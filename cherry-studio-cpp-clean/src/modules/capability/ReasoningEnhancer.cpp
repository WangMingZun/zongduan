#include "ReasoningEnhancer.h"
#include "infrastructure/Logger.h"
#include "infrastructure/ThreadPool.h"
#include <sstream>
#include <algorithm>

namespace cs {

// ==================== Plan ====================

std::string Plan::ToString() const {
    std::ostringstream oss;
    oss << "Task: " << original_task << "\n";
    oss << "Overall Approach: " << overall_approach << "\n";
    oss << "Expected Output: " << expected_output << "\n";
    oss << "Success Criteria: " << success_criteria << "\n";
    oss << "Steps:\n";
    for (const auto& step : steps) {
        oss << "  [" << step.step_id << "] " << step.title << ": " << step.description << "\n";
    }
    return oss.str();
}

// ==================== ReasoningEnhancer::Impl ====================

class ReasoningEnhancer::Impl {
public:
    ReasoningConfig config;
    std::mutex mutex;
    
    // 统计信息
    struct Stats {
        int total_plans = 0;
        int total_reflections = 0;
        int total_enhancements = 0;
        double total_time_ms = 0.0;
    } stats;
};

// ==================== ReasoningEnhancer ====================

ReasoningEnhancer::ReasoningEnhancer() : pimpl_(std::make_unique<Impl>()) {
    CS_LOG_INFO("ReasoningEnhancer", "ReasoningEnhancer initialized");
}

ReasoningEnhancer::~ReasoningEnhancer() = default;

ReasoningEnhancer& ReasoningEnhancer::Instance() {
    static ReasoningEnhancer instance;
    return instance;
}

void ReasoningEnhancer::SetConfig(const ReasoningConfig& config) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config = config;
    CS_LOG_INFO("ReasoningEnhancer", "Config updated, enabled: " + std::string(config.enabled ? "true" : "false"));
}

const ReasoningConfig& ReasoningEnhancer::GetConfig() const {
    return pimpl_->config;
}

bool ReasoningEnhancer::IsEnabled() const {
    return pimpl_->config.enabled;
}

void ReasoningEnhancer::SetMode(ReasoningMode mode) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config.mode = mode;
    CS_LOG_INFO("ReasoningEnhancer", "Mode set to: " + std::to_string(static_cast<int>(mode)));
}

// ==================== DecomposeTask ====================

