#pragma once

#include <string>
#include <memory>

namespace cs {

class WordExporter {
public:
    static WordExporter& Instance();

    bool ExportConversation(int64_t conversationId, const std::string& filePath) const;

private:
    WordExporter();
    ~WordExporter();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs