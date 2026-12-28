#include <GLFW/glfw3.h>
#include "mesh.h"
unsigned int create_mesh(const float *vertices, size_t size, const unsigned int *indices, size_t size_indices)
{
    unsigned int vbo = 0;
    unsigned int vao = 0;
    unsigned int ebo = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    // give me a buffer
    glGenBuffers(1, &vbo);

    // Where im working on
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // And we copy the (6rows * 8 floats* 4 byte per float)bytes to the gpu
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size_indices, indices, GL_STATIC_DRAW);
    /*
        0	this is information number 0: the position
        3	each point has 3 numbers
        GL_FLOAT	they're floats
        GL_FALSE	don't change the values
        8 * sizeof(float)	jump 32 bytes to get to the next point
        (void *)0	the first one starts at byte 0
    */
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void *)(8 * sizeof(float)));
    glEnableVertexAttribArray(3);

    return vao;
}