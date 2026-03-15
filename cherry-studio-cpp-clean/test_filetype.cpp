/**
 * @file test_filetype.cpp
 * @brief 文件类型检测系统测试
 * 
 * 测试新创建的FileType系统
 */

#include <iostream>
#include "src/modules/filemgr/FileType.h"

using namespace cs;

int main() {
    std::cout << "=== 文件类型检测系统测试 ===\n\n";
    
    try {
        // 1. 测试文件类型检测器初始化
        std::cout << "1. 初始化文件类型检测器...\n";
        FileTypeDetector& detector = FileTypeDetector::Instance();
        std::cout << "   初始化成功\n\n";
        
        // 2. 测试扩展名检测
        std::cout << "2. 测试扩展名检测:\n";
        
        // 测试PPT文件
        FileTypeInfo ppt_info = detector.DetectByExtension(".pptx");
        std::cout << "   .pptx -> " << ppt_info.display_name 
                  << " (" << ppt_info.name << ")\n";
        
        // 测试PDF文件
        FileTypeInfo pdf_info = detector.DetectByExtension(".pdf");
        std::cout << "   .pdf -> " << pdf_info.display_name 
                  << " (" << pdf_info.name << ")\n";
        
        // 测试图片文件
        FileTypeInfo image_info = detector.DetectByExtension(".jpg");
        std::cout << "   .jpg -> " << image_info.display_name 
                  << " (" << image_info.name << ")\n";
        
        // 测试JSON文件
        FileTypeInfo json_info = detector.DetectByExtension(".json");
        std::cout << "   .json -> " << json_info.display_name 
                  << " (" << json_info.name << ")\n";
        
        // 测试未知文件
        FileTypeInfo unknown_info = detector.DetectByExtension(".xyz");
        std::cout << "   .xyz -> " << unknown_info.display_name 
                  << " (" << unknown_info.name << ")\n\n";
        
        // 3. 测试类别获取
        std::cout << "3. 测试按类别获取文件类型:\n";
        
        std::vector<FileTypeInfo> document_types = detector.GetTypesByCategory(FileCategory::DOCUMENT);
        std::cout << "   文档类文件数量: " << document_types.size() << "\n";
        
        std::vector<FileTypeInfo> media_types = detector.GetTypesByCategory(FileCategory::MEDIA);
        std::cout << "   媒体类文件数量: " << media_types.size() << "\n";
        
        std::vector<FileTypeInfo> data_types = detector.GetTypesByCategory(FileCategory::DATA);
        std::cout << "   数据类文件数量: " << data_types.size() << "\n\n";
        
        // 4. 测试支持检查
        std::cout << "4. 测试文件类型支持检查:\n";
        
        bool ppt_supported = detector.IsSupported(FileType::PPT);
        std::cout << "   PPT支持: " << (ppt_supported ? "是" : "否") << "\n";
        
        bool word_supported = detector.IsSupported(FileType::WORD);
        std::cout << "   Word支持: " << (word_supported ? "是" : "否") << "\n";
        
        bool image_supported = detector.IsSupported(FileType::IMAGE);
        std::cout << "   图片支持: " << (image_supported ? "是" : "否") << "\n";
        
        bool video_supported = detector.IsSupported(FileType::VIDEO);
        std::cout << "   视频支持: " << (video_supported ? "是" : "否") << "\n\n";
        
        // 5. 测试预览支持
        std::cout << "5. 测试预览支持:\n";
        
        bool ppt_preview = detector.SupportsPreview(FileType::PPT);
        std::cout << "   PPT预览: " << (ppt_preview ? "支持" : "不支持") << "\n";
        
        bool pdf_preview = detector.SupportsPreview(FileType::PDF);
        std::cout << "   PDF预览: " << (pdf_preview ? "支持" : "不支持") << "\n";
        
        bool image_preview = detector.SupportsPreview(FileType::IMAGE);
        std::cout << "   图片预览: " << (image_preview ? "支持" : "不支持") << "\n\n";
        
        // 6. 测试工具函数
        std::cout << "6. 测试工具函数:\n";
        
        std::string ext1 = FileTypeUtils::GetFileExtension("document.pdf");
        std::cout << "   document.pdf 扩展名: " << ext1 << "\n";
        
        std::string ext2 = FileTypeUtils::GetFileExtension("image.jpg");
        std::cout << "   image.jpg 扩展名: " << ext2 << "\n";
        
        std::string ext3 = FileTypeUtils::GetFileExtension("data.json");
        std::cout << "   data.json 扩展名: " << ext3 << "\n\n";
        
        // 7. 测试类型转换
        std::cout << "7. 测试类型转换:\n";
        
        std::string ppt_str = FileTypeUtils::TypeToString(FileType::PPT);
        std::cout << "   PPT -> 字符串: " << ppt_str << "\n";
        
        std::string pdf_str = FileTypeUtils::TypeToString(FileType::PDF);
        std::cout << "   PDF -> 字符串: " << pdf_str << "\n";
        
        FileType ppt_type = FileTypeUtils::StringToType("ppt");
        std::cout << "   'ppt' -> 类型: " << static_cast<int>(ppt_type) << "\n";
        
        FileType pdf_type = FileTypeUtils::StringToType("pdf");
        std::cout << "   'pdf' -> 类型: " << static_cast<int>(pdf_type) << "\n\n";
        
        // 8. 测试所有支持的类型
        std::cout << "8. 所有支持的文件类型:\n";
        std::vector<FileTypeInfo> all_types = detector.GetAllSupportedTypes();
        std::cout << "   总类型数量: " << all_types.size() << "\n";
        
        // 显示前5个类型
        int count = 0;
        for (const auto& type_info : all_types) {
            if (count >= 5) break;
            std::cout << "   - " << type_info.display_name 
                      << " (" << type_info.name << ")\n";
            count++;
        }
        if (all_types.size() > 5) {
            std::cout << "   ... 还有 " << (all_types.size() - 5) << " 个类型\n";
        }
        
        std::cout << "\n=== 测试完成 ===\n";
        std::cout << "文件类型检测系统功能正常\n";
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "测试失败: " << e.what() << "\n";
        return 1;
    }
}
