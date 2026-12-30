#include <GLFW/glfw3.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "entity.h"

void init_entity(entity_t *entity, model_t model, int mesh, float x, float y, float z, float radius)
{
    entity->mesh = mesh;
    entity->model = model;
    entity->shape = CIRCLE;
    entity->collision_radius = radius;
    entity->x = x;
    entity->y = y;
    entity->z = z;
    entity->size = 1.0f;
}
void draw_model(entity_t entity, int place_location, int size_location)
{
    glBindVertexArray(entity.mesh); // and these points

    glUniform3f(place_location, entity.x, entity.y, entity.z); // cube 1 goes here
    for (int p = 0; p < entity.model.part_count; p++)
    {
        glUniform1f(size_location, entity.size);
        glBindTexture(GL_TEXTURE_2D, entity.model.parts[p].texture);
        glDrawArrays(GL_TRIANGLES, entity.model.parts[p].start, entity.model.parts[p].count);
    }
}