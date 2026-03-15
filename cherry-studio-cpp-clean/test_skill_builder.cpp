/**
 * @file test_skill_builder.cpp
 * @brief Phase 17-4.4 技能构建器单元测试
 */

#include <iostream>
#include <cassert>

// Phase 17-4.4 Builder
#include "src/infrastructure/skills/builder/SkillBuilder.h"

using namespace cs;

/**
 * @brief 测试 1: Builder 基本创建
 */
void Test_BuilderBasicCreation() {
    std::cout << "\n=== [Builder 测试 1] 基本创建 ===" << std::endl;
    
    auto builder = SkillBuilder::Create();
    assert(builder.WithId("test.skill").WithName("测试技能")
                  .WithDescription("用于测试的技能")
                  .WithVersion("1.0.0")
                  .WithRuntime(RuntimeType::PYTHON)
                  .Build().IsSuccess());
    
    std::cout << "✓ Builder 基本创建成功" << std::endl;
}

/**
 * @brief 测试 2: Builder 链式调用
 */
void Test_BuilderFluentInterface() {
    std::cout << "\n=== [Builder 测试 2] 链式调用 ===" << std::endl;
    
    auto result = SkillBuilder::Create()
        .WithId("vision.image_analysis")
        .WithName("图像分析")
        .WithDescription("分析图像内容并提取特征")
        .WithVersion("1.0.0")
        .WithRuntime(RuntimeType::PYTHON)
        .WithQuality(0.95, 1000)
        .WithDependency("opencv", "^4.0.0")
        .WithTags({"vision", "image", "premium"})
        .Build();
    
    assert(result.IsSuccess());
    auto descriptor = result.GetValue();
    
    assert(descriptor.GetSkillId() == "vision.image_analysis");
    assert(descriptor.GetName() == "图像分析");
    assert(descriptor.GetMinAccuracy() == 0.95);
    assert(descriptor.GetMaxLatencyMs() == 1000);
    
    std::cout << "✓ Builder 链式调用工作正常" << std::endl;
}

/**
 * @brief 测试 3: Builder 必填字段验证
 */
void Test_BuilderRequiredFieldsValidation() {
    std::cout << "\n=== [Builder 测试 3] 必填字段验证 ===" << std::endl;
    
    // 缺少 ID
    auto result1 = SkillBuilder::Create()
        .WithName("测试技能")
        .WithDescription("描述")
        .WithVersion("1.0.0")
        .WithRuntime(RuntimeType::PYTHON)
        .Build();
    
    assert(result1.IsError());
    std::cout << "✓ 缺少 ID 时验证失败：" << result1.GetErrorMessage() << std::endl;
    
    // 缺少名称
    auto result2 = SkillBuilder::Create()
        .WithId("test.skill")
        .WithDescription("描述")
        .WithVersion("1.0.0")
        .WithRuntime(RuntimeType::PYTHON)
        .Build();
    
    assert(result2.IsError());
    std::cout << "✓ 缺少名称时验证失败：" << result2.GetErrorMessage() << std::endl;
    
    // 缺少版本
    auto result3 = SkillBuilder::Create()
        .WithId("test.skill")
        .WithName("测试技能")
        .WithDescription("描述")
        .WithRuntime(RuntimeType::PYTHON)
        .Build();
    
    assert(result3.IsError());
    std::cout << "✓ 缺少版本时验证失败：" << result3.GetErrorMessage() << std::endl;
}

/**
 * @brief 测试 4: Builder 版本格式验证
 */
void Test_BuilderVersionFormatValidation() {
    std::cout << "\n=== [Builder 测试 4] 版本格式验证 ===" << std::endl;
    
    // 无效版本格式
    auto result = SkillBuilder::Create()
        .WithId("test.skill")
        .WithName("测试技能")
        .WithDescription("描述")
        .WithVersion("invalid_version")  // 无效版本
        .WithRuntime(RuntimeType::PYTHON)
        .Build();
    
    assert(result.IsError());
    std::cout << "✓ 无效版本格式验证失败：" << result.GetErrorMessage() << std::endl;
    
    // 有效版本格式
    auto result2 = SkillBuilder::Create()
        .WithId("test.skill")
        .WithName("测试技能")
        .WithDescription("描述")
        .WithVersion("1.2.3")
        .WithRuntime(RuntimeType::PYTHON)
        .Build();
    
    assert(result2.IsSuccess());
    std::cout << "✓ 有效版本格式验证通过" << std::endl;
}

/**
 * @brief 测试 5: Builder 质量要求设置
 */
