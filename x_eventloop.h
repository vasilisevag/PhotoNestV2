#ifndef X_EVENTLOOP_H
#define X_EVENTLOOP_H

#include <functional>
#include <queue>
#include <mutex>
#include "x_threadpool.h"

using Task = std::function<void()>;

struct DelayedTask {
    std::chrono::steady_clock::time_point time;
    Task task;
    bool operator<(const DelayedTask& other) const {
        return time > other.time;
    }
};


class X_EventLoop {

public:
    static void post(Task task);
    static void postDelayed(Task task, std::chrono::milliseconds delay);
    static void run();
    static void stop();

protected:
    X_EventLoop();
    ~X_EventLoop();
    void postImplementation(Task task);
    void postDelayedImplementation(Task task, std::chrono::milliseconds delay);
    void runImplementation();
    void stopImplementation();

private:
    std::queue<Task> m_tasks;
    std::priority_queue<DelayedTask> m_delayedTasks;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    bool m_running = false;
    X_ThreadPool m_pool;
    std::thread m_loopThread;
    static X_EventLoop* smp_eventLoop;
};

#endif // X_EVENTLOOP_H
