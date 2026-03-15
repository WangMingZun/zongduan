#pragma once
/**
 * @file CLIRuleEngine.h
 * @brief 智能CLI规则引擎 - 7条铁律规则实现
 * 
 * 设计原则：
 * 1. 收到任务自动提取用户要求、用户说明
 * 2. 边写边编译边对照用户要求进行验证
 * 3. 每小节完成全局回顾验证
 * 4. 全程记录、透明可追溯
 * 5. 心跳修复机制
 * 6. 灵活、安全、独立、自动可靠
 * 
 * 对照用户要求: "收到任务根据对话提取出用户要求、用户说明两条全自动指导方针。每个环节步骤边写边编译边对照用户要求、用户说明进行功能能力验证，核查自己行为准确性，每一小节完成除对本小节记录核查验证必全局回顾纪录核查验证，确保方向与质量。从小环境小细节小起点到整体大局全程有记录、有透明可追溯，保证最次功能质量对用户要求、用户说明，必须满足用户要求、用户说明所有功能要求，可覆盖全指标而不可不达标用户要求、用户说明要求，过程中用户有想法及要求会根据原有用户要求、用户说明调整，该要求直至项目全布完成不可松懈，此外CLI 要有C++全自动项目执行心跳修复机制，监督项目执行停下来的各类非必要人工问题与问题修复，非测试时灵活。实现灵活、安全、独立、自动可靠"
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <chrono>
#include <thread>
#include <atomic>
#include <mutex>
#include <nlohmann/json.hpp>

namespace cs {

/**
 * @brief 用户要求结构
 * 
 * 从对话中自动提取的用户要求
 */
struct UserRequirement {
    std::string id;                 ///< 要求ID
    std::string content;            ///< 要求内容
    std::string source_context;     ///< 来源上下文
    std::chrono::system_clock::time_point created_at; ///< 创建时间
    std::chrono::system_clock::time_point updated_at; ///< 更新时间
    bool is_active;                 ///< 是否活跃
    int priority;                   ///< 优先级 (1-10)
    
    nlohmann::json ToJson() const;
    static UserRequirement FromJson(const nlohmann::json& j);
};

/**
 * @brief 用户说明结构
 * 
 * 从对话中自动提取的用户说明
 */
struct UserInstruction {
    std::string id;                 ///< 说明ID
    std::string content;            ///< 说明内容
    std::string requirement_id;     ///< 关联的要求ID
    std::vector<std::string> constraints; ///< 约束条件
    std::chrono::system_clock::time_point created_at; ///< 创建时间
    bool is_mandatory;              ///< 是否强制要求
    
    nlohmann::json ToJson() const;
    static UserInstruction FromJson(const nlohmann::json& j);
};

/**
 * @brief 验证结果
 * 
 * 验证步骤的结果
 */
struct ValidationResult {
    enum class Status {
        PASSED,     ///< 验证通过
        FAILED,     ///< 验证失败
        WARNING,    ///< 警告
        SKIPPED     ///< 跳过
    };
    
    std::string step_id;            ///< 步骤ID
    Status status;                  ///< 状态
    std::string message;            ///< 消息
    std::chrono::system_clock::time_point timestamp; ///< 时间戳
    std::vector<std::string> details; ///< 详细信息
    
    nlohmann::json ToJson() const;
    static ValidationResult FromJson(const nlohmann::json& j);
};

/**
 * @brief 任务记录
 * 
 * 每个任务的完整记录
 */
struct TaskRecord {
    std::string task_id;            ///< 任务ID
    std::string description;        ///< 任务描述
    std::vector<UserRequirement> requirements; ///< 用户要求
    std::vector<UserInstruction> instructions; ///< 用户说明
    std::vector<ValidationResult> validations; ///< 验证结果
    std::chrono::system_clock::time_point start_time; ///< 开始时间
    std::chrono::system_clock::time_point end_time;   ///< 结束时间
    bool is_completed;              ///< 是否完成
    
    nlohmann::json ToJson() const;
    static TaskRecord FromJson(const nlohmann::json& j);
};

/**
 * @brief CLI规则类型
 * 
 * 7条铁律规则
 */
