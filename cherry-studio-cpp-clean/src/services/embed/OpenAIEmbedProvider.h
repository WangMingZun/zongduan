#pragma once

#include "IEmbedProvider.h"
#include <string>

namespace cs {

class OpenAIEmbedProvider : public IEmbedProvider {
public:
    OpenAIEmbedProvider();
    
    bool Authenticate(const std::string& api_key) override;
    EmbedResponse Embed(const EmbedRequest& request) override;
    std::vector<std::string> ListModels() override;
    int GetEmbeddingDimension(const std::string& model_id) override;

private:
    std::string api_key_;
    std::string api_base_;
};

} // namespace cs