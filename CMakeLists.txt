cmake_minimum_required(VERSION 3.21)

project(SortPilot
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTORCC ON)

add_executable(SortPilot
    src/main.cpp

    src/ui/main_window.h
    src/ui/main_window.cpp

    src/ui/pages/main_menu_page.h
    src/ui/pages/main_menu_page.cpp

    src/ui/pages/organization_page.h
    src/ui/pages/organization_page.cpp

    resources/resources.qrc

    src/models/file_info.h
    src/core/scanner/file_scanner.h
    src/core/scanner/file_scanner.cpp
)

target_include_directories(SortPilot
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SortPilot
    PRIVATE Qt6::Widgets
)