#include "ScreenService.h"
#include "infrastructure/Logger.h"
#include <vector>
#include <algorithm>
#include <objidl.h>     // For interface definitions
#include <gdiplus.h>    // For GDI+ operations
#include <shlwapi.h>    // For Path functions

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shlwapi.lib")

using namespace Gdiplus;

namespace cs {

class ScreenService::Impl {
public:
    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;

    Impl() {
        GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
    }

    ~Impl() {
        GdiplusShutdown(gdiplusToken);
    }

    // Helper function to create a compatible bitmap
    HBITMAP CreateCompatibleBitmap(HDC hdc, int width, int height) {
        return ::CreateCompatibleBitmap(hdc, width, height);
    }

    // Helper function to capture a specific region
    ScreenCaptureResult CaptureRegionImpl(const ScreenRegion& region) {
        ScreenCaptureResult result;
        
        HDC hScreenDC = GetDC(NULL);
        if (!hScreenDC) {
            CS_LOG_ERROR("ScreenService", "Failed to get screen DC");
            return result;
        }

        HDC hMemoryDC = CreateCompatibleDC(hScreenDC);
        if (!hMemoryDC) {
            ReleaseDC(NULL, hScreenDC);
            CS_LOG_ERROR("ScreenService", "Failed to create memory DC");
            return result;
        }

        int captureX = region.x;
        int captureY = region.y;
        int captureWidth = region.width;
        int captureHeight = region.height;

        // If no specific region, capture entire screen
        if (captureWidth == 0 || captureHeight == 0) {
            captureX = 0;
            captureY = 0;
            captureWidth = GetSystemMetrics(SM_CXSCREEN);
            captureHeight = GetSystemMetrics(SM_CYSCREEN);
        }

        HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, captureWidth, captureHeight);
        if (!hBitmap) {
            DeleteDC(hMemoryDC);
            ReleaseDC(NULL, hScreenDC);
            CS_LOG_ERROR("ScreenService", "Failed to create compatible bitmap");
            return result;
        }

        HGDIOBJ oldBitmap = SelectObject(hMemoryDC, hBitmap);
        if (!BitBlt(hMemoryDC, 0, 0, captureWidth, captureHeight, hScreenDC, captureX, captureY, SRCCOPY)) {
            DeleteObject(hBitmap);
            DeleteDC(hMemoryDC);
            ReleaseDC(NULL, hScreenDC);
            CS_LOG_ERROR("ScreenService", "Failed to perform BitBlt");
            return result;
        }

        SelectObject(hMemoryDC, oldBitmap);

        DeleteDC(hMemoryDC);
        ReleaseDC(NULL, hScreenDC);

        result.hBitmap = hBitmap;
        result.width = captureWidth;
        result.height = captureHeight;
        result.region = ScreenRegion(captureX, captureY, captureWidth, captureHeight);
        result.success = true;

        return result;
    }
};

ScreenService::ScreenService() : pimpl_(std::make_unique<Impl>()) {}

ScreenService::~ScreenService() {}

ScreenService& ScreenService::Instance() {
    static ScreenService instance;
    return instance;
}

ScreenCaptureResult ScreenService::CaptureScreen(const ScreenRegion& region) {
    CS_LOG_INFO("ScreenService", "Capturing screen region: %d, %d, %d, %d", 
               region.x, region.y, region.width, region.height);
    return pimpl_->CaptureRegionImpl(region);
}

ScreenCaptureResult ScreenService::CaptureFullScreen() {
    CS_LOG_INFO("ScreenService", "Capturing full screen");
    return pimpl_->CaptureRegionImpl(ScreenRegion(0, 0, 0, 0)); // 0s mean capture full screen
}

