#include <stdio.h>
#include <GLFW/glfw3.h>
#include "shader.h"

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

unsigned int create_program(const char *vertex_text, const char *fragment_text)
{
    unsigned int vertex = compile_shader(GL_VERTEX_SHADER, vertex_text);
    unsigned int fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_text);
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
        return 0;
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}
