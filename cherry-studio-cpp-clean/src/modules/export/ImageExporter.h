#pragma once

#include <string>
#include <memory>

namespace cs {

class ImageExporter {
public:
    static ImageExporter& Instance();

    bool ExportConversation(int64_t conversationId, const std::string& filePath) const;

private:
    ImageExporter();
    ~ImageExporter();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs