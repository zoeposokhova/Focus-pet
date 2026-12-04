cmake_minimum_required(VERSION 3.20)
project(focus_pet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(focus_pet
        src/core.cpp
        src/core.hpp
        "src/third party/json.hpp"
        src/main.cpp
        src/mainwindow.hpp
        src/mainwindow.cpp
)

target_include_directories(focus_pet PRIVATE
        src
        "${CMAKE_SOURCE_DIR}/third party"
)

target_link_libraries(focus_pet PRIVATE Qt6::Widgets)

qt_add_resources(focus_pet "app_assets"
        PREFIX "/"
        FILES
        src/assets/bg.png
        src/assets/fredoka-one.one-regular.ttf
)