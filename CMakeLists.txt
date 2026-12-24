# SPDX-License-Identifier: BSD-3-Clause
# Copyright (C) 2026 Timur Gabdrakhmanov

cmake_minimum_required(VERSION 3.15)

project(tul LANGUAGES CXX)

include(GNUInstallDirs)

add_library(tul INTERFACE)
add_library(tul::tul ALIAS tul)

target_compile_features(tul INTERFACE cxx_std_17)

target_include_directories(tul INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Install headers
install(
    DIRECTORY include/tul
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.hpp"
)

# Install CMake package configuration
install(TARGETS tul EXPORT tulTargets)

install(
    EXPORT tulTargets
    FILE tulConfig.cmake
    NAMESPACE tul::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/tul
)