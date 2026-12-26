// ps2math.cpp -- examples for tools/rules.c: assembly that nobody has accepted. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

#define LOAD_VECTOR(p) __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(p))    //! R31

/*
================
pxMath_MulMatrix

The original has instructions for it that C can't give, but a block of assembly needs an entry in config/accepted.csv
================
*/
void pxMath_MulMatrix(float (*m0)[4], float (*m1)[4])
{
    LOAD_VECTOR(m1);    //! R18
    __asm__ volatile("sqc2 $vf5, 0(%0)" : : "r"(m0));    //! R18 match
    __asm__ volatile("addiu $2, $2, 1");    //! R18 match
    __asm__ volatile("lqc2 $vf4, 0($29)\n .word 0");    //! R18 match
}
