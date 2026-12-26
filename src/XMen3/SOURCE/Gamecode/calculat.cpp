// calculat.cpp -- distances between two points

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
LesserOf2Floats
================
*/
float LesserOf2Floats(float point1, float point2)
{
    if (point1 <= point2)
    {
        return point1;
    }
    return point2;
}

/*
================
Distance_2D_Float
================
*/
float Distance_2D_Float(float x1, float y1, float x2, float y2)
{
    float x;
    float y;

    x = x1 - x2;
    y = y1 - y2;
    return sqrtf(x * x + y * y);
}

/*
================
Distance_3D_Float
================
*/
float Distance_3D_Float(float x1, float y1, float z1, float x2, float y2, float z2)
{
    float x;
    float y;
    float z;

    x = x1 - x2;
    y = y1 - y2;
    z = z1 - z2;
    return sqrtf(x * x + y * y + z * z);
}

/*
================
Distance_3D_vec4_t

The distance between two points given as vectors. The fourth component of each isn't used
================
*/
float Distance_3D_vec4_t(float *point1, float *point2)
{
    float x;
    float y;
    float z;

    x = point1[0] - point2[0];
    y = point1[1] - point2[1];
    z = point1[2] - point2[2];
    return sqrtf(x * x + y * y + z * z);
}
