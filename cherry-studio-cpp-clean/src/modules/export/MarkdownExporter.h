#pragma once

#include <string>
#include <memory>

namespace cs {

class MarkdownExporter {
public:
    static MarkdownExporter& Instance();

    bool ExportConversation(int64_t conversationId, const std::string& filePath) const;

private:
    MarkdownExporter();
    ~MarkdownExporter();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs