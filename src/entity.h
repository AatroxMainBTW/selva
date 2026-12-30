#pragma once
#include "model.h"
typedef enum
{
    CIRCLE,
    RECTANGLE,
} collision_shape_t;
typedef struct
{
    model_t model;
    int mesh;
    float x, y, z;
    float collision_radius;
    collision_shape_t shape;
    float size; // its the scale lil bro
} entity_t;

void init_entity(entity_t *entity_t, model_t model, int mesh, float x, float y, float z, float radius);
void draw_model(entity_t entity, int place_location, int size_location);
