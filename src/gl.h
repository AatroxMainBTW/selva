#pragma once
// The only file that knows where the OpenGL functions come from.
// macOS gives them directly. Windows only gives the old ones,
// so glad asks the graphics card for the others.
#ifdef _WIN32
#include <glad/gl.h>
#endif
#include <GLFW/glfw3.h>

int load_gl(void); // call it once, after glfwMakeContextCurrent. 0 = it failed
