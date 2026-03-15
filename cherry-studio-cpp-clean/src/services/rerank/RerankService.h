#pragma once

#include "IRerankProvider.h"
#include <string>
#include <memory>

namespace cs {

class RerankService {
public:
    static RerankService& Instance();

    bool RegisterProvider(const std::string& provider_id, std::unique_ptr<IRerankProvider> provider);
    bool SetDefaultProvider(const std::string& provider_id);
    
    RerankResponse Rerank(const std::string& model_id, const RerankRequest& request);
    RerankResponse Rerank(const RerankRequest& request);  // Uses default provider
    
    std::vector<std::string> ListModels(const std::string& provider_id);

    ~RerankService();

private:
    RerankService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs