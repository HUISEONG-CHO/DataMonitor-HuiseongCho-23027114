#include "ConsoleDisplay.h"
#include <iostream>

void ConsoleDisplay::showRecords(const JsonValue& data) const {
    std::cout << "=== Records ===\n";
    if (!data.isArray() || data.size() == 0) {
        std::cout << "  (empty)\n";
        std::cout << "===============\n";
        return;
    }
    for (size_t i = 0; i < data.size(); ++i) {
        const JsonValue& obj = data[i];
        std::cout << "  ID="    << static_cast<int>(obj["id"].asDouble())
                  << " | Name=" << obj["name"].asString()
                  << " | Value=" << obj["value"].asDouble()
                  << "\n";
    }
    std::cout << "===============\n";
}

void ConsoleDisplay::showMessage(const std::string& message) const {
    std::cout << message << "\n";
}

void ConsoleDisplay::showError(const std::string& error) const {
    std::cout << "[ERROR] " << error << "\n";
}