ScreenCaptureResult ScreenService::CaptureWindow(HWND hwnd) {
    CS_LOG_INFO("ScreenService", "Capturing window");
    
    ScreenCaptureResult result;
    
    if (!hwnd) {
        CS_LOG_ERROR("ScreenService", "Invalid window handle");
        return result;
    }

    RECT windowRect;
    if (!GetWindowRect(hwnd, &windowRect)) {
        CS_LOG_ERROR("ScreenService", "Failed to get window rect");
        return result;
    }

    // Get window DC
    HDC hWindowDC = GetWindowDC(hwnd);
    if (!hWindowDC) {
        CS_LOG_ERROR("ScreenService", "Failed to get window DC");
        return result;
    }

    int width = windowRect.right - windowRect.left;
    int height = windowRect.bottom - windowRect.top;

    HDC hMemoryDC = CreateCompatibleDC(hWindowDC);
    if (!hMemoryDC) {
        ReleaseDC(hwnd, hWindowDC);
        CS_LOG_ERROR("ScreenService", "Failed to create memory DC");
        return result;
    }

    HBITMAP hBitmap = CreateCompatibleBitmap(hWindowDC, width, height);
    if (!hBitmap) {
        DeleteDC(hMemoryDC);
        ReleaseDC(hwnd, hWindowDC);
        CS_LOG_ERROR("ScreenService", "Failed to create compatible bitmap");
        return result;
    }

    HGDIOBJ oldBitmap = SelectObject(hMemoryDC, hBitmap);
    if (!PrintWindow(hwnd, hMemoryDC, PW_RENDERFULLCONTENT)) {
        // If PrintWindow fails, try BitBlt as fallback
        if (!BitBlt(hMemoryDC, 0, 0, width, height, hWindowDC, 0, 0, SRCCOPY)) {
            DeleteObject(hBitmap);
            DeleteDC(hMemoryDC);
            ReleaseDC(hwnd, hWindowDC);
            CS_LOG_ERROR("ScreenService", "Failed to capture window");
            return result;
        }
    }

    SelectObject(hMemoryDC, oldBitmap);

    DeleteDC(hMemoryDC);
    ReleaseDC(hwnd, hWindowDC);

    result.hBitmap = hBitmap;
    result.width = width;
    result.height = height;
    result.region = ScreenRegion(windowRect.left, windowRect.top, width, height);
    result.success = true;

    return result;
}

ImageMatchResult ScreenService::FindImage(HBITMAP screenshot, const std::string& templatePath, float threshold) {
    CS_LOG_INFO("ScreenService", "Finding image in screenshot");
    
    // This is a simplified implementation
    // In a real implementation, we would use image matching algorithms like SQDIFF_NORMED
    ImageMatchResult result;
    result.found = false;
    result.confidence = 0.0f;
    
    // For now, returning a default result
    // A full implementation would compare the template image with the screenshot
    CS_LOG_WARN("ScreenService", "FindImage is not fully implemented yet");
    return result;
}

ImageMatchResult ScreenService::FindImageInRegion(const ScreenRegion& region, const std::string& templatePath, float threshold) {
    CS_LOG_INFO("ScreenService", "Finding image in region: %d, %d, %d, %d", 
               region.x, region.y, region.width, region.height);
    
    // Capture the specific region first
    ScreenCaptureResult captureResult = CaptureScreen(region);
    if (!captureResult.success) {
        return ImageMatchResult{};
    }
    
    // Then find the image in the captured region
    ImageMatchResult result = FindImage(captureResult.hBitmap, templatePath, threshold);
    
    // Clean up the captured bitmap
    if (captureResult.hBitmap) {
        DeleteObject(captureResult.hBitmap);
    }
    
    return result;
}