enum class CLIRuleType {
    RULE1_EXTRACT_REQUIREMENTS,     ///< 规则1: 提取用户要求和说明
    RULE2_COMPILE_AND_VERIFY,       ///< 规则2: 边写边编译边验证
    RULE3_SECTION_VALIDATION,       ///< 规则3: 每小节验证
    RULE4_GLOBAL_REVIEW,            ///< 规则4: 全局回顾
    RULE5_FULL_TRACEABILITY,        ///< 规则5: 全程可追溯
    RULE6_HEARTBEAT_MONITORING,     ///< 规则6: 心跳监控
    RULE7_AUTO_RECOVERY             ///< 规则7: 自动恢复
};

/**
 * @brief CLI规则接口
 */
class ICLIRule {
public:
    virtual ~ICLIRule() = default;
    
    /**
     * @brief 获取规则类型
     */
    virtual CLIRuleType GetType() const = 0;
    
    /**
     * @brief 获取规则名称
     */
    virtual std::string GetName() const = 0;
    
    /**
     * @brief 获取规则描述
     */
    virtual std::string GetDescription() const = 0;
    
    /**
     * @brief 执行规则
     * @param context 执行上下文
     * @return 是否成功
     */
    virtual bool Execute(nlohmann::json& context) = 0;
    
    /**
     * @brief 验证规则
     * @param context 验证上下文
     * @return 验证结果
     */
    virtual ValidationResult Validate(const nlohmann::json& context) = 0;
    
    /**
     * @brief 获取规则配置
     */
    virtual nlohmann::json GetConfig() const = 0;
    
    /**
     * @brief 设置规则配置
     */
    virtual void SetConfig(const nlohmann::json& config) = 0;
};

/**
 * @brief CLI规则引擎
 * 
 * 管理7条铁律规则的执行和监控
 */
class CLIRuleEngine {
public:
    CLIRuleEngine();
    ~CLIRuleEngine();
    
    /**
     * @brief 初始化规则引擎
     */
    bool Initialize();
    
    /**
     * @brief 启动规则引擎
     */
    bool Start();
    
    /**
     * @brief 停止规则引擎
     */
    void Stop();
    
    /**
     * @brief 处理新任务
     * @param task_description 任务描述
     * @param conversation_context 对话上下文
     * @return 任务ID
     */
    std::string ProcessNewTask(const std::string& task_description, 
                              const nlohmann::json& conversation_context);
    
    /**
     * @brief 执行任务步骤
     * @param task_id 任务ID
     * @param step_description 步骤描述
     * @return 是否成功
     */
    bool ExecuteTaskStep(const std::string& task_id, 
                        const std::string& step_description);
    
    /**
     * @brief 验证当前步骤
     * @param task_id 任务ID
     * @param step_id 步骤ID
     * @return 验证结果
     */
    ValidationResult ValidateCurrentStep(const std::string& task_id, 
                                        const std::string& step_id);
    
    /**
     * @brief 全局回顾验证
     * @param task_id 任务ID
     * @return 验证结果
     */
    ValidationResult PerformGlobalReview(const std::string& task_id);
    
    /**
     * @brief 获取任务记录
     */
    TaskRecord GetTaskRecord(const std::string& task_id) const;
    
    /**
     * @brief 获取所有任务记录
     */
    std::vector<TaskRecord> GetAllTaskRecords() const;
    
    /**
     * @brief 获取规则状态
     */
    nlohmann::json GetRuleStatus() const;
    
    /**
     * @brief 更新用户要求
     */
    bool UpdateUserRequirements(const std::string& task_id, 
                               const std::vector<UserRequirement>& new_requirements);
    
    /**
     * @brief 更新用户说明
     */
    bool UpdateUserInstructions(const std::string& task_id, 
                               const std::vector<UserInstruction>& new_instructions);
    
    /**
     * @brief 开始心跳监控
     */
    void StartHeartbeatMonitoring();
    
    /**
     * @brief 停止心跳监控
     */
    void StopHeartbeatMonitoring();
    
    /**
     * @brief 执行自动恢复
     */
    bool PerformAutoRecovery();
    
