#include "ToolAssistant.h"
#include "infrastructure/Logger.h"
#include "infrastructure/ThreadPool.h"
#include <sstream>
#include <algorithm>

namespace cs {

class ToolAssistant::Impl {
public:
    ToolAssistantConfig config;
    std::vector<Tool> tools;
    ToolExecutor executor;
    std::mutex mutex;
    
    struct Stats {
        int total_tool_calls = 0;
        int successful_calls = 0;
        int failed_calls = 0;
        double total_time_ms = 0.0;
    } stats;
};

ToolAssistant::ToolAssistant() : pimpl_(std::make_unique<Impl>()) {
    CS_LOG_INFO("ToolAssistant", "ToolAssistant initialized");
}

ToolAssistant::~ToolAssistant() = default;

ToolAssistant& ToolAssistant::Instance() {
    static ToolAssistant instance;
    return instance;
}

void ToolAssistant::SetConfig(const ToolAssistantConfig& config) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config = config;
    CS_LOG_INFO("ToolAssistant", "Config updated");
}

const ToolAssistantConfig& ToolAssistant::GetConfig() const {
    return pimpl_->config;
}

bool ToolAssistant::IsEnabled() const {
    return pimpl_->config.enabled;
}

void ToolAssistant::SetStrategy(EnhancementStrategy strategy) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config.strategy = strategy;
}

bool ToolAssistant::NeedsAssistance(const ModelCapabilities& caps) const {
    return !caps.supports_function_calling;
}

// ==================== Tool Management ====================

void ToolAssistant::RegisterTool(const Tool& tool) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    auto it = std::find_if(pimpl_->tools.begin(), pimpl_->tools.end(),
        [&tool](const Tool& t) { return t.name == tool.name; });
    if (it != pimpl_->tools.end()) {
        *it = tool;
        CS_LOG_INFO("ToolAssistant", "Tool updated: " + tool.name);
    } else {
        pimpl_->tools.push_back(tool);
        CS_LOG_INFO("ToolAssistant", "Tool registered: " + tool.name);
    }
}

void ToolAssistant::RegisterTools(const std::vector<Tool>& tools) {
    for (const auto& tool : tools) {
        RegisterTool(tool);
    }
}

void ToolAssistant::UnregisterTool(const std::string& tool_name) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->tools.erase(
        std::remove_if(pimpl_->tools.begin(), pimpl_->tools.end(),
            [&tool_name](const Tool& t) { return t.name == tool_name; }),
        pimpl_->tools.end()
    );
    CS_LOG_INFO("ToolAssistant", "Tool unregistered: " + tool_name);
}

std::vector<Tool> ToolAssistant::GetAvailableTools() const {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    return pimpl_->tools;
}

std::optional<Tool> ToolAssistant::GetTool(const std::string& tool_name) const {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    auto it = std::find_if(pimpl_->tools.begin(), pimpl_->tools.end(),
        [&tool_name](const Tool& t) { return t.name == tool_name; });
    if (it != pimpl_->tools.end()) {
        return *it;
    }
    return std::nullopt;
}

void ToolAssistant::SetToolExecutor(ToolExecutor executor) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->executor = executor;
}

// ==================== Tool Selection ====================

