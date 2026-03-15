#pragma once

#include <string>
#include <memory>

namespace cs {

class KbExporter {
public:
    static KbExporter& Instance();

    // Export knowledge base for sharing
    bool ExportKnowledgeBase(const std::string& kbId, const std::string& exportPath) const;
    
    // Import shared knowledge base
    bool ImportKnowledgeBase(const std::string& importPath, const std::string& newName) const;

private:
    KbExporter();
    ~KbExporter();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs