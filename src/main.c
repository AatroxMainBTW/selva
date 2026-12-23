#include <stdio.h>
#include <GLFW/glfw3.h>
int main(void)
{
    // Init glfw
    if (glfwInit() == 0)
    {
        fprintf(stderr, "Something went wrong when init glfw\n");
        return 1;
    }
    // setting open gl 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    // Creating a window
    GLFWwindow *window = glfwCreateWindow(800, 600, "Triangle", NULL, NULL);

    if (window == NULL)
    {
        fprintf(stderr, "Something went wrong when creating glfw window\n");
        return 1;
    }
    // Where i want to draw is basically what glfwMakeContextCurrent is
    glfwMakeContextCurrent(window);

    // the loop
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.1f, 0.2f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}