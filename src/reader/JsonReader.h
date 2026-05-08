#pragma once
#include "json/JsonValue.h"
#include <string>

class JsonReader {
public:
    explicit JsonReader(const std::string& filePath);

    JsonValue load() const;
    bool      fileExists() const;

private:
    std::string filePath;
};