std::vector<Tool> ToolAssistant::SelectTools(const std::string& user_query, int max_tools) {
    CS_LOG_INFO("ToolAssistant", "Selecting tools for query: " + user_query);
    
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    
    if (pimpl_->tools.empty()) {
        return {};
    }
    
    // 简化的工具选择逻辑（实际应调用LLM）
    std::vector<std::pair<Tool, int>> scored_tools;
    
    std::string lower_query = user_query;
    std::transform(lower_query.begin(), lower_query.end(), lower_query.begin(), ::tolower);
    
    for (const auto& tool : pimpl_->tools) {
        int score = 0;
        
        // 检查工具名称和描述是否匹配查询
        std::string lower_desc = tool.description;
        std::transform(lower_desc.begin(), lower_desc.end(), lower_desc.begin(), ::tolower);
        
        // 简单关键词匹配
        if (lower_query.find(tool.name) != std::string::npos) {
            score += 100;
        }
        
        if (lower_query.find("calculate") != std::string::npos && tool.name.find("calcul") != std::string::npos) {
            score += 50;
        }
        
        if (lower_query.find("search") != std::string::npos && tool.name.find("search") != std::string::npos) {
            score += 50;
        }
        
        if (lower_query.find("file") != std::string::npos && tool.name.find("file") != std::string::npos) {
            score += 50;
        }
        
        scored_tools.push_back({tool, score});
    }
    
    // 按分数排序
    std::sort(scored_tools.begin(), scored_tools.end(),
        [](const auto& a, const auto& b) { return a.second > b.second; });
    
    // 返回前N个工具
    std::vector<Tool> selected;
    int count = std::min(max_tools, static_cast<int>(scored_tools.size()));
    for (int i = 0; i < count; i++) {
        if (scored_tools[i].second > 0) {
            selected.push_back(scored_tools[i].first);
        }
    }
    
    CS_LOG_INFO("ToolAssistant", "Selected " + std::to_string(selected.size()) + " tools");
    
    return selected;
}

std::future<std::vector<Tool>> ToolAssistant::SelectToolsAsync(const std::string& user_query, int max_tools) {
    return ThreadPool::Instance().SubmitIO([this, user_query, max_tools]() {
        return SelectTools(user_query, max_tools);
    });
}

// ==================== Tool Prompt Building ====================

std::string ToolAssistant::BuildToolPrompt(const std::string& user_query, const std::vector<Tool>& available_tools) {
    CS_LOG_INFO("ToolAssistant", "Building tool prompt");
    
    std::string prompt = user_query + "\n\n";
    
    if (!available_tools.empty()) {
        prompt += pimpl_->config.tool_selection_prompt + "\n\n";
        
        // 格式化工具列表
        std::string tools_str;
        for (const auto& tool : available_tools) {
            tools_str += "- " + tool.name + ": " + tool.description + "\n";
        }
        
        // 替换模板变量
        size_t pos = prompt.find("{{tools}}");
        if (pos != std::string::npos) {
            prompt.replace(pos, 9, tools_str);
        }
        
        prompt += "\n" + pimpl_->config.tool_simulation_prompt + "\n\n";
    }
    
    return prompt;
}

// ==================== Tool Call Parsing ====================

SimulatedToolCall ToolAssistant::ParseToolCall(const std::string& model_response) {
    CS_LOG_INFO("ToolAssistant", "Parsing tool call from response");
    
    SimulatedToolCall result;
    result.raw_response = model_response;
    result.parse_success = false;
    
    try {
        // 尝试解析JSON格式的工具调用
        auto json_start = model_response.find('{');
        auto json_end = model_response.rfind('}');
        
        if (json_start != std::string::npos && json_end != std::string::npos && json_end > json_start) {
            std::string json_str = model_response.substr(json_start, json_end - json_start + 1);
            
            nlohmann::json j = nlohmann::json::parse(json_str);
            
            if (j.contains("tool") && j.contains("parameters")) {
                ToolCall call;
                call.id = "call_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
                call.tool_name = j["tool"];
                call.arguments = j["parameters"];
                call.timestamp = std::chrono::system_clock::now();
                
                result.tool_calls.push_back(call);
                result.parse_success = true;
                
                CS_LOG_INFO("ToolAssistant", "Successfully parsed tool call: " + call.tool_name);
            }
        }
        
        if (!result.parse_success) {
            result.parse_error = "No valid tool call found in response";
            CS_LOG_WARN("ToolAssistant", "Failed to parse tool call: " + result.parse_error);
        }
        
    } catch (const std::exception& e) {
        result.parse_error = e.what();
        CS_LOG_ERROR("ToolAssistant", "Error parsing tool call: " + result.parse_error);
    }
    
    return result;
}

// ==================== Tool Execution ====================

