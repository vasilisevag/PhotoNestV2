#include "x_eventloop.h"

X_EventLoop::X_EventLoop() : m_pool(32/*std::thread::hardware_concurrency()*/)
{
    m_loopThread = std::move(std::thread([this](){run();}));
}

X_EventLoop::~X_EventLoop()
{
    stop();
}

void X_EventLoop::post(Task task)
{
    smp_eventLoop->postImplementation(std::move(task));
}

void X_EventLoop::postDelayed(Task task, std::chrono::milliseconds delay)
{
    smp_eventLoop->postDelayedImplementation(std::move(task), delay);
}

void X_EventLoop::run()
{
    smp_eventLoop->runImplementation();
}

void X_EventLoop::stop()
{
    smp_eventLoop->stopImplementation();
}

void X_EventLoop::postImplementation(Task task)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_tasks.push(std::move(task));
    m_cv.notify_one();
}

void X_EventLoop::postDelayedImplementation(Task task, std::chrono::milliseconds delay) {
    auto time = std::chrono::steady_clock::now() + delay;
    std::lock_guard<std::mutex> lock(m_mutex);
    m_delayedTasks.push({time, std::move(task)});
    m_cv.notify_one();
}

void X_EventLoop::runImplementation() {
    m_running = true;

    while (m_running) {
        Task task;

        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_tasks.empty() && m_delayedTasks.empty())
            m_cv.wait(lock);

        auto now = std::chrono::steady_clock::now();
        while (!m_delayedTasks.empty() && m_delayedTasks.top().time <= now) {
            m_pool.submit(std::move(m_delayedTasks.top().task));
            m_delayedTasks.pop();
        }

        while (!m_tasks.empty()) {
            m_pool.submit(std::move(m_tasks.front()));
            m_tasks.pop();
        }
    }
}

void X_EventLoop::stopImplementation() {
    m_running = false;
    m_loopThread.join();
}

X_EventLoop* X_EventLoop::smp_eventLoop = new X_EventLoop;
