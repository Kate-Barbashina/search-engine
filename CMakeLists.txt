cmake_minimum_required(VERSION 3.14)
project(search_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   

add_library(searcheng
    src/document.cpp
    src/formats.cpp
    src/json_reader.cpp
    src/csv_reader.cpp
    src/xlsx_reader.cpp
    src/tokenizer.cpp
    src/relevancy_search.cpp
    src/spellchecker.cpp
    src/print_outs.cpp)
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)
target_link_libraries(searcheng PRIVATE nlohmann_json::nlohmann_json)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
FetchContent_Declare(OpenXLSX GIT_REPOSITORY https://github.com/troldal/OpenXLSX.git GIT_SHALLOW TRUE)
set(OPENXLSX_CREATE_DOCS    OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_SAMPLES  OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(OpenXLSX)
target_link_libraries(searcheng PRIVATE OpenXLSX::OpenXLSX)
FetchContent_Declare(rapidfuzz GIT_REPOSITORY https://github.com/rapidfuzz/rapidfuzz-cpp.git GIT_TAG main GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(rapidfuzz)
target_link_libraries(searcheng PRIVATE rapidfuzz::rapidfuzz)
target_compile_options(searcheng PRIVATE -Wall -Wextra)
target_include_directories(searcheng PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(apps) 
enable_testing()
add_subdirectory(tests)