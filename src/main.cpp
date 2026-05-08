#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include "reader/JsonReader.h"
#include "display/ConsoleDisplay.h"
#include <iostream>
#include <string>

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    const std::string dataFile = "records.json";
    JsonReader      reader(dataFile);
    ConsoleDisplay  display;

    display.showMessage("=== Data Monitor ===");
    display.showMessage("  1. 새로고침 (r / refresh)");
    display.showMessage("  0. 종료     (q / quit)");
    display.showMessage("====================");

    std::string cmd;
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, cmd);
        if (!cmd.empty() && cmd.back() == '\r') cmd.pop_back();

        if (cmd == "0" || cmd == "q" || cmd == "quit" || cmd == "종료") {
            display.showMessage("종료합니다.");
            break;
        }

        if (cmd == "1" || cmd == "r" || cmd == "refresh" || cmd == "새로고침") {
            if (!reader.fileExists()) {
                display.showError("파일을 찾을 수 없습니다: " + dataFile);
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

        display.showMessage("잘못된 입력입니다. 1(새로고침) 또는 0(종료)을 입력하세요.");
    }

    return 0;
}
