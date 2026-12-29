#pragma once
#include "model.h"
typedef enum
{
    CIRCLE,
    RECTANGLE,
} collision_shape_t;
typedef struct
{
    Model model;
    int mesh;
    float x, y, z;
    float collision_radius;
    collision_shape_t shape;
} entity_t;

void init_entity(entity_t *entity_t, Model model, int mesh, float x, float y, float z, float radius);
void draw_model(entity_t entity, int place_location);
