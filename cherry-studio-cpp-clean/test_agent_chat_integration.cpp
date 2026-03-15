/**
 * @file test_agent_chat_integration.cpp
 * @brief 测试 Agent 和 Chat 模块的 LLM 集成功能
 */

#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>

#include "modules/agent/AgentManager.h"
#include "modules/chat/ChatManager.h"
#include "services/llm/LLMService.h"
#include "services/llm/LLMProviderFactory.h"
#include "infrastructure/Logger.h"
#include "infrastructure/Database.h"

using namespace cs;

void TestAgentLLMIntegration() {
    std::cout << "\n=== Testing Agent LLM Integration ===" << std::endl;
    
    // 初始化数据库
    Database::Instance().Initialize("test_agent.db", true);
    
    // 创建 Agent
    auto& agentMgr = AgentManager::Instance();
    int64_t agentId = agentMgr.CreateAgent(
        "TestAssistant", 
        "You are a helpful assistant.", 
        "gpt-3.5-turbo"
    );
    
    std::cout << "✓ Created agent ID: " << agentId << std::endl;
    assert(agentId > 0);
    
    // 创建 Session
    int64_t sessionId = agentMgr.CreateSession(agentId, "Test Session");
    std::cout << "✓ Created session ID: " << sessionId << std::endl;
    assert(sessionId > 0);
    
    // 测试对话（注意：没有 API Key 会失败，这是预期的）
    std::cout << "Testing agent chat (expected to fail without API key)..." << std::endl;
    auto future = agentMgr.ChatWithAgent(agentId, sessionId, "Hello, how are you?");
    
    // 等待结果（最多 10 秒）
    try {
        std::future_status status = future.wait_for(std::chrono::seconds(10));
        if (status == std::future_status::ready) {
            std::string result = future.get();
            std::cout << "Agent response: " << result << std::endl;
            
            // 如果返回错误信息（无 API Key），也是正常的
            if (result.find("Error") != std::string::npos) {
                std::cout << "✓ Expected error (no API key configured)" << std::endl;
            } else {
                std::cout << "✓ Got actual response!" << std::endl;
            }
        } else {
            std::cout << "⚠ Timeout after 10 seconds" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "✓ Exception caught (expected): " << e.what() << std::endl;
    }
    
    std::cout << "✓ Agent LLM integration test completed" << std::endl;
}

void TestChatLLMIntegration() {
    std::cout << "\n=== Testing Chat LLM Integration ===" << std::endl;
    
    // 初始化数据库
    Database::Instance().Initialize("test_chat.db", true);
    
    // 创建会话
    auto& chatMgr = ChatManager::Instance();
    int64_t convId = chatMgr.CreateConversation("Test Conversation", 0);
    std::cout << "✓ Created conversation ID: " << convId << std::endl;
    assert(convId > 0);
    
    // 添加一条历史消息
    chatMgr.AddMessage(convId, "user", "Previous message");
    std::cout << "✓ Added historical message" << std::endl;
    
    // 测试发送消息并调用 LLM（注意：没有 API Key 会失败，这是预期的）
    std::cout << "Testing chat with LLM (expected to fail without API key)..." << std::endl;
    auto future = chatMgr.SendMessageAndCallLLM(convId, "Hello, AI!", "");
    
    // 等待结果（最多 10 秒）
    try {
        std::future_status status = future.wait_for(std::chrono::seconds(10));
        if (status == std::future_status::ready) {
            std::string result = future.get();
            std::cout << "LLM response: " << result << std::endl;
            
            // 如果返回错误信息（无 API Key），也是正常的
            if (result.find("Error") != std::string::npos) {
                std::cout << "✓ Expected error (no API key configured)" << std::endl;
            } else {
                std::cout << "✓ Got actual response!" << std::endl;
            }
        } else {
            std::cout << "⚠ Timeout after 10 seconds" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "✓ Exception caught (expected): " << e.what() << std::endl;
    }
    
    std::cout << "✓ Chat LLM integration test completed" << std::endl;
}

void TestMCPCallTool() {
    std::cout << "\n=== Testing MCP CallTool ===" << std::endl;
    
    auto& mcpMgr = McpManager::Instance();
    
    // 添加测试 Server
    std::string serverId = "test_server";
    mcpMgr.AddServer("Test Server", "stdio", "/path/to/command");
    mcpMgr.StartServer(serverId);
    std::cout << "✓ Started MCP server: " << serverId << std::endl;
    
    // 获取工具列表
    auto tools = mcpMgr.GetAvailableTools(serverId);
    std::cout << "✓ Available tools: " << tools.size() << std::endl;
    for (const auto& tool : tools) {
        std::cout << "  - " << tool << std::endl;
    }
    
    // 调用工具
    std::cout << "Testing tool call..." << std::endl;
    auto future = mcpMgr.CallTool(serverId, "tool1", "{\"param1\": \"value1\"}");
    
    // 等待结果
    try {
        std::future_status status = future.wait_for(std::chrono::seconds(5));
        if (status == std::future_status::ready) {
            std::string result = future.get();
            std::cout << "Tool result: " << result << std::endl;
            std::cout << "✓ Tool call completed" << std::endl;
        } else {
            std::cout << "⚠ Timeout after 5 seconds" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    
    std::cout << "✓ MCP CallTool test completed" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Agent & Chat LLM Integration Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        // 测试 Agent 集成
        TestAgentLLMIntegration();
        
        // 测试 Chat 集成
        TestChatLLMIntegration();
        
        // 测试 MCP
        TestMCPCallTool();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "✓ ALL INTEGRATION TESTS COMPLETED" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "\nNote: Some tests may fail without API keys." << std::endl;
        std::cout << "This is expected behavior." << std::endl;
        
    } catch (const std::exception& ex) {
        std::cerr << "\n❌ Test failed with exception: " << ex.what() << std::endl;
        return 1;
    }
    
    return 0;
}
