#include <stdio.h>
#include <math.h>
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include "maths.h"
#include "shader.h"
#include "texture.h"
#include "mesh.h"
#include "model.h"
#include "entity.h"
/*
Before the loop, I prepare: points in the VBO, notes in the VAO, image in the texture.
In the loop, I say "draw", and the shaders do the rest.
*/
static const char *vertex_source =
    "#version 330 core\n"
    "layout (location = 0) in vec3 position;\n"
    "layout (location = 1) in vec3 corner_color;\n" // under the location = 0 line
    "layout (location = 2) in vec2 texture_s;\n"
    "layout (location = 3) in vec3 normals;\n"
    "uniform mat3 rotation_x;\n"
    "uniform mat3 rotation_y;\n"
    "out vec3 my_color;\n" // just below
    "out vec2 my_texture;\n"
    "out vec3 my_normal;\n"
    "out vec3 to_lamp;\n"
    "uniform float eye_z;\n"
    "uniform float eye_y;\n"
    "uniform float eye_x;\n"
    "uniform mat3 look_y;\n"
    "uniform mat3 look_x;\n"
    "uniform vec3 place;\n"
    "uniform float size;\n"
    "void main() {\n"
    "    vec3 turned = (rotation_y * rotation_x * position * size) + place;\n" // turn the cube
    "my_normal = rotation_y * rotation_x * normals;\n"
    "    vec3 seen = look_x * look_y * (turned - vec3(eye_x, eye_y, eye_z));\n"       // compared to me
    "    float distance = -seen.z;\n"                                                 // how far
    "    gl_Position = vec4(seen.x * 2.0, seen.y * 2.0, distance - 0.2, distance);\n" // on the screen
    "    my_color = corner_color;\n"
    "    my_texture = texture_s;\n"
    "    to_lamp = vec3(eye_x, eye_y, eye_z) - turned;\n"

    "}\n";

static const char *fragment_source =
    "#version 330 core\n"
    "out vec4 color;\n"
    "in vec3 my_color;\n"
    "in vec2 my_texture;\n"
    "in vec3 my_normal;\n"
    "in vec3 to_lamp;\n"
    "uniform sampler2D image;\n"
    "void main() {\n"
    "    vec4 image_col = texture(image, my_texture);\n"
    "    vec3 sun = normalize(to_lamp);\n"                          // which way is the lamp
    "    float light = max(dot(normalize(my_normal), sun), 0.0);\n" // does this spot face it?
    "    float far = length(to_lamp);\n"
    "    light = light * 4.0 / far;\n"   // the further, the weaker
    "    light = 0.05 + light * 0.95;\n" // never completely black
    "    color = vec4(my_color * light, 1.0) * image_col;\n"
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
    model_t raptor_model = load_model("../assets/models/turok/raptor/raptor_type1.obj", "../assets/models/turok/raptor/Textures");
    model_t sleg_model = load_model("../assets/models/turok/soldierBackpack/sleg_warrior.obj", "../assets/models/turok/soldierBackpack/Textures");
    model_t terrain_model = load_model("../assets/models/testGround.obj", "../assets/models/");
    entity_t raptor_entity;
    entity_t sleg_entity;
    entity_t terrain_entity;
    printf("points: %d\n", raptor_model.count);
    if (raptor_model.count == 0 || sleg_model.count == 0)
    {
        fprintf(stderr, "Something went wrong when loading the model\n");
        return 1;
    }
    unsigned int indices[] = {
        // Front -> Back +4
        0, 1, 2, 1, 3, 2,
        4, 5, 6, 5, 7, 6,
        // Right -> Left + 4 each row
        8, 9, 10, 9, 11, 10,
        12, 13, 14, 13, 15, 14,
        // Top -> Down  + 4 each row
        16, 17, 18, 17, 19, 18,
        20, 21, 22, 21, 23, 22};
    // clang-format on
    unsigned int raptor_mesh = create_mesh(raptor_model.vertices, raptor_model.count * 11 * sizeof(float), indices, sizeof(indices));
    unsigned int sleg_mesh = create_mesh(sleg_model.vertices, sleg_model.count * 11 * sizeof(float), indices, sizeof(indices));
    unsigned int terrain_mesh = create_mesh(terrain_model.vertices, terrain_model.count * 11 * sizeof(float), indices, sizeof(indices));
    init_entity(&raptor_entity, raptor_model, raptor_mesh, 1.0f, 0.0f, 0.0f);
    init_entity(&sleg_entity, sleg_model, sleg_mesh, -2.0f, 0.0f, 0.0f);
    init_entity(&terrain_entity, terrain_model, terrain_mesh, 0.0f, 0.0f, 0.0f);
    // sleg_entity.size = 3.0f;
    add_circle(&raptor_entity, 0.0f, -1.8f, 1.0f);
    add_circle(&raptor_entity, 0.0f, 0.5f, 1.0f);
    add_circle(&raptor_entity, 0.0f, 3.5f, 1.0f);
    add_circle(&sleg_entity, 0.0f, 0.0f, 1.0f); // just one, on himself
    unsigned int program = create_program(vertex_source, fragment_source);
    if (program == 0)
    {
        return 1;
    }
    // gget position of the program
    float camera_x = 0.0f;
    float camera_y = 10.0f;
    float speed_y = 0.0f;
    float camera_z = 5.0f;
    int rotation_location_x = glGetUniformLocation(program, "rotation_x");
    int rotation_location_y = glGetUniformLocation(program, "rotation_y");

    float horse_rotation_x = 0.0f;
    float horse_rotation_y = 0.0f;
    float look_angle_x = 0.0f, look_angle_y = 0.0f;
    int camera_rotation_y = glGetUniformLocation(program, "look_y");
    int camera_rotation_x = glGetUniformLocation(program, "look_x");

    int camera_location_x = glGetUniformLocation(program, "eye_x");
    int camera_location_y = glGetUniformLocation(program, "eye_y");
    int camera_location_z = glGetUniformLocation(program, "eye_z");
    int size_location = glGetUniformLocation(program, "size");
    int place_location = glGetUniformLocation(program, "place");
    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    double last_x = 0;
    double last_y = 0;
    glfwGetCursorPos(window, &last_x, &last_y);

    //  the loop
    entity_t entities[] = {raptor_entity, sleg_entity, terrain_entity};
    int entity_count = sizeof(entities) / sizeof(entities[0]);

    model_t circle_model = load_model("../assets/models/circle.obj", "../assets/models/");
    int circle_mesh = create_mesh(circle_model.vertices, circle_model.count * 11 * sizeof(float), indices, sizeof(indices));
    entity_t circle_entity;
    bool debug_collision = false;
    while (!glfwWindowShouldClose(window))
    {
        bool grounded = (camera_y <= 1.6f);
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
        glUseProgram(program); // with these shaders
        // glBindVertexArray(square); // and these points
        //  Send the position to the vertex shader to make it move
        //  sinf(time * speed) * distance

        float old_x = camera_x;
        float old_z = camera_z;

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
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && grounded)
        {
            speed_y = 0.1f;
            camera_y += speed_y;
        }
        if (glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS)
        {
            camera_y -= 0.02f;
        }
        if (is_blocked(entities, entity_count, camera_x, old_z))
        {
            camera_x = old_x;
        }
        if (is_blocked(entities, entity_count, old_x, camera_z))
        {
            camera_z = old_z;
        }
        if (is_blocked(entities, entity_count, camera_x, camera_z))
        {
            camera_x = old_x;
            camera_z = old_z;
        }
        camera_y += speed_y;
        speed_y = speed_y - 0.003f;
        if (camera_y < 1.6f)
        {
            camera_y = 1.6f;
            speed_y = 0.0f;
        }
        clamp(&camera_x, -19, 19);
        clamp(&camera_z, -19, 19);
        clamp(&camera_y, 1.6, 20);
        glUniform1f(camera_location_x, camera_x);
        glUniform1f(camera_location_y, camera_y);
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
        draw_model(raptor_entity, place_location, size_location);
        draw_model(sleg_entity, place_location, size_location);
        draw_model(terrain_entity, place_location, size_location);
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_TRUE)
        {
            debug_collision = !debug_collision;
            //            printf("%s\n", debug_collision ? "true" : "false"); // true

            circle_entity.mesh = circle_mesh;
            circle_entity.model = circle_model;
            for (int i = 0; i < entity_count; i++) // each monster
            {
                for (int c = 0; c < entities[i].circle_count; c++) // each of his circles
                {
                    circle_entity.x = entities[i].x + entities[i].circles[c].far_x * entities[i].size;
                    circle_entity.z = entities[i].z + entities[i].circles[c].far_z * entities[i].size;
                    circle_entity.y = 0.02f;
                    circle_entity.size = entities[i].circles[c].radius * entities[i].size;
                    draw_model(circle_entity, place_location, size_location);
                }
            }
        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
