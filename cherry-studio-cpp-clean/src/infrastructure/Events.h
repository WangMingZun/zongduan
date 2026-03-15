#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <optional>
#include <map>

namespace cs {

struct MessageStreamChunkEvent {
    std::string conversationId;
    std::string messageId;
    std::string assistantId;
    std::string content;
    bool isComplete = false;
    std::int64_t timestamp = 0;
};

struct MessageSentEvent {
    std::string conversationId;
    std::string messageId;
    std::string content;
    std::string senderId;
    std::int64_t timestamp = 0;
};

struct MessageReceivedEvent {
    std::string conversationId;
    std::string messageId;
    std::string assistantId;
    std::string content;
    std::int64_t timestamp = 0;
};

struct MessageEditedEvent {
    std::string conversationId;
    std::string messageId;
    std::string oldContent;
    std::string newContent;
    std::int64_t editedAt = 0;
};

struct MessageDeletedEvent {
    std::string conversationId;
    std::string messageId;
};

struct ConversationCreatedEvent {
    std::string conversationId;
    std::string title;
    std::string assistantId;
    std::int64_t createdAt = 0;
};

struct ConversationDeletedEvent {
    std::string conversationId;
};

struct ConversationRenamedEvent {
    std::string conversationId;
    std::string oldTitle;
    std::string newTitle;
};

struct ConversationContextClearedEvent {
    std::string conversationId;
    int keepMessageCount = 0;
};

struct ConversationForkedEvent {
    std::string parentConversationId;
    std::string newConversationId;
    std::string fromMessageId;
    std::int64_t createdAt = 0;
};

struct AssistantCreatedEvent {
    std::string assistantId;
    std::string name;
    std::string description;
    std::string modelId;
    std::int64_t createdAt = 0;
};

struct AssistantUpdatedEvent {
    std::string assistantId;
    std::string name;
    std::string systemPrompt;
};

struct AssistantDeletedEvent {
    std::string assistantId;
};

struct AgentTaskStartedEvent {
    std::string taskId;
    std::string agentId;
    std::string description;
    std::int64_t startTime = 0;
};

struct AgentTaskCompletedEvent {
    std::string taskId;
    std::string result;
    int exitCode = 0;
    std::int64_t endTime = 0;
};

struct AgentTaskFailedEvent {
    std::string taskId;
    std::string errorMessage;
    std::int64_t failureTime = 0;
};

struct AgentToolCallEvent {
    std::string taskId;
    std::string toolName;
    std::string parameters;
    std::string result;
};

struct AgentAskUserEvent {
    std::string taskId;
    std::string question;
    std::string inputType;
    std::vector<std::string> options;
};

struct KnowledgeBaseCreatedEvent {
    std::string knowledgeBaseId;
    std::string name;
    std::string description;
    std::int64_t createdAt = 0;
};

struct KnowledgeBaseDeletedEvent {
    std::string knowledgeBaseId;
};

struct DocumentImportStartedEvent {
    std::string knowledgeBaseId;
    std::string documentId;
    std::string fileName;
    std::string fileType;
    std::uint64_t fileSize = 0;
};

struct DocumentImportProgressEvent {
    std::string documentId;
    float progress = 0.0f;
    std::string status;
};

struct DocumentImportCompletedEvent {
    std::string documentId;
    int chunkCount = 0;
    std::int64_t completedAt = 0;
};

struct DocumentImportFailedEvent {
    std::string documentId;
    std::string errorMessage;
};

struct VectorSearchEvent {
    std::string knowledgeBaseId;
    std::string queryEmbedding;
    int topK = 5;
    std::vector<std::string> resultChunks;
};

struct ModelLoadedEvent {
    std::string modelId;
    std::string modelName;
    std::string providerName;
    std::int64_t loadTime = 0;
};

struct ApiCallStartedEvent {
    std::string requestId;
    std::string endpoint;
    int inputTokens = 0;
};

struct ApiCallCompletedEvent {
    std::string requestId;
    int outputTokens = 0;
    int totalTokens = 0;
    float costEstimate = 0.0f;
    int latencyMs = 0;
};

struct ApiCallFailedEvent {
    std::string requestId;
    std::string errorCode;
    std::string errorMessage;
    int retryCount = 0;
};

struct ConfigChangedEvent {
    std::string key;
    std::string oldValue;
    std::string newValue;
    std::string category;
};

struct ApplicationStartedEvent {
    std::string version;
    std::int64_t startTime = 0;
};

struct ApplicationShuttingDownEvent {
    std::int64_t startShutdownTime = 0;
};

struct DatabaseMigrationCompletedEvent {
    int version = 0;
    std::string description;
    std::int64_t migratedAt = 0;
};

struct CacheClearedEvent {
    std::string cacheType;
};

struct WindowFocusedEvent {
    std::int64_t focusTime = 0;
};

struct WindowBlurredEvent {
    std::int64_t blurTime = 0;
};

struct SidebarToggleEvent {
    bool isExpanded = false;
};

struct ThemeChangedEvent {
    std::string theme;
};

struct KeyRotationEvent {
    std::string keyId;
    std::string algorithm;
    std::int64_t rotatedAt = 0;
};

struct SensitiveDataAccessEvent {
    std::string dataType;
    std::string action;
    std::string userId;
    std::int64_t accessTime = 0;
};

struct CrashEvent {
    std::string dumpFilePath;
    std::string exceptionCode;
    std::string callStackTrace;
    std::int64_t crashTime = 0;
};

struct NetworkStatusChangedEvent {
    bool isConnected = false;
    std::string networkType;
};

struct UpdateCheckCompletedEvent {
    bool hasUpdate = false;
    std::string newVersion;
    std::string downloadUrl;
    std::string releaseNotes;
};

struct UpdateDownloadProgressEvent {
    float progress = 0.0f;
    std::uint64_t downloadedBytes = 0;
    std::uint64_t totalBytes = 0;
};

struct ExportStartedEvent {
    std::string exportId;
    std::string format;
    std::int64_t startTime = 0;
};

struct ExportProgressEvent {
    std::string exportId;
    float progress = 0.0f;
};

struct ExportCompletedEvent {
    std::string exportId;
    std::string filePath;
    std::uint64_t fileSize = 0;
};

struct SearchExecutedEvent {
    std::string query;
    int resultCount = 0;
    int searchTimeMs = 0;
    std::string searchType;
};

struct QuickPhraseTriggeredEvent {
    std::string phraseId;
    std::string phraseName;
    std::string expandedContent;
};

struct MetricsReportedEvent {
    std::map<std::string, double> metrics;
    std::int64_t reportTime = 0;
};

// AI绘画相关事件
struct PaintStartedEvent {
    std::string paintId;
    std::string providerId;
    std::string model;
    std::string prompt;
    std::int64_t startTime = 0;
};

struct PaintProgressEvent {
    std::string paintId;
    float progress = 0.0f;
    std::string status;
};

struct PaintCompletedEvent {
    std::string paintId;
    std::string filePath;
    std::int64_t completedAt = 0;
};

struct PaintFailedEvent {
    std::string paintId;
    std::string errorMessage;
};

// 翻译相关事件
struct TranslateStartedEvent {
    std::string translateId;
    std::string sourceLang;
    std::string targetLang;
    std::string modelId;
    std::int64_t startTime = 0;
};

struct TranslateCompletedEvent {
    std::string translateId;
    std::string sourceText;
    std::string translatedText;
    std::int64_t completedAt = 0;
};

// MCP服务器事件
struct MCPServerStartedEvent {
    std::string serverId;
    std::string name;
    std::int64_t startTime = 0;
};

struct MCPServerStoppedEvent {
    std::string serverId;
    std::string reason;
};

struct MCPServerErrorEvent {
    std::string serverId;
    std::string errorMessage;
};

// Agent会话事件
struct AgentSessionCreatedEvent {
    std::string sessionId;
    std::string agentId;
    std::string title;
    std::int64_t createdAt = 0;
};

struct AgentSessionEndedEvent {
    std::string sessionId;
    std::string reason;
    std::int64_t endedAt = 0;
};

// 工具调用事件
struct ToolCallStartedEvent {
    std::string toolCallId;
    std::string toolName;
    std::string parameters;
    std::int64_t startTime = 0;
};

struct ToolCallCompletedEvent {
    std::string toolCallId;
    std::string result;
    std::int64_t completedAt = 0;
};

// 备份/恢复事件
struct BackupStartedEvent {
    std::string backupId;
    std::string type;
    std::int64_t startTime = 0;
};

struct BackupCompletedEvent {
    std::string backupId;
    std::string filePath;
    std::uint64_t fileSize = 0;
    std::int64_t completedAt = 0;
};

struct RestoreStartedEvent {
    std::string restoreId;
    std::string backupId;
    std::int64_t startTime = 0;
};

struct RestoreCompletedEvent {
    std::string restoreId;
    std::string status;
    std::int64_t completedAt = 0;
};

// 国际化事件
struct LanguageChangedEvent {
    std::string oldLang;
    std::string newLang;
};

// 通知事件
struct NotificationEvent {
    std::string id;
    std::string title;
    std::string message;
    std::string type; // info, warning, error, success
    std::int64_t timestamp = 0;
};

} // namespace cs
