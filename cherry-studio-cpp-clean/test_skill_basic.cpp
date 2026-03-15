/**
 * @file test_skill_basic.cpp
 * @brief 技能基础框架单元测试
 * 
 * 测试内容：
 * 1. ISkill 接口定义
 * 2. SkillBase 基类功能
 * 3. SkillDescriptor 序列化
 * 4. 巧手模式配置验证
 */

#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>

#include "infrastructure/skills/ISkill.h"
#include "infrastructure/skills/SkillBase.h"
#include "infrastructure/skills/SkillDescriptor.h"

using namespace cs;

// ==================== 测试用示例技能 ====================

/**
 * @brief 简单的计算器技能（用于测试）
 */
class CalculatorSkill : public SkillBase {
public:
    CalculatorSkill() 
        : SkillBase("calculator", "简易计算器", "支持加减乘除四则运算") {}
    
protected:
    Result<SkillResult> OnExecute(const SkillInput& input,
                                  const SkillContext& context) override {
        (void)context;  // 避免未使用参数警告
        
        // 获取参数
        auto a_json = input.GetParam<nlohmann::json>("a");
        auto b_json = input.GetParam<nlohmann::json>("b");
        auto op = input.GetParam<std::string>("operation");
        
        if (!a_json || !b_json || !op) {
            return Result<SkillResult>::Error("缺少必要参数");
        }
        
        double a = a_json->get<double>();
        double b = b_json->get<double>();
        
        double result_value = 0.0;
        std::string operation = *op;
        
        if (operation == "add") {
            result_value = a + b;
        } else if (operation == "subtract") {
            result_value = a - b;
        } else if (operation == "multiply") {
            result_value = a * b;
        } else if (operation == "divide") {
            if (b == 0.0) {
                return Result<SkillResult>::Error("除数不能为零");
            }
            result_value = a / b;
        } else {
            return Result<SkillResult>::Error("不支持的运算符：" + operation);
        }
        
        // 返回结果
        nlohmann::json result;
        result["result"] = result_value;
        result["operation"] = operation;
        
        SkillResult sr = SkillResult::Success(result);
        return Result<SkillResult>::Success(sr);
    }
};

/**
 * @brief 模拟慢速技能（用于测试超时）
 */
class SlowSkill : public SkillBase {
public:
    SlowSkill(int delay_seconds) 
        : SkillBase("slow_skill", "慢速技能", "故意延迟的技能"),
          delay_seconds_(delay_seconds) {}
    
protected:
    Result<SkillResult> OnExecute(const SkillInput& input,
                                  const SkillContext& context) override {
        (void)input;    // 避免未使用参数警告
        (void)context;  // 避免未使用参数警告
        CS_LOG_INFO("SlowSkill", "开始执行，延迟 " + std::to_string(delay_seconds_) + " 秒");
        std::this_thread::sleep_for(std::chrono::seconds(delay_seconds_));
        
        SkillResult sr = SkillResult::Success(std::string("完成"));
        return Result<SkillResult>::Success(sr);
    }
    
private:
    int delay_seconds_;
};

// ==================== 测试函数 ====================

void Test_SkillCreation() {
    std::cout << "\n=== 测试 1: 技能创建 ===" << std::endl;
    
    CalculatorSkill calc;
    
    assert(calc.GetId() == "calculator");
    assert(calc.GetName() == "简易计算器");
    assert(calc.GetVersion() == "1.0.0");
    assert(calc.IsAvailable());
    assert(!calc.IsInitialized());  // 还未初始化
    
    std::cout << "✓ 技能基本信息正确" << std::endl;
}

void Test_SkillInitialization() {
    std::cout << "\n=== 测试 2: 技能初始化 ===" << std::endl;
    
    CalculatorSkill calc;
    
    SkillConfig config;
    config.name = "Calculator";
    config.min_accuracy = 0.95;
    config.max_latency_ms = 1000;
    
    auto result = calc.Initialize(config);
    
    assert(result.IsSuccess());
    assert(calc.IsInitialized());
    
    std::cout << "✓ 技能初始化成功" << std::endl;
}

