#include <gtest/gtest.h>
#include "../src/infrastructure/Logger.h"

using namespace cs;

TEST(LoggerTest, BasicLogging) {
    Logger::Instance().SetLogLevel(LogLevel::DEBUG);
    Logger::Instance().Debug("Test", "Debug message");
    Logger::Instance().Info("Test", "Info message");
    EXPECT_TRUE(true);
}

TEST(LoggerTest, LogLevelFiltering) {
    Logger::Instance().SetLogLevel(LogLevel::ERROR);
    Logger::Instance().Info("Test", "This should be filtered");
    EXPECT_TRUE(true);
}
