#include "FileType.h"
#include "infrastructure/Logger.h"
#include <fstream>
#include <algorithm>
#include <cctype>

namespace cs {

// ==================== FileTypeInfo 方法实现 ====================

bool FileTypeInfo::MatchesExtension(const std::string& ext) const {
    std::string lower_ext = ext;
    std::transform(lower_ext.begin(), lower_ext.end(), lower_ext.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    for (const auto& extension : extensions) {
        std::string lower_extension = extension;
        std::transform(lower_extension.begin(), lower_extension.end(), lower_extension.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        
        if (lower_extension == lower_ext) {
            return true;
        }
    }
    return false;
}

std::string FileTypeInfo::GetPrimaryExtension() const {
    return extensions.empty() ? "" : extensions[0];
}

std::string FileTypeInfo::GetPrimaryMimeType() const {
    return mime_types.empty() ? "application/octet-stream" : mime_types[0];
}

nlohmann::json FileTypeInfo::ToJson() const {
    nlohmann::json j;
    j["type"] = static_cast<int>(type);
    j["name"] = name;
    j["display_name"] = display_name;
    j["category"] = static_cast<int>(category);
    j["extensions"] = extensions;
    j["mime_types"] = mime_types;
    j["description"] = description;
    j["preview_supported"] = preview_supported;
    j["conversion_supported"] = conversion_supported;
    j["icon_name"] = icon_name;
    return j;
}

FileTypeInfo FileTypeInfo::FromJson(const nlohmann::json& j) {
    FileTypeInfo info;
    info.type = static_cast<FileType>(j.value("type", 0));
    info.name = j.value("name", "");
    info.display_name = j.value("display_name", "");
    info.category = static_cast<FileCategory>(j.value("category", 0));
    info.extensions = j.value("extensions", std::vector<std::string>());
    info.mime_types = j.value("mime_types", std::vector<std::string>());
    info.description = j.value("description", "");
    info.preview_supported = j.value("preview_supported", false);
    info.conversion_supported = j.value("conversion_supported", false);
    info.icon_name = j.value("icon_name", "");
    return info;
}

// ==================== FileTypeDetector 静态成员 ====================

std::unique_ptr<FileTypeDetector> FileTypeDetector::s_instance = nullptr;
std::once_flag FileTypeDetector::s_onceFlag;

// ==================== FileTypeDetector 方法实现 ====================

FileTypeDetector& FileTypeDetector::Instance() {
    std::call_once(s_onceFlag, []() {
        s_instance = std::unique_ptr<FileTypeDetector>(new FileTypeDetector());
        s_instance->Initialize();
    });
    return *s_instance;
}

FileTypeDetector::FileTypeDetector() {
    CS_LOG_INFO("FileTypeDetector", "File type detector created");
}

FileTypeDetector::~FileTypeDetector() {
    CS_LOG_INFO("FileTypeDetector", "File type detector destroyed");
}

void FileTypeDetector::Initialize() {
    CS_LOG_INFO("FileTypeDetector", "Initializing file type detector");
    LoadTypeDatabase();
    RegisterBuiltinTypes();
    CS_LOG_INFO("FileTypeDetector", 
                "File type detector initialized with " + 
                std::to_string(type_database_.size()) + " file types");
}

void FileTypeDetector::LoadTypeDatabase() {
    // 这里可以加载外部配置文件
    // 暂时使用内置类型注册
}

void FileTypeDetector::RegisterBuiltinTypes() {
    // ==================== 文档类 ====================
    FileTypeInfo ppt_info;
    ppt_info.type = FileType::PPT;
    ppt_info.name = "ppt";
    ppt_info.display_name = "PowerPoint演示文稿";
    ppt_info.category = FileCategory::DOCUMENT;
    ppt_info.extensions = {".ppt", ".pptx", ".pps", ".ppsx"};
    ppt_info.mime_types = {"application/vnd.ms-powerpoint", 
                          "application/vnd.openxmlformats-officedocument.presentationml.presentation"};
    ppt_info.description = "Microsoft PowerPoint演示文稿";
    ppt_info.preview_supported = true;
    ppt_info.conversion_supported = true;
    ppt_info.icon_name = "file-ppt";
    type_database_[FileType::PPT] = ppt_info;
    
    // Word文档
    FileTypeInfo word_info;
    word_info.type = FileType::WORD;
    word_info.name = "word";
    word_info.display_name = "Word文档";
    word_info.category = FileCategory::DOCUMENT;
    word_info.extensions = {".doc", ".docx", ".dot", ".dotx"};
    word_info.mime_types = {"application/msword", 
                           "application/vnd.openxmlformats-officedocument.wordprocessingml.document"};
    word_info.description = "Microsoft Word文档";
    word_info.preview_supported = true;
    word_info.conversion_supported = true;
    word_info.icon_name = "file-word";
    type_database_[FileType::WORD] = word_info;
    
    // PDF文档
    FileTypeInfo pdf_info;
    pdf_info.type = FileType::PDF;
    pdf_info.name = "pdf";
    pdf_info.display_name = "PDF文档";
    pdf_info.category = FileCategory::DOCUMENT;
    pdf_info.extensions = {".pdf"};
    pdf_info.mime_types = {"application/pdf"};
    pdf_info.description = "便携式文档格式";
    pdf_info.preview_supported = true;
    pdf_info.conversion_supported = true;
    pdf_info.icon_name = "file-pdf";
    type_database_[FileType::PDF] = pdf_info;
    
    // Excel表格
    FileTypeInfo excel_info;
    excel_info.type = FileType::EXCEL;
    excel_info.name = "excel";
    excel_info.display_name = "Excel表格";
    excel_info.category = FileCategory::DOCUMENT;
    excel_info.extensions = {".xls", ".xlsx", ".xlsm", ".xltx"};
    excel_info.mime_types = {"application/vnd.ms-excel",
                            "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"};
    excel_info.description = "Microsoft Excel电子表格";
    excel_info.preview_supported = true;
    excel_info.conversion_supported = true;
    excel_info.icon_name = "file-excel";
    type_database_[FileType::EXCEL] = excel_info;
    
    // ==================== 媒体类 ====================
    FileTypeInfo image_info;
    image_info.type = FileType::IMAGE;
    image_info.name = "image";
    image_info.display_name = "图片";
    image_info.category = FileCategory::MEDIA;
    image_info.extensions = {".jpg", ".jpeg", ".png", ".gif", ".bmp", ".webp", ".tiff", ".ico", ".svg"};
    image_info.mime_types = {"image/jpeg", "image/png", "image/gif", "image/bmp", "image/webp", "image/svg+xml"};
    image_info.description = "图像文件";
    image_info.preview_supported = true;
    image_info.conversion_supported = true;
    image_info.icon_name = "file-image";
    type_database_[FileType::IMAGE] = image_info;
    
    // 视频
    FileTypeInfo video_info;
    video_info.type = FileType::VIDEO;
    video_info.name = "video";
    video_info.display_name = "视频";
    video_info.category = FileCategory::MEDIA;
    video_info.extensions = {".mp4", ".avi", ".mov", ".wmv", ".flv", ".mkv", ".webm"};
    video_info.mime_types = {"video/mp4", "video/avi", "video/quicktime", "video/x-ms-wmv"};
    video_info.description = "视频文件";
    video_info.preview_supported = true;
    video_info.conversion_supported = true;
    video_info.icon_name = "file-video";
    type_database_[FileType::VIDEO] = video_info;
    
    // 音频
    FileTypeInfo audio_info;
    audio_info.type = FileType::AUDIO;
    audio_info.name = "audio";
    audio_info.display_name = "音频";
    audio_info.category = FileCategory::MEDIA;
    audio_info.extensions = {".mp3", ".wav", ".flac", ".aac", ".ogg", ".m4a", ".wma"};
    audio_info.mime_types = {"audio/mpeg", "audio/wav", "audio/flac", "audio/aac"};
    audio_info.description = "音频文件";
    audio_info.preview_supported = true;
    audio_info.conversion_supported = true;
    audio_info.icon_name = "file-audio";
    type_database_[FileType::AUDIO] = audio_info;
    
    // ==================== 数据类 ====================
    FileTypeInfo json_info;
    json_info.type = FileType::JSON;
    json_info.name = "json";
    json_info.display_name = "JSON数据";
    json_info.category = FileCategory::DATA;
    json_info.extensions = {".json", ".json5"};
    json_info.mime_types = {"application/json"};
    json_info.description = "JavaScript对象表示法";
    json_info.preview_supported = true;
    json_info.conversion_supported = true;
    json_info.icon_name = "file-json";
    type_database_[FileType::JSON] = json_info;
    
    FileTypeInfo xml_info;
    xml_info.type = FileType::XML;
    xml_info.name = "xml";
    xml_info.display_name = "XML文件";
    xml_info.category = FileCategory::DATA;
    xml_info.extensions = {".xml", ".xsd", ".xsl"};
    xml_info.mime_types = {"application/xml", "text/xml"};
    xml_info.description = "可扩展标记语言";
    xml_info.preview_supported = true;
    xml_info.conversion_supported = true;
    xml_info.icon_name = "file-xml";
    type_database_[FileType::XML] = xml_info;
    
    // ==================== 源码类 ====================
    FileTypeInfo source_code_info;
    source_code_info.type = FileType::SOURCE_CODE;
    source_code_info.name = "source_code";
    source_code_info.display_name = "源代码";
    source_code_info.category = FileCategory::RESOURCE;
    source_code_info.extensions = {".cpp", ".h", ".hpp", ".c", ".py", ".js", ".ts", 
                                  ".java", ".cs", ".go", ".rs", ".php", ".html", ".css"};
    source_code_info.mime_types = {"text/x-c++src", "text/x-python", "application/javascript", 
                                  "text/x-java-source"};
    source_code_info.description = "编程源代码文件";
    source_code_info.preview_supported = true;
    source_code_info.conversion_supported = false;
    source_code_info.icon_name = "file-code";
    type_database_[FileType::SOURCE_CODE] = source_code_info;
    
    // ==================== 压缩包 ====================
    FileTypeInfo archive_info;
    archive_info.type = FileType::ARCHIVE;
    archive_info.name = "archive";
    archive_info.display_name = "压缩包";
    archive_info.category = FileCategory::RESOURCE;
    archive_info.extensions = {".zip", ".rar", ".7z", ".tar", ".gz", ".bz2"};
    archive_info.mime_types = {"application/zip", "application/x-rar-compressed", 
                              "application/x-7z-compressed"};
    archive_info.description = "压缩文件";
    archive_info.preview_supported = true;
    archive_info.conversion_supported = false;
    archive_info.icon_name = "file-archive";
    type_database_[FileType::ARCHIVE] = archive_info;
    
    // ==================== CSV文件 ====================
    FileTypeInfo csv_info;
    csv_info.type = FileType::CSV;
    csv_info.name = "csv";
    csv_info.display_name = "CSV数据文件";
    csv_info.category = FileCategory::DOCUMENT;
    csv_info.extensions = {".csv", ".tsv"};
    csv_info.mime_types = {"text/csv", "text/tab-separated-values"};
    csv_info.description = "逗号分隔值文件";
    csv_info.preview_supported = true;
    csv_info.conversion_supported = true;
    csv_info.icon_name = "file-csv";
    type_database_[FileType::CSV] = csv_info;
    
    // ==================== Markdown文件 ====================
    FileTypeInfo markdown_info;
    markdown_info.type = FileType::MARKDOWN;
    markdown_info.name = "markdown";
    markdown_info.display_name = "Markdown文档";
    markdown_info.category = FileCategory::DOCUMENT;
    markdown_info.extensions = {".md", ".markdown", ".mdown"};
    markdown_info.mime_types = {"text/markdown", "text/x-markdown"};
    markdown_info.description = "Markdown格式文档";
    markdown_info.preview_supported = true;
    markdown_info.conversion_supported = true;
    markdown_info.icon_name = "file-markdown";
    type_database_[FileType::MARKDOWN] = markdown_info;
    
    // ==================== 纯文本文件 ====================
    FileTypeInfo txt_info;
    txt_info.type = FileType::TXT;
    txt_info.name = "txt";
    txt_info.display_name = "纯文本文件";
    txt_info.category = FileCategory::DOCUMENT;
    txt_info.extensions = {".txt", ".text", ".log", ".cfg", ".conf", ".ini"};
    txt_info.mime_types = {"text/plain"};
    txt_info.description = "纯文本文件";
    txt_info.preview_supported = true;
    txt_info.conversion_supported = true;
    txt_info.icon_name = "file-text";
    type_database_[FileType::TXT] = txt_info;
    
    // ==================== 动图/GIF ====================
    FileTypeInfo animated_gif_info;
    animated_gif_info.type = FileType::ANIMATED_GIF;
    animated_gif_info.name = "animated_gif";
    animated_gif_info.display_name = "动图/GIF";
    animated_gif_info.category = FileCategory::MEDIA;
    animated_gif_info.extensions = {".gif"};
    animated_gif_info.mime_types = {"image/gif"};
    animated_gif_info.description = "动画GIF图像";
    animated_gif_info.preview_supported = true;
    animated_gif_info.conversion_supported = true;
    animated_gif_info.icon_name = "file-gif";
    type_database_[FileType::ANIMATED_GIF] = animated_gif_info;
    
    // ==================== 矢量图 ====================
    FileTypeInfo vector_image_info;
    vector_image_info.type = FileType::VECTOR_IMAGE;
    vector_image_info.name = "vector_image";
    vector_image_info.display_name = "矢量图";
    vector_image_info.category = FileCategory::MEDIA;
    vector_image_info.extensions = {".svg", ".ai", ".eps", ".pdf"};
    vector_image_info.mime_types = {"image/svg+xml", "application/pdf", "application/postscript"};
    vector_image_info.description = "矢量图形文件";
    vector_image_info.preview_supported = true;
    vector_image_info.conversion_supported = true;
    vector_image_info.icon_name = "file-vector";
    type_database_[FileType::VECTOR_IMAGE] = vector_image_info;
    
    // ==================== 数据库文件 ====================
    FileTypeInfo database_info;
    database_info.type = FileType::DATABASE;
    database_info.name = "database";
    database_info.display_name = "数据库文件";
    database_info.category = FileCategory::DATA;
    database_info.extensions = {".db", ".sqlite", ".sqlite3", ".mdb", ".accdb"};
    database_info.mime_types = {"application/x-sqlite3", "application/vnd.ms-access"};
    database_info.description = "数据库文件";
    database_info.preview_supported = false;
    database_info.conversion_supported = false;
    database_info.icon_name = "file-database";
    type_database_[FileType::DATABASE] = database_info;
    
    // ==================== 日志文件 ====================
    FileTypeInfo log_info;
    log_info.type = FileType::LOG;
    log_info.name = "log";
    log_info.display_name = "日志文件";
    log_info.category = FileCategory::DATA;
    log_info.extensions = {".log", ".txt"};
    log_info.mime_types = {"text/plain"};
    log_info.description = "系统或应用程序日志文件";
    log_info.preview_supported = true;
    log_info.conversion_supported = true;
    log_info.icon_name = "file-log";
    type_database_[FileType::LOG] = log_info;
    
    // ==================== 网页文件 ====================
    FileTypeInfo webpage_info;
    webpage_info.type = FileType::WEBPAGE;
    webpage_info.name = "webpage";
    webpage_info.display_name = "网页文件";
    webpage_info.category = FileCategory::WEB;
    webpage_info.extensions = {".html", ".htm", ".xhtml", ".php", ".asp", ".jsp"};
    webpage_info.mime_types = {"text/html", "application/xhtml+xml"};
    webpage_info.description = "网页文件";
    webpage_info.preview_supported = true;
    webpage_info.conversion_supported = true;
    webpage_info.icon_name = "file-html";
    type_database_[FileType::WEBPAGE] = webpage_info;
    
    // ==================== 3D模型 ====================
    FileTypeInfo model_3d_info;
    model_3d_info.type = FileType::MODEL_3D;
    model_3d_info.name = "model_3d";
    model_3d_info.display_name = "3D模型";
    model_3d_info.category = FileCategory::CREATIVE;
    model_3d_info.extensions = {".obj", ".fbx", ".stl", ".3ds", ".blend", ".dae"};
    model_3d_info.mime_types = {"application/x-wavefront-obj", "application/x-fbx"};
    model_3d_info.description = "3D模型文件";
    model_3d_info.preview_supported = true;
    model_3d_info.conversion_supported = true;
    model_3d_info.icon_name = "file-3d";
    type_database_[FileType::MODEL_3D] = model_3d_info;
    
    // 构建扩展名映射
    for (const auto& [type, info] : type_database_) {
        for (const auto& ext : info.extensions) {
            extension_map_[ext] = type;
        }
        for (const auto& mime : info.mime_types) {
            mime_type_map_[mime] = type;
        }
    }
}

FileTypeInfo FileTypeDetector::Detect(const std::string& file_path) {
    // 首先尝试通过扩展名检测
    std::string ext = FileTypeUtils::GetFileExtension(file_path);
    FileTypeInfo ext_result = DetectByExtension(ext);
    
    if (ext_result.type != FileType::UNKNOWN) {
        return ext_result;
    }
    
    // 如果扩展名检测失败，尝试通过魔数检测
    return DetectByMagic(file_path);
}

FileTypeInfo FileTypeDetector::DetectByExtension(const std::string& extension) {
    std::string ext_with_dot = extension;
    if (!ext_with_dot.empty() && ext_with_dot[0] != '.') {
        ext_with_dot = "." + ext_with_dot;
    }
    
    auto it = extension_map_.find(ext_with_dot);
    if (it != extension_map_.end()) {
        return GetTypeInfo(it->second);
    }
    
    // 返回未知类型
    FileTypeInfo unknown;
    unknown.type = FileType::UNKNOWN;
    unknown.name = "unknown";
    unknown.display_name = "未知文件";
    unknown.category = FileCategory::DOCUMENT; // 默认类别
    unknown.description = "未知文件类型";
    unknown.preview_supported = false;
    unknown.conversion_supported = false;
    unknown.icon_name = "file-unknown";
    return unknown;
}

FileTypeInfo FileTypeDetector::DetectByMagic(const std::string& file_path) {
    // 简化实现：读取文件头进行检测
    // 实际实现需要读取文件前几个字节并匹配魔数
    (void)file_path; // 标记参数为未使用，避免警告
    
    // 这里返回未知类型，实际实现需要完善
    return DetectByExtension("");
}

std::vector<FileTypeInfo> FileTypeDetector::GetAllSupportedTypes() const {
    std::vector<FileTypeInfo> types;
    types.reserve(type_database_.size());
    
    for (const auto& [type, info] : type_database_) {
        types.push_back(info);
    }
    
    return types;
}

std::vector<FileTypeInfo> FileTypeDetector::GetTypesByCategory(FileCategory category) const {
    std::vector<FileTypeInfo> types;
    
    for (const auto& [type, info] : type_database_) {
        if (info.category == category) {
            types.push_back(info);
        }
    }
    
    return types;
}

bool FileTypeDetector::IsSupported(FileType type) const {
    return type_database_.find(type) != type_database_.end();
}

bool FileTypeDetector::SupportsPreview(FileType type) const {
    auto it = type_database_.find(type);
    if (it != type_database_.end()) {
        return it->second.preview_supported;
    }
    return false;
}

bool FileTypeDetector::SupportsConversion(FileType type) const {
    auto it = type_database_.find(type);
    if (it != type_database_.end()) {
        return it->second.conversion_supported;
    }
    return false;
}

FileTypeInfo FileTypeDetector::GetTypeInfo(FileType type) const {
    auto it = type_database_.find(type);
    if (it != type_database_.end()) {
        return it->second;
    }
    
    // 返回未知类型
    FileTypeInfo unknown;
    unknown.type = FileType::UNKNOWN;
    unknown.name = "unknown";
    unknown.display_name = "未知文件";
    unknown.description = "未知文件类型";
    unknown.preview_supported = false;
    unknown.conversion_supported = false;
    unknown.icon_name = "file-unknown";
    return unknown;
}

// ==================== FileTypeUtils 方法实现 ====================

std::string FileTypeUtils::GetFileExtension(const std::string& file_path) {
    size_t dot_pos = file_path.find_last_of('.');
    if (dot_pos != std::string::npos && dot_pos < file_path.length() - 1) {
        return file_path.substr(dot_pos);
    }
    return "";
}

std::string FileTypeUtils::GetMimeType(const std::string& file_path) {
    FileTypeInfo info = FileTypeDetector::Instance().Detect(file_path);
    return info.GetPrimaryMimeType();
}

std::vector<unsigned char> FileTypeUtils::ReadFileMagic(const std::string& file_path, size_t bytes) {
    std::vector<unsigned char> magic;
    
    std::ifstream file(file_path, std::ios::binary);
    if (!file.is_open()) {
        return magic;
    }
    
    magic.resize(bytes);
    file.read(reinterpret_cast<char*>(magic.data()), bytes);
    magic.resize(file.gcount());
    
    return magic;
}

std::string FileTypeUtils::CategoryToString(FileCategory category) {
    switch (category) {
        case FileCategory::DOCUMENT: return "document";
        case FileCategory::MEDIA: return "media";
        case FileCategory::RESOURCE: return "resource";
        case FileCategory::SYSTEM: return "system";
        case FileCategory::DATA: return "data";
        case FileCategory::WEB: return "web";
        case FileCategory::CREATIVE: return "creative";
        default: return "unknown";
    }
}

std::string FileTypeUtils::TypeToString(FileType type) {
    switch (type) {
        // 文档类
        case FileType::PPT: return "ppt";
        case FileType::WORD: return "word";
        case FileType::PDF: return "pdf";
        case FileType::EXCEL: return "excel";
        case FileType::CSV: return "csv";
        case FileType::MARKDOWN: return "markdown";
        case FileType::TXT: return "txt";
        
        // 媒体类
        case FileType::IMAGE: return "image";
        case FileType::VIDEO: return "video";
        case FileType::AUDIO: return "audio";
        case FileType::ANIMATED_GIF: return "animated_gif";
        case FileType::VECTOR_IMAGE: return "vector_image";
        
        // 数据类
        case FileType::JSON: return "json";
        case FileType::XML: return "xml";
        case FileType::DATABASE: return "database";
        case FileType::LOG: return "log";
        
        // 源码类
        case FileType::SOURCE_CODE: return "source_code";
        
        // 压缩包
        case FileType::ARCHIVE: return "archive";
        
        // Web类
        case FileType::WEBPAGE: return "webpage";
        
        // 创意类
        case FileType::MODEL_3D: return "model_3d";
        
        default: return "unknown";
    }
}

FileType FileTypeUtils::StringToType(const std::string& type_str) {
    // 完整映射所有支持的文件类型
    if (type_str == "ppt") return FileType::PPT;
    if (type_str == "word") return FileType::WORD;
    if (type_str == "pdf") return FileType::PDF;
    if (type_str == "excel") return FileType::EXCEL;
    if (type_str == "csv") return FileType::CSV;
    if (type_str == "markdown") return FileType::MARKDOWN;
    if (type_str == "txt") return FileType::TXT;
    if (type_str == "image") return FileType::IMAGE;
    if (type_str == "video") return FileType::VIDEO;
    if (type_str == "audio") return FileType::AUDIO;
    if (type_str == "animated_gif") return FileType::ANIMATED_GIF;
    if (type_str == "vector_image") return FileType::VECTOR_IMAGE;
    if (type_str == "json") return FileType::JSON;
    if (type_str == "xml") return FileType::XML;
    if (type_str == "database") return FileType::DATABASE;
    if (type_str == "log") return FileType::LOG;
    if (type_str == "source_code") return FileType::SOURCE_CODE;
    if (type_str == "archive") return FileType::ARCHIVE;
    if (type_str == "webpage") return FileType::WEBPAGE;
    if (type_str == "model_3d") return FileType::MODEL_3D;
    
    return FileType::UNKNOWN;
}

std::string FileTypeUtils::GetCategoryIcon(FileCategory category) {
    switch (category) {
        case FileCategory::DOCUMENT: return "folder-document";
        case FileCategory::MEDIA: return "folder-media";
        case FileCategory::RESOURCE: return "folder-resource";
        case FileCategory::SYSTEM: return "folder-system";
        case FileCategory::DATA: return "folder-data";
        case FileCategory::WEB: return "folder-web";
        case FileCategory::CREATIVE: return "folder-creative";
        default: return "folder";
    }
}

std::string FileTypeUtils::GetTypeIcon(FileType type) {
    FileTypeInfo info = FileTypeDetector::Instance().GetTypeInfo(type);
    return info.icon_name;
}

} // namespace cs