void Test_CalculatorExecution() {
    std::cout << "\n=== 测试 3: 计算器执行 ===" << std::endl;
    
    CalculatorSkill calc;
    calc.Initialize(SkillConfig{});
    
    // 准备输入
    SkillInput input;
    nlohmann::json json_a = 10.0;
    nlohmann::json json_b = 5.0;
    input.SetParam("a", json_a);
    input.SetParam("b", json_b);
    input.SetParam("operation", std::string("add"));
    
    SkillContext context("user_001", "session_001");
    
    // 执行
    auto result = calc.Execute(input, context);
    
    assert(result.IsSuccess());
    auto skill_result = result.GetValue();
    assert(skill_result.GetConfidence() == 1.0);
    assert(skill_result.GetProvider() == "CalculatorSkill");
    
    // 解析结果
    auto data = skill_result.GetData<nlohmann::json>();
    assert(data.has_value());
    assert((*data)["result"] == 15.0);
    assert((*data)["operation"] == "add");
    
    std::cout << "✓ 加法运算正确：10 + 5 = 15" << std::endl;
    
    // 测试除法
    input.SetParam("operation", std::string("divide"));
    result = calc.Execute(input, context);
    assert(result.IsSuccess());
    data = result.GetValue().GetData<nlohmann::json>();
    assert((*data)["result"] == 2.0);
    
    std::cout << "✓ 除法运算正确：10 / 5 = 2" << std::endl;
    
    // 测试错误处理（除以零）
    nlohmann::json json_zero = 0.0;
    input.SetParam("b", json_zero);
    result = calc.Execute(input, context);
    assert(result.IsError());
    std::cout << "✓ 除零错误正确处理" << std::endl;
}

void Test_AsyncExecution() {
    std::cout << "\n=== 测试 4: 异步执行 ===" << std::endl;
    
    CalculatorSkill calc;
    calc.Initialize(SkillConfig{});
    
    SkillInput input;
    nlohmann::json json_a = 7.0;
    nlohmann::json json_b = 8.0;
    input.SetParam("a", json_a);
    input.SetParam("b", json_b);
    input.SetParam("operation", std::string("multiply"));
    
    SkillContext context("user_001", "session_002");
    
    // 异步执行
    auto future = calc.ExecuteAsync(input, context);
    
    // 等待结果
    auto result = future.get();
    
    assert(result.IsSuccess());
    auto data = result.GetValue().GetData<nlohmann::json>();
    assert((*data)["result"] == 56.0);
    
    std::cout << "✓ 异步执行正确：7 × 8 = 56" << std::endl;
}

void Test_SkillStatistics() {
    std::cout << "\n=== 测试 5: 技能统计 ===" << std::endl;
    
    CalculatorSkill calc;
    calc.Initialize(SkillConfig{});
    
    SkillContext context("user_001", "session_003");
    
    // 执行多次
    for (int i = 0; i < 5; ++i) {
        SkillInput input;
        nlohmann::json json_a = static_cast<double>(i);
        nlohmann::json json_b = 1.0;
        input.SetParam("a", json_a);
        input.SetParam("b", json_b);
        input.SetParam("operation", std::string("add"));
        
        calc.Execute(input, context);
    }
    
    // 检查统计
    auto stats = calc.GetStatistics();
    assert(stats.total_executions == 5);
    assert(stats.successful_executions == 5);
    assert(stats.failed_executions == 0);
    assert(stats.GetSuccessRate() == 1.0);
    
    std::cout << "✓ 执行统计正确：总次数=" << stats.total_executions 
              << ", 成功率=" << (stats.GetSuccessRate() * 100) << "%" << std::endl;
}

void Test_SkillDescriptor() {
    std::cout << "\n=== 测试 6: 技能描述符 ===" << std::endl;
    
    SkillDescriptor desc;
    desc.SetSkillId("test.skill");
    desc.SetName("测试技能");
    desc.SetDescription("这是一个测试技能");
    desc.SetVersion("1.0.0");
    desc.SetMinAccuracy(0.95);
    desc.SetMaxLatencyMs(1000);
    desc.AddTag("test");
    desc.AddTag("demo");
    
    // 验证
    assert(desc.GetSkillId() == "test.skill");
    assert(desc.GetMinAccuracy() == 0.95);
    assert(desc.GetTags().size() == 2);
    
    // JSON 序列化
    nlohmann::json json = desc.ToJson();
    
    // 反序列化
    SkillDescriptor desc2 = SkillDescriptor::FromJson(json);
    
    assert(desc2.GetSkillId() == desc.GetSkillId());
    assert(desc2.GetName() == desc.GetName());
    assert(desc2.GetMinAccuracy() == desc.GetMinAccuracy());
    
    std::cout << "✓ 技能描述符序列化/反序列化正确" << std::endl;
    std::cout << "  JSON 输出：" << json.dump(2) << std::endl;
}

