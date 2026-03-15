#pragma once

#include "IWebSearchProvider.h"
#include <string>
#include <memory>

namespace cs {

class WebSearchService {
public:
    static WebSearchService& Instance();

    bool RegisterProvider(const std::string& provider_id, std::unique_ptr<IWebSearchProvider> provider);
    bool SetDefaultProvider(const std::string& provider_id);
    
    WebSearchResponse Search(const std::string& provider_id, const WebSearchRequest& request);
    WebSearchResponse Search(const WebSearchRequest& request);  // Uses default provider
    
    std::vector<std::string> ListProviders() const;
    std::vector<std::string> ListSearchTypes(const std::string& provider_id);

    ~WebSearchService();

private:
    WebSearchService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs