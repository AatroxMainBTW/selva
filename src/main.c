#include <stdio.h>
#include <math.h>
#define STB_IMAGE_IMPLEMENTATION
#include "maths.h"
#include "shader.h"
#include "texture.h"
#include <GLFW/glfw3.h>
/*
Before the loop, I prepare: points in the VBO, notes in the VAO, image in the texture.
In the loop, I say "draw", and the shaders do the rest.
*/
static unsigned int create_mesh(const float *vertices, size_t size, const unsigned int *indices, size_t size_indices);

static const char *vertex_source =
    "#version 330 core\n"
    "layout (location = 0) in vec3 position;\n"
    "layout (location = 1) in vec3 corner_color;\n" // under the location = 0 line
    "layout (location = 2) in vec2 texture_s;\n"
    "uniform mat3 rotation_x;\n"
    "uniform mat3 rotation_y;\n"
    "out vec3 my_color;\n" // just below
    "out vec2 my_texture;\n"
    "uniform float eye_z;\n"
    "uniform float eye_x;\n"
    "uniform mat3 look_y;\n"
    "uniform mat3 look_x;\n"
    "uniform vec3 place;\n"
    "void main() {\n"
    "    vec3 turned = rotation_y * rotation_x * position + place;\n"                 // turn the cube
    "    vec3 seen = look_x * look_y * (turned - vec3(eye_x, 0.0, eye_z));\n"         // compared to me
    "    float distance = -seen.z;\n"                                                 // how far
    "    gl_Position = vec4(seen.x * 2.0, seen.y * 2.0, distance - 0.2, distance);\n" // on the screen
    "    my_color = corner_color;\n"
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
    "    color = vec4(my_color, 1.0)* image_col;\n"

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
    // U : LEFT 0 -> RIGHT 1 V: BOTTOM 0 -> TOP 1
    // clang-format off
    float cube[] = {
        //  x      y      z        r       g       b        u      v
        // Front: red
         -0.5f,   0.5f,   0.5f,    1.0f,   0.0f,   0.0f,    0.0f,   1.0f, // top left
         -0.5f,  -0.5f,   0.5f,    1.0f,   0.0f,   0.0f,    0.0f,   0.0f, // bottom left
          0.5f,   0.5f,   0.5f,    1.0f,   0.0f,   0.0f,    1.0f,   1.0f, // top right
          0.5f,  -0.5f,   0.5f,    1.0f,   0.0f,   0.0f,    1.0f,   0.0f, // bottom right
        // Back: green
         -0.5f,   0.5f,  -0.5f,    0.0f,   1.0f,   0.0f,    0.0f,   1.0f, // top left
         -0.5f,  -0.5f,  -0.5f,    0.0f,   1.0f,   0.0f,    0.0f,   0.0f, // bottom left
          0.5f,   0.5f,  -0.5f,    0.0f,   1.0f,   0.0f,    1.0f,   1.0f, // top right
          0.5f,  -0.5f,  -0.5f,    0.0f,   1.0f,   0.0f,    1.0f,   0.0f, // bottom right
        // Right: yellow
          0.5f,   0.5f,   0.5f,    1.0f,   1.0f,   0.0f,    0.0f,   1.0f, // top right front
          0.5f,  -0.5f,   0.5f,    1.0f,   1.0f,   0.0f,    0.0f,   0.0f, // bottom right front
          0.5f,   0.5f,  -0.5f,    1.0f,   1.0f,   0.0f,    1.0f,   1.0f, // top right back
          0.5f,  -0.5f,  -0.5f,    1.0f,   1.0f,   0.0f,    1.0f,   0.0f, // bottom right back
        // Left: pink
         -0.5f,   0.5f,   0.5f,    1.0f,  0.28f,  0.78f,    0.0f,   1.0f, // top left front
         -0.5f,  -0.5f,   0.5f,    1.0f,  0.28f,  0.78f,    0.0f,   0.0f, // bottom left front
         -0.5f,   0.5f,  -0.5f,    1.0f,  0.28f,  0.78f,    1.0f,   1.0f, // top left back
         -0.5f,  -0.5f,  -0.5f,    1.0f,  0.28f,  0.78f,    1.0f,   0.0f, // bottom left back
        // Top: blue
         -0.5f,   0.5f,   0.5f,    0.0f,   0.0f,  0.78f,    0.0f,   1.0f, // top left front
          0.5f,   0.5f,   0.5f,    0.0f,   0.0f,  0.78f,    0.0f,   0.0f, // top right front
         -0.5f,   0.5f,  -0.5f,    0.0f,   0.0f,  0.78f,    1.0f,   1.0f, // top left back
          0.5f,   0.5f,  -0.5f,    0.0f,   0.0f,  0.78f,    1.0f,   0.0f, // top right back
        // Down: turquoise
          0.5f,  -0.5f,   0.5f,    0.0f,  0.88f,  0.88f,    0.0f,   0.0f, // bottom right front
         -0.5f,  -0.5f,   0.5f,    0.0f,  0.88f,  0.88f,    0.0f,   1.0f, // bottom left front
          0.5f,  -0.5f,  -0.5f,    0.0f,  0.88f,  0.88f,    1.0f,   0.0f, // bottom right back
         -0.5f,  -0.5f,  -0.5f,    0.0f,  0.88f,  0.88f,    1.0f,   1.0f, // bottom left back
    };
    // clang-format on

    // clang-format off
    unsigned int indices [] = {
        //Front -> Back +4 
        0, 1, 2,  1, 3, 2,
        4, 5, 6,  5, 7, 6,
        //Right -> Left + 4 each row
        8, 9, 10, 9, 11, 10,
        12, 13, 14, 13, 15, 14,
        //Top -> Down  + 4 each row
        16,  17, 18, 17, 19, 18,
        20, 21, 22, 21, 23, 22
    };
    // clang-format on
    unsigned int square = create_mesh(cube, sizeof(cube), indices, sizeof(indices));

    unsigned int program = create_program(vertex_source, fragment_source);
    if (program == 0)
    {
        return 1;
    }
    // gget position of the program
    float camera_x = 0.0f;
    float camera_z = 3.0f;
    int rotation_location_x = glGetUniformLocation(program, "rotation_x");
    int rotation_location_y = glGetUniformLocation(program, "rotation_y");

    float horse_rotation_x = 0.0f;
    float horse_rotation_y = 0.0f;
    float look_angle_x = 0.0f, look_angle_y = 0.0f;
    int camera_rotation_y = glGetUniformLocation(program, "look_y");
    int camera_rotation_x = glGetUniformLocation(program, "look_x");

    int camera_location_x = glGetUniformLocation(program, "eye_x");
    int camera_location_z = glGetUniformLocation(program, "eye_z");
    int place_location = glGetUniformLocation(program, "place");
    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    double last_x = 0;
    double last_y = 0;
    glfwGetCursorPos(window, &last_x, &last_y);

    //  the loop
    while (!glfwWindowShouldClose(window))
    {

        double mouse_x = 0;
        double mouse_y = 0;
        glfwGetCursorPos(window, &mouse_x, &mouse_y);
        look_angle_x += (float)(mouse_x - last_x) * 0.1f;
        look_angle_y += (float)(mouse_y - last_y) * 0.1f;
        last_x = mouse_x;
        last_y = mouse_y;
        clamp(&look_angle_y, -89, 89);
        glClearColor(0.211f, 0.211f, 0.211f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(program);     // with these shaders
        glBindVertexArray(square); // and these points
        // Send the position to the vertex shader to make it move
        // sinf(time * speed) * distance

        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            camera_x += cosf(to_radians(look_angle_x)) * 0.02f;
            camera_z += sinf(to_radians(look_angle_x)) * 0.02f;
        }
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            camera_x -= cosf(to_radians(look_angle_x)) * 0.02f;
            camera_z -= sinf(to_radians(look_angle_x)) * 0.02f;
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            camera_x += sinf(to_radians(look_angle_x)) * 0.02f;
            camera_z -= cosf(to_radians(look_angle_x)) * 0.02f;
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            camera_x -= sinf(to_radians(look_angle_x)) * 0.02f;
            camera_z += cosf(to_radians(look_angle_x)) * 0.02f;
        }
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        {
            horse_rotation_x += 2.0f;
        }
        else if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        {
            horse_rotation_x -= 2.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        {
            horse_rotation_y += 2.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
        {
            horse_rotation_y -= 2.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        {
            look_angle_x += 2.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
        {
            look_angle_x -= 2.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, 1);
        }
        clamp(&camera_x, -5, 5);
        clamp(&camera_z, -10, 10);
        glUniform1f(camera_location_x, camera_x);
        glUniform1f(camera_location_z, camera_z);

        float transform[] = {
            cosf(to_radians((horse_rotation_x))), 0, -sinf(to_radians((horse_rotation_x))), // tip of the red arrow
            0, 1, 0,
            sinf(to_radians((horse_rotation_x))), 0, cosf(to_radians((horse_rotation_x))) // tip of the green arrow
        };

        float nod[] = {
            1, 0, 0, // tip of the red arrow
            0, cosf(to_radians((horse_rotation_y))), sinf(to_radians((horse_rotation_y))),
            0, -sinf(to_radians((horse_rotation_y))), cosf(to_radians((horse_rotation_y))) // tip of the green arrow
        };
        float transform_camera_y[] = {
            cosf(to_radians((look_angle_x))), 0, -sinf(to_radians((look_angle_x))), // tip of the red arrow
            0, 1, 0,
            sinf(to_radians((look_angle_x))), 0, cosf(to_radians((look_angle_x))) // tip of the green arrow
        };
        float transform_camera_x[] = {
            1, 0, 0, // tip of the red arrow
            0, cosf(to_radians((look_angle_y))), sinf(to_radians((look_angle_y))),
            0, -sinf(to_radians((look_angle_y))), cosf(to_radians((look_angle_y))) // tip of the green arrow
        };
        glUniformMatrix3fv(rotation_location_x, 1, GL_FALSE, transform);
        glUniformMatrix3fv(rotation_location_y, 1, GL_FALSE, nod);

        glUniformMatrix3fv(camera_rotation_y, 1, GL_FALSE, transform_camera_y);
        glUniformMatrix3fv(camera_rotation_x, 1, GL_FALSE, transform_camera_x);

        for (int i = 0; i < 10; i++)
        {
            glUniform3f(place_location, i - 5, 0.0f, 0.0f); // cube 1 goes here
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void *)0);
            for (int j = 0; j < 10; j++)
            {
                float clock = (float)glfwGetTime() * 0.5f + i; // each column's watch
                float height = sinf(clock) * 0.3f - 1.0f;      // smaller, then under my feet
                glUniform3f(place_location, i - 5, height, j - 5);
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void *)0);
            }
        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}

static unsigned int create_mesh(const float *vertices, size_t size, const unsigned int *indices, size_t size_indices)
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    return vao;
}