#pragma once

#include "IWebSearchProvider.h"
#include <string>

namespace cs {

class TavilySearchProvider : public IWebSearchProvider {
public:
    TavilySearchProvider();
    
    bool Authenticate(const std::string& api_key) override;
    WebSearchResponse Search(const WebSearchRequest& request) override;
    std::vector<std::string> ListSearchTypes() override;

private:
    std::string api_key_;
    std::string api_base_;
};

} // namespace cs