ToolResult ToolAssistant::ExecuteTool(const ToolCall& call) {
    auto start_time = std::chrono::steady_clock::now();
    
    CS_LOG_INFO("ToolAssistant", "Executing tool: " + call.tool_name);
    
    ToolResult result;
    result.call_id = call.id;
    result.success = false;
    
    if (!pimpl_->executor) {
        result.error = "No tool executor configured";
        CS_LOG_ERROR("ToolAssistant", result.error);
        return result;
    }
    
    try {
        result = pimpl_->executor(call);
        
        auto end_time = std::chrono::steady_clock::now();
        result.duration_ms = static_cast<int>(
            std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count()
        );
        
        {
            std::lock_guard<std::mutex> lock(pimpl_->mutex);
            pimpl_->stats.total_tool_calls++;
            if (result.success) {
                pimpl_->stats.successful_calls++;
            } else {
                pimpl_->stats.failed_calls++;
            }
            pimpl_->stats.total_time_ms += result.duration_ms;
        }
        
        CS_LOG_INFO("ToolAssistant", "Tool execution " + std::string(result.success ? "succeeded" : "failed") + 
                    " in " + std::to_string(result.duration_ms) + "ms");
        
    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
        result.duration_ms = static_cast<int>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - start_time
            ).count()
        );
        
        {
            std::lock_guard<std::mutex> lock(pimpl_->mutex);
            pimpl_->stats.total_tool_calls++;
            pimpl_->stats.failed_calls++;
            pimpl_->stats.total_time_ms += result.duration_ms;
        }
        
        CS_LOG_ERROR("ToolAssistant", "Tool execution failed: " + result.error);
    }
    
    return result;
}

std::vector<ToolResult> ToolAssistant::ExecuteTools(const std::vector<ToolCall>& calls) {
    std::vector<ToolResult> results;
    results.reserve(calls.size());
    
    for (const auto& call : calls) {
        results.push_back(ExecuteTool(call));
    }
    
    return results;
}

// ==================== Complete Flow ====================

std::string ToolAssistant::EnhanceQuery(const std::string& user_query) {
    CS_LOG_INFO("ToolAssistant", "Enhancing query with tool assistance");
    
    auto selected_tools = SelectTools(user_query);
    
    if (selected_tools.empty()) {
        CS_LOG_INFO("ToolAssistant", "No tools selected, returning original query");
        return user_query;
    }
    
    return BuildToolPrompt(user_query, selected_tools);
}

std::vector<ToolResult> ToolAssistant::ProcessResponse(const std::string& model_response) {
    CS_LOG_INFO("ToolAssistant", "Processing model response for tool calls");
    
    auto simulated_call = ParseToolCall(model_response);
    
    if (!simulated_call.parse_success) {
        CS_LOG_INFO("ToolAssistant", "No tool calls found in response");
        return {};
    }
    
    return ExecuteTools(simulated_call.tool_calls);
}

std::string ToolAssistant::RunToolLoop(const std::string& user_query, std::function<std::string(const std::string&)> llm_callback, int max_iterations) {
    CS_LOG_INFO("ToolAssistant", "Starting tool loop, max iterations: " + std::to_string(max_iterations));
    
    std::string current_query = EnhanceQuery(user_query);
    std::string final_answer;
    
    for (int i = 0; i < max_iterations; i++) {
        CS_LOG_INFO("ToolAssistant", "Tool loop iteration " + std::to_string(i + 1) + "/" + std::to_string(max_iterations));
        
        // 调用LLM
        std::string response = llm_callback(current_query);
        
        // 检查是否需要工具调用
        auto tool_results = ProcessResponse(response);
        
        if (tool_results.empty()) {
            // 没有工具调用，得到最终答案
            final_answer = response;
            CS_LOG_INFO("ToolAssistant", "Tool loop completed at iteration " + std::to_string(i + 1));
            break;
        }
        
        // 有工具调用，将结果注入到下一轮查询
        std::string tool_results_str;
        for (const auto& result : tool_results) {
            if (result.success) {
                tool_results_str += "Tool " + result.call_id + " result: " + result.content + "\n";
            } else {
                tool_results_str += "Tool " + result.call_id + " error: " + result.error + "\n";
            }
        }
        
        current_query = response + "\n\nTool results:\n" + tool_results_str + "\nPlease continue based on these results.";
    }
    
    if (final_answer.empty()) {
        final_answer = "Tool loop reached maximum iterations without completion";
        CS_LOG_WARN("ToolAssistant", "Tool loop reached max iterations");
    }
    
    return final_answer;
}

} // namespace cs
