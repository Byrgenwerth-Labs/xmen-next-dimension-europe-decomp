// General.cpp -- turning points on the ground

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
OldRotate2DCoords

Turns a vector around the y axis. angle is in the game's old unit, 4096 for a full turn
================
*/
void OldRotate2DCoords(float angle, float *input, float *output)
{
    pxMatrix44 matrix;

    pxMath_UnitMatrix(matrix);
    pxMath_RotMatrixY(matrix, matrix, angle * 6.2831853f / 4096.0f);
    pxMath_ApplyMatrix(output, matrix, input);
}

/*
================
Rotate2DCoords

The same with the angle in radians
================
*/
void Rotate2DCoords(float angle, float *input, float *output)
{
    pxMatrix44 matrix;

    pxMath_UnitMatrix(matrix);
    pxMath_RotMatrixY(matrix, matrix, angle);
    pxMath_ApplyMatrix(output, matrix, input);
}
