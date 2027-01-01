#ifdef _WIN32
#define GLAD_GL_IMPLEMENTATION // the code of glad goes here, and only here
#endif
#include "gl.h"

int load_gl(void)
{
#ifdef _WIN32
    return gladLoadGL(glfwGetProcAddress);
#else
    return 1; // nothing to load on macOS
#endif
}
