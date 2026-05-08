#include "JsonReader.h"
#include "json/json.h"
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

JsonReader::JsonReader(const std::string& filePath) : filePath(filePath) {}

JsonValue JsonReader::load() const {
    if (!fileExists())
        throw std::runtime_error("File not found: " + filePath);
    return Json::parseFile(filePath);
}

bool JsonReader::fileExists() const {
    return fs::exists(filePath);
}
