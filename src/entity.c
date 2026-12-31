#include <GLFW/glfw3.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "maths.h"
#include "entity.h"

float health = 100.0f;
int bite_wait = 0;
void init_entity(entity_t *entity, model_t model, int mesh, float x, float y, float z, float angle)
{
    entity->mesh = mesh;
    entity->model = model;
    entity->shape = CIRCLE;
    entity->circle_count = 0;
    entity->x = x;
    entity->y = y;
    entity->z = z;
    entity->size = 1.0f;
    entity->angle = angle;
}
void draw_model(entity_t entity, int place_location, int size_location, int rotation_location)
{
    glBindVertexArray(entity.mesh); // and these points

    glUniform3f(place_location, entity.x, entity.y, entity.z); // cube 1 goes here
    float transform[] = {
        cosf(to_radians(entity.angle)), 0, -sinf(to_radians(entity.angle)), // tip of the red arrow
        0, 1, 0,
        sinf(to_radians(entity.angle)), 0, cosf(to_radians(entity.angle)) // tip of the green arrow
    };
    glUniformMatrix3fv(rotation_location, 1, GL_FALSE, transform);

    for (int p = 0; p < entity.model.part_count; p++)
    {
        glUniform1f(size_location, entity.size);
        glBindTexture(GL_TEXTURE_2D, entity.model.parts[p].texture);
        glDrawArrays(GL_TRIANGLES, entity.model.parts[p].start, entity.model.parts[p].count);
    }
}
void add_circle(entity_t *entity, float far_x, float far_z, float radius)
{
    if (entity->circle_count >= 4)
    {
        return;
    }
    entity->circles[entity->circle_count].far_x = far_x;
    entity->circles[entity->circle_count].far_z = far_z;
    entity->circles[entity->circle_count].radius = radius;
    entity->circle_count += 1;
}

int is_blocked(entity_t *entities, int entity_count, float x, float z)
{
    // your two for loops, copied from main.c
    //     camera_x  →  x
    //     camera_z  →  z
    //     inside the if:  return 1;     (yes, blocked)
    for (int i = 0; i < entity_count; i++)
    {
        for (int c = 0; c < entities[i].circle_count; c++) // each of his circles
        {
            float dx = x - (entities[i].x + entities[i].circles[c].far_x * entities[i].size);
            float dz = z - (entities[i].z + entities[i].circles[c].far_z * entities[i].size);
            float distance = sqrtf(dx * dx + dz * dz);
            if (distance < entities[i].circles[c].radius * entities[i].size)
            {
                return 1;
            }
        }
    }

    return 0; // nobody blocks us
}

void look_at(entity_t *entity, float player_x, float player_z)
{
    float dx = entity->x - player_x;
    float dz = entity->z - player_z;
    entity->angle = to_degrees(atan2f(dx, dz));
}

void go_to(entity_t *entity, float player_x, float player_z, float angle_from_player)
{
    float dx = player_x - entity->x;
    float dz = player_z - entity->z;
    float distance = sqrtf(dx * dx + dz * dz);
    if (bite_wait > 0)
    {
        bite_wait -= 1;
    }

    if (distance > 2.0f)
    {
        entity->x += dx / distance * 0.01f;
        entity->z += dz / distance * 0.01f;
    }
    else if (distance < 2.0f && bite_wait == 0)
    {
        health = health - 20;
        clamp(&health, 0, 100);
        printf("bite! health: %.1f\n", health);
        printf("wait: %d\n", bite_wait);
        bite_wait = 60;
        float side = dmg_taken_from_where(*entity, player_x, player_z, angle_from_player);
        printf("hit from: %.0f\n", side);
    }
}

float dmg_taken_from_where(entity_t entity, float player_x, float player_z, float angle_from_player)
{
    float dx = entity.x - player_x;
    float dz = entity.z - player_z;
    //-dz because opengl count backwards
    float angle = to_degrees(atan2f(dx, -dz));
    return angle - angle_from_player;
}