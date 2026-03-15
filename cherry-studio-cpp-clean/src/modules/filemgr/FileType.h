#pragma once
/**
 * @file FileType.h
 * @brief 50+文件类型定义 - 全类型文件处理系统
 * 
 * 设计原则：
 * 1. 支持用户要求的50+文件类型
 * 2. 按类别组织（文档、媒体、资源、系统、数据、Web、创意）
 * 3. 支持文件类型检测、预览、转换
 * 
 * 对照用户要求: "要求可语音、语音电话、PPT、TXT、Word、PDF、Excel、CSV、Markdown、笔记文档、电子书、富文本、图片、视频、音频、动图、GIF、表情包、文件包、矢量图、原画、剪辑素材、软件包、安装包、压缩包、源码、脚本、插件、小程序、APP、驱动、网络直播、实时频道、实时流、弹幕、在线会议、实时互动、连麦、数据库、JSON、XML、日志、传感器数据、接口数据、物联网数据、网页、H5、游戏、VR内容、AR内容、3D模型、CAD文件、数字资产、二维码、条码、矢量图形、思维导图、流程图、原型图、设计稿各类型文件文档分享"
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <nlohmann/json.hpp>

namespace cs {

/**
 * @brief 文件类别枚举
 * 
 * 将50+文件类型分为7大类，便于管理和扩展
 */
enum class FileCategory {
    DOCUMENT,      ///< 文档类（语音、PPT、Word、PDF、Excel等）
    MEDIA,         ///< 媒体类（图片、视频、音频、动图、GIF等）
    RESOURCE,      ///< 资源类（文件包、软件包、源码、脚本等）
    SYSTEM,        ///< 系统类（驱动、数据库）
    DATA,          ///< 数据类（JSON、XML、日志、传感器数据等）
    WEB,           ///< Web类（网页、H5、游戏、直播流等）
    CREATIVE       ///< 创意类（VR/AR、3D模型、CAD、思维导图等）
};

/**
 * @brief 文件类型枚举
 * 
 * 详细定义50+文件类型，每个类型都有唯一标识
 */
enum class FileType {
    // ==================== 文档类 (8种) ====================
    AUDIO_CALL,     ///< 语音电话
    PPT,           ///< PowerPoint演示文稿
    TXT,           ///< 纯文本文件
    WORD,          ///< Word文档 (.doc, .docx)
    PDF,           ///< PDF文档
    EXCEL,         ///< Excel表格 (.xls, .xlsx)
    CSV,           ///< CSV数据文件
    MARKDOWN,      ///< Markdown文档
    
    // ==================== 富文本文档 (3种) ====================
    NOTES,         ///< 笔记文档
    EBOOK,         ///< 电子书 (epub, mobi)
    RICH_TEXT,     ///< 富文本 (rtf, odt)
    
    // ==================== 媒体类 (7种) ====================
    IMAGE,         ///< 图片 (jpg, png, gif, webp)
    VIDEO,         ///< 视频 (mp4, avi, mov)
    AUDIO,         ///< 音频 (mp3, wav, flac)
    ANIMATED_GIF,  ///< 动图/动画GIF
    EMOJI,         ///< 表情包
    VECTOR_IMAGE,  ///< 矢量图 (svg, ai)
    ORIGINAL_ART,  ///< 原画/绘画源文件 (psd, clip)
    
    // ==================== 创作素材 (3种) ====================
    EDITING_MATERIAL, ///< 剪辑素材 (视频项目文件)
    FILE_PACKAGE,   ///< 文件包 (文件夹/项目包)
    
    // ==================== 软件资源 (6种) ====================
    SOFTWARE_PACKAGE, ///< 软件包
    INSTALLER,      ///< 安装包 (exe, msi, dmg)
    ARCHIVE,        ///< 压缩包 (zip, rar, 7z)
    SOURCE_CODE,    ///< 源码 (cpp, py, js, java)
    SCRIPT,         ///< 脚本 (bat, sh, ps1)
    PLUGIN,         ///< 插件 (dll, so, bundle)
    
    // ==================== 应用类 (3种) ====================
    MINI_PROGRAM,   ///< 小程序
    APP,            ///< 应用程序
    DRIVER,         ///< 驱动程序
    
    // ==================== 实时交互 (7种) ====================
    LIVE_STREAM,    ///< 网络直播
    REAL_TIME_CHANNEL, ///< 实时频道
    REAL_TIME_STREAM, ///< 实时流
    DANMAKU,        ///< 弹幕数据
    ONLINE_MEETING, ///< 在线会议
    REAL_TIME_INTERACTION, ///< 实时互动
    VOICE_CHAT,     ///< 连麦/语音聊天
    
    // ==================== 数据格式 (6种) ====================
    DATABASE,       ///< 数据库文件 (sqlite, mdb)
    JSON,           ///< JSON数据文件
    XML,            ///< XML文件
    LOG,            ///< 日志文件
    SENSOR_DATA,    ///< 传感器数据
    API_DATA,       ///< 接口数据
    
    // ==================== 物联网 (1种) ====================
    IOT_DATA,       ///< 物联网数据
    
    // ==================== Web内容 (3种) ====================
    WEBPAGE,        ///< 网页 (html, htm)
    H5,             ///< H5页面/应用
    GAME,           ///< 游戏文件/资源
    
    // ==================== 沉浸式内容 (3种) ====================
    VR_CONTENT,     ///< VR内容
    AR_CONTENT,     ///< AR内容
    MODEL_3D,       ///< 3D模型 (obj, fbx, stl)
    
    // ==================== 专业设计 (4种) ====================
    CAD,            ///< CAD文件 (dwg, dxf)
    DIGITAL_ASSET,  ///< 数字资产
    QR_CODE,        ///< 二维码
    BARCODE,        ///< 条码
    
    // ==================== 图形设计 (5种) ====================
    VECTOR_GRAPHIC, ///< 矢量图形
    MIND_MAP,       ///< 思维导图
    FLOWCHART,      ///< 流程图
    WIREFRAME,      ///< 原型图
    DESIGN_DRAFT,   ///< 设计稿
    
    // ==================== 其他 ====================
    UNKNOWN         ///< 未知类型
};

/**
 * @brief 文件类型信息结构
 * 
 * 包含文件类型的详细信息：扩展名、MIME类型、类别、描述等
 */
struct FileTypeInfo {
    FileType type;                  ///< 文件类型枚举
    std::string name;               ///< 类型名称（英文）
    std::string display_name;       ///< 显示名称（中文）
    FileCategory category;          ///< 所属类别
    std::vector<std::string> extensions; ///< 支持的扩展名
    std::vector<std::string> mime_types; ///< MIME类型
    std::string description;        ///< 类型描述
    bool preview_supported;         ///< 是否支持预览
    bool conversion_supported;      ///< 是否支持转换
    std::string icon_name;          ///< 图标名称
    
    /**
     * @brief 检查文件扩展名是否匹配
     */
    bool MatchesExtension(const std::string& ext) const;
    
    /**
     * @brief 获取主要扩展名
     */
    std::string GetPrimaryExtension() const;
    
    /**
     * @brief 获取主要MIME类型
     */
    std::string GetPrimaryMimeType() const;
    
    /**
     * @brief 从JSON反序列化
     */
    static FileTypeInfo FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
};

/**
 * @brief 文件类型检测器
 * 
 * 支持基于扩展名和魔数（文件头）的文件类型检测
 */
class FileTypeDetector {
public:
    static FileTypeDetector& Instance();
    
    /**
     * @brief 初始化文件类型数据库
     */
    void Initialize();
    
    /**
     * @brief 检测文件类型
     * @param file_path 文件路径
     * @return 检测到的文件类型信息
     */
    FileTypeInfo Detect(const std::string& file_path);
    
    /**
     * @brief 仅通过扩展名检测
     */
    FileTypeInfo DetectByExtension(const std::string& extension);
    
    /**
     * @brief 通过魔数（文件头）检测
     */
    FileTypeInfo DetectByMagic(const std::string& file_path);
    
    /**
     * @brief 获取所有支持的文件类型
     */
    std::vector<FileTypeInfo> GetAllSupportedTypes() const;
    
    /**
     * @brief 按类别获取文件类型
     */
    std::vector<FileTypeInfo> GetTypesByCategory(FileCategory category) const;
    
    /**
     * @brief 检查文件类型是否支持
     */
    bool IsSupported(FileType type) const;
    
    /**
     * @brief 检查文件类型是否支持预览
     */
    bool SupportsPreview(FileType type) const;
    
    /**
     * @brief 检查文件类型是否支持转换
     */
    bool SupportsConversion(FileType type) const;
    
    /**
     * @brief 获取文件类型信息
     */
    FileTypeInfo GetTypeInfo(FileType type) const;
    
private:
    FileTypeDetector();
    ~FileTypeDetector();
    
    // 声明删除器为友元，以便unique_ptr可以访问私有析构函数
    friend struct std::default_delete<FileTypeDetector>;
    
    void LoadTypeDatabase();
    void RegisterBuiltinTypes();
    
    std::map<FileType, FileTypeInfo> type_database_;
    std::map<std::string, FileType> extension_map_;
    std::map<std::string, FileType> mime_type_map_;
    
    static std::unique_ptr<FileTypeDetector> s_instance;
    static std::once_flag s_onceFlag;
};

/**
 * @brief 文件类型工具函数
 */
namespace FileTypeUtils {
    
    /**
     * @brief 获取文件扩展名（小写，不带点）
     */
    std::string GetFileExtension(const std::string& file_path);
    
    /**
     * @brief 获取文件MIME类型
     */
    std::string GetMimeType(const std::string& file_path);
    
    /**
     * @brief 读取文件魔数（前几个字节）
     */
    std::vector<unsigned char> ReadFileMagic(const std::string& file_path, size_t bytes = 256);
    
    /**
     * @brief 类别转字符串
     */
    std::string CategoryToString(FileCategory category);
    
    /**
     * @brief 类型转字符串
     */
    std::string TypeToString(FileType type);
    
    /**
     * @brief 字符串转类型
     */
    FileType StringToType(const std::string& type_str);
    
    /**
     * @brief 获取类别图标
     */
    std::string GetCategoryIcon(FileCategory category);
    
    /**
     * @brief 获取类型图标
     */
    std::string GetTypeIcon(FileType type);
    
} // namespace FileTypeUtils

} // namespace cs