Plan ReasoningEnhancer::DecomposeTask(const std::string& task, const std::string& context) {
    auto start_time = std::chrono::steady_clock::now();
    
    CS_LOG_INFO("ReasoningEnhancer", "Decomposing task: " + task);
    
    Plan plan;
    plan.task_id = "plan_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
    plan.original_task = task;
    plan.created_at = std::chrono::system_clock::now();
    
    // 简化的任务分解逻辑（实际应调用LLM）
    // 这里使用启发式规则进行演示
    
    // 分析任务类型
    if (task.find("calculate") != std::string::npos || 
        task.find("compute") != std::string::npos ||
        task.find("math") != std::string::npos) {
        // 数学计算任务
        plan.overall_approach = "Break down the calculation into logical steps";
        plan.expected_output = "Accurate mathematical result";
        plan.success_criteria = "Result verified by alternative method";
        
        PlanStep step1;
        step1.step_id = 1;
        step1.title = "Understand the problem";
        step1.description = "Identify what needs to be calculated";
        step1.estimated_time_seconds = 5;
        step1.requires_tools = false;
        plan.steps.push_back(step1);
        
        PlanStep step2;
        step2.step_id = 2;
        step2.title = "Formulate approach";
        step2.description = "Determine the mathematical method";
        step2.estimated_time_seconds = 10;
        step2.requires_tools = false;
        plan.steps.push_back(step2);
        
        PlanStep step3;
        step3.step_id = 3;
        step3.title = "Execute calculation";
        step3.description = "Perform the calculation";
        step3.estimated_time_seconds = 15;
        step3.requires_tools = true;
        step3.required_tools = {"calculator"};
        plan.steps.push_back(step3);
        
        PlanStep step4;
        step4.step_id = 4;
        step4.title = "Verify result";
        step4.description = "Check the result for accuracy";
        step4.estimated_time_seconds = 10;
        step4.requires_tools = false;
        plan.steps.push_back(step4);
        
    } else if (task.find("write") != std::string::npos || 
               task.find("create") != std::string::npos ||
               task.find("generate") != std::string::npos) {
        // 创作类任务
        plan.overall_approach = "Plan, draft, review, and refine";
        plan.expected_output = "High-quality written content";
        plan.success_criteria = "Meets requirements and quality standards";
        
        PlanStep step1;
        step1.step_id = 1;
        step1.title = "Analyze requirements";
        step1.description = "Understand what needs to be written";
        step1.estimated_time_seconds = 10;
        step1.requires_tools = false;
        plan.steps.push_back(step1);
        
        PlanStep step2;
        step2.step_id = 2;
        step2.title = "Create outline";
        step2.description = "Structure the content";
        step2.estimated_time_seconds = 15;
        step2.requires_tools = false;
        plan.steps.push_back(step2);
        
        PlanStep step3;
        step3.step_id = 3;
        step3.title = "Write draft";
        step3.description = "Create the initial draft";
        step3.estimated_time_seconds = 60;
        step3.requires_tools = true;
        step3.required_tools = {"text_editor"};
        plan.steps.push_back(step3);
        
        PlanStep step4;
        step4.step_id = 4;
        step4.title = "Review and edit";
        step4.description = "Improve the draft";
        step4.estimated_time_seconds = 30;
        step4.requires_tools = false;
        plan.steps.push_back(step4);
        
    } else {
        // 默认通用任务分解
        plan.overall_approach = "Analyze, plan, execute, and verify";
        plan.expected_output = "Complete task successfully";
        plan.success_criteria = "All steps completed and verified";
        
        PlanStep step1;
        step1.step_id = 1;
        step1.title = "Understand requirements";
        step1.description = "Clarify what needs to be done";
        step1.estimated_time_seconds = 10;
        step1.requires_tools = false;
        plan.steps.push_back(step1);
        
        PlanStep step2;
        step2.step_id = 2;
        step2.title = "Plan approach";
        step2.description = "Determine how to accomplish the task";
        step2.estimated_time_seconds = 15;
        step2.requires_tools = false;
        plan.steps.push_back(step2);
        
        PlanStep step3;
        step3.step_id = 3;
        step3.title = "Execute task";
        step3.description = "Perform the actual work";
        step3.estimated_time_seconds = 60;
        step3.requires_tools = true;
        plan.steps.push_back(step3);
        
        PlanStep step4;
        step4.step_id = 4;
        step4.title = "Verify completion";
        step4.description = "Check that task is complete";
        step4.estimated_time_seconds = 10;
        step4.requires_tools = false;
        plan.steps.push_back(step4);
    }
    
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    {
        std::lock_guard<std::mutex> lock(pimpl_->mutex);
        pimpl_->stats.total_plans++;
        pimpl_->stats.total_time_ms += duration.count();
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "Task decomposition completed in " + std::to_string(duration.count()) + "ms, " + 
                std::to_string(plan.steps.size()) + " steps generated");
    
    return plan;
}

std::future<Plan> ReasoningEnhancer::DecomposeTaskAsync(const std::string& task, const std::string& context) {
    return ThreadPool::Instance().SubmitIO([this, task, context]() {
        return DecomposeTask(task, context);
    });
}

// ==================== Reflect ====================

