#include "maths.h"

float clamp(float *value, float min, float max)
{
    if (*value > max)
    {
        *value = max;
    }
    else if (*value < min)
    {
        *value = min;
    }
    return *value;
}

float to_radians(float degrees)
{
    return degrees * 3.14159f / 180.0f;
}