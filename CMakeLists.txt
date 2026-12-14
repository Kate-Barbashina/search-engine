cmake_minimum_required(VERSION 3.14)
project(search_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   

add_library(searcheng src/document.cpp)
target_compile_options(searcheng PRIVATE -Wall -Wextra)
target_include_directories(searcheng PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(apps) 