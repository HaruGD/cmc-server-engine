#pragma once

#include "Common.h"
#include <Queue>
#include <mutex>

template <typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;
    mutable std::mutex mutex;
    std::condition_variable cond;

public:
    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            queue.push(std::move(value));
        }
        cond.notify_one();
    }

    //std::optional<std::string> wait_and_pop() {
    //    std::unique_lock<std::mutex> lock(mutex);
    //    cond.wait(lock, [this] { return !queue.empty(); });

    //    std::string value = std::move(queue.front());
    //    queue.pop();
    //    return value;
    //}

    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(mutex);

        if (queue.empty()) {
            return false;
        }

        value = std::move(queue.front());
        queue.pop();
        return true;
    }
};