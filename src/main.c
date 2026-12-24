#include <stdio.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static unsigned int compile_shader(GLenum type, const char *source);
static unsigned int load_texture(const char *path);
static const char *vertex_source =
    "#version 330 core\n"
    "layout (location = 0) in vec3 position;\n"
    "layout (location = 1) in vec3 corner_color;\n" // under the location = 0 line
    "layout (location = 2) in vec2 texture_s;\n"
    "out vec3 my_color;\n" // just below
    "out vec2 my_texture;\n"
    "void main() {\n"
    "    gl_Position = vec4(position, 1.0);\n"
    "    my_color = corner_color;\n" // inside main, under gl_Position
    "    my_texture = texture_s;\n"
    "}\n";

static const char *fragment_source =
    "#version 330 core\n"
    "out vec4 color;\n"
    "in vec3 my_color;\n"
    "in vec2 my_texture;\n"
    "uniform sampler2D image;\n"
    "void main() {\n"
    "   vec4 image_col = texture(image, my_texture);\n"
    "    color = vec4(my_color, 1.0) * image_col;\n"

    "}\n";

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
    GLFWwindow *window = glfwCreateWindow(600, 600, "Triangle", NULL, NULL);

    if (window == NULL)
    {
        fprintf(stderr, "Something went wrong when creating glfw window\n");
        return 1;
    }
    // Where i want to draw is basically what glfwMakeContextCurrent is
    glfwMakeContextCurrent(window);
    unsigned int texture = load_texture("../assets/sample_image.jpeg");
    if (texture == 0)
    {
        return 1;
    }
    unsigned int vbo = 0;
    unsigned int vao = 0;

    // U : LEFT 0 -> RIGHT 1 V: BOTTOM 0 -> TOP 1
    float vertices[] = {
        -0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // top left //last u,v for texturing
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, // bottom left
        0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // top right
        0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // top right 2nd
        0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f  // bottom left 2nd
    };

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    // give me a buffer
    glGenBuffers(1, &vbo);

    // Where im working on
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // And we copy the (6rows * 8 floats* 4 byte per float)bytes from vertices to the gpu
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    /*
        0	this is information number 0: the position
        3	each point has 3 numbers
        GL_FLOAT	they're floats
        GL_FALSE	don't change the values
        3 * sizeof(float)	jump 12 bytes to get to the next point
        (void *)0	the first one starts at byte 0
    */
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int vertex = compile_shader(GL_VERTEX_SHADER, vertex_source);
    unsigned int fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_source);
    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    int ok;
    char log[512];
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    glGetProgramInfoLog(program, 512, NULL, log);
    if (ok == 0)
    {
        fprintf(stderr, "%s", log);
    }
    // the loop
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.211f, 0.211f, 0.211f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);            // with these shaders
        glBindVertexArray(vao);           // and these points
        glDrawArrays(GL_TRIANGLES, 0, 6); // draw!
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}

static unsigned int compile_shader(GLenum type, const char *source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    int ok = 0;
    char log[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    glGetShaderInfoLog(shader, 512, NULL, log);
    if (ok == 0)
    {
        fprintf(stderr, "%s", log);
    }
    return shader;
}

static unsigned int load_texture(const char *path)
{
    // Textures
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned int texture = 0;

    stbi_set_flip_vertically_on_load(1);
    // gie me a texture
    glGenTextures(1, &texture);
    // Where im working on "It means "from now on, when I say the texture, I mean this one"."
    glBindTexture(GL_TEXTURE_2D, texture);
    /*
        "../assets/sample_image.png"	you run from build/, so ../ goes up one folder first
        &width, &height	it fills them for you, that's why there's a &
        &channels	how many numbers per pixel the file has
        4	"always give me 4": red, green, blue, opacity
        unsigned char *	each number is one byte, from 0 to 255
    */
    unsigned char *pixels = stbi_load(path, &width, &height, &channels, 4);
    if (pixels == NULL)
    {
        fprintf(stderr, "Something went wrong when loading a texture\n");
        return 0;
    }
    printf("Width: %d\n Height: %d\n", width, height);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    stbi_image_free(pixels);

    return texture;
}