#pragma once

#include <string>
#include <vector>

namespace cs {

/// 完整的数据库表结构定义，符合 CherryStudio_CPP_Spec_v3_Ultimate.txt 规范
class DatabaseSchema {
public:
    /// 获取所有表的创建SQL语句
    static std::vector<std::string> GetCreateTableSQLs() {
        return {
            // 应用元数据表
            "CREATE TABLE IF NOT EXISTS app_meta ("
            "    key TEXT PRIMARY KEY,"
            "    value TEXT"
            ");",

            // 对话表 - 符合规范
            "CREATE TABLE IF NOT EXISTS conversations ("
            "    id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    assistant_id TEXT,"
            "    title TEXT NOT NULL,"
            "    system_prompt TEXT,"
            "    model_id TEXT,"
            "    params_json TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    deleted_at DATETIME,"
            "    pinned INTEGER DEFAULT 0,"
            "    sort_order INTEGER DEFAULT 0,"
            "    ai_named INTEGER DEFAULT 0"
            ");",

            // 消息表 - 符合规范
            "CREATE TABLE IF NOT EXISTS messages ("
            "    id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "    conv_id INTEGER NOT NULL,"
            "    role TEXT NOT NULL,"
            "    content_type TEXT DEFAULT 'text',"
            "    content_blob BLOB,"
            "    thinking_blob BLOB,"
            "    tool_calls_json TEXT,"
            "    tool_call_id TEXT,"
            "    tokens INTEGER DEFAULT 0,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    status TEXT DEFAULT 'completed',"
            "    is_starred INTEGER DEFAULT 0,"
            "    finish_reason TEXT,"
            "    extra_json TEXT,"
            "    FOREIGN KEY(conv_id) REFERENCES conversations(id) ON DELETE CASCADE"
            ");",

            // 助手表 - 符合规范
            "CREATE TABLE IF NOT EXISTS assistants ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT UNIQUE NOT NULL,"
            "    icon TEXT,"
            "    system_prompt TEXT,"
            "    model_id TEXT,"
            "    params_json TEXT,"
            "    mcp_server_ids_json TEXT,"
            "    tool_permissions_json TEXT,"
            "    category_id TEXT,"
            "    is_builtin INTEGER DEFAULT 0,"
            "    sort_order INTEGER DEFAULT 0,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 助手分类表
            "CREATE TABLE IF NOT EXISTS assistant_categories ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    icon TEXT,"
            "    sort_order INTEGER DEFAULT 0,"
            "    parent_id TEXT"
            ");",

            // Agent表 - 规范要求
            "CREATE TABLE IF NOT EXISTS agents ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT UNIQUE NOT NULL,"
            "    icon TEXT,"
            "    system_prompt TEXT,"
            "    model_id TEXT,"
            "    params_json TEXT,"
            "    mcp_server_ids_json TEXT,"
            "    tool_permissions_json TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // Agent会话表
            "CREATE TABLE IF NOT EXISTS agent_sessions ("
            "    id TEXT PRIMARY KEY,"
            "    agent_id TEXT NOT NULL,"
            "    title TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    FOREIGN KEY(agent_id) REFERENCES agents(id) ON DELETE CASCADE"
            ");",

            // Agent消息表
            "CREATE TABLE IF NOT EXISTS agent_messages ("
            "    id TEXT PRIMARY KEY,"
            "    session_id TEXT NOT NULL,"
            "    role TEXT NOT NULL,"
            "    content_blob BLOB,"
            "    tool_calls_json TEXT,"
            "    tool_call_id TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    extra_json TEXT,"
            "    FOREIGN KEY(session_id) REFERENCES agent_sessions(id) ON DELETE CASCADE"
            ");",

            // 调用链追踪表
            "CREATE TABLE IF NOT EXISTS call_traces ("
            "    id TEXT PRIMARY KEY,"
            "    session_id TEXT NOT NULL,"
            "    tool_name TEXT NOT NULL,"
            "    tool_input_json TEXT,"
            "    tool_output_json TEXT,"
            "    duration_ms INTEGER,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    FOREIGN KEY(session_id) REFERENCES agent_sessions(id) ON DELETE CASCADE"
            ");",

            // 提供商表 - 符合规范
            "CREATE TABLE IF NOT EXISTS providers ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT UNIQUE NOT NULL,"
            "    type TEXT,"
            "    api_key_enc_json TEXT,"
            "    api_base TEXT,"
            "    extra_json TEXT,"
            "    enabled INTEGER DEFAULT 1,"
            "    sort_order INTEGER DEFAULT 0,"
            "    icon TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 提供商模型表
            "CREATE TABLE IF NOT EXISTS provider_models ("
            "    id TEXT PRIMARY KEY,"
            "    provider_id TEXT NOT NULL,"
            "    model_id TEXT NOT NULL,"
            "    display_name TEXT NOT NULL,"
            "    vision INTEGER DEFAULT 0,"
            "    function_call INTEGER DEFAULT 0,"
            "    reasoning INTEGER DEFAULT 0,"
            "    max_ctx INTEGER DEFAULT 4096,"
            "    type TEXT,"
            "    enabled INTEGER DEFAULT 1,"
            "    icon TEXT,"
            "    FOREIGN KEY(provider_id) REFERENCES providers(id) ON DELETE CASCADE"
            ");",

            // 提示词模板表
            "CREATE TABLE IF NOT EXISTS prompt_templates ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    category_id TEXT,"
            "    content_blob BLOB,"
            "    variables_json TEXT,"
            "    tags_json TEXT,"
            "    sort_order INTEGER DEFAULT 0,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 提示词分类表
            "CREATE TABLE IF NOT EXISTS prompt_categories ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    icon TEXT,"
            "    sort_order INTEGER DEFAULT 0,"
            "    parent_id TEXT"
            ");",

            // 快捷短语表
            "CREATE TABLE IF NOT EXISTS quick_phrases ("
            "    id TEXT PRIMARY KEY,"
            "    title TEXT NOT NULL,"
            "    content TEXT,"
            "    shortcut TEXT,"
            "    sort_order INTEGER DEFAULT 0"
            ");",

            // Notes笔记表 - 规范要求
            "CREATE TABLE IF NOT EXISTS notes ("
            "    id TEXT PRIMARY KEY,"
            "    title TEXT NOT NULL,"
            "    content_blob BLOB,"
            "    kb_id TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    pinned INTEGER DEFAULT 0,"
            "    tags_json TEXT"
            ");",

            // 知识库表 - 符合规范
            "CREATE TABLE IF NOT EXISTS knowledge_bases ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT UNIQUE NOT NULL,"
            "    desc TEXT,"
            "    embed_model_id TEXT,"
            "    embed_provider_id TEXT,"
            "    embed_dim INTEGER DEFAULT 1536,"
            "    chunk_size INTEGER DEFAULT 1000,"
            "    chunk_overlap INTEGER DEFAULT 200,"
            "    rerank_model_id TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 知识库文档表
            "CREATE TABLE IF NOT EXISTS kb_documents ("
            "    id TEXT PRIMARY KEY,"
            "    kb_id TEXT NOT NULL,"
            "    name TEXT,"
            "    type TEXT,"
            "    source_path_or_url TEXT,"
            "    status TEXT DEFAULT 'pending',"
            "    chunk_count INTEGER DEFAULT 0,"
            "    indexed_at DATETIME,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    FOREIGN KEY(kb_id) REFERENCES knowledge_bases(id) ON DELETE CASCADE"
            ");",

            // 知识库块表
            "CREATE TABLE IF NOT EXISTS kb_chunks ("
            "    id TEXT PRIMARY KEY,"
            "    doc_id TEXT NOT NULL,"
            "    kb_id TEXT NOT NULL,"
            "    content_blob BLOB,"
            "    embedding_blob BLOB,"
            "    metadata_json TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "    FOREIGN KEY(doc_id) REFERENCES kb_documents(id) ON DELETE CASCADE,"
            "    FOREIGN KEY(kb_id) REFERENCES knowledge_bases(id) ON DELETE CASCADE"
            ");",

            // 绘画历史表
            "CREATE TABLE IF NOT EXISTS paint_history ("
            "    id TEXT PRIMARY KEY,"
            "    provider_id TEXT,"
            "    model TEXT,"
            "    prompt TEXT,"
            "    negative_prompt TEXT,"
            "    params_json TEXT,"
            "    file_path TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 翻译历史表
            "CREATE TABLE IF NOT EXISTS translate_history ("
            "    id TEXT PRIMARY KEY,"
            "    source_blob BLOB,"
            "    target_blob BLOB,"
            "    source_lang TEXT,"
            "    target_lang TEXT,"
            "    model_id TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // MCP服务器表
            "CREATE TABLE IF NOT EXISTS mcp_servers ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    type TEXT,"
            "    command TEXT,"
            "    args_json TEXT,"
            "    env_json TEXT,"
            "    url TEXT,"
            "    enabled INTEGER DEFAULT 1,"
            "    is_builtin INTEGER DEFAULT 0,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 搜索提供商表
            "CREATE TABLE IF NOT EXISTS search_providers ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    type TEXT,"
            "    api_key_enc TEXT,"
            "    extra_json TEXT,"
            "    enabled INTEGER DEFAULT 1"
            ");",

            // 备份配置表
            "CREATE TABLE IF NOT EXISTS backup_config ("
            "    id TEXT PRIMARY KEY,"
            "    type TEXT NOT NULL,"
            "    config_json TEXT,"
            "    enabled INTEGER DEFAULT 1,"
            "    schedule_cron TEXT,"
            "    last_at DATETIME"
            ");",

            // 导出配置表
            "CREATE TABLE IF NOT EXISTS export_config ("
            "    id TEXT PRIMARY KEY,"
            "    target TEXT NOT NULL,"
            "    config_json TEXT,"
            "    enabled INTEGER DEFAULT 1"
            ");",

            // 文件记录表
            "CREATE TABLE IF NOT EXISTS file_records ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    type TEXT,"
            "    source TEXT,"
            "    file_path TEXT,"
            "    conv_id TEXT,"
            "    size INTEGER,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 自动化流程表
            "CREATE TABLE IF NOT EXISTS automation_flows ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    desc TEXT,"
            "    graph_json TEXT,"
            "    enabled INTEGER DEFAULT 1,"
            "    last_run_at DATETIME"
            ");",

            // 调度任务表
            "CREATE TABLE IF NOT EXISTS scheduled_tasks ("
            "    id TEXT PRIMARY KEY,"
            "    name TEXT NOT NULL,"
            "    flow_id TEXT,"
            "    trigger_type TEXT,"
            "    trigger_expr TEXT,"
            "    priority INTEGER DEFAULT 0,"
            "    enabled INTEGER DEFAULT 1,"
            "    retry_count INTEGER DEFAULT 0,"
            "    timeout_ms INTEGER DEFAULT 30000,"
            "    last_result TEXT,"
            "    next_run_at DATETIME,"
            "    FOREIGN KEY(flow_id) REFERENCES automation_flows(id) ON DELETE SET NULL"
            ");",

            // 应用配置表
            "CREATE TABLE IF NOT EXISTS app_config ("
            "    key TEXT PRIMARY KEY,"
            "    value_blob BLOB,"
            "    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 收藏消息表
            "CREATE TABLE IF NOT EXISTS starred_messages ("
            "    id TEXT PRIMARY KEY,"
            "    msg_id TEXT NOT NULL,"
            "    conv_id TEXT,"
            "    note TEXT,"
            "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
            ");",

            // 更新配置表
            "CREATE TABLE IF NOT EXISTS update_config ("
            "    channel TEXT PRIMARY KEY,"
            "    last_check_at DATETIME,"
            "    skipped_version TEXT"
            ");"
        };
    }
};

} // namespace cs