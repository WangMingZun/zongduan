#pragma once

#include <string>
#include <memory>
#include <functional>

namespace cs {

class AutomationEngine {
public:
    using NodeExecuteCallback = std::function<void(const std::string& nodeId, bool success, const std::string& result)>;
    using FlowStatusCallback = std::function<void(const std::string& flowId, const std::string& status, const std::string& message)>;

    static AutomationEngine& Instance();

    bool ExecuteFlow(const std::string& flowId, NodeExecuteCallback nodeCb = nullptr, FlowStatusCallback flowCb = nullptr);
    bool ExecuteFlowAsync(const std::string& flowId, NodeExecuteCallback nodeCb = nullptr, FlowStatusCallback flowCb = nullptr);
    void StopFlow(const std::string& flowId);
    void PauseFlow(const std::string& flowId);
    void ResumeFlow(const std::string& flowId);

    bool IsFlowRunning(const std::string& flowId) const;
    bool IsFlowPaused(const std::string& flowId) const;

private:
    AutomationEngine();
    ~AutomationEngine();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs