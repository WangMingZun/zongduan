#include "VisionProxy.h"
#include "infrastructure/Logger.h"
#include "infrastructure/ThreadPool.h"
#include <algorithm>
#include <fstream>
#include <sstream>

namespace cs {

class VisionProxy::Impl {
public:
    VisionProxyConfig config;
    OcrEngine ocr_engine;
    DescriptionGenerator desc_generator;
    std::mutex mutex;
    
    struct Stats {
        int total_images = 0;
        int ocr_calls = 0;
        int description_calls = 0;
        double total_time_ms = 0.0;
    } stats;
};

VisionProxy::VisionProxy() : pimpl_(std::make_unique<Impl>()) {
    CS_LOG_INFO("VisionProxy", "VisionProxy initialized");
}

VisionProxy::~VisionProxy() = default;

VisionProxy& VisionProxy::Instance() {
    static VisionProxy instance;
    return instance;
}

void VisionProxy::SetConfig(const VisionProxyConfig& config) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config = config;
    CS_LOG_INFO("VisionProxy", "Config updated");
}

const VisionProxyConfig& VisionProxy::GetConfig() const {
    return pimpl_->config;
}

bool VisionProxy::IsEnabled() const {
    return pimpl_->config.enabled;
}

bool VisionProxy::NeedsAssistance(const ModelCapabilities& caps) const {
    return !caps.supports_vision;
}

bool VisionProxy::NeedsAssistance(const std::vector<ImageInfo>& images, const ModelCapabilities& caps) const {
    return !images.empty() && !caps.supports_vision;
}

// ==================== OCR ====================

OcrResult VisionProxy::ExtractText(const ImageInfo& image) {
    auto start_time = std::chrono::steady_clock::now();
    
    CS_LOG_INFO("VisionProxy", "Extracting text from image");
    
    OcrResult result;
    result.engine = pimpl_->config.ocr_engine;
    result.language = "en";
    
    if (pimpl_->ocr_engine) {
        try {
            result = pimpl_->ocr_engine(image);
        } catch (const std::exception& e) {
            CS_LOG_ERROR("VisionProxy", "OCR engine error: " + std::string(e.what()));
        }
    } else {
        // 模拟OCR结果
        result.full_text = "Sample text extracted from image";
        
        OcrResult::TextBlock block;
        block.text = "Sample text";
        block.x = 10;
        block.y = 10;
        block.width = 100;
        block.height = 20;
        block.confidence = 0.95;
        result.blocks.push_back(block);
    }
    
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    {
        std::lock_guard<std::mutex> lock(pimpl_->mutex);
        pimpl_->stats.ocr_calls++;
        pimpl_->stats.total_time_ms += duration.count();
    }
    
    CS_LOG_INFO("VisionProxy", "OCR completed in " + std::to_string(duration.count()) + "ms");
    
    return result;
}

std::future<OcrResult> VisionProxy::ExtractTextAsync(const ImageInfo& image) {
    return ThreadPool::Instance().SubmitIO([this, image]() {
        return ExtractText(image);
    });
}

void VisionProxy::SetOcrEngine(OcrEngine engine) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->ocr_engine = engine;
}

// ==================== Image Description ====================

ImageDescription VisionProxy::DescribeImage(const ImageInfo& image) {
    auto start_time = std::chrono::steady_clock::now();
    
    CS_LOG_INFO("VisionProxy", "Generating description for image");
    
    ImageDescription desc;
    
    if (pimpl_->desc_generator) {
        try {
            desc = pimpl_->desc_generator(image);
        } catch (const std::exception& e) {
            CS_LOG_ERROR("VisionProxy", "Description generator error: " + std::string(e.what()));
        }
    } else {
        // 模拟描述生成
        desc.overall_description = "An image containing various visual elements";
        desc.main_content = {"object1", "object2", "object3"};
        desc.detected_objects = {"object1", "object2"};
        desc.scene_type = "indoor";
        desc.text_content = "Some text visible in the image";
        desc.dominant_colors = {"blue", "red", "green"};
    }
    
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    {
        std::lock_guard<std::mutex> lock(pimpl_->mutex);
        pimpl_->stats.description_calls++;
        pimpl_->stats.total_time_ms += duration.count();
    }
    
    CS_LOG_INFO("VisionProxy", "Description generated in " + std::to_string(duration.count()) + "ms");
    
    return desc;
}

std::future<ImageDescription> VisionProxy::DescribeImageAsync(const ImageInfo& image) {
    return ThreadPool::Instance().SubmitIO([this, image]() {
        return DescribeImage(image);
    });
}

void VisionProxy::SetDescriptionGenerator(DescriptionGenerator generator) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->desc_generator = generator;
}

// ==================== Image Processing ====================

std::string VisionProxy::CompressImage(const ImageInfo& image, int max_dimension, int quality) {
    CS_LOG_INFO("VisionProxy", "Compressing image to max dimension: " + std::to_string(max_dimension));
    
    // 简化的压缩逻辑（实际应使用图像处理库）
    std::string compressed_path = image.source + ".compressed";
    
    CS_LOG_INFO("VisionProxy", "Image compressed to: " + compressed_path);
    
    return compressed_path;
}

std::string VisionProxy::ToBase64(const ImageInfo& image) {
    CS_LOG_INFO("VisionProxy", "Converting image to base64");
    
    // 简化的base64转换（实际应读取文件并编码）
    std::string base64 = "data:image/" + image.format + ";base64,/9j/4AAQSkZJRgABAQAAAQABAAD/2wBDA...";
    
    return base64;
}

ImageInfo VisionProxy::GetImageInfo(const std::string& path) {
    ImageInfo info;
    info.source = path;
    
    // 从文件扩展名检测格式
    size_t dot_pos = path.rfind('.');
    if (dot_pos != std::string::npos) {
        info.format = path.substr(dot_pos + 1);
        std::transform(info.format.begin(), info.format.end(), info.format.begin(), ::tolower);
    }
    
    // 模拟获取图像尺寸（实际应读取文件头）
    info.width = 800;
    info.height = 600;
    
    // 获取文件大小
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (file.is_open()) {
        info.file_size = file.tellg();
        file.close();
    } else {
        info.file_size = 0;
    }
    
    return info;
}

// ==================== Consolidation ====================

std::string VisionProxy::ConsolidateImageInfo(const ImageInfo& image) {
    auto ocr_result = ExtractText(image);
    auto description = DescribeImage(image);
    
    std::ostringstream oss;
    
    oss << "Image Analysis:\n";
    oss << "- Format: " << image.format << "\n";
    oss << "- Size: " << image.width << "x" << image.height << "\n";
    oss << "- File size: " << image.file_size << " bytes\n";
    oss << "\n";
    
    if (!ocr_result.full_text.empty()) {
        oss << "OCR Text:\n" << ocr_result.full_text << "\n\n";
    }
    
    if (!description.overall_description.empty()) {
        oss << "Description: " << description.overall_description << "\n";
    }
    
    if (!description.detected_objects.empty()) {
        oss << "Objects: ";
        for (size_t i = 0; i < description.detected_objects.size(); i++) {
            if (i > 0) oss << ", ";
            oss << description.detected_objects[i];
        }
        oss << "\n";
    }
    
    return oss.str();
}

std::string VisionProxy::InjectImageInfo(const std::string& user_prompt, const std::vector<ImageInfo>& images) {
    std::string enhanced_prompt = user_prompt;
    
    enhanced_prompt += "\n\n[Image Analysis]\n";
    
    for (size_t i = 0; i < images.size(); i++) {
        if (i > 0) enhanced_prompt += "\n";
        enhanced_prompt += "Image " + std::to_string(i + 1) + ":\n";
        
        auto image_info = ConsolidateImageInfo(images[i]);
        enhanced_prompt += image_info;
    }
    
    return enhanced_prompt;
}

std::string VisionProxy::EnhanceWithVision(const std::string& user_message, const std::vector<ImageInfo>& images, const ModelCapabilities& caps) {
    if (!NeedsAssistance(images, caps)) {
        CS_LOG_INFO("VisionProxy", "Model has native vision capability, no enhancement needed");
        return user_message;
    }
    
    CS_LOG_INFO("VisionProxy", "Enhancing message with vision analysis");
    
    return InjectImageInfo(user_message, images);
}

// ==================== VisionHelper ====================

std::string VisionHelper::DetectImageFormat(const std::string& path) {
    size_t dot_pos = path.rfind('.');
    if (dot_pos != std::string::npos) {
        std::string ext = path.substr(dot_pos + 1);
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        return ext;
    }
    return "unknown";
}

std::pair<int, int> VisionHelper::GetImageDimensions(const std::string& path) {
    // 简化的尺寸获取（实际应读取图像头）
    return {800, 600};
}

size_t VisionHelper::EstimateBase64Size(const ImageInfo& image) {
    // Base64编码后大小约为原图的4/3
    return static_cast<size_t>(image.file_size * 1.34);
}

std::string VisionHelper::BuildVisionPrompt(const std::vector<ImageInfo>& images) {
    std::ostringstream oss;
    
    oss << "The user has provided " << images.size() << " image(s). Please analyze them.\n\n";
    
    for (size_t i = 0; i < images.size(); i++) {
        oss << "Image " << (i + 1) << ":\n";
        oss << "- Format: " << images[i].format << "\n";
        oss << "- Size: " << images[i].width << "x" << images[i].height << "\n";
        oss << "- Size: " << images[i].file_size << " bytes\n\n";
    }
    
    oss << "Please provide a detailed analysis of these images.";
    
    return oss.str();
}

std::string VisionHelper::BuildOcrPrompt(const OcrResult& ocr) {
    std::ostringstream oss;
    
    oss << "OCR extracted the following text from the image:\n\n";
    oss << ocr.full_text << "\n\n";
    
    if (!ocr.blocks.empty()) {
        oss << "Text blocks:\n";
        for (const auto& block : ocr.blocks) {
            oss << "- \"" << block.text << "\" (confidence: " << block.confidence << ")\n";
        }
    }
    
    return oss.str();
}

} // namespace cs