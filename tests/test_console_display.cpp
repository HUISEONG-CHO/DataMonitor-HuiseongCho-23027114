#include <gtest/gtest.h>
#include "display/ConsoleDisplay.h"

class ConsoleDisplayTest : public ::testing::Test {
protected:
    ConsoleDisplay display;
};

TEST_F(ConsoleDisplayTest, ShowRecordsContainsFields) {
    JsonValue arr = JsonValue::makeArray();
    JsonValue obj = JsonValue::makeObject();
    obj["id"]    = JsonValue(1.0);
    obj["name"]  = JsonValue(std::string("Temperature"));
    obj["value"] = JsonValue(36.5);
    arr.push(obj);

    testing::internal::CaptureStdout();
    display.showRecords(arr);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_NE(out.find("Temperature"), std::string::npos);
    EXPECT_NE(out.find("36.5"),        std::string::npos);
}

TEST_F(ConsoleDisplayTest, ShowMessageContainsText) {
    testing::internal::CaptureStdout();
    display.showMessage("Hello Monitor");
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_NE(out.find("Hello Monitor"), std::string::npos);
}

TEST_F(ConsoleDisplayTest, ShowErrorContainsText) {
    testing::internal::CaptureStdout();
    display.showError("File not found");
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_NE(out.find("File not found"), std::string::npos);
}

TEST_F(ConsoleDisplayTest, ShowEmptyArrayPrintsEmpty) {
    JsonValue arr = JsonValue::makeArray();

    testing::internal::CaptureStdout();
    display.showRecords(arr);
    std::string out = testing::internal::GetCapturedStdout();

    EXPECT_FALSE(out.empty());
}
