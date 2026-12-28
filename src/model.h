#pragma once
typedef struct
{
    int start;
    int count;
    unsigned int texture;
} Part;
typedef struct
{
    float *vertices; // the finished list
    int count;       // how many points: 36 for the cube
    int part_count;
    Part *parts;
} Model;

Model load_model(const char *path, const char *folder);