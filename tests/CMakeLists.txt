add_executable(DataMonitor_Tests
    test_placeholder.cpp
    test_json_reader.cpp
    test_console_display.cpp
    ${CMAKE_SOURCE_DIR}/src/json/JsonValue.cpp
    ${CMAKE_SOURCE_DIR}/src/json/JsonParser.cpp
    ${CMAKE_SOURCE_DIR}/src/json/JsonSerializer.cpp
    ${CMAKE_SOURCE_DIR}/src/reader/JsonReader.cpp
    ${CMAKE_SOURCE_DIR}/src/display/ConsoleDisplay.cpp
)
target_include_directories(DataMonitor_Tests PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(DataMonitor_Tests GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(DataMonitor_Tests)
