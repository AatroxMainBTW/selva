cmake_minimum_required(VERSION 3.24)
project(triangle C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 REQUIRED)

add_executable(triangle src/main.c
                        src/maths.h
                        src/maths.c
                        src/shader.h
                        src/shader.c
                        src/texture.c
                        src/texture.h
                        src/mesh.c
                        src/mesh.h
                        src/model.h
                        src/model.c
                        src/entity.h
                        src/entity.c)
target_compile_options(triangle PRIVATE -Wall -Wextra -g)
target_compile_definitions(triangle PRIVATE GL_SILENCE_DEPRECATION GLFW_INCLUDE_GLCOREARB)
target_link_libraries(triangle PRIVATE glfw "-framework OpenGL")