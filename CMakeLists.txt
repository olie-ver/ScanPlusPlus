cmake_minimum_required(VERSION 3.20)

project(
    scanpp
    VERSION 20.1.0
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Define the header-only library
add_library(scanpp INTERFACE)
add_library(scanpp::scanpp ALIAS scanpp)

# Include directories
target_include_directories(scanpp INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Require C++20
target_compile_features(scanpp INTERFACE cxx_std_20)

# Installation
install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    PATTERN ".DS_Store" EXCLUDE
)

# Install the library target
install(
    TARGETS scanpp
    EXPORT scanppTargets
)

# Export the library target
install(
    EXPORT scanppTargets
    FILE scanppTargets.cmake
    NAMESPACE scanpp::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/scanpp
)

# Generate package configuration
configure_package_config_file(
    cmake/scanppConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/scanppConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/scanpp
)

# Generate package version configuration
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/scanppConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# Install package configuration files
install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/scanppConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/scanppConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/scanpp
)
