#pragma once

#include <string>
#include <memory>
#include <functional>
#undef function

namespace cs { class UIControl; }

namespace cs {

class SettingsView {
public:
    static SettingsView& Instance();
    
    bool Initialize();
    void Render();
    void Update(float deltaTime);
    
    void SetVisible(bool visible);
    bool IsVisible() const;
    
    void Show();
    void Hide();
    
    ~SettingsView();

private:
    SettingsView();
    bool visible_;
    
    std::unique_ptr<UIControl> mainContainer_;
    
    void CreateUI();
    void UpdateLayout();
    void SaveSettings();
    void LoadSettings();
};

} // namespace cs