ReflectionResult ReasoningEnhancer::Reflect(const std::string& question, const std::string& answer, const std::string& criteria) {
    auto start_time = std::chrono::steady_clock::now();
    
    CS_LOG_INFO("ReasoningEnhancer", "Reflecting on answer");
    
    ReflectionResult result;
    result.passed = true;
    result.confidence_score = 0.8;
    result.needs_replanning = false;
    
    // 简化的反思逻辑（实际应调用LLM）
    // 这里使用启发式规则进行演示
    
    // 检查答案长度
    if (answer.length() < 10) {
        result.issues.push_back("Answer is too short");
        result.passed = false;
        result.confidence_score -= 0.2;
    }
    
    // 检查是否包含"I don't know"或类似表达
    std::string lower_answer = answer;
    std::transform(lower_answer.begin(), lower_answer.end(), lower_answer.begin(), ::tolower);
    if (lower_answer.find("i don't know") != std::string::npos ||
        lower_answer.find("i'm not sure") != std::string::npos ||
        lower_answer.find("uncertain") != std::string::npos) {
        result.issues.push_back("Answer expresses uncertainty");
        result.passed = false;
        result.confidence_score -= 0.3;
    }
    
    // 检查是否包含具体细节
    bool has_details = answer.find("because") != std::string::npos ||
                       answer.find("for example") != std::string::npos ||
                       answer.find("specifically") != std::string::npos;
    if (!has_details) {
        result.suggestions.push_back("Add more specific details or examples");
        result.confidence_score -= 0.1;
    }
    
    // 检查语法和拼写（简化版）
    int question_marks = std::count(answer.begin(), answer.end(), '?');
    if (question_marks > 0) {
        result.issues.push_back("Answer contains questions instead of statements");
        result.passed = false;
        result.confidence_score -= 0.2;
    }
    
    // 生成改进建议
    if (!result.passed) {
        result.suggestions.push_back("Provide more specific information");
        result.suggestions.push_back("Use more confident language");
        result.suggestions.push_back("Add examples or evidence");
        
        // 生成修正后的答案（简化版）
        result.corrected_answer = "Based on the question, here's a more complete answer: " + answer;
        if (!has_details) {
            result.corrected_answer += " For example, [specific details would be added here].";
        }
    } else {
        result.corrected_answer = answer;
    }
    
    // 确保置信度在0-1范围内
    result.confidence_score = std::max(0.0, std::min(1.0, result.confidence_score));
    
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    {
        std::lock_guard<std::mutex> lock(pimpl_->mutex);
        pimpl_->stats.total_reflections++;
        pimpl_->stats.total_time_ms += duration.count();
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "Reflection completed in " + std::to_string(duration.count()) + "ms, " +
                (result.passed ? "passed" : "failed") + ", confidence: " + std::to_string(result.confidence_score));
    
    return result;
}

std::future<ReflectionResult> ReasoningEnhancer::ReflectAsync(const std::string& question, const std::string& answer, const std::string& criteria) {
    return ThreadPool::Instance().SubmitIO([this, question, answer, criteria]() {
        return Reflect(question, answer, criteria);
    });
}

// ==================== ThinkStepByStep ====================

std::string ReasoningEnhancer::ThinkStepByStep(const std::string& problem, bool show_working) {
    CS_LOG_INFO("ReasoningEnhancer", "Thinking step by step about: " + problem);
    
    std::string result;
    
    if (show_working) {
        result += "Let's think about this step by step:\n\n";
        result += "1. First, I need to understand what is being asked.\n";
        result += "   The problem is: " + problem + "\n\n";
        result += "2. Next, I should identify the key elements of this problem.\n";
        result += "   - What information is given?\n";
        result += "   - What needs to be found or done?\n";
        result += "   - What constraints or conditions apply?\n\n";
        result += "3. Now I can formulate an approach to solve this.\n";
        result += "   Based on the type of problem, I will:\n";
        result += "   - Break it down into smaller parts\n";
        result += "   - Apply relevant principles or rules\n";
        result += "   - Work through each part systematically\n\n";
        result += "4. Let me work through the solution:\n";
        result += "   [Working through the problem step by step...]\n\n";
        result += "5. Finally, I should verify my answer:\n";
        result += "   - Does it make sense?\n";
        result += "   - Does it satisfy all conditions?\n";
        result += "   - Can I check it in another way?\n\n";
        result += "Based on this step-by-step analysis, the answer is:\n";
    }
    
    // 简化的逐步推理（实际应调用LLM）
    result += "After careful step-by-step analysis, the solution to \"" + problem + "\" is: [solution would be generated here]";
    
    return result;
}

std::future<std::string> ReasoningEnhancer::ThinkStepByStepAsync(const std::string& problem, bool show_working) {
    return ThreadPool::Instance().SubmitIO([this, problem, show_working]() {
        return ThinkStepByStep(problem, show_working);
    });
}

// ==================== ExecutePlan ====================

