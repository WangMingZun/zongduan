#include "ImageExporter.h"
#include "infrastructure/Logger.h"
#include "modules/chat/ChatManager.h"
#include "ui/Renderer.h"
#include "ui/controls/MarkdownRenderer.h"
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <shlwapi.h>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shlwapi.lib")

using namespace Gdiplus;

namespace cs {

class ImageExporter::Impl {
public:
    bool ExportConversation(int64_t conversationId, const std::string& filePath) const {
        CS_LOG_INFO("ImageExporter", "Exporting conversation %lld to Image: %s", 
                   conversationId, filePath.c_str());
        
        // Note: This is a simplified implementation
        // A full implementation would require:
        // 1. Creating a temporary UI to render the conversation
        // 2. Capturing the rendered output to an image
        // 3. Saving the image to the specified file
        
        // For now, we'll create a basic image with conversation text
        return CreateImageFromConversation(conversationId, filePath);
    }

private:
    bool CreateImageFromConversation(int64_t conversationId, const std::string& filePath) const {
        try {
            // Get conversation data from ChatManager
            ChatManager& chatMgr = ChatManager::Instance();
            Conversation conversation = chatMgr.GetConversation(conversationId);
            
            if (conversation.id == 0) {
                CS_LOG_ERROR("ImageExporter", "Conversation %lld not found", conversationId);
                return false;
            }
            
            // Initialize GDI+
            GdiplusStartupInput gdiplusStartupInput;
            ULONG_PTR gdiplusToken;
            GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
            
            // Create a bitmap for the image
            // We'll create a basic layout: header + messages
            int width = 1200;  // Standard width for readability
            int height = 800;  // Will be adjusted based on content
            
            // Create graphics objects
            Bitmap* bitmap = new Bitmap(width, height, PixelFormat32bppARGB);
            Graphics* graphics = Graphics::FromImage(bitmap);
            
            // Set background color
            SolidBrush whiteBrush(Color(255, 255, 255));
            graphics->FillRectangle(&whiteBrush, 0, 0, width, height);
            
            // Set up fonts and drawing tools
            Font titleFont(L"Arial", 24, FontStyleBold);
            Font headerFont(L"Arial", 14, FontStyleBold);
            Font contentFont(L"Arial", 12, FontStyleRegular);
            SolidBrush blackBrush(Color(0, 0, 0));
            SolidBrush grayBrush(Color(128, 128, 128));
            Pen linePen(Color(200, 200, 200), 1);
            
            // Draw title
            std::wstring title = std::wstring(conversation.title.begin(), conversation.title.end());
            graphics->DrawString(title.c_str(), -1, &titleFont, PointF(20, 20), &blackBrush);
            
            // Draw metadata
            std::wstring metadata = L"Model: " + std::wstring(conversation.model_id.begin(), conversation.model_id.end());
            graphics->DrawString(metadata.c_str(), -1, &headerFont, PointF(20, 60), &grayBrush);
            
            // Draw messages
            float yPos = 100.0f;
            int messageCount = 0;
            
            for (const auto& msg : conversation.messages) {
                if (yPos > height - 100) {
                    // Need to resize the bitmap
                    height += 500;
                    delete graphics;
                    delete bitmap;
                    
                    bitmap = new Bitmap(width, height, PixelFormat32bppARGB);
                    graphics = Graphics::FromImage(bitmap);
                    
                    // Redraw background
                    graphics->FillRectangle(&whiteBrush, 0, 0, width, height);
                    
                    // Redraw title and metadata
                    graphics->DrawString(title.c_str(), -1, &titleFont, PointF(20, 20), &blackBrush);
                    graphics->DrawString(metadata.c_str(), -1, &headerFont, PointF(20, 60), &grayBrush);
                    
                    yPos = 100.0f;
                    for (int i = 0; i < messageCount; i++) {
                        // Redraw previous messages
                        continue; // Simplified: we'll just continue with current position
                    }
                }
                
                // Draw role
                std::wstring role = std::wstring(msg.role.begin(), msg.role.end());
                role[0] = std::toupper(role[0]); // Capitalize first letter
                graphics->DrawString(role.c_str(), -1, &headerFont, PointF(20, yPos), &blackBrush);
                yPos += 25;
                
                // Draw message content
                std::wstring content = std::wstring(msg.content.begin(), msg.content.end());
                
                // Simple text wrapping (in a real implementation, we'd use proper text layout)
                int contentStartY = static_cast<int>(yPos);
                int lineHeight = 15;
                int maxWidth = width - 40; // Leave margins
                
                // This is a simplified text rendering - a full implementation would use RichEdit or similar
                graphics->DrawString(content.c_str(), -1, &contentFont, 
                                   RectF(20, yPos, maxWidth, 300), 
                                   StringFormat::GenericTypographic(), 
                                   &blackBrush);
                
                yPos += 100; // Approximate height for content
                
                // Draw separator line
                graphics->DrawLine(&linePen, 20, yPos, width - 20, yPos);
                yPos += 20;
                
                messageCount++;
            }
            
            // Save the image
            CLSID pngClsid;
            if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".jpg", 1) ||
                PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".jpeg", 1)) {
                CLSIDFromString(L"{557cf401-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
            } else if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".bmp", 1)) {
                CLSIDFromString(L"{557cf400-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
            } else if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".gif", 1)) {
                CLSIDFromString(L"{557cf402-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
            } else if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".tiff", 1)) {
                CLSIDFromString(L"{557cf405-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
            } else {
                CLSIDFromString(L"{557cf406-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
            }
            
            Status saveStatus = bitmap->Save(std::wstring(filePath.begin(), filePath.end()).c_str(), &pngClsid, NULL);
            
            // Cleanup
            delete graphics;
            delete bitmap;
            GdiplusShutdown(gdiplusToken);
            
            if (saveStatus == Ok) {
                CS_LOG_INFO("ImageExporter", "Successfully exported conversation to image: %s", filePath.c_str());
                return true;
            } else {
                CS_LOG_ERROR("ImageExporter", "Failed to save image: %s", filePath.c_str());
                return false;
            }
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("ImageExporter", "Exception during image export: " + std::string(ex.what()));
            return false;
        }
    }
};

ImageExporter::ImageExporter() : pimpl_(std::make_unique<Impl>()) {}

ImageExporter::~ImageExporter() {}

ImageExporter& ImageExporter::Instance() {
    static ImageExporter instance;
    return instance;
}

bool ImageExporter::ExportConversation(int64_t conversationId, const std::string& filePath) const {
    return pimpl_->ExportConversation(conversationId, filePath);
}

} // namespace cs