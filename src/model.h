#pragma once
typedef struct
{
    int start;
    int count;
    unsigned int texture;
} part_t;
typedef struct
{
    float *vertices; // the finished list
    int count;       // how many points: 36 for the cube
    int part_count;
    part_t *parts;
} model_t;

model_t load_model(const char *path, const char *folder);