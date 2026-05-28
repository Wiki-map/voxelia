cmake_minimum_required(VERSION 3.10.0)
project(voxelia VERSION 0.1.0 LANGUAGES C CXX)

file(GLOB_RECURSE MY_SOURCES_C CONFIG_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")

file(GLOB_RECURSE MY_SOURCES_CPP CONFIG_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(voxelia ${MY_SOURCES_C} ${MY_SOURCES_CPP})

target_include_directories(voxelia PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_compile_definitions(voxelia PUBLIC RESOURCE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/rez/")
target_compile_definitions(voxelia PUBLIC SHADER_PATH="${CMAKE_CURRENT_SOURCE_DIR}/shaders/")
