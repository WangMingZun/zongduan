#pragma once

#include <windows.h>
#include <string>
#include <memory>
#include <future>
#include <vector>
#undef future

namespace cs {

class OcrService {
public:
    enum class OcrEngineType {
        WindowsBuiltin,
        Tesseract,
        PaddleOcr
    };

    static OcrService& Instance();

    void SetPreferredEngine(OcrEngineType type);
    std::future<std::wstring> RecognizeRegion(HBITMAP bmp, RECT region, const std::wstring& lang = L"");
    std::future<std::wstring> RecognizeWithCoords(HBITMAP bmp, RECT region, const std::wstring& lang = L"");
    
    std::vector<std::wstring> GetSupportedLanguages() const;
    bool IsEngineAvailable(OcrEngineType type) const;

private:
    OcrService();
    ~OcrService();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs