#include "MarkdownExporter.h"
#include "infrastructure/Logger.h"
#include "modules/chat/ChatManager.h"
#include "infrastructure/Utils.h"
#include <fstream>
#include <sstream>

namespace cs {

class MarkdownExporter::Impl {
public:
    bool ExportConversation(int64_t conversationId, const std::string& filePath) const {
        CS_LOG_INFO("MarkdownExporter", "Exporting conversation %lld to Markdown: %s", 
                   conversationId, filePath.c_str());
        
        try {
            // Get conversation data from ChatManager
            ChatManager& chatMgr = ChatManager::Instance();
            Conversation conversation = chatMgr.GetConversation(conversationId);
            
            if (conversation.id == 0) {
                CS_LOG_ERROR("MarkdownExporter", "Conversation %lld not found", conversationId);
                return false;
            }
            
            std::ostringstream markdownStream;
            
            // Add title and metadata
            markdownStream << "# " << conversation.title << "\n\n";
            markdownStream << "**Model:** " << conversation.model_id << "  \n";
            markdownStream << "**Created:** " << Utils::FormatTimestamp(conversation.created_at) << "  \n";
            markdownStream << "**System Prompt:** " << conversation.system_prompt << "\n\n";
            
            // Add messages
            for (const auto& msg : conversation.messages) {
                std::string role = msg.role;
                std::transform(role.begin(), role.end(), role.begin(), ::toupper);
                
                markdownStream << "## " << role << "\n\n";
                markdownStream << msg.content << "\n\n";
                
                // Add horizontal rule between messages
                markdownStream << "---\n\n";
            }
            
            // Write to file
            std::ofstream file(filePath);
            if (!file.is_open()) {
                CS_LOG_ERROR("MarkdownExporter", "Failed to open file for writing: %s", filePath.c_str());
                return false;
            }
            
            file << markdownStream.str();
            file.close();
            
            CS_LOG_INFO("MarkdownExporter", "Successfully exported conversation to Markdown: %s", filePath.c_str());
            return true;
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("MarkdownExporter", "Exception during Markdown export: " + std::string(ex.what()));
            return false;
        }
    }
};

MarkdownExporter::MarkdownExporter() : pimpl_(std::make_unique<Impl>()) {}

MarkdownExporter::~MarkdownExporter() {}

MarkdownExporter& MarkdownExporter::Instance() {
    static MarkdownExporter instance;
    return instance;
}

bool MarkdownExporter::ExportConversation(int64_t conversationId, const std::string& filePath) const {
    return pimpl_->ExportConversation(conversationId, filePath);
}

} // namespace cs