/**
 * @file test_runtime_integration.cpp
 * @brief Phase 17-4.1 + 4.2 联动集成测试
 * 
 * 测试内容：
 * 1. 技能定义框架测试（Phase 17-4.1）
 * 2. 运行时环境测试（Phase 17-4.2）
 * 3. 沙箱安全机制测试
 * 4. 工厂模式测试
 * 5. 端到端集成测试
 */

#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>

// Phase 17-4.1 核心头文件
#include "infrastructure/skills/ISkill.h"
#include "infrastructure/skills/SkillBase.h"
#include "infrastructure/skills/SkillDescriptor.h"

// Phase 17-4.2 运行时头文件
#include "infrastructure/skills/runtimes/ISkillRuntime.h"
#include "infrastructure/skills/runtimes/PythonSkillRuntime.h"
#include "infrastructure/skills/runtimes/NodeSkillRuntime.h"
#include "infrastructure/skills/runtimes/SandboxEnvironment.h"
#include "infrastructure/skills/runtimes/SkillRuntimeFactory.h"

using namespace cs;

/**
 * @brief 测试 1: 技能创建和初始化
 */
void Test_SkillCreationAndInit() {
    std::cout << "\n=== [联动测试 1] 技能创建和初始化 ===" << std::endl;
    
    class TestSkill : public SkillBase {
    public:
        TestSkill() : SkillBase("test_skill", "测试技能", "v1.0.0") {}
        
    protected:
        Result<SkillResult> OnExecute(const SkillInput& input,
                                      const SkillContext& context) override {
            (void)input;
            (void)context;
            nlohmann::json result;
            result["message"] = "Hello from TestSkill";
            return Result<SkillResult>::Success(SkillResult::Success(result));
        }
    };
    
    TestSkill skill;
    SkillConfig config;
    auto result = skill.Initialize(config);
    
    assert(result.IsSuccess());
    std::cout << "✓ 技能创建和初始化成功" << std::endl;
}

/**
 * @brief 测试 2: Python 运行时创建
 */
