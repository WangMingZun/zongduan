#include "WordExporter.h"
#include "infrastructure/Logger.h"
#include "modules/chat/ChatManager.h"
#include "infrastructure/Utils.h"
#include <fstream>
#include <sstream>

namespace cs {

class WordExporter::Impl {
public:
    bool ExportConversation(int64_t conversationId, const std::string& filePath) const {
        CS_LOG_INFO("WordExporter", "Exporting conversation %lld to Word: %s", 
                   conversationId, filePath.c_str());
        
        try {
            // Get conversation data from ChatManager
            ChatManager& chatMgr = ChatManager::Instance();
            Conversation conversation = chatMgr.GetConversation(conversationId);
            
            if (conversation.id == 0) {
                CS_LOG_ERROR("WordExporter", "Conversation %lld not found", conversationId);
                return false;
            }
            
            // Create HTML representation (Word can open HTML files and we can create .docx using zip)
            std::ostringstream htmlStream;
            
            // HTML document structure
            htmlStream << "<!DOCTYPE html>\n";
            htmlStream << "<html>\n<head>\n";
            htmlStream << "<meta charset=\"UTF-8\">\n";
            htmlStream << "<title>" << conversation.title << "</title>\n";
            htmlStream << "<style>\n";
            htmlStream << "body { font-family: Calibri, Arial, sans-serif; margin: 40px; }\n";
            htmlStream << ".header { background-color: #f0f0f0; padding: 15px; border-radius: 5px; margin-bottom: 20px; }\n";
            htmlStream << ".message { margin-bottom: 20px; padding: 10px; border-left: 3px solid #007acc; }\n";
            htmlStream << ".user { border-left-color: #007acc; }\n";
            htmlStream << ".assistant { border-left-color: #28a745; }\n";
            htmlStream << ".system { border-left-color: #ffc107; }\n";
            htmlStream << ".role { font-weight: bold; margin-bottom: 5px; }\n";
            htmlStream << "pre { background-color: #f8f9fa; padding: 10px; border-radius: 3px; overflow-x: auto; }\n";
            htmlStream << "code { background-color: #f8f9fa; padding: 2px 4px; border-radius: 3px; }\n";
            htmlStream << "</style>\n";
            htmlStream << "</head>\n<body>\n";
            
            // Add title and metadata
            htmlStream << "<div class=\"header\">\n";
            htmlStream << "<h1>" << conversation.title << "</h1>\n";
            htmlStream << "<p><strong>Model:</strong> " << conversation.model_id << "</p>\n";
            htmlStream << "<p><strong>Created:</strong> " << Utils::FormatTimestamp(conversation.created_at) << "</p>\n";
            htmlStream << "<p><strong>System Prompt:</strong> " << conversation.system_prompt << "</p>\n";
            htmlStream << "</div>\n\n";
            
            // Add messages
            for (const auto& msg : conversation.messages) {
                std::string roleClass = "message ";
                if (msg.role == "user") roleClass += "user";
                else if (msg.role == "assistant") roleClass += "assistant";
                else if (msg.role == "system") roleClass += "system";
                else roleClass += "message"; // default
                
                htmlStream << "<div class=\"" << roleClass << "\">\n";
                htmlStream << "<div class=\"role\">" << msg.role << "</div>\n";
                htmlStream << "<div class=\"content\">" << EscapeHtml(msg.content) << "</div>\n";
                htmlStream << "</div>\n\n";
            }
            
            htmlStream << "</body>\n</html>";
            
            // For now, save as HTML - in a full implementation we would create a proper .docx file
            // using the Office Open XML format
            std::ofstream file(filePath);
            if (!file.is_open()) {
                CS_LOG_ERROR("WordExporter", "Failed to open file for writing: %s", filePath.c_str());
                return false;
            }
            
            file << htmlStream.str();
            file.close();
            
            CS_LOG_INFO("WordExporter", "Successfully exported conversation to Word-compatible format: %s", filePath.c_str());
            return true;
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("WordExporter", "Exception during Word export: " + std::string(ex.what()));
            return false;
        }
    }

private:
    std::string EscapeHtml(const std::string& input) const {
        std::string output = input;
        // Simple HTML escaping
        size_t pos = 0;
        while ((pos = output.find("&", pos)) != std::string::npos) {
            output.replace(pos, 1, "&amp;");
            pos += 5;
        }
        pos = 0;
        while ((pos = output.find("<", pos)) != std::string::npos) {
            output.replace(pos, 1, "&lt;");
            pos += 4;
        }
        pos = 0;
        while ((pos = output.find(">", pos)) != std::string::npos) {
            output.replace(pos, 1, "&gt;");
            pos += 4;
        }
        return output;
    }
};

WordExporter::WordExporter() : pimpl_(std::make_unique<Impl>()) {}

WordExporter::~WordExporter() {}

WordExporter& WordExporter::Instance() {
    static WordExporter instance;
    return instance;
}

bool WordExporter::ExportConversation(int64_t conversationId, const std::string& filePath) const {
    return pimpl_->ExportConversation(conversationId, filePath);
}

} // namespace cs