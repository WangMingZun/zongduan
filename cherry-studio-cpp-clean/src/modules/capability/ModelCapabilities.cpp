#include "ModelCapabilities.h"
#include "infrastructure/Logger.h"
#include <sstream>

namespace cs {

// ==================== ModelCapabilities ====================

nlohmann::json ModelCapabilities::ToJson() const {
    nlohmann::json j;
    j["model_id"] = model_id;
    j["provider_id"] = provider_id;
    j["supports_streaming"] = supports_streaming;
    j["supports_json_mode"] = supports_json_mode;
    j["supports_vision"] = supports_vision;
    j["supported_modalities"] = supported_modalities;
    j["supports_function_calling"] = supports_function_calling;
    j["max_tools"] = max_tools;
    j["supports_parallel_tools"] = supports_parallel_tools;
    j["supports_reasoning"] = supports_reasoning;
    j["reasoning_budget_param"] = reasoning_budget_param;
    j["exposes_reasoning_content"] = exposes_reasoning_content;
    j["supports_search"] = supports_search;
    j["builtin_search_engines"] = builtin_search_engines;
    j["supports_file_upload"] = supports_file_upload;
    j["supported_file_types"] = supported_file_types;
    j["max_file_size_mb"] = max_file_size_mb;
    j["supports_image_generation"] = supports_image_generation;
    j["image_generation_model"] = image_generation_model;
    j["max_context_tokens"] = max_context_tokens;
    j["max_output_tokens"] = max_output_tokens;
    j["supports_context_compression"] = supports_context_compression;
    j["supports_system_prompt"] = supports_system_prompt;
    j["supports_temperature"] = supports_temperature;
    j["supports_top_p"] = supports_top_p;
    j["supports_penalty"] = supports_penalty;
    j["supports_stop_sequences"] = supports_stop_sequences;
    j["supports_seed"] = supports_seed;
    j["supports_logprobs"] = supports_logprobs;
    return j;
}

ModelCapabilities ModelCapabilities::FromJson(const nlohmann::json& j) {
    ModelCapabilities caps;
    caps.model_id = j.value("model_id", "");
    caps.provider_id = j.value("provider_id", "");
    caps.supports_streaming = j.value("supports_streaming", true);
    caps.supports_json_mode = j.value("supports_json_mode", false);
    caps.supports_vision = j.value("supports_vision", false);
    caps.supported_modalities = j.value("supported_modalities", std::vector<std::string>());
    caps.supports_function_calling = j.value("supports_function_calling", false);
    caps.max_tools = j.value("max_tools", 0);
    caps.supports_parallel_tools = j.value("supports_parallel_tools", false);
    caps.supports_reasoning = j.value("supports_reasoning", false);
    caps.reasoning_budget_param = j.value("reasoning_budget_param", "");
    caps.exposes_reasoning_content = j.value("exposes_reasoning_content", false);
    caps.supports_search = j.value("supports_search", false);
    caps.builtin_search_engines = j.value("builtin_search_engines", std::vector<std::string>());
    caps.supports_file_upload = j.value("supports_file_upload", false);
    caps.supported_file_types = j.value("supported_file_types", std::vector<std::string>());
    caps.max_file_size_mb = j.value("max_file_size_mb", 0);
    caps.supports_image_generation = j.value("supports_image_generation", false);
    caps.image_generation_model = j.value("image_generation_model", "");
    caps.max_context_tokens = j.value("max_context_tokens", 4096);
    caps.max_output_tokens = j.value("max_output_tokens", 4096);
    caps.supports_context_compression = j.value("supports_context_compression", false);
    caps.supports_system_prompt = j.value("supports_system_prompt", true);
    caps.supports_temperature = j.value("supports_temperature", true);
    caps.supports_top_p = j.value("supports_top_p", true);
    caps.supports_penalty = j.value("supports_penalty", true);
    caps.supports_stop_sequences = j.value("supports_stop_sequences", true);
    caps.supports_seed = j.value("supports_seed", false);
    caps.supports_logprobs = j.value("supports_logprobs", false);
    return caps;
}

std::string ModelCapabilities::GetSummary() const {
    std::ostringstream oss;
    oss << "Model: " << model_id << " (" << provider_id << ")\n";
    oss << "Capabilities:\n";
    oss << "  - Streaming: " << (supports_streaming ? "Yes" : "No") << "\n";
    oss << "  - JSON Mode: " << (supports_json_mode ? "Yes" : "No") << "\n";
    oss << "  - Vision: " << (supports_vision ? "Yes" : "No") << "\n";
    oss << "  - Function Calling: " << (supports_function_calling ? "Yes" : "No") << "\n";
    oss << "  - Reasoning: " << (supports_reasoning ? "Yes" : "No") << "\n";
    oss << "  - Search: " << (supports_search ? "Yes" : "No") << "\n";
    oss << "  - File Upload: " << (supports_file_upload ? "Yes" : "No") << "\n";
    oss << "  - Image Generation: " << (supports_image_generation ? "Yes" : "No") << "\n";
    oss << "  - Context: " << max_context_tokens << " tokens\n";
    return oss.str();
}

// ==================== BuiltinCapabilities ====================

namespace BuiltinCapabilities {

ModelCapabilities GPT4o() {
    ModelCapabilities caps;
    caps.model_id = "gpt-4o";
    caps.provider_id = "openai";
    caps.supports_vision = true;
    caps.supports_function_calling = true;
    caps.supports_parallel_tools = true;
    caps.max_tools = 128;
    caps.max_context_tokens = 128000;
    caps.max_output_tokens = 4096;
    caps.supported_modalities = {"image"};
    return caps;
}

ModelCapabilities GPT4oMini() {
    ModelCapabilities caps;
    caps.model_id = "gpt-4o-mini";
    caps.provider_id = "openai";
    caps.supports_vision = true;
    caps.supports_function_calling = true;
    caps.supports_parallel_tools = true;
    caps.max_tools = 128;
    caps.max_context_tokens = 128000;
    caps.max_output_tokens = 16384;
    caps.supported_modalities = {"image"};
    return caps;
}

ModelCapabilities O1() {
    ModelCapabilities caps;
    caps.model_id = "o1-preview";
    caps.provider_id = "openai";
    caps.supports_reasoning = true;
    caps.reasoning_budget_param = "reasoning_effort";
    caps.exposes_reasoning_content = false;
    caps.supports_system_prompt = false;
    caps.max_context_tokens = 128000;
    caps.max_output_tokens = 32768;
    return caps;
}

ModelCapabilities Claude3Opus() {
    ModelCapabilities caps;
    caps.model_id = "claude-3-opus-20240229";
    caps.provider_id = "anthropic";
    caps.supports_vision = true;
    caps.supports_function_calling = true;
    caps.supports_reasoning = true;
    caps.reasoning_budget_param = "thinking_budget";
    caps.exposes_reasoning_content = true;
    caps.max_context_tokens = 200000;
    caps.max_output_tokens = 4096;
    caps.supported_modalities = {"image"};
    return caps;
}

ModelCapabilities Claude35Sonnet() {
    ModelCapabilities caps;
    caps.model_id = "claude-3-5-sonnet-20241022";
    caps.provider_id = "anthropic";
    caps.supports_vision = true;
    caps.supports_function_calling = true;
    caps.supports_reasoning = true;
    caps.reasoning_budget_param = "thinking_budget";
    caps.exposes_reasoning_content = true;
    caps.max_context_tokens = 200000;
    caps.max_output_tokens = 8192;
    caps.supported_modalities = {"image"};
    return caps;
}

ModelCapabilities GeminiPro() {
    ModelCapabilities caps;
    caps.model_id = "gemini-1.5-pro";
    caps.provider_id = "google";
    caps.supports_vision = true;
    caps.supports_function_calling = true;
    caps.supports_reasoning = true;
    caps.reasoning_budget_param = "thinkingBudget";
    caps.exposes_reasoning_content = true;
    caps.max_context_tokens = 2000000;
    caps.max_output_tokens = 8192;
    caps.supported_modalities = {"image", "audio", "video"};
    return caps;
}

ModelCapabilities GeminiFlash() {
    ModelCapabilities caps;
    caps.model_id = "gemini-1.5-flash";
    caps.provider_id = "google";
    caps.supports_vision = true;
    caps.supports_function_calling = true;
    caps.supports_reasoning = true;
    caps.reasoning_budget_param = "thinkingBudget";
    caps.exposes_reasoning_content = true;
    caps.max_context_tokens = 1000000;
    caps.max_output_tokens = 8192;
    caps.supported_modalities = {"image", "audio", "video"};
    return caps;
}

ModelCapabilities DeepSeekChat() {
    ModelCapabilities caps;
    caps.model_id = "deepseek-chat";
    caps.provider_id = "deepseek";
    caps.supports_function_calling = true;
    caps.max_context_tokens = 32768;
    caps.max_output_tokens = 4096;
    return caps;
}

ModelCapabilities DeepSeekR1() {
    ModelCapabilities caps;
    caps.model_id = "deepseek-reasoner";
    caps.provider_id = "deepseek";
    caps.supports_reasoning = true;
    caps.exposes_reasoning_content = true;
    caps.max_context_tokens = 32768;
    caps.max_output_tokens = 4096;
    return caps;
}

ModelCapabilities QwenMax() {
    ModelCapabilities caps;
    caps.model_id = "qwen-max";
    caps.provider_id = "qwen";
    caps.supports_function_calling = true;
    caps.max_context_tokens = 32000;
    caps.max_output_tokens = 4096;
    return caps;
}

ModelCapabilities GLM4() {
    ModelCapabilities caps;
    caps.model_id = "glm-4";
    caps.provider_id = "zhipu";
    caps.supports_function_calling = true;
    caps.max_context_tokens = 128000;
    caps.max_output_tokens = 4096;
    return caps;
}

ModelCapabilities Kimi() {
    ModelCapabilities caps;
    caps.model_id = "kimi";
    caps.provider_id = "moonshot";
    caps.supports_function_calling = true;
    caps.max_context_tokens = 200000;
    caps.max_output_tokens = 8192;
    return caps;
}

ModelCapabilities ERNIE() {
    ModelCapabilities caps;
    caps.model_id = "ernie-bot-4";
    caps.provider_id = "baidu";
    caps.supports_function_calling = true;
    caps.max_context_tokens = 128000;
    caps.max_output_tokens = 4096;
    return caps;
}

ModelCapabilities OllamaGeneric() {
    ModelCapabilities caps;
    caps.model_id = "ollama-generic";
    caps.provider_id = "ollama";
    caps.supports_function_calling = false;
    caps.supports_vision = false;
    caps.max_context_tokens = 2048;
    caps.max_output_tokens = 2048;
    return caps;
}

} // namespace BuiltinCapabilities

} // namespace cs
