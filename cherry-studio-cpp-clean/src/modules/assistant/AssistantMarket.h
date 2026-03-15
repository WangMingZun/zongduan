#pragma once

#include <string>
#include <memory>

namespace cs {

class AssistantMarket {
public:
    static AssistantMarket& Instance();

    void LoadBuiltinAssistants();
    std::vector<Assistant> GetAssistantsByCategory(const std::string& category) const;
    std::vector<std::string> GetCategories() const;
    std::vector<Assistant> SearchAssistants(const std::string& query) const;

private:
    AssistantMarket();
    ~AssistantMarket();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs