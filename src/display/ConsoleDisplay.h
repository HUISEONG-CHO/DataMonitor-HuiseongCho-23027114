#pragma once
#include "json/JsonValue.h"
#include <string>

class ConsoleDisplay {
public:
    void showRecords(const JsonValue& data) const;
    void showMessage(const std::string& message) const;
    void showError(const std::string& error) const;
};
