cmake_minimum_required(VERSION 3.20)
project(JQBHelloWindow LANGUAGES CXX)

# When used via add_subdirectory from the library tree
if(NOT TARGET JQBWindowsLib::JQBWindowsLib)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../.. ${CMAKE_CURRENT_BINARY_DIR}/JQBWindowsLib)
endif()

add_executable(JQBHelloWindow WIN32 main.cpp)

target_link_libraries(JQBHelloWindow PRIVATE JQBWindowsLib::JQBWindowsLib)

# wWinMain (Unicode) entry point is provided by the library in Core.cpp.
# Tell the MSVC linker to use the Unicode entry point.
target_link_options(JQBHelloWindow PRIVATE /ENTRY:wWinMainCRTStartup)
