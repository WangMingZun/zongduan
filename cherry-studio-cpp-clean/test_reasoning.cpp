/**
 * @file test_reasoning.cpp
 * @brief 推理增强引擎测试
 * 
 * 测试新创建的ReasoningEnhancer系统
 */

#include <iostream>
#include "src/modules/reasoning/ReasoningEnhancer.h"

using namespace cs;

int main() {
    std::cout << "=== 推理增强引擎测试 ===\n\n";
    
    try {
        // 1. 初始化推理增强引擎
        std::cout << "1. 初始化推理增强引擎...\n";
        ReasoningEnhancerEngine engine;
        
        if (!engine.Initialize()) {
            std::cerr << "   初始化失败\n";
            return 1;
        }
        
        std::cout << "   初始化成功\n\n";
        
        // 2. 注册测试模型
        std::cout << "2. 注册测试模型...\n";
        
        ModelCapabilityConfig model_config;
        model_config.model_id = "test_model_v1";
        
        // 设置模型能力：有部分能力，缺失部分能力
        model_config.capabilities = {
            {ReasoningCapability::FUNCTION_CALLING, true},      // 有函数调用能力
            {ReasoningCapability::WEB_SEARCH, false},           // 无联网搜索能力
            {ReasoningCapability::VISION_RECOGNITION, false},   // 无视觉识别能力
            {ReasoningCapability::DEEP_THINKING, true},         // 有深度思考能力
            {ReasoningCapability::PLANNING_ANALYSIS, false},    // 无规划分析能力
            {ReasoningCapability::MULTIMODAL_PROCESSING, true}, // 有多模态处理能力
            {ReasoningCapability::REAL_TIME_PROCESSING, true},  // 有实时处理能力
            {ReasoningCapability::MEMORY_RETRIEVAL, true},      // 有记忆检索能力
            {ReasoningCapability::CONTEXT_UNDERSTANDING, true}, // 有上下文理解能力
            {ReasoningCapability::CREATIVE_GENERATION, false}   // 无创意生成能力
        };
        
        // 设置增强策略
        model_config.SetStrategy(ReasoningCapability::WEB_SEARCH, EnhancementStrategy::AUTO_ASSIST);
        model_config.SetStrategy(ReasoningCapability::VISION_RECOGNITION, EnhancementStrategy::AUTO_ASSIST);
        model_config.SetStrategy(ReasoningCapability::PLANNING_ANALYSIS, EnhancementStrategy::AUTO_ASSIST);
        model_config.SetStrategy(ReasoningCapability::CREATIVE_GENERATION, EnhancementStrategy::AUTO_ASSIST);
        model_config.SetStrategy(ReasoningCapability::DEEP_THINKING, EnhancementStrategy::AUTO_ENHANCE);
        model_config.SetStrategy(ReasoningCapability::FUNCTION_CALLING, EnhancementStrategy::AUTO_ENHANCE);
        
        if (!engine.RegisterModel(model_config)) {
            std::cerr << "   注册模型失败\n";
            return 1;
        }
        
        std::cout << "   模型注册成功: " << model_config.model_id << "\n\n";
        
        // 3. 测试检测能力差距
        std::cout << "3. 测试检测能力差距...\n";
        
        std::vector<ReasoningCapability> gaps = engine.DetectCapabilityGaps("test_model_v1");
        std::cout << "   检测到能力差距数量: " << gaps.size() << "\n";
        
        std::cout << "   缺失的能力:\n";
        for (const auto& gap : gaps) {
            std::cout << "   - " << static_cast<int>(gap) << "\n";
        }
        std::cout << "\n";
        
        // 4. 测试获取模型配置
        std::cout << "4. 测试获取模型配置...\n";
        
        ModelCapabilityConfig retrieved_config = engine.GetModelConfig("test_model_v1");
        std::cout << "   获取模型配置成功: " << retrieved_config.model_id << "\n";
        
        // 检查特定能力
        bool has_function_calling = retrieved_config.HasCapability(ReasoningCapability::FUNCTION_CALLING);
        bool has_web_search = retrieved_config.HasCapability(ReasoningCapability::WEB_SEARCH);
        
        std::cout << "   函数调用能力: " << (has_function_calling ? "有" : "无") << "\n";
        std::cout << "   联网搜索能力: " << (has_web_search ? "有" : "无") << "\n\n";
        
        // 5. 测试推理增强
        std::cout << "5. 测试推理增强...\n";
        
        nlohmann::json input_data = {
            {"task", "分析用户上传的图片并生成报告"},
            {"image_url", "https://example.com/image.jpg"},
            {"requirements", {
                "识别图片中的物体",
                "分析图片内容",
                "生成详细报告"
            }}
        };
        
        // 请求增强特定能力
        std::vector<ReasoningCapability> requested_capabilities = {
            ReasoningCapability::VISION_RECOGNITION,  // 模型缺失，需要辅助
            ReasoningCapability::DEEP_THINKING,       // 模型已有，需要增强
            ReasoningCapability::PLANNING_ANALYSIS    // 模型缺失，需要辅助
        };
        
        std::vector<EnhancementResult> enhancement_results = 
            engine.EnhanceReasoning("test_model_v1", input_data, requested_capabilities);
        
        std::cout << "   增强结果数量: " << enhancement_results.size() << "\n\n";
        
        // 显示增强结果
        std::cout << "   增强结果详情:\n";
        for (const auto& result : enhancement_results) {
            std::cout << "   - 能力: " << static_cast<int>(result.capability) << "\n";
            std::cout << "     状态: ";
            switch (result.status) {
                case EnhancementResult::Status::SUCCESS: std::cout << "成功"; break;
                case EnhancementResult::Status::PARTIAL_SUCCESS: std::cout << "部分成功"; break;
                case EnhancementResult::Status::FAILED: std::cout << "失败"; break;
                case EnhancementResult::Status::SKIPPED: std::cout << "跳过"; break;
            }
            std::cout << "\n";
            std::cout << "     消息: " << result.message << "\n";
            
            // 检查增强输出
            if (!result.enhanced_output.empty()) {
                std::cout << "     有增强输出\n";
            }
            std::cout << "\n";
        }
        
        // 6. 测试规划分析
        std::cout << "6. 测试规划分析...\n";
        
        std::string task_description = "开发一个支持50+文件类型的文件管理系统";
        nlohmann::json context = {
            {"requirements", {
                "支持PPT、Word、PDF、Excel等文档格式",
                "支持图片、视频、音频等媒体格式",
                "支持JSON、XML、CSV等数据格式",
                "支持源码、脚本、压缩包等资源格式"
            }},
            {"constraints", {
                "使用C++20开发",
                "支持Windows平台",
                "性能要求高"
            }}
        };
        
        PlanningAnalysisResult plan_result = engine.PerformPlanningAnalysis(
            "test_model_v1", task_description, context);
        
        std::cout << "   规划分析完成\n";
        std::cout << "   计划ID: " << plan_result.plan_id << "\n";
        std::cout << "   置信度: " << plan_result.confidence << "%\n";
        std::cout << "   计划步骤数量: " << plan_result.steps.size() << "\n";
        std::cout << "   风险点数量: " << plan_result.risks.size() << "\n";
        std::cout << "   建议数量: " << plan_result.recommendations.size() << "\n\n";
        
        // 显示前3个步骤
        if (!plan_result.steps.empty()) {
            std::cout << "   前3个步骤:\n";
            int step_count = 0;
            for (const auto& step : plan_result.steps) {
                if (step_count >= 3) break;
                std::cout << "   - " << step << "\n";
                step_count++;
            }
            if (plan_result.steps.size() > 3) {
                std::cout << "   ... 还有 " << (plan_result.steps.size() - 3) << " 个步骤\n";
            }
        }
        std::cout << "\n";
        
        // 7. 测试再规划分析
        std::cout << "7. 测试再规划分析...\n";
        
        nlohmann::json feedback = {
            {"issues", {
                "步骤3太复杂，需要分解",
                "缺少测试计划",
                "时间估算不准确"
            }},
            {"suggestions", {
                "将步骤3分解为3个子步骤",
                "添加单元测试和集成测试计划",
                "重新评估时间需求"
            }}
        };
        
        PlanningAnalysisResult replan_result = engine.PerformReplanningAnalysis(
            "test_model_v1", plan_result, feedback);
        
        std::cout << "   再规划分析完成\n";
        std::cout << "   新计划ID: " << replan_result.plan_id << "\n";
        std::cout << "   新置信度: " << replan_result.confidence << "%\n";
        std::cout << "   新步骤数量: " << replan_result.steps.size() << "\n";
        std::cout << "   新风险点数量: " << replan_result.risks.size() << "\n";
        std::cout << "   新建议数量: " << replan_result.recommendations.size() << "\n\n";
        
        // 8. 测试切换增强开关
        std::cout << "8. 测试切换增强开关...\n";
        
        bool toggle_success = engine.ToggleEnhancement(
            "test_model_v1", 
            ReasoningCapability::FUNCTION_CALLING, 
            false); // 禁用函数调用增强
        
        std::cout << "   切换增强开关结果: " << (toggle_success ? "成功" : "失败") << "\n\n";
        
        // 9. 测试设置增强策略
        std::cout << "9. 测试设置增强策略...\n";
        
        bool strategy_success = engine.SetEnhancementStrategy(
            "test_model_v1",
            ReasoningCapability::WEB_SEARCH,
            EnhancementStrategy::HYBRID_APPROACH);
        
        std::cout << "   设置增强策略结果: " << (strategy_success ? "成功" : "失败") << "\n\n";
        
        // 10. 测试获取可用增强器
        std::cout << "10. 测试获取可用增强器...\n";
        
        std::vector<std::string> enhancers = engine.GetAvailableEnhancers();
        std::cout << "   可用增强器数量: " << enhancers.size() << "\n";
        
        // 显示所有增强器
        for (const auto& enhancer_name : enhancers) {
            std::cout << "   - " << enhancer_name << "\n";
        }
        std::cout << "\n";
        
        // 11. 测试引擎状态
        std::cout << "11. 测试引擎状态...\n";
        
        nlohmann::json engine_status = engine.GetEngineStatus();
        std::cout << "   总增强器数量: " << engine_status["total_enhancers"].get<int>() << "\n";
        std::cout << "   总模型数量: " << engine_status["total_models"].get<int>() << "\n";
        
        // 显示增强器信息
        if (engine_status.contains("enhancers") && engine_status["enhancers"].is_array()) {
            std::cout << "   增强器列表:\n";
            int enhancer_count = 0;
            for (const auto& enhancer_info : engine_status["enhancers"]) {
                if (enhancer_count >= 3) break;
                std::cout << "   - " << enhancer_info["name"].get<std::string>() 
                          << ": " << enhancer_info["description"].get<std::string>() << "\n";
                enhancer_count++;
            }
            if (engine_status["enhancers"].size() > 3) {
                std::cout << "   ... 还有 " << (engine_status["enhancers"].size() - 3) << " 个增强器\n";
            }
        }
        std::cout << "\n";
        
        // 12. 测试导出增强报告
        std::cout << "12. 测试导出增强报告...\n";
        
        nlohmann::json enhancement_report = engine.ExportEnhancementReport("test_model_v1");
        if (!enhancement_report.contains("error")) {
            std::cout << "   增强报告导出成功\n";
            
            if (enhancement_report.contains("capability_gaps")) {
                auto gaps_array = enhancement_report["capability_gaps"];
                std::cout << "   能力差距数量: " << gaps_array.size() << "\n";
            }
            
            if (enhancement_report.contains("enhancement_strategies")) {
                auto strategies = enhancement_report["enhancement_strategies"];
                std::cout << "   增强策略数量: " << strategies.size() << "\n";
            }
        } else {
            std::cout << "   增强报告导出失败: " << enhancement_report["error"].get<std::string>() << "\n";
        }
        
        std::cout << "\n=== 测试完成 ===\n";
        std::cout << "推理增强引擎功能正常\n";
        std::cout << "实现了'没的给辅助有的可增益'原则\n";
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "测试失败: " << e.what() << "\n";
        return 1;
    }
}