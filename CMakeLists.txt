cmake_minimum_required(VERSION 3.15)
project(DataMonitor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

set(JSON_SOURCES
    src/json/JsonValue.cpp
    src/json/JsonParser.cpp
    src/json/JsonSerializer.cpp
)

add_executable(DataMonitor
    src/main.cpp
    src/reader/JsonReader.cpp
    src/display/ConsoleDisplay.cpp
    ${JSON_SOURCES}
)
target_include_directories(DataMonitor PRIVATE src)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_subdirectory(tests)
