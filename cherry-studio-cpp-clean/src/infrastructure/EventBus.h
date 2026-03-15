#pragma once

#include <functional>
#include <map>
#include <vector>
#include <typeinfo>
#include <memory>
#include <any>
#include <queue>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <cstdint>

namespace cs {

/// 事件处理器类型定义（可调用对象）
template<typename Event>
using EventHandler = std::function<void(const Event&)>;

/// 事件优先级
enum class EventPriority : int {
    Low = 0,
    Normal = 10,
    High = 20,
    Critical = 30
};

/// 事件总线 - C++20 类型安全的事件发布/订阅系统
/// 
/// 用法：
///   EventBus::Subscribe<MyEvent>([](const MyEvent& e) { ... });
///   EventBus::Publish(myEvent);
class EventBus {
public:
    /// 获取单例实例
    static EventBus& Instance();

    /// 订阅事件（使用 Lambda 或 std::function）
    template<typename Event>
    void Subscribe(EventHandler<Event> handler, EventPriority priority = EventPriority::Normal) {
        const auto& type_info = typeid(Event);
        const std::string typeName = type_info.name();
        
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        auto& handlers = subscriptions_[typeName];
        handlers.push_back(std::make_any<std::pair<int, EventHandler<Event>>>(
            std::make_pair(static_cast<int>(priority), handler)
        ));
        
        // Sort by priority (descending)
        // Note: This is simplified; proper implementation would maintain priority queue
    }

    /// 发布事件 - 同步模式
    template<typename Event>
    void Publish(const Event& event) {
        const auto& type_info = typeid(Event);
        const std::string typeName = type_info.name();
        
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        auto it = subscriptions_.find(typeName);
        if (it != subscriptions_.end()) {
            for (const auto& handlerAny : it->second) {
                try {
                    auto pair = std::any_cast<std::pair<int, EventHandler<Event>>>(handlerAny);
                    pair.second(event);
                } catch (const std::bad_any_cast&) {
                    // Handler doesn't match this event type - skip silently
                }
            }
        }
    }

    /// 异步发布事件（加入队列，由后台线程处理）
    /// 注意：此实现为基础版本，完整版应有真正的异步线程池
    template<typename Event>
    void PublishAsync(const Event& event) {
        // 简化实现：直接发布，生产环境应使用真正的异步队列
        Publish(event);
    }

    /// 取消订阅所有事件处理器（实现困难，暂不支持）
    template<typename Event>
    void Unsubscribe() {
        const auto& type_info = typeid(Event);
        const std::string typeName = type_info.name();
        
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        subscriptions_.erase(typeName);
    }

    /// 清除所有订阅
    void ClearAllSubscriptions() {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        subscriptions_.clear();
    }

    /// 销毁实例（应用关闭时调用）
    static void Shutdown() {
        std::lock_guard<std::recursive_mutex> lock(Instance().mutex_);
        Instance().subscriptions_.clear();
    }

private:
    // 单例 - 删除拷贝和移动构造
    EventBus() = default;
    ~EventBus() = default;
    EventBus(const EventBus&) = delete;
    EventBus(EventBus&&) = delete;
    EventBus& operator=(const EventBus&) = delete;
    EventBus& operator=(EventBus&&) = delete;

    mutable std::recursive_mutex mutex_;
    std::map<std::string, std::vector<std::any>> subscriptions_;
};

// 实现单例模式
inline EventBus& EventBus::Instance() {
    static EventBus instance;
    return instance;
}

} // namespace cs
