#pragma once

#include <windows.h>
#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace cs {

struct ScreenRegion {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    
    ScreenRegion(int x = 0, int y = 0, int width = 0, int height = 0) 
        : x(x), y(y), width(width), height(height) {}
};

struct ScreenCaptureResult {
    HBITMAP hBitmap = nullptr;  // Handle to captured bitmap
    int width = 0;
    int height = 0;
    ScreenRegion region;
    bool success = false;
};

struct ImageMatchResult {
    bool found = false;
    int x = 0;      // Top-left x coordinate
    int y = 0;      // Top-left y coordinate
    int width = 0;  // Template width
    int height = 0; // Template height
    float confidence = 0.0f;  // Match confidence (0.0-1.0)
    ScreenRegion matched_region;  // Matched region
};

class ScreenService {
public:
    static ScreenService& Instance();

    // Screen capture methods
    ScreenCaptureResult CaptureScreen(const ScreenRegion& region = ScreenRegion());
    ScreenCaptureResult CaptureFullScreen();
    ScreenCaptureResult CaptureWindow(HWND hwnd);
    
    // Image matching methods
    ImageMatchResult FindImage(HBITMAP screenshot, const std::string& templatePath, 
                              float threshold = 0.8f);
    ImageMatchResult FindImageInRegion(const ScreenRegion& region, const std::string& templatePath, 
                                      float threshold = 0.8f);
    
    // Utility methods
    bool SaveBitmapToFile(HBITMAP hBitmap, const std::string& filePath);
    HBITMAP LoadBitmapFromFile(const std::string& filePath);
    ScreenRegion GetScreenBounds();
    std::vector<ScreenRegion> GetMonitorBounds();
    
    // OCR-related method (to be used with OCR service)
    std::function<std::wstring(HBITMAP, ScreenRegion, std::wstring)> ocrCallback;
    
    ~ScreenService();

private:
    ScreenService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs