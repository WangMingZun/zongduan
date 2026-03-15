#pragma once
/**
 * @file SearchProxy.h
 * @brief 联网搜索代理 - 弥补模型无搜索能力
 *
 * 设计原则：
 * 1. 自动检测是否需要搜索
 * 2. 自动执行搜索并注入结果
 * 3. 支持多种策略（Auto/Always/Manual）
 *
 * 对照用户要求: "有些没有联网搜索"
 *
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <functional>
#include <future>
#include <chrono>

#include "CapabilityConfig.h"
#include "ModelCapabilities.h"

namespace cs {

/**
 * @brief 搜索结果项
 */
struct SearchResult {
    /// 结果ID
    int rank;

    /// 标题
    std::string title;

    /// 摘要/片段
    std::string snippet;

    /// URL
    std::string url;

    /// 来源域名
    std::string domain;

    /// 发布时间（如果有）
    std::optional<std::chrono::system_clock::time_point> publish_date;

    /// 相关度分数
    double relevance_score;
};

/**
 * @brief 搜索结果集
 */
struct SearchResults {
    /// 查询词
    std::string query;

    /// 结果列表
    std::vector<SearchResult> results;

    /// 总结果数
    int total_results;

    /// 搜索耗时（毫秒）
    int search_time_ms;

    /// 搜索时间戳
    std::chrono::system_clock::time_point timestamp;
};

/**
 * @brief 搜索代理
 */
class SearchProxy {
public:
    using SearchProvider = std::function<SearchResults(const std::string& query, int count)>;
    using QueryAnalyzer = std::function<bool(const std::string& query)>;

    /**
     * @brief 获取单例实例
     */
    static SearchProxy& Instance();

    // ==================== 配置管理 ====================

    /**
     * @brief 设置配置
     */
    void SetConfig(const SearchProxyConfig& config);

    /**
     * @brief 获取当前配置
     */
    const SearchProxyConfig& GetConfig() const;

    /**
     * @brief 检查是否启用
     */
    bool IsEnabled() const;

    /**
     * @brief 设置策略
     */
    void SetStrategy(EnhancementStrategy strategy);

    /**
     * @brief 检查模型是否需要搜索辅助
     */
    bool NeedsAssistance(const ModelCapabilities& caps) const;

    // ==================== 搜索执行 ====================

    /**
     * @brief 执行搜索
     *
     * @param query 查询词
     * @param count 结果数量
     * @return 搜索结果
     */
    SearchResults Search(const std::string& query, int count = 5);

    /**
     * @brief 异步搜索
     */
    std::future<SearchResults> SearchAsync(const std::string& query, int count = 5);

    /**
     * @brief 设置搜索提供商
     */
    void SetSearchProvider(SearchProvider provider);

    // ==================== 智能检测 ====================

    /**
     * @brief 检测查询是否需要搜索
     *
     * 基于关键词、时效性、事实性等判断
     *
     * @param query 用户查询
     * @return 是否需要搜索
     */
    bool NeedsSearch(const std::string& query);

    /**
     * @brief 提取查询中的搜索关键词
     */
    std::string ExtractSearchQuery(const std::string& user_message);

    /**
     * @brief 检测查询是否涉及时效性信息
     */
    bool IsTimeSensitive(const std::string& query);

    /**
     * @brief 检测查询是否涉及事实性信息
     */
    bool IsFactual(const std::string& query);

    // ==================== 结果处理 ====================

    /**
     * @brief 压缩搜索结果
     *
     * @param results 原始结果
     * @param mode 压缩模式 (none/truncate/rag)
     * @param max_length 最大长度
     * @return 压缩后的文本
     */
    std::string CompressResults(const SearchResults& results,
                               const std::string& mode = "rag",
                               int max_length = 2000);

    /**
     * @brief 格式化搜索结果为文本
     */
    std::string FormatResultsAsText(const SearchResults& results);

    /**
     * @brief 格式化搜索结果为Markdown
     */
    std::string FormatResultsAsMarkdown(const SearchResults& results);

    // ==================== 结果注入 ====================

    /**
     * @brief 将搜索结果注入提示词
     *
     * @param user_query 用户查询
     * @param results 搜索结果
     * @return 增强后的提示词
     */
    std::string InjectSearchResults(const std::string& user_query,
                                   const SearchResults& results);

    /**
     * @brief 完整搜索增强流程
     *
     * 1. 检测是否需要搜索
     * 2. 提取搜索查询
     * 3. 执行搜索
     * 4. 压缩结果
     * 5. 注入提示词
     *
     * @param user_message 用户消息
     * @return 增强后的消息（如果需要搜索）或原文
     */
    std::string EnhanceWithSearch(const std::string& user_message);

    /**
     * @brief 异步完整增强
     */
    std::future<std::string> EnhanceWithSearchAsync(const std::string& user_message);

    // ==================== 缓存管理 ====================

    /**
     * @brief 获取缓存的搜索结果
     */
    std::optional<SearchResults> GetCachedResults(const std::string& query);

    /**
     * @brief 缓存搜索结果
     */
    void CacheResults(const std::string& query, const SearchResults& results);

    /**
     * @brief 清空搜索缓存
     */
    void ClearCache();

private:
    SearchProxy();
    ~SearchProxy();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

/**
 * @brief 搜索辅助函数
 */
class SearchHelper {
public:
    /**
     * @brief 检测关键词是否涉及时效性
     */
    static bool ContainsTimeKeywords(const std::string& query);

    /**
     * @brief 获取时效性关键词列表
     */
    static std::vector<std::string> GetTimeKeywords();

    /**
     * @brief 估算搜索结果的相关度
     */
    static double CalculateRelevance(const std::string& query,
                                    const SearchResult& result);

    /**
     * @brief 截断文本到指定长度
     */
    static std::string TruncateText(const std::string& text, int max_length);

    /**
     * @brief 使用RAG压缩搜索结果
     */
    static std::string RAGCompress(const std::string& query,
                                  const std::vector<SearchResult>& results);
};

} // namespace cs