void Test_BuilderQualityRequirements() {
    std::cout << "\n=== [Builder 测试 5] 质量要求设置 ===" << std::endl;
    
    auto result = SkillBuilder::Create()
        .WithId("premium.skill")
        .WithName("巧手技能")
        .WithDescription("高质量技能")
        .WithVersion("1.0.0")
        .WithRuntime(RuntimeType::PYTHON)
        .WithQuality(0.98, 500)  // 更高的质量要求
        .Build();
    
    assert(result.IsSuccess());
    auto descriptor = result.GetValue();
    
    assert(descriptor.GetMinAccuracy() == 0.98);
    assert(descriptor.GetMaxLatencyMs() == 500);
    assert(descriptor.GetRequireConfidence() == true);
    
    std::cout << "✓ 质量要求设置正确:" << std::endl;
    std::cout << "  - 最小精度：" << (descriptor.GetMinAccuracy() * 100) << "%" << std::endl;
    std::cout << "  - 最大延迟：" << descriptor.GetMaxLatencyMs() << "ms" << std::endl;
    std::cout << "  - 置信度要求：" << (descriptor.GetRequireConfidence() ? "是" : "否") << std::endl;
}

/**
 * @brief 测试 6: Builder 依赖管理
 */
void Test_BuilderDependencyManagement() {
    std::cout << "\n=== [Builder 测试 6] 依赖管理 ===" << std::endl;
    
    auto result = SkillBuilder::Create()
        .WithId("complex.skill")
        .WithName("复杂技能")
        .WithDescription("有多个依赖的技能")
        .WithVersion("1.0.0")
        .WithRuntime(RuntimeType::PYTHON)
        .WithDependency("dependency_a", "^1.0.0")
        .WithDependency("dependency_b", "~2.0.0")
        .WithDependency("dependency_c", ">=3.0.0")
        .Build();
    
    assert(result.IsSuccess());
    auto descriptor = result.GetValue();
    
    auto dependencies = descriptor.GetDependencies();
    assert(dependencies.size() == 3);
    
    std::cout << "✓ 依赖管理正确，添加了 " << dependencies.size() << " 个依赖" << std::endl;
}

/**
 * @brief 测试 7: Builder 默认值应用
 */
void Test_BuilderDefaultValues() {
    std::cout << "\n=== [Builder 测试 7] 默认值应用 ===" << std::endl;
    
    // 不设置版本和运行时，应该使用默认值
    auto result = SkillBuilder::Create()
        .WithId("test.skill")
        .WithName("测试技能")
        .WithDescription("描述")
        .Build();
    
    assert(result.IsSuccess());
    auto descriptor = result.GetValue();
    
    assert(descriptor.GetVersion() == "1.0.0");  // 默认版本
    assert(descriptor.GetRuntime() == "python");  // 默认运行时
    assert(descriptor.GetMinAccuracy() == 0.95);  // 默认巧手标准
    assert(descriptor.GetMaxLatencyMs() == 1000);  // 默认巧手标准
    
    std::cout << "✓ 默认值应用正确:" << std::endl;
    std::cout << "  - 版本：" << descriptor.GetVersion() << std::endl;
    std::cout << "  - 运行时：" << descriptor.GetRuntime() << std::endl;
    std::cout << "  - 最小精度：" << (descriptor.GetMinAccuracy() * 100) << "%" << std::endl;
    std::cout << "  - 最大延迟：" << descriptor.GetMaxLatencyMs() << "ms" << std::endl;
}

/**
 * @brief 测试 8: Builder Reset 功能
 */
void Test_BuilderReset() {
    std::cout << "\n=== [Builder 测试 8] Reset 功能 ===" << std::endl;
    
    auto builder = SkillBuilder::Create();
    builder.WithId("first.skill")
           .WithName("第一个技能")
           .WithDescription("描述")
           .WithVersion("1.0.0")
           .WithRuntime(RuntimeType::PYTHON);
    
    // 重置
    builder.Reset();
    
    // 重新构建应该失败（因为没有设置必填字段）
    auto result = builder.Build();
    assert(result.IsError());
    
    std::cout << "✓ Reset 功能工作正常" << std::endl;
}

/**
 * @brief 主测试函数
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Phase 17-4.4 技能构建器单元测试" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        Test_BuilderBasicCreation();
        Test_BuilderFluentInterface();
        Test_BuilderRequiredFieldsValidation();
        Test_BuilderVersionFormatValidation();
        Test_BuilderQualityRequirements();
        Test_BuilderDependencyManagement();
        Test_BuilderDefaultValues();
        Test_BuilderReset();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "✓ 所有 Phase 17-4.4 Builder 测试通过！" << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ 测试失败：" << e.what() << std::endl;
        return 1;
    }
}