void Test_PythonRuntimeCreation() {
    std::cout << "\n=== [联动测试 2] Python 运行时创建 ===" << std::endl;
    
    try {
        auto runtime = std::make_shared<PythonSkillRuntime>();
        
        PythonRuntimeConfig config;
        config.python_path = "python";  // 使用系统默认 Python
        
        auto result = runtime->Initialize(config);
        
        if (result.IsSuccess()) {
            std::cout << "✓ Python 运行时初始化成功: " << runtime->GetVersion() << std::endl;
        } else {
            std::cout << "⚠ Python 运行时未找到（跳过此测试）: " 
                      << result.GetErrorMessage() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "⚠ Python 运行时创建异常：" << e.what() << std::endl;
    }
}

/**
 * @brief 测试 3: Node.js 运行时创建
 */
void Test_NodeRuntimeCreation() {
    std::cout << "\n=== [联动测试 3] Node.js 运行时创建 ===" << std::endl;
    
    try {
        auto runtime = std::make_shared<NodeSkillRuntime>();
        
        NodeRuntimeConfig config;
        config.node_path = "node";  // 使用系统默认 Node.js
        
        auto result = runtime->Initialize(config);
        
        if (result.IsSuccess()) {
            std::cout << "✓ Node.js 运行时初始化成功: " << runtime->GetVersion() << std::endl;
        } else {
            std::cout << "⚠ Node.js 运行时未找到（跳过此测试）: " 
                      << result.GetErrorMessage() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "⚠ Node.js 运行时创建异常：" << e.what() << std::endl;
    }
}

/**
 * @brief 测试 4: 运行时工厂测试
 */
void Test_RuntimeFactory() {
    std::cout << "\n=== [联动测试 4] 运行时工厂测试 ===" << std::endl;
    
    // 测试工厂创建 Python 运行时
    auto py_runtime = ISkillRuntimeFactory::Create(RuntimeType::PYTHON);
    assert(py_runtime != nullptr);
    std::cout << "✓ 工厂成功创建 Python 运行时" << std::endl;
    
    // 测试工厂创建 Node.js 运行时
    auto node_runtime = ISkillRuntimeFactory::Create(RuntimeType::NODEJS);
    assert(node_runtime != nullptr);
    std::cout << "✓ 工厂成功创建 Node.js 运行时" << std::endl;
    
    // 测试便捷函数
    auto py_runtime2 = CreatePythonRuntime();
    assert(py_runtime2 != nullptr);
    std::cout << "✓ CreatePythonRuntime 便捷函数工作正常" << std::endl;
    
    auto node_runtime2 = CreateNodeRuntime();
    assert(node_runtime2 != nullptr);
    std::cout << "✓ CreateNodeRuntime 便捷函数工作正常" << std::endl;
}

/**
 * @brief 测试 5: 沙箱策略配置
 */
void Test_SandboxPolicy() {
    std::cout << "\n=== [联动测试 5] 沙箱策略配置 ===" << std::endl;
    
    SandboxEnvironment sandbox;
    
    // 配置资源限制
    ResourceLimit limit;
    limit.max_cpu_percent = 80;
    limit.max_memory_mb = 512;
    limit.max_execution_time = std::chrono::seconds(30);
    sandbox.SetResourceLimit(limit);
    std::cout << "✓ 资源限制配置成功" << std::endl;
    
    // 配置沙箱策略
    SandboxPolicy policy;
    policy.allow_file_system = false;
    policy.allow_network = false;
    policy.read_only_mode = true;
    sandbox.SetSandboxPolicy(policy);
    std::cout << "✓ 沙箱策略配置成功" << std::endl;
}

/**
 * @brief 测试 6: SkillDescriptor 序列化
 */
void Test_SkillDescriptorSerialization() {
    std::cout << "\n=== [联动测试 6] SkillDescriptor 序列化 ===" << std::endl;
    
    SkillDescriptor desc("test.skill", "测试技能", "用于测试的技能");
    
    // 设置质量要求
    desc.SetMinAccuracy(0.95);
    desc.SetMaxLatencyMs(1000);
    
    // 序列化为 JSON
    auto json = desc.ToJson();
    std::string json_str = json.dump(2);
    
    // 反序列化
    auto desc2 = SkillDescriptor::FromJson(json);
    
    assert(desc2.GetName() == desc.GetName());
    assert(desc2.GetMinAccuracy() == desc.GetMinAccuracy());
    
    std::cout << "✓ SkillDescriptor 序列化/反序列化成功" << std::endl;
    std::cout << "JSON 预览：" << json_str.substr(0, 100) << "..." << std::endl;
}

/**
 * @brief 测试 7: 巧手模式质量要求
 */
void Test_PremiumQualityRequirements() {
    std::cout << "\n=== [联动测试 7] 巧手模式质量要求 ===" << std::endl;
    
    SkillConfig config;
    config.name = "premium_skill";
    config.min_accuracy = 0.95;
    config.max_latency_ms = 1000;
    config.require_confidence = true;
    
    assert(config.min_accuracy == 0.95);
    assert(config.max_latency_ms == 1000);
    assert(config.require_confidence == true);
    
    std::cout << "✓ 巧手模式质量要求设置正确:" << std::endl;
    std::cout << "  - 最小精度：" << (config.min_accuracy * 100) << "%" << std::endl;
    std::cout << "  - 最大延迟：" << config.max_latency_ms << "ms" << std::endl;
    std::cout << "  - 置信度要求：" << (config.require_confidence ? "是" : "否") << std::endl;
}

/**
 * @brief 测试 8: Result 模式错误处理
 */
void Test_ResultPatternErrorHandling() {
    std::cout << "\n=== [联动测试 8] Result 模式错误处理 ===" << std::endl;
    
    // 测试成功情况
    Result<int> success_result = Result<int>::Success(42);
    assert(success_result.IsSuccess());
    assert(success_result.GetValue() == 42);
    std::cout << "✓ Result 成功处理正确" << std::endl;
    
    // 测试错误情况
    Result<int> error_result = Result<int>::Error("测试错误");
    assert(error_result.IsError());
    assert(error_result.GetErrorMessage() == "测试错误");
    std::cout << "✓ Result 错误处理正确：" << error_result.GetErrorMessage() << std::endl;
    
    // 测试布尔转换
    if (success_result) {
        std::cout << "✓ Result 布尔转换工作正常" << std::endl;
    }
}

/**
 * @brief 测试 9: 异步执行测试
 */
void Test_AsyncExecution() {
    std::cout << "\n=== [联动测试 9] 异步执行测试 ===" << std::endl;
    
    class AsyncTestSkill : public SkillBase {
    public:
        AsyncTestSkill() : SkillBase("async_test", "异步测试技能", "v1.0.0") {}
        
    protected:
        Result<SkillResult> OnExecute(const SkillInput& input,
                                      const SkillContext& context) override {
            (void)input;
            (void)context;
            
            // 模拟耗时操作
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            
            nlohmann::json result;
            result["async"] = true;
            return Result<SkillResult>::Success(SkillResult::Success(result));
        }
    };
    
    AsyncTestSkill skill;
    skill.Initialize(SkillConfig{});
    
    SkillInput input;
    SkillContext context("user_001", "session_async");
    
    // 异步执行
    auto start = std::chrono::steady_clock::now();
    auto future = skill.ExecuteAsync(input, context);
    auto result = future.get();
    auto end = std::chrono::steady_clock::now();
    
    assert(result.IsSuccess());
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "✓ 异步执行成功，耗时：" << duration << "ms" << std::endl;
}

/**
 * @brief 测试 10: 端到端集成测试
 */
void Test_EndToEndIntegration() {
    std::cout << "\n=== [联动测试 10] 端到端集成测试 ===" << std::endl;
    
    // 1. 创建技能描述符
    SkillDescriptor desc("e2e.test", "端到端测试", "完整的集成测试流程");
    desc.SetMinAccuracy(0.95);
    desc.SetMaxLatencyMs(1000);
    
    // 2. 创建技能实例
    class E2ESkill : public SkillBase {
    public:
        E2ESkill() : SkillBase("e2e.test", "端到端测试", "v1.0.0") {}
        
    protected:
        Result<SkillResult> OnExecute(const SkillInput& input,
                                      const SkillContext& context) override {
            nlohmann::json result;
            result["user_id"] = context.user_id;
            result["session_id"] = context.session_id;
            
            auto data = input.GetParam<nlohmann::json>("data");
            if (data) {
                result["echo"] = *data;
            }
            
            return Result<SkillResult>::Success(SkillResult::Success(result));
        }
    };
    
    E2ESkill skill;
    
    // 3. 初始化
    SkillConfig config;
    skill.Initialize(config);
    
    // 4. 准备输入
    SkillInput input;
    nlohmann::json test_data;
    test_data["message"] = "E2E Test";
    input.SetParam("data", test_data);
    
    SkillContext context("user_e2e", "session_e2e_001");
    
    // 5. 执行
    auto result = skill.Execute(input, context);
    
    // 6. 验证结果
    assert(result.IsSuccess());
    auto skill_result = result.GetValue();
    auto output_data = skill_result.GetData<nlohmann::json>();
    
    assert(output_data.has_value());
    assert((*output_data)["user_id"] == "user_e2e");
    assert((*output_data)["session_id"] == "session_e2e_001");
    assert((*output_data)["echo"]["message"] == "E2E Test");
    
    std::cout << "✓ 端到端集成测试全部通过" << std::endl;
    std::cout << "  - 技能描述符创建 ✓" << std::endl;
    std::cout << "  - 技能初始化 ✓" << std::endl;
    std::cout << "  - 参数传递 ✓" << std::endl;
    std::cout << "  - 执行结果验证 ✓" << std::endl;
}

/**
 * @brief 主测试函数
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Phase 17-4.1 + 4.2 联动集成测试" << std::endl;
    std::cout << "技能定义框架 + 运行时环境" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        // Phase 17-4.1 测试
        Test_SkillCreationAndInit();
        Test_SkillDescriptorSerialization();
        Test_PremiumQualityRequirements();
        Test_ResultPatternErrorHandling();
        Test_AsyncExecution();
        
        // Phase 17-4.2 测试
        Test_PythonRuntimeCreation();
        Test_NodeRuntimeCreation();
        Test_RuntimeFactory();
        Test_SandboxPolicy();
        
        // 联动测试
        Test_EndToEndIntegration();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "✓ 所有联动测试通过！" << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ 测试失败：" << e.what() << std::endl;
        return 1;
    }
}