bool ScreenService::SaveBitmapToFile(HBITMAP hBitmap, const std::string& filePath) {
    CS_LOG_INFO("ScreenService", "Saving bitmap to file: %s", filePath.c_str());
    
    if (!hBitmap) {
        CS_LOG_ERROR("ScreenService", "Invalid bitmap handle");
        return false;
    }

    // Get bitmap info
    BITMAP bitmapInfo;
    if (!GetObject(hBitmap, sizeof(BITMAP), &bitmapInfo)) {
        CS_LOG_ERROR("ScreenService", "Failed to get bitmap info");
        return false;
    }

    // Initialize GDI+
    Gdiplus::Bitmap* gdiBitmap = nullptr;
    
    // Create a new GDI+ bitmap from the HBITMAP
    gdiBitmap = Gdiplus::Bitmap::FromHBITMAP(hBitmap, NULL);
    if (!gdiBitmap) {
        CS_LOG_ERROR("ScreenService", "Failed to create GDI+ bitmap from HBITMAP");
        return false;
    }

    // Determine image format based on file extension
    const wchar_t* format = L"image/png";
    if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".jpg", 1) ||
        PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".jpeg", 1)) {
        format = L"image/jpeg";
    } else if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".bmp", 1)) {
        format = L"image/bmp";
    } else if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".gif", 1)) {
        format = L"image/gif";
    } else if (PathFindSuffixArrayW(std::wstring(filePath.begin(), filePath.end()).c_str(), L".tiff", 1)) {
        format = L"image/tiff";
    }

    // Save the bitmap
    CLSID pngClsid;
    if (format == L"image/jpeg") {
        CLSIDFromString(L"{557cf401-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
    } else if (format == L"image/bmp") {
        CLSIDFromString(L"{557cf400-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
    } else if (format == L"image/gif") {
        CLSIDFromString(L"{557cf402-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
    } else if (format == L"image/tiff") {
        CLSIDFromString(L"{557cf405-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
    } else {
        CLSIDFromString(L"{557cf406-1a04-11d3-9a73-0000f81ef32e}", &pngClsid);
    }

    Status status = gdiBitmap->Save(std::wstring(filePath.begin(), filePath.end()).c_str(), &pngClsid, NULL);

    delete gdiBitmap;

    return status == Ok;
}

HBITMAP ScreenService::LoadBitmapFromFile(const std::string& filePath) {
    CS_LOG_INFO("ScreenService", "Loading bitmap from file: %s", filePath.c_str());
    
    HBITMAP hBitmap = NULL;
    
    // Convert string to wstring
    std::wstring wPath(filePath.begin(), filePath.end());
    
    // Use GDI+ to load the image
    Gdiplus::Bitmap* gdiBitmap = Gdiplus::Bitmap::FromFile(wPath.c_str());
    if (!gdiBitmap) {
        CS_LOG_ERROR("ScreenService", "Failed to load bitmap from file: %s", filePath.c_str());
        return NULL;
    }
    
    // Convert GDI+ bitmap to HBITMAP
    Status status = gdiBitmap->GetHBITMAP(NULL, &hBitmap);
    delete gdiBitmap;
    
    if (status != Ok) {
        CS_LOG_ERROR("ScreenService", "Failed to convert GDI+ bitmap to HBITMAP: %s", filePath.c_str());
        return NULL;
    }
    
    return hBitmap;
}

ScreenRegion ScreenService::GetScreenBounds() {
    CS_LOG_INFO("ScreenService", "Getting screen bounds");
    
    int width = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);
    
    return ScreenRegion(0, 0, width, height);
}

std::vector<ScreenRegion> ScreenService::GetMonitorBounds() {
    CS_LOG_INFO("ScreenService", "Getting monitor bounds");
    
    std::vector<ScreenRegion> monitors;
    
    // Enumerate all monitors
    EnumDisplayMonitors(NULL, NULL, [](HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor, LPARAM dwData) -> BOOL {
        std::vector<ScreenRegion>* pMonitors = reinterpret_cast<std::vector<ScreenRegion>*>(dwData);
        
        ScreenRegion monitor;
        monitor.x = lprcMonitor->left;
        monitor.y = lprcMonitor->top;
        monitor.width = lprcMonitor->right - lprcMonitor->left;
        monitor.height = lprcMonitor->bottom - lprcMonitor->top;
        
        pMonitors->push_back(monitor);
        
        return TRUE; // Continue enumeration
    }, reinterpret_cast<LPARAM>(&monitors));
    
    return monitors;
}

} // namespace cs