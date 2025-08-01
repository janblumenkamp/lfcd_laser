cmake_minimum_required(VERSION 3.12)
project(lfcd_lidar VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type to Release if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -Wall")

# Find required packages
find_package(Boost REQUIRED COMPONENTS system)
find_package(Threads REQUIRED)

# Include directories
include_directories(include)

# Create library target (static only)
add_library(lfcd_lidar STATIC src/lfcd_laser.cpp)

# Set library properties
set_target_properties(lfcd_lidar PROPERTIES
        OUTPUT_NAME "lfcd_lidar"
        VERSION ${PROJECT_VERSION}
        )

# Link libraries to target
target_link_libraries(lfcd_lidar
        PUBLIC
        Boost::system
        Threads::Threads
        )

# Set target include directories
target_include_directories(lfcd_lidar
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        )

# Create alias target for easier usage
add_library(lfcd_lidar::lfcd_lidar ALIAS lfcd_lidar)

# Create example executable
add_executable(lidar_reader examples/lidar_reader.cpp)
target_link_libraries(lidar_reader PRIVATE lfcd_lidar)

# Set executable properties
set_target_properties(lidar_reader PROPERTIES
        OUTPUT_NAME "lidar_reader"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples"
        )

# Installation
include(GNUInstallDirs)

# Install library target
install(TARGETS lfcd_lidar
        EXPORT lfcd_lidar_targets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        )

# Optionally install example (commented out by default)
# install(TARGETS lidar_reader
#     RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
# )

# Install headers
install(DIRECTORY include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILES_MATCHING PATTERN "*.hpp"
        )

# Export targets
install(EXPORT lfcd_lidar_targets
        FILE lfcd_lidar-targets.cmake
        NAMESPACE lfcd_lidar::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lfcd_lidar
        )

# Create and install package config files
include(CMakePackageConfigHelpers)

configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/lfcd_lidar-config.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/lfcd_lidar-config.cmake"
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lfcd_lidar
)

write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/lfcd_lidar-config-version.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)

install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/lfcd_lidar-config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/lfcd_lidar-config-version.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lfcd_lidar
        )

# Export targets for build tree usage
export(EXPORT lfcd_lidar_targets
        FILE "${CMAKE_CURRENT_BINARY_DIR}/lfcd_lidar-targets.cmake"
        NAMESPACE lfcd_lidar::
        )

# Register package in user package registry
export(PACKAGE lfcd_lidar)

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Boost version: ${Boost_VERSION}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
