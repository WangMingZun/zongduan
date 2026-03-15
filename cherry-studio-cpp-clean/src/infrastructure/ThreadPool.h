#pragma once

#include <string>
#include <vector>
#include <functional>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <future>
#include <atomic>
#include <memory>

namespace cs {

enum class ThreadPoolType {
    IO,      // For I/O operations (HTTP, File, etc.)
    CPU,     // For CPU-bound operations
    Timer    // For timed operations
};

class ThreadPool {
public:
    static ThreadPool& Instance();

    void Initialize(size_t io_threads = 8, size_t cpu_threads = 4);
    void Shutdown();

    // Submit task to IO thread pool and return future
    template<typename Func, typename... Args>
    auto SubmitIO(Func&& func, Args&&... args) -> std::future<typename std::invoke_result<Func, Args...>::type> {
        return Submit(ThreadPoolType::IO, std::forward<Func>(func), std::forward<Args>(args)...);
    }

    // Submit task to CPU thread pool and return future
    template<typename Func, typename... Args>
    auto SubmitCPU(Func&& func, Args&&... args) -> std::future<typename std::invoke_result<Func, Args...>::type> {
        return Submit(ThreadPoolType::CPU, std::forward<Func>(func), std::forward<Args>(args)...);
    }

    // Submit task to Timer thread pool and return future
    template<typename Func, typename... Args>
    auto SubmitTimer(Func&& func, Args&&... args) -> std::future<typename std::invoke_result<Func, Args...>::type> {
        return Submit(ThreadPoolType::Timer, std::forward<Func>(func), std::forward<Args>(args)...);
    }

    ~ThreadPool();

private:
    ThreadPool();

    template<typename Func, typename... Args>
    auto Submit(ThreadPoolType type, Func&& func, Args&&... args) -> std::future<typename std::invoke_result<Func, Args...>::type>;

    struct PoolImpl;
    std::unique_ptr<PoolImpl> pimpl_;
};

} // namespace cs
