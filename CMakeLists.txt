cmake_minimum_required(VERSION 3.24)
project(triangle C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# macOS: GLFW comes from Homebrew. Windows: CMake downloads it the first time.
if(WIN32)
    include(FetchContent)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(glfw
        URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(glfw)
else()
    find_package(glfw3 REQUIRED)
endif()

add_executable(triangle src/main.c
                        src/gl.h
                        src/gl.c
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

if(MSVC)
    target_compile_options(triangle PRIVATE /W3)
    target_compile_definitions(triangle PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(triangle PRIVATE -Wall -Wextra -g)
endif()

if(WIN32)
    # glad is already inside GLFW, in the folder deps
    target_include_directories(triangle PRIVATE ${glfw_SOURCE_DIR}/deps)
    target_compile_definitions(triangle PRIVATE GLFW_INCLUDE_NONE)
    target_link_libraries(triangle PRIVATE glfw)
else()
    target_compile_definitions(triangle PRIVATE GL_SILENCE_DEPRECATION GLFW_INCLUDE_GLCOREARB)
    target_link_libraries(triangle PRIVATE glfw "-framework OpenGL")
endif()
