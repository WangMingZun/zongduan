#include "OcrService.h"
#include "infrastructure/Logger.h"

namespace cs {

class OcrService::Impl {
public:
    OcrEngineType preferredEngine = OcrEngineType::WindowsBuiltin;
};

OcrService::OcrService() : pimpl_(std::make_unique<Impl>()) {}

OcrService::~OcrService() {}

OcrService& OcrService::Instance() {
    static OcrService instance;
    return instance;
}

void OcrService::SetPreferredEngine(OcrEngineType type) {
    pimpl_->preferredEngine = type;
    CS_LOG_INFO("OcrService", "Set preferred engine to %d", static_cast<int>(type));
}

std::future<std::wstring> OcrService::RecognizeRegion(HBITMAP bmp, RECT region, const std::wstring& lang) {
    return std::async(std::launch::async, [bmp, region, lang]() -> std::wstring {
        // In a real implementation, this would perform OCR on the specified region
        CS_LOG_INFO("OcrService", "Performing OCR on region (%d, %d, %d, %d)", 
                   region.left, region.top, region.right, region.bottom);
        return L"Sample OCR result"; // Placeholder result
    });
}

std::future<std::wstring> OcrService::RecognizeWithCoords(HBITMAP bmp, RECT region, const std::wstring& lang) {
    return std::async(std::launch::async, [bmp, region, lang]() -> std::wstring {
        // In a real implementation, this would perform OCR and return coordinates
        CS_LOG_INFO("OcrService", "Performing OCR with coordinates on region (%d, %d, %d, %d)", 
                   region.left, region.top, region.right, region.bottom);
        return L"Sample OCR result with coordinates"; // Placeholder result
    });
}

std::vector<std::wstring> OcrService::GetSupportedLanguages() const {
    // In a real implementation, this would return actual supported languages
    return {L"en", L"zh", L"ja", L"ko", L"fr", L"de", L"es"}; // Placeholder
}

bool OcrService::IsEngineAvailable(OcrEngineType type) const {
    // In a real implementation, this would check if the specific engine is available
    return true; // Placeholder
}

} // namespace cs