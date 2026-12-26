// ps2math.cpp -- examples for tools/rules.c: assembly that accepted.csv of this folder lists, for one function, and a header that it lists although the code is
// the same without it. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "../steer.h"    //! R17 match

/*
================
pxMath_SetTranslation
================
*/
void pxMath_SetTranslation(float (*matrix)[4], float *trans)
{
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(trans));    //! R18
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(matrix[3]));    //! R18
}

/*
================
pxMath_AddVector
================
*/
void pxMath_AddVector(float *v0, float *v1, float *v2)    //! R17 match
{
    __asm__ volatile("vadd.xyzw $vf6, $vf4, $vf5");    //! R18
    v0[0] = v1[0] + v2[0];
}

/*
================
LoadLight
================
*/
static inline void LoadLight(float *v)    //! R7
{
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(v));    //! R18
}

/*
================
LoadColour
================
*/
static inline void LoadColour(float *v)    //! R7
{
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(v));    //! R18 match
}

/*
================
pxMath_MulMatrix
================
*/
void pxMath_MulMatrix(float (*m0)[4], float (*m1)[4])
{
    LoadLight(m1[0]);
    LoadColour(m1[1]);
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(m0));    //! R18
}
