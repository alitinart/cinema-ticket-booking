cmake_minimum_required(VERSION 3.10)
project(cinema-ticket-booking LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # ndihmon editorin (VS Code / CLion) te gjeje headers

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra)
endif()

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(cinema ${SOURCES})
target_include_directories(cinema PRIVATE ${CMAKE_SOURCE_DIR}/include)
