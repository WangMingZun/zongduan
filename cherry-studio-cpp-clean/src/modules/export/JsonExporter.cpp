#include "JsonExporter.h"
#include "infrastructure/Logger.h"
#include "modules/chat/ChatManager.h"
#include "infrastructure/Utils.h"
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

namespace cs {

class JsonExporter::Impl {
public:
    bool ExportConversation(int64_t conversationId, const std::string& filePath) const {
        CS_LOG_INFO("JsonExporter", "Exporting conversation %lld to JSON: %s", 
                   conversationId, filePath.c_str());
        
        try {
            // Get conversation data from ChatManager
            ChatManager& chatMgr = ChatManager::Instance();
            Conversation conversation = chatMgr.GetConversation(conversationId);
            
            if (conversation.id == 0) {
                CS_LOG_ERROR("JsonExporter", "Conversation %lld not found", conversationId);
                return false;
            }
            
            // Create JSON structure
            json exportData;
            exportData["export_version"] = "1.0";
            exportData["export_timestamp"] = Utils::GetCurrentTimestamp();
            exportData["conversation_id"] = conversationId;
            exportData["title"] = conversation.title;
            exportData["system_prompt"] = conversation.system_prompt;
            exportData["model_id"] = conversation.model_id;
            exportData["created_at"] = conversation.created_at;
            exportData["updated_at"] = conversation.updated_at;
            
            // Add messages
            json messagesArray = json::array();
            for (const auto& msg : conversation.messages) {
                json msgJson;
                msgJson["id"] = msg.id;
                msgJson["role"] = msg.role;
                msgJson["content"] = msg.content;
                msgJson["tokens"] = msg.tokens;
                msgJson["created_at"] = msg.created_at;
                msgJson["is_starred"] = msg.is_starred;
                messagesArray.push_back(msgJson);
            }
            exportData["messages"] = messagesArray;
            
            // Write to file
            std::ofstream file(filePath);
            if (!file.is_open()) {
                CS_LOG_ERROR("JsonExporter", "Failed to open file for writing: %s", filePath.c_str());
                return false;
            }
            
            file << exportData.dump(4); // Pretty print with 4-space indentation
            file.close();
            
            CS_LOG_INFO("JsonExporter", "Successfully exported conversation to JSON: %s", filePath.c_str());
            return true;
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("JsonExporter", "Exception during JSON export: " + std::string(ex.what()));
            return false;
        }
    }
};

JsonExporter::JsonExporter() : pimpl_(std::make_unique<Impl>()) {}

JsonExporter::~JsonExporter() {}

JsonExporter& JsonExporter::Instance() {
    static JsonExporter instance;
    return instance;
}

bool JsonExporter::ExportConversation(int64_t conversationId, const std::string& filePath) const {
    return pimpl_->ExportConversation(conversationId, filePath);
}

} // namespace cs