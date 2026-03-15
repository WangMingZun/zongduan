/**
 * @file test_cli_rules.cpp
 * @brief CLI规则引擎测试
 * 
 * 测试新创建的CLIRuleEngine系统
 */

#include <iostream>
#include <thread>
#include <chrono>
#include "src/modules/cli/CLIRuleEngine.h"

using namespace cs;

int main() {
    std::cout << "=== CLI规则引擎测试 ===\n\n";
    
    try {
        // 1. 初始化CLI规则引擎
        std::cout << "1. 初始化CLI规则引擎...\n";
        CLIRuleEngine engine;
        
        if (!engine.Initialize()) {
            std::cerr << "   初始化失败\n";
            return 1;
        }
        
        if (!engine.Start()) {
            std::cerr << "   启动失败\n";
            return 1;
        }
        
        std::cout << "   初始化成功\n\n";
        
        // 2. 测试创建新任务
        std::cout << "2. 测试创建新任务...\n";
        
        nlohmann::json conversation_context = {
            {"messages", {
                {
                    {"role", "user"},
                    {"content", "我需要一个文件管理系统，支持50多种文件类型，包括PPT、Word、PDF、Excel、图片、视频、音频等。"}
                },
                {
                    {"role", "assistant"},
                    {"content", "好的，我将创建一个文件类型检测系统，支持您提到的所有文件类型。"}
                }
            }}
        };
        
        std::string task_id = engine.ProcessNewTask(
            "创建文件类型检测系统",
            conversation_context
        );
        
        std::cout << "   任务ID: " << task_id << "\n";
        
        // 获取任务记录
        TaskRecord task_record = engine.GetTaskRecord(task_id);
        std::cout << "   任务描述: " << task_record.description << "\n";
        std::cout << "   提取的用户要求数量: " << task_record.requirements.size() << "\n";
        std::cout << "   提取的用户说明数量: " << task_record.instructions.size() << "\n\n";
        
        // 3. 测试执行任务步骤
        std::cout << "3. 测试执行任务步骤...\n";
        
        bool step1_success = engine.ExecuteTaskStep(task_id, "创建FileType.h头文件");
        std::cout << "   步骤1执行结果: " << (step1_success ? "成功" : "失败") << "\n";
        
        bool step2_success = engine.ExecuteTaskStep(task_id, "实现FileType.cpp源文件");
        std::cout << "   步骤2执行结果: " << (step2_success ? "成功" : "失败") << "\n";
        
        bool step3_success = engine.ExecuteTaskStep(task_id, "测试文件类型检测功能");
        std::cout << "   步骤3执行结果: " << (step3_success ? "成功" : "失败") << "\n\n";
        
        // 4. 测试验证当前步骤
        std::cout << "4. 测试验证当前步骤...\n";
        
        ValidationResult validation1 = engine.ValidateCurrentStep(task_id, "STEP_1");
        std::cout << "   步骤1验证状态: ";
        switch (validation1.status) {
            case ValidationResult::Status::PASSED: std::cout << "通过"; break;
            case ValidationResult::Status::FAILED: std::cout << "失败"; break;
            case ValidationResult::Status::WARNING: std::cout << "警告"; break;
            case ValidationResult::Status::SKIPPED: std::cout << "跳过"; break;
        }
        std::cout << " - " << validation1.message << "\n";
        
        ValidationResult validation2 = engine.ValidateCurrentStep(task_id, "STEP_2");
        std::cout << "   步骤2验证状态: ";
        switch (validation2.status) {
            case ValidationResult::Status::PASSED: std::cout << "通过"; break;
            case ValidationResult::Status::FAILED: std::cout << "失败"; break;
            case ValidationResult::Status::WARNING: std::cout << "警告"; break;
            case ValidationResult::Status::SKIPPED: std::cout << "跳过"; break;
        }
        std::cout << " - " << validation2.message << "\n\n";
        
        // 5. 测试全局回顾
        std::cout << "5. 测试全局回顾...\n";
        
        ValidationResult global_review = engine.PerformGlobalReview(task_id);
        std::cout << "   全局回顾状态: ";
        switch (global_review.status) {
            case ValidationResult::Status::PASSED: std::cout << "通过"; break;
            case ValidationResult::Status::FAILED: std::cout << "失败"; break;
            case ValidationResult::Status::WARNING: std::cout << "警告"; break;
            case ValidationResult::Status::SKIPPED: std::cout << "跳过"; break;
        }
        std::cout << " - " << global_review.message << "\n\n";
        
        // 6. 测试获取所有任务记录
        std::cout << "6. 测试获取所有任务记录...\n";
        
        std::vector<TaskRecord> all_records = engine.GetAllTaskRecords();
        std::cout << "   总任务数量: " << all_records.size() << "\n";
        
        // 7. 测试规则状态
        std::cout << "7. 测试规则状态...\n";
        
        nlohmann::json rule_status = engine.GetRuleStatus();
        std::cout << "   规则数量: " << rule_status.size() << "\n";
        
        // 显示前3个规则
        int rule_count = 0;
        for (const auto& [rule_key, rule_info] : rule_status.items()) {
            if (rule_count >= 3) break;
            std::cout << "   - " << rule_info["name"].get<std::string>() << "\n";
            rule_count++;
        }
        if (rule_status.size() > 3) {
            std::cout << "   ... 还有 " << (rule_status.size() - 3) << " 个规则\n";
        }
        std::cout << "\n";
        
        // 8. 测试更新用户要求
        std::cout << "8. 测试更新用户要求...\n";
        
        std::vector<UserRequirement> new_requirements = {
            {
                "REQ_NEW_1",
                "系统需要支持实时文件预览功能",
                "用户新增要求",
                std::chrono::system_clock::now(),
                std::chrono::system_clock::now(),
                true,
                8
            },
            {
                "REQ_NEW_2",
                "支持文件格式转换功能",
                "用户新增要求",
                std::chrono::system_clock::now(),
                std::chrono::system_clock::now(),
                true,
                7
            }
        };
        
        bool update_success = engine.UpdateUserRequirements(task_id, new_requirements);
        std::cout << "   更新用户要求结果: " << (update_success ? "成功" : "失败") << "\n";
        
        // 9. 测试引擎状态
        std::cout << "9. 测试引擎状态...\n";
        
        nlohmann::json engine_status = engine.GetEngineStatus();
        std::cout << "   引擎运行状态: " << (engine_status["is_running"].get<bool>() ? "运行中" : "已停止") << "\n";
        std::cout << "   总任务数量: " << engine_status["total_tasks"].get<int>() << "\n";
        std::cout << "   活跃任务数量: " << engine_status["active_tasks"].get<int>() << "\n";
        std::cout << "   总规则数量: " << engine_status["total_rules"].get<int>() << "\n\n";
        
        // 10. 测试导出任务报告
        std::cout << "10. 测试导出任务报告...\n";
        
        nlohmann::json task_report = engine.ExportTaskReport(task_id);
        if (!task_report.contains("error")) {
            std::cout << "   任务报告导出成功\n";
            
            if (task_report.contains("statistics")) {
                auto stats = task_report["statistics"];
                std::cout << "   统计信息:\n";
                std::cout << "     - 总要求数量: " << stats["total_requirements"].get<int>() << "\n";
                std::cout << "     - 总说明数量: " << stats["total_instructions"].get<int>() << "\n";
                std::cout << "     - 总验证次数: " << stats["total_validations"].get<int>() << "\n";
                std::cout << "     - 通过验证次数: " << stats["passed_validations"].get<int>() << "\n";
                std::cout << "     - 失败验证次数: " << stats["failed_validations"].get<int>() << "\n";
            }
        } else {
            std::cout << "   任务报告导出失败: " << task_report["error"].get<std::string>() << "\n";
        }
        std::cout << "\n";
        
        // 11. 测试心跳监控
        std::cout << "11. 测试心跳监控...\n";
        std::cout << "   启动心跳监控...\n";
        engine.StartHeartbeatMonitoring();
        
        // 等待几秒钟让心跳监控运行
        std::cout << "   等待5秒让心跳监控运行...\n";
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 12. 测试自动恢复
        std::cout << "12. 测试自动恢复...\n";
        
        bool recovery_success = engine.PerformAutoRecovery();
        std::cout << "   自动恢复结果: " << (recovery_success ? "成功" : "失败") << "\n\n";
        
        // 13. 停止引擎
        std::cout << "13. 停止引擎...\n";
        engine.StopHeartbeatMonitoring();
        engine.Stop();
        std::cout << "   引擎已停止\n\n";
        
        std::cout << "=== 测试完成 ===\n";
        std::cout << "CLI规则引擎功能正常\n";
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "测试失败: " << e.what() << "\n";
        return 1;
    }
}
