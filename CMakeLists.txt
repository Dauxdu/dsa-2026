cmake_minimum_required(VERSION 4.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_MODULE_STD ON)

project(dsa-2026 LANGUAGES CXX)

if(CMAKE_CXX_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$")
    add_compile_options(-Wall -Wconversion -Wextra -Wpedantic)
elseif(MSVC)
    add_compile_options(/utf-8 /W4)
endif()

add_subdirectory(lab/lab_01)
add_subdirectory(lab/lab_02)
add_subdirectory(lab/lab_03)
