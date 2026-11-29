cmake_minimum_required(VERSION 3.20)
project(focus_pet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(focus_pet
        src/core.cpp
        src/core.hpp
        "src/third party/json.hpp"
)

target_include_directories(focus_pet PRIVATE
        src
        "${CMAKE_SOURCE_DIR}/third party")