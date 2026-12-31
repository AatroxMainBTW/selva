#pragma once
#include "model.h"
typedef enum
{
    CIRCLE,
    RECTANGLE,
} collision_shape_t;

typedef struct
{
    float far_x;
    float far_z;
    float radius;
} collision_circle_t;

typedef struct
{
    model_t model;
    int mesh;
    float x, y, z;
    collision_circle_t circles[4];
    int circle_count;
    collision_shape_t shape;
    float size; // its the scale lil bro
    float angle;
} entity_t;

void init_entity(entity_t *entity_t, model_t model, int mesh, float x, float y, float z, float angle);
void draw_model(entity_t entity, int place_location, int size_location, int rotation_location);
void add_circle(entity_t *entity, float far_x, float far_z, float radius);
int is_blocked(entity_t *entities, int entity_count, float x, float z);
void look_at(entity_t *entity, float player_x, float player_z);
void go_to(entity_t *entity, float player_x, float player_z, float angle_from_player);
float dmg_taken_from_where(entity_t entity, float player_x, float player_y, float angle_from_player);