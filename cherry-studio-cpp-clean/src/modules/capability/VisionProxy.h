#pragma once
/**
 * @file VisionProxy.h
 * @brief 图像理解代理 - 弥补模型无视觉能力
 *
 * 设计原则：
 * 1. 优先使用模型原生vision能力
 * 2. OCR作为备选方案
 * 3. 支持图像描述生成
 *
 * 对照用户要求: "有些没有图像识别能力"
 *
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <functional>
#include <future>
#include <memory>

#include "CapabilityConfig.h"
#include "ModelCapabilities.h"

namespace cs {

/**
 * @brief 图像信息
 */
struct ImageInfo {
    /// 图像路径或base64
    std::string source;

    /// 是否base64编码
    bool is_base64 = false;

    /// 图像格式 (jpg/png/gif等)
    std::string format;

    /// 宽度
    int width = 0;

    /// 高度
    int height = 0;

    /// 文件大小 (字节)
    size_t file_size = 0;
};

/**
 * @brief OCR结果
 */
struct OcrResult {
    /// 识别的完整文本
    std::string full_text;

    /// 文字块列表
    struct TextBlock {
        std::string text;
        int x, y, width, height;
        double confidence;
    };
    std::vector<TextBlock> blocks;

    /// 识别语言
    std::string language;

    /// 识别引擎
    std::string engine;
};

/**
 * @brief 图像描述
 */
struct ImageDescription {
    /// 整体描述
    std::string overall_description;

    /// 主要内容
    std::vector<std::string> main_content;

    /// 检测到的对象
    std::vector<std::string> detected_objects;

    /// 场景类型
    std::string scene_type;

    /// 文字内容（如果有）
    std::string text_content;

    /// 颜色信息
    std::vector<std::string> dominant_colors;
};

/**
 * @brief 视觉代理
 */
class VisionProxy {
public:
    using OcrEngine = std::function<OcrResult(const ImageInfo&)>;
    using DescriptionGenerator = std::function<ImageDescription(const ImageInfo&)>;

    /**
     * @brief 获取单例实例
     */
    static VisionProxy& Instance();

    // ==================== 配置管理 ====================

    /**
     * @brief 设置配置
     */
    void SetConfig(const VisionProxyConfig& config);

    /**
     * @brief 获取当前配置
     */
    const VisionProxyConfig& GetConfig() const;

    /**
     * @brief 检查是否启用
     */
    bool IsEnabled() const;

    /**
     * @brief 检查模型是否需要视觉辅助
     */
    bool NeedsAssistance(const ModelCapabilities& caps) const;

    /**
     * @brief 检查图像列表是否需要辅助
     */
    bool NeedsAssistance(const std::vector<ImageInfo>& images,
                        const ModelCapabilities& caps) const;

    // ==================== OCR功能 ====================

    /**
     * @brief 提取图像中的文字
     *
     * @param image 图像信息
     * @return OCR结果
     */
    OcrResult ExtractText(const ImageInfo& image);

    /**
     * @brief 异步OCR
     */
    std::future<OcrResult> ExtractTextAsync(const ImageInfo& image);

    /**
     * @brief 设置OCR引擎
     */
    void SetOcrEngine(OcrEngine engine);

    // ==================== 图像描述 ====================

    /**
     * @brief 生成图像描述
     *
     * 使用LLM或其他图像理解模型生成描述
     *
     * @param image 图像信息
     * @return 图像描述
     */
    ImageDescription DescribeImage(const ImageInfo& image);

    /**
     * @brief 异步生成描述
     */
    std::future<ImageDescription> DescribeImageAsync(const ImageInfo& image);

    /**
     * @brief 设置描述生成器
     */
    void SetDescriptionGenerator(DescriptionGenerator generator);

    // ==================== 图像处理 ====================

    /**
     * @brief 压缩图像
     *
     * @param image 原始图像
     * @param max_dimension 最大尺寸
     * @param quality 质量 (1-100)
     * @return 压缩后的图像路径/base64
     */
    std::string CompressImage(const ImageInfo& image,
                             int max_dimension = 2048,
                             int quality = 85);

    /**
     * @brief 转换为base64
     */
    std::string ToBase64(const ImageInfo& image);

    /**
     * @brief 获取图像信息
     */
    ImageInfo GetImageInfo(const std::string& path);

    // ==================== 结果整合 ====================

    /**
     * @brief 整合图像信息为文本
     *
     * 结合OCR和描述生成综合文本
     *
     * @param image 图像
     * @return 整合后的文本描述
     */
    std::string ConsolidateImageInfo(const ImageInfo& image);

    /**
     * @brief 将图像信息注入提示词
     *
     * @param user_prompt 用户提示词
     * @param images 图像列表
     * @return 增强后的提示词
     */
    std::string InjectImageInfo(const std::string& user_prompt,
                               const std::vector<ImageInfo>& images);

    /**
     * @brief 完整视觉增强流程
     *
     * 1. 检查模型能力
     * 2. 处理图像（压缩/OCR/描述）
     * 3. 注入提示词
     *
     * @param user_message 用户消息
     * @param images 图像列表
     * @param caps 模型能力
     * @return 增强后的消息
     */
    std::string EnhanceWithVision(const std::string& user_message,
                                 const std::vector<ImageInfo>& images,
                                 const ModelCapabilities& caps);

private:
    VisionProxy();
    ~VisionProxy();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

/**
 * @brief 视觉辅助函数
 */
class VisionHelper {
public:
    /**
     * @brief 检测图像格式
     */
    static std::string DetectImageFormat(const std::string& path);

    /**
     * @brief 获取图像尺寸
     */
    static std::pair<int, int> GetImageDimensions(const std::string& path);

    /**
     * @brief 估算base64大小
     */
    static size_t EstimateBase64Size(const ImageInfo& image);

    /**
     * @brief 构建视觉提示词模板
     */
    static std::string BuildVisionPrompt(const std::vector<ImageInfo>& images);

    /**
     * @brief 从OCR结果构建提示词
     */
    static std::string BuildOcrPrompt(const OcrResult& ocr);
};

} // namespace cs
