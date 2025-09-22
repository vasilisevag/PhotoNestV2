#ifndef X_TASK_H
#define X_TASK_H

#include "x_eventloop.h"
#include <functional>
#include <future>
#include <QMetaObject>
#include <QGuiApplication>

template <typename R>
struct X_SharedState {

    using Task = std::function<void(const R&)>;

    X_SharedState() : m_future(m_promise.get_future().share())
    {

    }

    void setValue(R value) {
        std::lock_guard lock(m_mutex);
        m_promise.set_value(value);
        auto conts = continuations;
        for (auto& cont : conts)
            X_EventLoop::post([cont, value]() mutable {cont(value);});
    }

    R get() {
        return m_future.get();
    }

    void addContinuation(Task task)
    {
        std::lock_guard lock(m_mutex);
        continuations.push_back(task);
    }

    std::promise<R> m_promise;
    std::shared_future<R> m_future;
    std::mutex m_mutex;
    std::vector<Task> continuations;
};


template <>
struct X_SharedState<void> {

    using Task = std::function<void()>;

    X_SharedState() : m_future(m_promise.get_future().share())
    {

    }

    void setValue() {
        std::lock_guard lock(m_mutex);
        m_promise.set_value();
        auto conts = continuations;
        for (auto& cont : conts)
            X_EventLoop::post([cont]() mutable {cont();});
    }

    void get() {
        return m_future.get();
    }

    void addContinuation(Task task)
    {
        std::lock_guard lock(m_mutex);
        continuations.push_back(task);
    }

    std::promise<void> m_promise;
    std::shared_future<void> m_future;
    std::mutex m_mutex;
    std::vector<Task> continuations;
};


template <typename R>
class X_Task {

    using State = X_SharedState<R>;

public:
    explicit X_Task(std::shared_ptr<State> state) : m_state(std::move(state))
    {

    }

    static X_Task<R> make() {
        return X_Task<R>(std::make_shared<State>());
    }

    void setValue(R value) {
        m_state->setValue(std::move(value));
    }

    R get() {
        return m_state->get();
    }

    template <typename F>
    auto then(F&& f) {
        using FR = std::invoke_result_t<F, R>;
        auto nextState = std::make_shared<X_SharedState<FR>>();

        auto callable = [f = std::forward<F>(f), nextState](const R& value) mutable {
            try {
                if constexpr (std::is_void_v<FR>) {
                    f(value);
                    nextState->setValue();
                } else {
                    FR result = f(value);
                    nextState->setValue(std::move(result));
                }
            } catch (...) {

            }
        };

        if (m_state->m_future.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            X_EventLoop::post([callable, value = get()]() mutable {callable(value);});
        } else {
            m_state->addContinuation(callable);
        }

        return X_Task<FR>(nextState);
    }

    template <typename F>
    auto thenOnMainThread(F&& f) {
        using FR = std::invoke_result_t<F, R>;
        auto nextState = std::make_shared<X_SharedState<FR>>();

        auto callable = [f = std::forward<F>(f), nextState](const R& value) mutable {
            try {
                if constexpr (std::is_void_v<FR>) {
                    f(value);
                    nextState->setValue();
                } else {
                    FR result = f(value);
                    nextState->setValue(std::move(result));
                }
            } catch (...) {

            }
        };

        auto mainThreadCallable = [callable](const R& value) mutable {
            QMetaObject::invokeMethod(qApp, callable, Qt::QueuedConnection, value);
        };

        if (m_state->m_future.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            X_EventLoop::post([mainThreadCallable, value = get()]() mutable {mainThreadCallable(value);});
        } else {
            m_state->addContinuation(mainThreadCallable);
        }

        return X_Task<FR>(nextState);
    }

private:
    std::shared_ptr<State> m_state;
};


template <>
class X_Task<void> {

    using State = X_SharedState<void>;

public:
    explicit X_Task(std::shared_ptr<State> state) : m_state(std::move(state))
    {

    }

    static X_Task<void> make() {
        return X_Task<void>(std::make_shared<State>());
    }

    void setValue() {
        m_state->setValue();
    }

    void get() {
        return m_state->get();
    }

    template <typename F>
    auto then(F&& f) {
        using FR = std::invoke_result_t<F>;
        auto nextState = std::make_shared<X_SharedState<FR>>();

        auto callable = [f = std::forward<F>(f), nextState]() mutable {
            try {
                if constexpr (std::is_void_v<FR>) {
                    f();
                    nextState->setValue();
                } else {
                    FR result = f();
                    nextState->setValue(std::move(result));
                }
            } catch (...) {

            }
        };

        if (m_state->m_future.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            X_EventLoop::post([callable]() mutable {callable();});
        } else {
            m_state->addContinuation(callable);
        }

        return X_Task<FR>(nextState);
    }

    template <typename F>
    auto thenOnMainThread(F&& f) {
        using FR = std::invoke_result_t<F>;
        auto nextState = std::make_shared<X_SharedState<FR>>();

        auto callable = [f = std::forward<F>(f), nextState]() mutable {
            try {
                if constexpr (std::is_void_v<FR>) {
                    f();
                    nextState->setValue();
                } else {
                    FR result = f();
                    nextState->setValue(std::move(result));
                }
            } catch (...) {

            }
        };

        auto mainThreadCallable = [callable]() mutable {
            QMetaObject::invokeMethod(qApp, callable, Qt::QueuedConnection);
        };

        if (m_state->m_future.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            X_EventLoop::post([mainThreadCallable]() mutable {mainThreadCallable();});
        } else {
            m_state->addContinuation(mainThreadCallable);
        }

        return X_Task<FR>(nextState);
    }

private:
    std::shared_ptr<State> m_state;
};

#endif // X_TASK_H
