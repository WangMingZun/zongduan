#include "ThreadPool.h"
#include "Logger.h"
#include <functional>
#include <algorithm>
#include <execution>

namespace cs {

struct ThreadPool::PoolImpl {
    std::vector<std::thread> io_threads;
    std::vector<std::thread> cpu_threads;
    std::vector<std::thread> timer_threads;
    std::vector<std::queue<std::function<void()>>> task_queues;
    std::vector<std::mutex> queue_mutexes;
    std::vector<std::condition_variable> condition_vars;
    std::atomic<bool> should_stop{false};

    PoolImpl() : task_queues(3), queue_mutexes(3), condition_vars(3) {}
};

ThreadPool::ThreadPool() : pimpl_(std::make_unique<PoolImpl>()) {}

ThreadPool::~ThreadPool() {
    Shutdown();
}

ThreadPool& ThreadPool::Instance() {
    static ThreadPool instance;
    return instance;
}

void ThreadPool::Initialize(size_t io_threads, size_t cpu_threads) {
    if (!pimpl_->io_threads.empty() || !pimpl_->cpu_threads.empty()) {
        CS_LOG_WARN("ThreadPool", "Thread pool already initialized");
        return;
    }

    // Create IO threads
    for (size_t i = 0; i < io_threads; ++i) {
        pimpl_->io_threads.emplace_back([this, i]() {
            while (true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(pimpl_->queue_mutexes[static_cast<int>(ThreadPoolType::IO)]);
                    pimpl_->condition_vars[static_cast<int>(ThreadPoolType::IO)].wait(lock, [this] {
                        return pimpl_->should_stop.load() || !pimpl_->task_queues[static_cast<int>(ThreadPoolType::IO)].empty();
                    });

                    if (pimpl_->should_stop.load() && pimpl_->task_queues[static_cast<int>(ThreadPoolType::IO)].empty()) {
                        return;
                    }

                    task = std::move(pimpl_->task_queues[static_cast<int>(ThreadPoolType::IO)].front());
                    pimpl_->task_queues[static_cast<int>(ThreadPoolType::IO)].pop();
                }

                try {
                    task();
                } catch (const std::exception& e) {
                    CS_LOG_ERROR("ThreadPool", std::string("IO thread task exception: ") + e.what());
                }
            }
        });
    }

    // Create CPU threads
    for (size_t i = 0; i < cpu_threads; ++i) {
        pimpl_->cpu_threads.emplace_back([this, i]() {
            while (true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(pimpl_->queue_mutexes[static_cast<int>(ThreadPoolType::CPU)]);
                    pimpl_->condition_vars[static_cast<int>(ThreadPoolType::CPU)].wait(lock, [this] {
                        return pimpl_->should_stop.load() || !pimpl_->task_queues[static_cast<int>(ThreadPoolType::CPU)].empty();
                    });

                    if (pimpl_->should_stop.load() && pimpl_->task_queues[static_cast<int>(ThreadPoolType::CPU)].empty()) {
                        return;
                    }

                    task = std::move(pimpl_->task_queues[static_cast<int>(ThreadPoolType::CPU)].front());
                    pimpl_->task_queues[static_cast<int>(ThreadPoolType::CPU)].pop();
                }

                try {
                    task();
                } catch (const std::exception& e) {
                    CS_LOG_ERROR("ThreadPool", std::string("CPU thread task exception: ") + e.what());
                }
            }
        });
    }

    // Create Timer threads
    pimpl_->timer_threads.emplace_back([this]() {
        while (true) {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> lock(pimpl_->queue_mutexes[static_cast<int>(ThreadPoolType::Timer)]);
                pimpl_->condition_vars[static_cast<int>(ThreadPoolType::Timer)].wait(lock, [this] {
                    return pimpl_->should_stop.load() || !pimpl_->task_queues[static_cast<int>(ThreadPoolType::Timer)].empty();
                });

                if (pimpl_->should_stop.load() && pimpl_->task_queues[static_cast<int>(ThreadPoolType::Timer)].empty()) {
                    return;
                }

                task = std::move(pimpl_->task_queues[static_cast<int>(ThreadPoolType::Timer)].front());
                pimpl_->task_queues[static_cast<int>(ThreadPoolType::Timer)].pop();
            }

            try {
                task();
            } catch (const std::exception& e) {
                CS_LOG_ERROR("ThreadPool", std::string("Timer thread task exception: ") + e.what());
            }
        }
    });

    CS_LOG_INFO("ThreadPool", "Initialized IO threads: " + std::to_string(io_threads) + 
                              ", CPU threads: " + std::to_string(cpu_threads));
}

void ThreadPool::Shutdown() {
    if (pimpl_->should_stop.exchange(true)) {
        return; // Already shutting down
    }

    CS_LOG_INFO("ThreadPool", "Shutting down thread pool");

    // Notify all condition variables
    for (auto& cv : pimpl_->condition_vars) {
        cv.notify_all();
    }

    // Join IO threads
    for (auto& thread : pimpl_->io_threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    // Join CPU threads
    for (auto& thread : pimpl_->cpu_threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    // Join Timer threads
    for (auto& thread : pimpl_->timer_threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    pimpl_->io_threads.clear();
    pimpl_->cpu_threads.clear();
    pimpl_->timer_threads.clear();
}

template<typename Func, typename... Args>
auto ThreadPool::Submit(ThreadPoolType type, Func&& func, Args&&... args) -> std::future<typename std::invoke_result<Func, Args...>::type> {
    using return_type = typename std::invoke_result<Func, Args...>::type;

    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<Func>(func), std::forward<Args>(args)...)
    );

    std::future<return_type> result = task->get_future();

    {
        std::unique_lock<std::mutex> lock(pimpl_->queue_mutexes[static_cast<int>(type)]);
        if (pimpl_->should_stop.load()) {
            throw std::runtime_error("Thread pool is shutting down");
        }

        pimpl_->task_queues[static_cast<int>(type)].emplace([task](){
            (*task)();
        });
    }

    pimpl_->condition_vars[static_cast<int>(type)].notify_one();

    return result;
}
} // namespace cs
