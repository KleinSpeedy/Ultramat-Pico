#pragma once

#include <pico/util/queue.h>

#include <optional>

namespace Ultramat::Util {

enum class SpinlockNum : uint
{
    InQ = 0,
    OutQ
};

template <class T, size_t N> class PicoQueue
{
public:
    // thread unsafe queue without spin lock
    PicoQueue<T, N>()
    {
        queue_init(&queue_, sizeof(T), N);
    }

    // thread safe queue with spin lock
    PicoQueue<T, N>(const SpinlockNum lockNum)
    {
        const auto num = static_cast<uint>(lockNum);
        queue_init_with_spinlock(&queue_, sizeof(T), N, num);
    }

    ~PicoQueue()
    {
        queue_free(&queue_);
    }

    [[nodiscard]] bool isEmpty()
    {
        return queue_is_empty(&queue_);
    }

    [[nodiscard]] bool isFull()
    {
        return queue_is_full(&queue_);
    }

    // Blocks if queue is full!
    void add(const T &elem)
    {
        queue_add_blocking(&queue_, &elem);
    }

    [[nodiscard]] std::optional<T> pop()
    {
        if(isEmpty())
            return std::nullopt;
        T elem;
        queue_remove_blocking(&queue_, &elem);
        return {elem};
    }

private:
    // queue handle
    queue_t queue_;
};

} // namespace Ultramat::Util
