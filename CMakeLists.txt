cmake_minimum_required(VERSION 3.24)
project(triangle C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 REQUIRED)

add_executable(triangle src/main.c)
target_compile_options(triangle PRIVATE -Wall -Wextra -g)
target_compile_definitions(triangle PRIVATE GL_SILENCE_DEPRECATION GLFW_INCLUDE_GLCOREARB)
target_link_libraries(triangle PRIVATE glfw "-framework OpenGL")