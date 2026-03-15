#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>

namespace cs {

enum class ThemeMode {
    Light,
    Dark,
    Custom
};

struct ThemeColors {
    D2D1_COLOR_F window_bg;
    D2D1_COLOR_F panel_bg;
    D2D1_COLOR_F text_primary;
    D2D1_COLOR_F text_secondary;
    D2D1_COLOR_F border;
    D2D1_COLOR_F accent;
    D2D1_COLOR_F button_normal;
    D2D1_COLOR_F button_hover;
    D2D1_COLOR_F button_pressed;
};

class Theme {
public:
    static Theme& Instance();
    
    void SetTheme(ThemeMode mode);
    ThemeMode GetThemeMode() const;
    
    const ThemeColors& GetColors() const;
    
    void SetCustomCSS(const std::wstring& css);
    std::wstring GetCustomCSS() const;
    
    bool IsDarkMode() const;
    
    void LoadFromConfig();
    void SaveToConfig();
    
private:
    Theme();
    ThemeMode current_mode_;
    ThemeColors colors_;
    std::wstring custom_css_;
    
    void ApplyLightTheme();
    void ApplyDarkTheme();
    void ApplyCustomTheme();
};

} // namespace cs