#pragma once

#include "IEmbedProvider.h"
#include <string>
#include <memory>

namespace cs {

class EmbedService {
public:
    static EmbedService& Instance();

    bool RegisterProvider(const std::string& provider_id, std::unique_ptr<IEmbedProvider> provider);
    bool SetDefaultProvider(const std::string& provider_id);
    
    EmbedResponse Embed(const std::string& model_id, const EmbedRequest& request);
    EmbedResponse Embed(const EmbedRequest& request);  // Uses default provider
    int GetEmbeddingDimension(const std::string& model_id);
    
    std::vector<std::string> ListModels(const std::string& provider_id);

    ~EmbedService();

private:
    EmbedService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs