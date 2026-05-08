#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>
#include "reader/JsonReader.h"

namespace fs = std::filesystem;

class JsonReaderTest : public ::testing::Test {
protected:
    const std::string testFile = "test_reader_data.json";

    void SetUp() override {
        std::ofstream f(testFile);
        f << R"([{"id":1,"name":"Temp","value":36.5},{"id":2,"name":"Pressure","value":101.3}])";
    }
    void TearDown() override {
        if (fs::exists(testFile)) fs::remove(testFile);
    }
};

TEST_F(JsonReaderTest, LoadReturnsValidData) {
    JsonReader reader(testFile);
    JsonValue data = reader.load();

    EXPECT_TRUE(data.isArray());
    EXPECT_EQ(data.size(), 2u);
    EXPECT_EQ(data[0]["name"].asString(), "Temp");
    EXPECT_DOUBLE_EQ(data[1]["value"].asDouble(), 101.3);
}

TEST_F(JsonReaderTest, FileExistsReturnsTrueWhenExists) {
    JsonReader reader(testFile);
    EXPECT_TRUE(reader.fileExists());
}

TEST_F(JsonReaderTest, FileExistsReturnsFalseWhenMissing) {
    JsonReader reader("nonexistent.json");
    EXPECT_FALSE(reader.fileExists());
}

TEST_F(JsonReaderTest, LoadThrowsWhenFileMissing) {
    JsonReader reader("nonexistent.json");
    EXPECT_THROW(reader.load(), std::runtime_error);
}
