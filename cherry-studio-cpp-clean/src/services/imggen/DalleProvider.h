#pragma once

#include "IImageGenProvider.h"
#include <string>

namespace cs {

class DalleProvider : public IImageGenProvider {
public:
    DalleProvider();
    
    bool Authenticate(const std::string& api_key) override;
    ImageGenResponse Generate(const ImageGenRequest& request) override;
    std::vector<std::string> ListModels() override;

private:
    std::string api_key_;
    std::string api_base_;
};

} // namespace cs