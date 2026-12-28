
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "model.h"
#include "texture.h"
typedef struct
{
    float x;
    float y;
    float z;
} Corner;

typedef struct
{
    float u;
    float v;
} Uv;

Model load_model(const char *path)
{
    Model model = {0}; // the card
    FILE *file = fopen(path, "r");
    if (file == NULL)
        return model;
    char line[256];
    int v_count = 0, vt_count = 0, f_count = 0, vn_count = 0, part_count = 0;
    int v[3], vt[3], vn[3];
    // First loop to get the count of parameters then we do a second one after initializing the structs
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strncmp(line, "v ", 2) == 0)
        {
            v_count++;
        }
        else if (strncmp(line, "f ", 2) == 0)
        {
            f_count++;
        }
        else if (strncmp(line, "vn ", 2) == 0)
        {
            vn_count++;
        }
        else if (strncmp(line, "vt ", 2) == 0)
        {
            vt_count++;
        }
        else if (strncmp(line, "usemtl ", 2) == 0)
        {
            part_count++;
        }
    }

    float x = 0, y = 0, z = 0, u_c = 0, v_c = 0;
    Corner *corners = malloc(v_count * sizeof(Corner));
    Uv *uv_coordinates = malloc(vt_count * sizeof(Uv));
    model.part_count = part_count;
    model.parts = malloc(part_count * sizeof(Part));
    model.vertices = malloc(f_count * 3 * 8 * sizeof(float)); // the list
    model.count = f_count * 3;

    v_count = 0;
    vt_count = 0;
    vn_count = 0;
    f_count = 0;
    part_count = 0;
    int n = 0;
    rewind(file);

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strncmp(line, "v ", 2) == 0)
        {
            sscanf(line, "v %f %f %f", &x, &y, &z);
            corners[v_count].x = x;
            corners[v_count].y = y;
            corners[v_count].z = z;
            v_count++;
        }
        else if (strncmp(line, "f ", 2) == 0)
        {
            sscanf(line, "f %d/%d/%d %d/%d/%d %d/%d/%d", &v[0], &vt[0], &vn[0],
                   &v[1], &vt[1], &vn[1],
                   &v[2], &vt[2], &vn[2]);
            f_count++;
            model.parts[part_count - 1].count += 3;
            for (int k = 0; k < 3; k++)
            {
                Corner c = corners[v[k] - 1];
                Uv t = uv_coordinates[vt[k] - 1];

                // printf("%f %f %f   %f %f\n", c.x, c.y, c.z, t.u, t.v);
                model.vertices[n++] = c.x;
                model.vertices[n++] = c.y;
                model.vertices[n++] = c.z;
                model.vertices[n++] = 1;
                model.vertices[n++] = 1;
                model.vertices[n++] = 1;
                model.vertices[n++] = t.u;
                model.vertices[n++] = t.v;
            }
        }
        else if (strncmp(line, "vn ", 2) == 0)
        {
            vn_count++;
        }
        else if (strncmp(line, "vt ", 2) == 0)
        {
            sscanf(line, "vt %f %f", &u_c, &v_c);
            uv_coordinates[vt_count].u = u_c;
            uv_coordinates[vt_count].v = v_c;
            vt_count++;
        }
        else if (strncmp(line, "usemtl ", 2) == 0)
        {
            char name[128];                     // a place for the word
            sscanf(line, "usemtl %127s", name); // take the word after "usemtl"
            printf("image: %s\n", name);        // look at it

            model.parts[part_count].start = f_count * 3;
            model.parts[part_count].count = 0;
            char image_path[512];
            snprintf(image_path, sizeof(image_path), "../assets/models/turok/soldierBackpack/Textures/%s.png", name);
            model.parts[part_count].texture = load_texture(image_path);
            part_count++;
        }
    }
    // printf("v_count: %d\nvt_count: %d\nvn_count:%d\nf_count: %d\n", v_count, vt_count, vn_count, f_count);
    fclose(file);

    // printf("corner[4]: %f %f %f\n", corners[4].x, corners[4].y, corners[4].z);
    // printf("uv_coordinates[4]: %f %f\n", uv_coordinates[4].u, uv_coordinates[4].v);
    // printf("f[0]: %d/%d/%d %d/%d/%d %d/%d/%d\n", v[0], vt[0], vn[0], v[1], vt[1], vn[1], v[2], vt[2], vn[2]);
    free(corners);
    free(uv_coordinates);
    return model;
}