    /**
     * @brief 导出任务报告
     */
    nlohmann::json ExportTaskReport(const std::string& task_id) const;
    
    /**
     * @brief 获取引擎状态
     */
    nlohmann::json GetEngineStatus() const;
    
private:
    void InitializeRules();
    void LoadRulesFromConfig();
    void SaveRulesToConfig();
    
    void ExtractRequirementsFromConversation(const nlohmann::json& conversation_context,
                                           std::vector<UserRequirement>& requirements,
                                           std::vector<UserInstruction>& instructions);
    
    bool ExecuteRule(CLIRuleType rule_type, nlohmann::json& context);
    ValidationResult ValidateRule(CLIRuleType rule_type, const nlohmann::json& context);
    
    void HeartbeatMonitorThread();
    void CheckForStalledTasks();
    void PerformHealthCheck();
    
    std::vector<std::unique_ptr<ICLIRule>> rules_;
    std::map<std::string, TaskRecord> task_records_;
    std::map<CLIRuleType, ICLIRule*> rule_map_;
    
    std::atomic<bool> is_running_{false};
    std::atomic<bool> heartbeat_monitoring_{false};
    std::thread heartbeat_thread_;
    
    std::string config_path_;
    std::string log_path_;
    
    mutable std::mutex mutex_;
};

/**
 * @brief 规则1: 提取用户要求和说明
 */
class RuleExtractRequirements : public ICLIRule {
public:
    RuleExtractRequirements();
    ~RuleExtractRequirements() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE1_EXTRACT_REQUIREMENTS; }
    std::string GetName() const override { return "规则1: 提取用户要求和说明"; }
    std::string GetDescription() const override { return "从对话中自动提取用户要求和用户说明，形成全自动指导方针"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct ExtractionConfig {
        bool use_nlp = true;
        int min_confidence = 70;
        std::vector<std::string> requirement_keywords = {"要求", "需要", "想要", "希望", "必须"};
        std::vector<std::string> instruction_keywords = {"说明", "解释", "描述", "详细", "具体"};
    };
    
    ExtractionConfig config_;
    
    std::vector<UserRequirement> ExtractRequirements(const std::string& text);
    std::vector<UserInstruction> ExtractInstructions(const std::string& text);
    int CalculateConfidence(const std::string& text, const std::vector<std::string>& keywords);
};

/**
 * @brief 规则2: 边写边编译边验证
 */
class RuleCompileAndVerify : public ICLIRule {
public:
    RuleCompileAndVerify();
    ~RuleCompileAndVerify() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE2_COMPILE_AND_VERIFY; }
    std::string GetName() const override { return "规则2: 边写边编译边验证"; }
    std::string GetDescription() const override { return "每个环节步骤边写边编译边对照用户要求、用户说明进行功能能力验证，核查自己行为准确性"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct CompileConfig {
        bool incremental_compilation = true;
        bool parallel_verification = true;
        int max_compile_errors = 10;
        std::string compile_command = "cmake --build . --config Release";
        std::string test_command = "ctest --output-on-failure";
    };
    
    CompileConfig config_;
    
    bool CompileCode(const std::string& code_path);
    bool RunTests(const std::string& test_path);
    ValidationResult VerifyAgainstRequirements(const std::vector<UserRequirement>& requirements,
                                             const std::vector<UserInstruction>& instructions);
};

/**
 * @brief 规则3: 每小节验证
 */
class RuleSectionValidation : public ICLIRule {
public:
    RuleSectionValidation();
    ~RuleSectionValidation() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE3_SECTION_VALIDATION; }
    std::string GetName() const override { return "规则3: 每小节验证"; }
    std::string GetDescription() const override { return "每一小节完成除对本小节记录核查验证必全局回顾纪录核查验证，确保方向与质量"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct ValidationConfig {
        bool validate_every_section = true;
        int section_timeout_seconds = 300;
        std::vector<std::string> validation_criteria = {"功能完整性", "代码质量", "性能要求", "安全性"};
    };
    
    ValidationConfig config_;
    
    ValidationResult ValidateSection(const std::string& section_id, 
                                   const nlohmann::json& section_data);
    void RecordSectionValidation(const std::string& section_id, 
                               const ValidationResult& result);
};

