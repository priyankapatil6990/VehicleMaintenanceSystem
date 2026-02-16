# CMakeLists.txt for Vehicle Maintenance Reminder System
# Minimum CMake version required
cmake_minimum_required(VERSION 3.10)

# Project name and version
project(VehicleMaintenanceSystem
    VERSION 1.0.0
    DESCRIPTION "A comprehensive vehicle maintenance tracking and reminder system"
    LANGUAGES CXX
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files - Data Models
set(DATA_MODEL_SOURCES
    src/Date.cpp
    src/Vehicle.cpp
    src/MaintenanceType.cpp
    src/MaintenanceSchedule.cpp
    src/ServiceRecord.cpp
    src/Reminder.cpp
)

# Source files - Business Logic
set(BUSINESS_LOGIC_SOURCES
    src/DateCalculator.cpp
    src/InputValidator.cpp
    src/VehicleManager.cpp
    src/MaintenanceManager.cpp
    src/ReminderManager.cpp
    src/ReportGenerator.cpp
)

# Source files - Persistence
set(PERSISTENCE_SOURCES
    src/FileManager.cpp
    src/DataParser.cpp
    src/DataValidator.cpp
)

# Source files - Presentation
set(PRESENTATION_SOURCES
    src/UIManager.cpp
    src/Menu.cpp
)

# Source files - Application
set(APPLICATION_SOURCES
    src/Application.cpp
    src/main.cpp
)

# Combine all source files
set(ALL_SOURCES
    ${DATA_MODEL_SOURCES}
    ${BUSINESS_LOGIC_SOURCES}
    ${PERSISTENCE_SOURCES}
    ${PRESENTATION_SOURCES}
    ${APPLICATION_SOURCES}
)

# Header files (for IDE integration)
set(HEADER_FILES
    include/Enums.h
    include/Date.h
    include/Vehicle.h
    include/MaintenanceType.h
    include/MaintenanceSchedule.h
    include/ServiceRecord.h
    include/Reminder.h
    include/DateCalculator.h
    include/InputValidator.h
    include/VehicleManager.h
    include/MaintenanceManager.h
    include/ReminderManager.h
    include/ReportGenerator.h
    include/FileManager.h
    include/DataParser.h
    include/DataValidator.h
    include/UIManager.h
    include/Menu.h
    include/Application.h
)

# Create executable
add_executable(${PROJECT_NAME} ${ALL_SOURCES} ${HEADER_FILES})

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Create data directories post-build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/bin/data
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/bin/backups
    COMMENT "Creating data and backup directories"
)

# Installation rules
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

install(DIRECTORY DESTINATION data)
install(DIRECTORY DESTINATION backups)

# Print configuration summary
message(STATUS "")
message(STATUS "=== Vehicle Maintenance System Configuration ===")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Install Prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "")

# Optional: Enable testing
option(BUILD_TESTS "Build unit tests" OFF)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
