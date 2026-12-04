cmake_minimum_required(VERSION 4.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_MODULE_STD ON)

project(dsa-2026 LANGUAGES CXX)

add_library(project_warnings INTERFACE)
if(CMAKE_CXX_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$")
    target_compile_options(project_warnings INTERFACE -Wall -Wconversion -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(project_warnings INTERFACE /utf-8 /W4)
endif()

add_subdirectory(lab/lab_01)
add_subdirectory(lab/lab_02)
add_subdirectory(lab/lab_03)
