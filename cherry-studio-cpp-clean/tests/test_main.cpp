#include "gtest/gtest.h"
#include "infrastructure/Logger.h"
#include "infrastructure/Config.h"
#include "ui/Theme.h"

// Basic unit tests for Cherry Studio C++
namespace {

class CherryStudioTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize minimal infrastructure for tests
        cs::Config::Instance().Initialize();
    }

    void TearDown() override {
        // Cleanup if needed
    }
};

// Test basic infrastructure initialization
TEST_F(CherryStudioTest, LoggerInitialization) {
    EXPECT_NO_THROW({
        cs::Logger::Instance().SetLogLevel(cs::LogLevel::DEBUG);
    });
}

TEST_F(CherryStudioTest, ThemeInitialization) {
    EXPECT_NO_THROW({
        cs::Theme& theme = cs::Theme::Instance();
        theme.SetTheme(cs::ThemeMode::Light);
        EXPECT_EQ(theme.GetThemeMode(), cs::ThemeMode::Light);
    });
}

TEST_F(CherryStudioTest, ConfigOperations) {
    auto& config = cs::Config::Instance();
    
    // Test setting and getting a value
    config.Set("test.key", "test_value");
    std::string value = config.Get<std::string>("test.key", "");
    
    EXPECT_EQ(value, "test_value");
}

} // namespace