void Test_QualityRequirements() {
    std::cout << "\n=== 测试 7: 巧手模式质量要求 ===" << std::endl;
    
    SkillDescriptor desc;
    desc.SetSkillId("premium.vision");
    desc.SetName("专业视觉分析");
    
    // 设置巧手模式要求
    desc.SetMinAccuracy(0.95);      // 精度 > 95%
    desc.SetMaxLatencyMs(1000);     // 延迟 < 1000ms
    desc.SetRequireConfidence(true); // 必须置信度评分
    
    assert(desc.GetMinAccuracy() == 0.95);
    assert(desc.GetMaxLatencyMs() == 1000);
    assert(desc.RequireConfidence());
    
    std::cout << "✓ 巧手模式质量要求设置正确:" << std::endl;
    std::cout << "  - 最小精度：" << (desc.GetMinAccuracy() * 100) << "%" << std::endl;
    std::cout << "  - 最大延迟：" << desc.GetMaxLatencyMs() << "ms" << std::endl;
    std::cout << "  - 置信度要求：" << (desc.RequireConfidence() ? "是" : "否") << std::endl;
}

void Test_ErrorHandling() {
    std::cout << "\n=== 测试 8: 错误处理 ===" << std::endl;
    
    CalculatorSkill calc;
    SkillContext context("user_001", "session_004");
    
    // 未初始化就执行
    auto result = calc.Execute(SkillInput{}, context);
    assert(result.IsError());
    std::cout << "✓ 未初始化执行错误：" << result.GetErrorMessage() << std::endl;
    
    // 初始化后执行错误操作
    calc.Initialize(SkillConfig{});
    
    SkillInput input;
    nlohmann::json json_a = 10.0;
    nlohmann::json json_b = 0.0;
    input.SetParam("a", json_a);
    input.SetParam("b", json_b);
    input.SetParam("operation", std::string("divide"));
    
    result = calc.Execute(input, context);
    assert(result.IsError());
    std::cout << "✓ 除零错误：" << result.GetErrorMessage() << std::endl;
    
    // 缺少参数
    input.Clear();
    result = calc.Execute(input, context);
    assert(result.IsError());
    std::cout << "✓ 缺少参数错误：" << result.GetErrorMessage() << std::endl;
}

void Test_TimeoutHandling() {
    std::cout << "\n=== 测试 9: 超时处理 ===" << std::endl;
    
    SlowSkill slow(3);  // 延迟 3 秒
    slow.Initialize(SkillConfig{});
    
    SkillInput input;
    SkillContext context("user_001", "session_005");
    context.timeout = std::chrono::milliseconds(1000);  // 设置 1 秒超时
    
    auto start = std::chrono::steady_clock::now();
    auto result = slow.Execute(input, context);
    auto end = std::chrono::steady_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    // 注意：当前实现没有强制超时，只是记录时间
    // 实际项目中需要添加超时检测逻辑
    std::cout << "✓ 慢速技能执行耗时：" << duration << "ms" << std::endl;
    std::cout << "  （提示：需要在 SkillBase 中添加超时检测逻辑）" << std::endl;
}

// ==================== 主测试函数 ====================

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Phase 17-4.1 技能基础框架单元测试" << std::endl;
    std::cout << "全巧手模式版本" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        Test_SkillCreation();
        Test_SkillInitialization();
        Test_CalculatorExecution();
        Test_AsyncExecution();
        Test_SkillStatistics();
        Test_SkillDescriptor();
        Test_QualityRequirements();
        Test_ErrorHandling();
        Test_TimeoutHandling();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "✓ 所有测试通过！" << std::endl;
        std::cout << "========================================\n" << std::endl;
        
        return 0;
        
    } catch (const std::exception& ex) {
        std::cerr << "\n❌ 测试失败：" << ex.what() << std::endl;
        return 1;
    }
}
