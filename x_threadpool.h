#ifndef X_THREADPOOL_H
#define X_THREADPOOL_H

#include <functional>
#include <thread>
#include <queue>
#include <mutex>

class X_ThreadPool {

public:
    using Task = std::function<void()>;
    X_ThreadPool(size_t n);
    ~X_ThreadPool();
    void submit(Task task);

private:
    std::vector<std::thread> m_workers;
    std::queue<Task> m_tasks;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    bool m_stop;
};

#endif // X_THREADPOOL_H
