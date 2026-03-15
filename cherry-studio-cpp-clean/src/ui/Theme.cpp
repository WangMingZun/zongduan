#include "Theme.h"
#include "infrastructure/Logger.h"
#include "infrastructure/Config.h"

namespace cs {

Theme::Theme() : current_mode_(ThemeMode::Light) {
    ApplyLightTheme();
}

Theme& Theme::Instance() {
    static Theme instance;
    return instance;
}

void Theme::SetTheme(ThemeMode mode) {
    current_mode_ = mode;
    
    switch (mode) {
        case ThemeMode::Light:
            ApplyLightTheme();
            break;
        case ThemeMode::Dark:
            ApplyDarkTheme();
            break;
        case ThemeMode::Custom:
            ApplyCustomTheme();
            break;
    }
}

ThemeMode Theme::GetThemeMode() const {
    return current_mode_;
}

const ThemeColors& Theme::GetColors() const {
    return colors_;
}

void Theme::SetCustomCSS(const std::wstring& css) {
    custom_css_ = css;
    if (current_mode_ == ThemeMode::Custom) {
        ApplyCustomTheme();
    }
}

std::wstring Theme::GetCustomCSS() const {
    return custom_css_;
}

bool Theme::IsDarkMode() const {
    return current_mode_ == ThemeMode::Dark;
}

void Theme::LoadFromConfig() {
    // Load theme from config
    auto& config = Config::Instance();
    std::string themeStr = config.Get<std::string>("ui.theme", "light");
    
    if (themeStr == "dark") {
        SetTheme(ThemeMode::Dark);
    } else if (themeStr == "custom") {
        SetTheme(ThemeMode::Custom);
        custom_css_ = config.Get<std::string>("ui.custom_css", "").c_str();
    } else {
        SetTheme(ThemeMode::Light);
    }
    
    CS_LOG_INFO("Theme", "Theme loaded from config: %s", themeStr.c_str());
}

void Theme::SaveToConfig() {
    // Save theme to config
    auto& config = Config::Instance();
    std::string themeStr;
    
    switch (current_mode_) {
        case ThemeMode::Light:
            themeStr = "light";
            break;
        case ThemeMode::Dark:
            themeStr = "dark";
            break;
        case ThemeMode::Custom:
            themeStr = "custom";
            break;
    }
    
    config.Set("ui.theme", themeStr);
    if (current_mode_ == ThemeMode::Custom) {
        config.Set("ui.custom_css", std::string(custom_css_.begin(), custom_css_.end()));
    }
    
    CS_LOG_INFO("Theme", "Theme saved to config: %s", themeStr.c_str());
}

void Theme::ApplyLightTheme() {
    colors_.window_bg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);  // White
    colors_.panel_bg = D2D1::ColorF(0.97f, 0.97f, 0.97f, 1.0f); // Light gray
    colors_.text_primary = D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f); // Black
    colors_.text_secondary = D2D1::ColorF(0.4f, 0.4f, 0.4f, 1.0f); // Gray
    colors_.border = D2D1::ColorF(0.8f, 0.8f, 0.8f, 1.0f); // Light gray border
    colors_.accent = D2D1::ColorF(0.2f, 0.4f, 0.8f, 1.0f); // Blue accent
    colors_.button_normal = D2D1::ColorF(0.85f, 0.85f, 0.85f, 1.0f);
    colors_.button_hover = D2D1::ColorF(0.75f, 0.75f, 0.75f, 1.0f);
    colors_.button_pressed = D2D1::ColorF(0.65f, 0.65f, 0.65f, 1.0f);
    
    CS_LOG_INFO("Theme", "Light theme applied");
}

void Theme::ApplyDarkTheme() {
    colors_.window_bg = D2D1::ColorF(0.1f, 0.1f, 0.1f, 1.0f);  // Dark background
    colors_.panel_bg = D2D1::ColorF(0.15f, 0.15f, 0.15f, 1.0f); // Dark panel
    colors_.text_primary = D2D1::ColorF(0.95f, 0.95f, 0.95f, 1.0f); // Light text
    colors_.text_secondary = D2D1::ColorF(0.7f, 0.7f, 0.7f, 1.0f); // Light gray text
    colors_.border = D2D1::ColorF(0.3f, 0.3f, 0.3f, 1.0f); // Dark gray border
    colors_.accent = D2D1::ColorF(0.3f, 0.5f, 0.9f, 1.0f); // Light blue accent
    colors_.button_normal = D2D1::ColorF(0.25f, 0.25f, 0.25f, 1.0f);
    colors_.button_hover = D2D1::ColorF(0.35f, 0.35f, 0.35f, 1.0f);
    colors_.button_pressed = D2D1::ColorF(0.45f, 0.45f, 0.45f, 1.0f);
    
    CS_LOG_INFO("Theme", "Dark theme applied");
}

void Theme::ApplyCustomTheme() {
    // For now, just use dark theme as base for custom
    // In a real implementation, we would parse the CSS and apply colors
    ApplyDarkTheme();
    
    CS_LOG_INFO("Theme", "Custom theme applied");
}

} // namespace cs