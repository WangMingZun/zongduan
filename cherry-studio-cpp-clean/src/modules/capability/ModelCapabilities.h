#pragma once
/**
 * @file ModelCapabilities.h
 * @brief 模型能力标记定义 - 能力增强适配层
 * 
 * 设计原则：
 * 1. 标记模型原生能力 (vision/tool_calling/reasoning等)
 * 2. 用于判断是否需要辅助增强
 * 3. 每个模型一个能力档案
 * 
 * 对照Spec: CherryStudio_CPP_Spec_v3_Ultimate.txt 第5章LLM接入
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

namespace cs {

/**
 * @brief 模型能力标记结构
 * 
 * 记录模型的原生支持能力，用于CapabilityEnhancer判断是否需要辅助
 */
struct ModelCapabilities {
    // ==================== 基础对话能力 ====================
    
    /// 模型ID (如 "gpt-4", "claude-3-opus")
    std::string model_id;
    
    /// 提供商ID (如 "openai", "anthropic")
    std::string provider_id;
    
    /// 是否支持流式输出 (SSE)
    bool supports_streaming = true;
    
    /// 是否支持JSON模式 (response_format: {type: "json_object"})
    bool supports_json_mode = false;
    
    // ==================== 多模态能力 ====================
    
    /// 是否支持图像理解 (Vision)
    /// 对应Spec: A24 上传图片（vision 模型）
    bool supports_vision = false;
    
    /// 支持的多模态输入类型 (image, audio, video)
    std::vector<std::string> supported_modalities;
    
    // ==================== 工具调用能力 ====================
    
    /// 是否支持Function Calling/Tool Use
    /// 对应Spec: B10 工具调用循环, H01-H09 MCP完整实现
    bool supports_function_calling = false;
    
    /// 支持的工具数量上限
    int max_tools = 0;
    
    /// 是否支持并行工具调用 (parallel tool calls)
    bool supports_parallel_tools = false;
    
    // ==================== 推理能力 ====================
    
    /// 是否支持深度思考/推理模式
    /// 对应Spec: 5.1节 推理模型专项
    /// OpenAI o1/o3-mini, Claude Extended Thinking, Gemini Thinking Mode
    bool supports_reasoning = false;
    
    /// 推理预算参数名称 (thinking_budget/budget_tokens)
    std::string reasoning_budget_param;
    
    /// 是否原生输出思考过程 (thinking_content字段)
    bool exposes_reasoning_content = false;
    
    // ==================== 联网搜索能力 ====================
    
    /// 是否支持原生联网搜索
    /// 对应Spec: J01-J04 联网搜索, A07 输入框联网搜索开关
    bool supports_search = false;
    
    /// 支持的搜索引擎 (内置)
    std::vector<std::string> builtin_search_engines;
    
    // ==================== 知识库/RAG能力 ====================
    
    /// 是否支持原生知识库/文件上传
    /// 对应Spec: A25 上传文档, C01-C13 知识库RAG
    bool supports_file_upload = false;
    
    /// 支持的文件类型 (pdf, docx, txt等)
    std::vector<std::string> supported_file_types;
    
    /// 最大文件大小 (MB)
    int max_file_size_mb = 0;
    
    // ==================== 图像生成能力 ====================
    
    /// 是否支持图像生成
    /// 对应Spec: D01-D08 AI绘画, A10 输入框图像生成开关
    bool supports_image_generation = false;
    
    /// 图像生成模型ID (如 "dall-e-3")
    std::string image_generation_model;
    
    // ==================== 上下文能力 ====================
    
    /// 最大上下文Token数
    /// 对应Spec: A15 Token估算显示
    int max_context_tokens = 4096;
    
    /// 最大输出Token数
    int max_output_tokens = 4096;
    
    /// 是否支持上下文压缩/摘要
    bool supports_context_compression = false;
    
    // ==================== 其他能力 ====================
    
    /// 是否支持系统提示词 (system prompt)
    /// 部分模型如 o1-preview 不支持 system 角色
    bool supports_system_prompt = true;
    
    /// 是否支持温度参数 (temperature)
    bool supports_temperature = true;
    
    /// 是否支持top_p参数
    bool supports_top_p = true;
    
    /// 是否支持frequency/presence penalty
    bool supports_penalty = true;
    
    /// 是否支持停止序列 (stop sequences)
    bool supports_stop_sequences = true;
    
    /// 是否支持种子参数 (seed，用于结果复现)
    bool supports_seed = false;
    
    /// 是否支持logprobs
    bool supports_logprobs = false;
    
    // ==================== 方法 ====================
    
    /**
     * @brief 从JSON反序列化
     */
    static ModelCapabilities FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
    
    /**
     * @brief 检查是否需要视觉辅助
     */
    bool NeedsVisionAssistance() const { return !supports_vision; }
    
    /**
     * @brief 检查是否需要工具调用辅助
     */
    bool NeedsToolAssistance() const { return !supports_function_calling; }
    
    /**
     * @brief 检查是否需要搜索辅助
     */
    bool NeedsSearchAssistance() const { return !supports_search; }
    
    /**
     * @brief 检查是否需要推理辅助
     */
    bool NeedsReasoningAssistance() const { return !supports_reasoning; }
    
    /**
     * @brief 获取能力摘要 (用于日志/调试)
     */
    std::string GetSummary() const;
};

/**
 * @brief 预定义常用模型的能力档案
 * 
 * 对照Spec Q01: 300+模型预设
 */
namespace BuiltinCapabilities {
    
    /// OpenAI GPT-4o
    ModelCapabilities GPT4o();
    
    /// OpenAI GPT-4o-mini
    ModelCapabilities GPT4oMini();
    
    /// OpenAI o1 / o3-mini
    ModelCapabilities O1();
    
    /// Anthropic Claude 3 Opus
    ModelCapabilities Claude3Opus();
    
    /// Anthropic Claude 3.5 Sonnet
    ModelCapabilities Claude35Sonnet();
    
    /// Google Gemini Pro
    ModelCapabilities GeminiPro();
    
    /// Google Gemini Flash
    ModelCapabilities GeminiFlash();
    
    /// DeepSeek Chat
    ModelCapabilities DeepSeekChat();
    
    /// DeepSeek R1 (Reasoning)
    ModelCapabilities DeepSeekR1();
    
    /// 阿里云 通义千问
    ModelCapabilities QwenMax();
    
    /// 智谱 GLM-4
    ModelCapabilities GLM4();
    
    /// 月之暗面 Kimi
    ModelCapabilities Kimi();
    
    /// 百度 文心一言
    ModelCapabilities ERNIE();
    
    /// 本地 Ollama (通用配置)
    ModelCapabilities OllamaGeneric();
    
} // namespace BuiltinCapabilities

} // namespace cs
