cmake_minimum_required(VERSION 3.21)

project(SortPilot
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

add_executable(SortPilot
    # Application
    src/main.cpp
    src/app/application.h
    src/app/application.cpp

    # Main window
    src/ui/main_window.h
    src/ui/main_window.cpp

    # UI pages
    src/ui/pages/main_menu_page.h
    src/ui/pages/main_menu_page.cpp
    src/ui/pages/organization_page.h
    src/ui/pages/organization_page.cpp
    src/ui/pages/rules_page.h
    src/ui/pages/rules_page.cpp
    src/ui/pages/settings_page.h
    src/ui/pages/settings_page.cpp
    src/ui/pages/history_page.h
    src/ui/pages/history_page.cpp

    # UI widgets
    src/ui/widgets/file_table_view.h
    src/ui/widgets/file_table_view.cpp
    src/ui/widgets/folder_tree_view.h
    src/ui/widgets/folder_tree_view.cpp

    # Models
    src/models/file_info.h
    src/models/monitored_folder.h
    src/models/operation_record.h
    src/models/organization_plan.h
    src/models/organization_profile.h
    src/models/organization_rule.h
    src/models/pending_file_suggestion.h
    src/models/planned_operation.h

    # File scanner
    src/core/scanner/file_scanner.h
    src/core/scanner/file_scanner.cpp
    src/core/scanner/scan_worker.h
    src/core/scanner/scan_worker.cpp

    # Rules engine
    src/core/rules/extension_rules.h
    src/core/rules/extension_rules.cpp
    src/core/rules/rules_engine.h
    src/core/rules/rules_engine.cpp

    # Relationship detection
    src/core/grouping/relationship_detector.h
    src/core/grouping/relationship_detector.cpp

    # Organization planner
    src/core/planner/organization_planner.h
    src/core/planner/organization_planner.cpp

    # Filesystem operations
    src/filesystem/folder_scope_manager.h
    src/filesystem/folder_scope_manager.cpp
    src/filesystem/file_operation_executor.h
    src/filesystem/file_operation_executor.cpp
    src/filesystem/conflict_manager.h
    src/filesystem/conflict_manager.cpp

    # Database
    src/database/database_manager.h
    src/database/database_manager.cpp

    # Profiles
    src/profiles/profile_repository.h
    src/profiles/profile_repository.cpp
    src/profiles/profile_service.h
    src/profiles/profile_service.cpp

    # Monitoring
    src/monitoring/folder_monitor.h
    src/monitoring/folder_monitor.cpp
    src/monitoring/monitoring_service.h
    src/monitoring/monitoring_service.cpp

    # Settings
    src/settings/settings_manager.h
    src/settings/settings_manager.cpp

    # Resources
    resources/resources.qrc
    
    src/profiles/built_in_profiles.h
    src/profiles/built_in_profiles.cpp
    src/ui/widgets/preset_dialog.h
    src/ui/widgets/preset_dialog.cpp
    src/ui/widgets/rule_dialog.h
    src/ui/widgets/rule_dialog.cpp
    src/ui/widgets/delete_confirmation_dialog.h
    src/ui/widgets/delete_confirmation_dialog.cpp
)

target_include_directories(SortPilot
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SortPilot
    PRIVATE 
        Qt6::Widgets
        Qt6::Sql
)