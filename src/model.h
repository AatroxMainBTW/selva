#pragma once
typedef struct
{
    float *vertices; // the finished list
    int count;       // how many points: 36 for the cube
} Model;

Model load_model(const char *path);