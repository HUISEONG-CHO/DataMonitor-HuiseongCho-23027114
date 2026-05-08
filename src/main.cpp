#include "reader/JsonReader.h"
#include "display/ConsoleDisplay.h"
#include <iostream>
#include <string>

int main() {
    const std::string dataFile = "records.json";
    JsonReader      reader(dataFile);
    ConsoleDisplay  display;

    display.showMessage("=== Data Monitor ===");
    display.showMessage("Commands: [r] Refresh  [q] Quit");
    display.showMessage("====================");

    std::string cmd;
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, cmd);
        if (!cmd.empty() && cmd.back() == '\r') cmd.pop_back();

        if (cmd == "q") {
            display.showMessage("Goodbye.");
            break;
        }

        if (cmd == "r") {
            if (!reader.fileExists()) {
                display.showError("File not found: " + dataFile);
                continue;
            }
            try {
                JsonValue data = reader.load();
                display.showRecords(data);
            } catch (const std::exception& e) {
                display.showError(e.what());
            }
            continue;
        }

        display.showMessage("Unknown command. Use [r] or [q].");
    }

    return 0;
}
