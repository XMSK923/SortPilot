
cmake_minimum_required(VERSION 3.21)

project(SortPilot
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find Qt 6 Widgets
set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Enable Qt resource compilation
set(CMAKE_AUTORCC ON)

# Create the application
add_executable(SortPilot
    src/main.cpp
    src/ui/main_window.h
    src/ui/main_window.cpp
    resources/resources.qrc
)

# Link Qt Widgets
target_link_libraries(SortPilot
    PRIVATE Qt6::Widgets
)