bool ReasoningEnhancer::ExecutePlan(const Plan& plan, StepCallback step_callback, ProgressCallback progress_callback) {
    CS_LOG_INFO("ReasoningEnhancer", "Executing plan with " + std::to_string(plan.steps.size()) + " steps");
    
    int completed_steps = 0;
    int total_steps = static_cast<int>(plan.steps.size());
    
    if (progress_callback) {
        progress_callback("Starting plan execution", 0.0f);
    }
    
    for (auto& step : const_cast<Plan&>(plan).steps) {
        if (progress_callback) {
            float progress = static_cast<float>(completed_steps) / total_steps * 100.0f;
            progress_callback("Executing step " + std::to_string(step.step_id), progress);
        }
        
        if (step_callback) {
            step_callback(step, completed_steps + 1, total_steps);
        }
        
        CS_LOG_INFO("ReasoningEnhancer", "Executing step " + std::to_string(step.step_id) + ": " + step.title);
        
        // 模拟步骤执行
        step.status = PlanStep::Status::InProgress;
        
        // 模拟耗时
        std::this_thread::sleep_for(std::chrono::milliseconds(step.estimated_time_seconds * 10));
        
        // 模拟执行结果
        step.result = "Step " + std::to_string(step.step_id) + " completed successfully";
        step.status = PlanStep::Status::Completed;
        
        completed_steps++;
        
        CS_LOG_INFO("ReasoningEnhancer", "Step " + std::to_string(step.step_id) + " completed");
    }
    
    if (progress_callback) {
        progress_callback("Plan execution completed", 100.0f);
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "Plan execution completed, " + std::to_string(completed_steps) + "/" + std::to_string(total_steps) + " steps");
    
    return completed_steps == total_steps;
}

// ==================== VerifyAnswer ====================

bool ReasoningEnhancer::VerifyAnswer(const std::string& answer, const std::string& success_criteria) {
    CS_LOG_INFO("ReasoningEnhancer", "Verifying answer against criteria: " + success_criteria);
    
    // 简化的验证逻辑
    if (success_criteria.empty()) {
        return !answer.empty();
    }
    
    // 检查是否包含成功标准中的关键词
    std::vector<std::string> keywords;
    std::istringstream iss(success_criteria);
    std::string keyword;
    while (iss >> keyword) {
        if (keyword.length() > 3) { // 忽略短词
            keywords.push_back(keyword);
        }
    }
    
    std::string lower_answer = answer;
    std::transform(lower_answer.begin(), lower_answer.end(), lower_answer.begin(), ::tolower);
    
    int matched_keywords = 0;
    for (const auto& kw : keywords) {
        std::string lower_kw = kw;
        std::transform(lower_kw.begin(), lower_kw.end(), lower_kw.begin(), ::tolower);
        if (lower_answer.find(lower_kw) != std::string::npos) {
            matched_keywords++;
        }
    }
    
    double match_ratio = static_cast<double>(matched_keywords) / keywords.size();
    bool verified = match_ratio > 0.3; // 至少匹配30%的关键词
    
    CS_LOG_INFO("ReasoningEnhancer", "Answer verification: " + std::string(verified ? "PASSED" : "FAILED") + 
                " (matched " + std::to_string(matched_keywords) + "/" + std::to_string(keywords.size()) + " keywords)");
    
    return verified;
}

// ==================== IterateEnhance ====================

std::string ReasoningEnhancer::IterateEnhance(const std::string& question, const std::string& initial_answer, int max_iterations) {
    CS_LOG_INFO("ReasoningEnhancer", "Starting iterative enhancement, max iterations: " + std::to_string(max_iterations));
    
    std::string current_answer = initial_answer;
    
    for (int i = 0; i < max_iterations; i++) {
        CS_LOG_INFO("ReasoningEnhancer", "Iteration " + std::to_string(i + 1) + "/" + std::to_string(max_iterations));
        
        auto reflection = Reflect(question, current_answer);
        
        if (reflection.passed) {
            CS_LOG_INFO("ReasoningEnhancer", "Reflection passed at iteration " + std::to_string(i + 1));
            break;
        }
        
        if (reflection.needs_replanning) {
            CS_LOG_INFO("ReasoningEnhancer", "Replanning needed at iteration " + std::to_string(i + 1));
            // 这里可以调用DecomposeTask重新规划
        }
        
        current_answer = reflection.corrected_answer;
        
        // 如果置信度足够高，提前结束
        if (reflection.confidence_score > 0.9) {
            CS_LOG_INFO("ReasoningEnhancer", "High confidence achieved at iteration " + std::to_string(i + 1));
            break;
        }
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "Iterative enhancement completed");
    
    return current_answer;
}

// ==================== Statistics ====================

ReasoningEnhancer::Statistics ReasoningEnhancer::GetStatistics() const {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    return pimpl_->stats;
}

void ReasoningEnhancer::ResetStatistics() {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->stats = Statistics();
}

} // namespace cs