/**
 * @brief 规则4: 全局回顾
 */
class RuleGlobalReview : public ICLIRule {
public:
    RuleGlobalReview();
    ~RuleGlobalReview() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE4_GLOBAL_REVIEW; }
    std::string GetName() const override { return "规则4: 全局回顾"; }
    std::string GetDescription() const override { return "从小环境小细节小起点到整体大局全程有记录、有透明可追溯，保证最次功能质量对用户要求、用户说明"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct ReviewConfig {
        bool comprehensive_review = true;
        bool traceability_enabled = true;
        std::vector<std::string> review_aspects = {"架构设计", "代码质量", "测试覆盖", "文档完整", "性能指标"};
    };
    
    ReviewConfig config_;
    
    ValidationResult PerformComprehensiveReview(const TaskRecord& task_record);
    bool CheckTraceability(const TaskRecord& task_record);
    std::string GenerateTraceabilityReport(const TaskRecord& task_record);
};

/**
 * @brief 规则5: 全程可追溯
 */
class RuleFullTraceability : public ICLIRule {
public:
    RuleFullTraceability();
    ~RuleFullTraceability() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE5_FULL_TRACEABILITY; }
    std::string GetName() const override { return "规则5: 全程可追溯"; }
    std::string GetDescription() const override { return "必须满足用户要求、用户说明所有功能要求，可覆盖全指标而不可不达标用户要求、用户说明要求"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct TraceabilityConfig {
        bool requirement_coverage = true;
        bool instruction_coverage = true;
        std::map<std::string, std::string> coverage_mapping;
    };
    
    TraceabilityConfig config_;
    
    bool CheckRequirementCoverage(const std::vector<UserRequirement>& requirements,
                                 const TaskRecord& task_record);
    bool CheckInstructionCoverage(const std::vector<UserInstruction>& instructions,
                                 const TaskRecord& task_record);
    std::string GenerateCoverageReport(const TaskRecord& task_record);
};

/**
 * @brief 规则6: 心跳监控
 */
class RuleHeartbeatMonitoring : public ICLIRule {
public:
    RuleHeartbeatMonitoring();
    ~RuleHeartbeatMonitoring() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE6_HEARTBEAT_MONITORING; }
    std::string GetName() const override { return "规则6: 心跳监控"; }
    std::string GetDescription() const override { return "CLI 要有C++全自动项目执行心跳修复机制，监督项目执行停下来的各类非必要人工问题与问题修复"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct HeartbeatConfig {
        int heartbeat_interval_seconds = 30;
        int max_missed_heartbeats = 3;
        std::vector<std::string> monitored_processes = {"compiler", "builder", "tester"};
    };
    
    HeartbeatConfig config_;
    
    bool CheckHeartbeat();
    bool DetectStalledProcesses();
    std::vector<std::string> GetRunningProcesses();
    void LogHeartbeatStatus();
};

/**
 * @brief 规则7: 自动恢复
 */
class RuleAutoRecovery : public ICLIRule {
public:
    RuleAutoRecovery();
    ~RuleAutoRecovery() override = default;
    
    CLIRuleType GetType() const override { return CLIRuleType::RULE7_AUTO_RECOVERY; }
    std::string GetName() const override { return "规则7: 自动恢复"; }
    std::string GetDescription() const override { return "实现灵活、安全、独立、自动可靠，通过制作完成为直接用的成品后可在聊天页面发出安装包与说明书"; }
    
    bool Execute(nlohmann::json& context) override;
    ValidationResult Validate(const nlohmann::json& context) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct RecoveryConfig {
        bool auto_recovery_enabled = true;
        int recovery_attempts = 3;
        std::vector<std::string> recovery_strategies = {"重启进程", "清理缓存", "回滚更改", "重新编译"};
    };
    
    RecoveryConfig config_;
    
    bool AttemptRecovery(const std::string& issue_type);
    bool RestartProcess(const std::string& process_name);
    bool CleanCache();
    bool RollbackChanges();
    bool RecompileProject();
};

} // namespace cs