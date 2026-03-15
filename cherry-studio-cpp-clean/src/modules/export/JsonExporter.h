#pragma once

#include <string>
#include <memory>

namespace cs {

class JsonExporter {
public:
    static JsonExporter& Instance();

    bool ExportConversation(int64_t conversationId, const std::string& filePath) const;

private:
    JsonExporter();
    ~JsonExporter();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs