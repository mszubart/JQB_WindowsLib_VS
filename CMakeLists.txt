# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 JAQUBA (https://github.com/JAQUBA)
# Part of JQB_WindowsLib — https://github.com/JAQUBA/JQB_WindowsLib

cmake_minimum_required(VERSION 3.20)

# ── vcpkg toolchain (must be set before project()) ──────────────────────────
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(VCPKG_ROOT "D:/Cpp/CzytaczkaKTBCM_v8/vcpkg"
        CACHE PATH "Path to vcpkg installation")
    set(CMAKE_TOOLCHAIN_FILE "${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "vcpkg toolchain file")
endif()

project(JQBWindowsLib
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "C++ library for building native Windows desktop applications with WinAPI"
)

# ── Platform guard ──────────────────────────────────────────────────────────
if(NOT WIN32)
    message(FATAL_ERROR "JQBWindowsLib targets Windows only.")
endif()
if(NOT MSVC)
    message(FATAL_ERROR "JQBWindowsLib CMake build targets MSVC only. Use PlatformIO for MinGW.")
endif()

# ── Options ─────────────────────────────────────────────────────────────────
option(BUILD_SHARED_LIBS "Build JQBWindowsLib as a shared library (DLL)" OFF)
option(JQB_BUILD_EXAMPLES "Build the example applications" OFF)

# ── C++ standard ────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── CRT linkage ─────────────────────────────────────────────────────────────
# Static lib → static CRT (/MT); DLL → dynamic CRT (/MD)
if(BUILD_SHARED_LIBS)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
else()
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# ── Source files ────────────────────────────────────────────────────────────
set(JQB_SOURCES
    # Core
    src/Core.cpp

    # IO
    src/IO/Audio/AudioEngine.cpp
    src/IO/Audio/WaveGen.cpp
    src/IO/BLE/BLE.cpp
    src/IO/HID/HID.cpp
    src/IO/Serial/Serial.cpp

    # UI
    src/UI/Button/Button.cpp
    src/UI/CanvasWindow/CanvasWindow.cpp
    src/UI/Chart/Chart.cpp
    src/UI/CheckBox/CheckBox.cpp
    src/UI/ImageView/ImageView.cpp
    src/UI/InputField/InputField.cpp
    src/UI/KeyCapture/KeyCapture.cpp
    src/UI/Label/Label.cpp
    src/UI/LogWindow/LogWindow.cpp
    src/UI/MenuBar/MenuBar.cpp
    src/UI/OverlayWindow/OverlayWindow.cpp
    src/UI/ProgressBar/ProgressBar.cpp
    src/UI/Select/Select.cpp
    src/UI/SimpleWindow/SimpleWindow.cpp
    src/UI/TabControl/TabControl.cpp
    src/UI/TextArea/TextArea.cpp
    src/UI/TrayIcon/TrayIcon.cpp
    src/UI/ValueDisplay/ValueDisplay.cpp

    # Util
    src/Util/ConfigManager.cpp
    src/Util/DataLogger.cpp
    src/Util/HotkeyManager.cpp
    src/Util/StringUtils.cpp
)

# ── Library target ──────────────────────────────────────────────────────────
add_library(JQBWindowsLib ${JQB_SOURCES})
add_library(JQBWindowsLib::JQBWindowsLib ALIAS JQBWindowsLib)

target_include_directories(JQBWindowsLib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
)

# ── Compile definitions ────────────────────────────────────────────────────
target_compile_definitions(JQBWindowsLib
    PUBLIC
        UNICODE
        _UNICODE
        NOMINMAX
    PRIVATE
        _WIN32_WINNT=0x0601
        _WIN32_IE=0x0600
)

if(BUILD_SHARED_LIBS)
    target_compile_definitions(JQBWindowsLib
        PUBLIC  JQB_WINDOWSLIB_SHARED
        PRIVATE JQB_WINDOWSLIB_EXPORTS
    )
    set_target_properties(JQBWindowsLib PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS ON
    )
endif()

# ── Compile options (MSVC) ──────────────────────────────────────────────────
target_compile_options(JQBWindowsLib PRIVATE
    /W4          # Warning level 4
    /utf-8       # Source and execution charset UTF-8
    /Zc:__cplusplus  # Report correct __cplusplus value
)

# ── Link system libraries ──────────────────────────────────────────────────
# Only statically-linked libs. Dynamic DLLs (hid.dll, setupapi.dll,
# BluetoothApis.dll, gdiplus.dll, shlwapi.dll, uxtheme.dll) are loaded
# at runtime via LoadLibrary/GetProcAddress — no link-time dependency.
target_link_libraries(JQBWindowsLib
    PRIVATE
        gdi32
        comctl32
        comdlg32
        winmm
        ole32
        shell32
)

# ── Examples ────────────────────────────────────────────────────────────────
if(JQB_BUILD_EXAMPLES)
    add_subdirectory(examples/cmake_hello)
endif()

# ── Install & Export ────────────────────────────────────────────────────────
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS JQBWindowsLib
    EXPORT JQBWindowsLibTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Install headers preserving directory structure
install(DIRECTORY src/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

install(EXPORT JQBWindowsLibTargets
    FILE JQBWindowsLibTargets.cmake
    NAMESPACE JQBWindowsLib::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/JQBWindowsLib
)

configure_package_config_file(
    cmake/JQBWindowsLibConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/JQBWindowsLibConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/JQBWindowsLib
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/JQBWindowsLibConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/JQBWindowsLibConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/JQBWindowsLibConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/JQBWindowsLib
)
