#pragma once

#include <string>
#include <memory>

namespace cs {

class ModelProfile {
public:
    std::string model_id;
    std::string display_name;
    std::string provider_id;
    bool supports_vision = false;
    bool supports_function_calling = false;
    bool supports_reasoning = false;
    int max_context_tokens = 0;
    std::string model_type;  // "chat", "image", "embed", "reasoning"
    int embedding_dimension = 0;  // For embedding models
    std::string icon_path;

    // Model-specific parameters
    double default_temperature = 0.7;
    double default_top_p = 1.0;
    int default_max_tokens = 4096;
    double default_frequency_penalty = 0.0;
    double default_presence_penalty = 0.0;
};

} // namespace cs