// unnamed_0018CC58.cpp -- random numbers. The name of the original file isn't known

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

int rtable[256];

/*
================
init_rand

Fills the table that rand_pete works with
================
*/
void init_rand()
{
    int i;

    for (i = 0; i < 256; i++)
    {
        rtable[i] = (rand() + rand() + (rand() << 16)) & 0x7FFFFFFF;
    }
}

/*
================
rand_pete

A random number, never negative: two places run through a table of 256 numbers, and the number at the first one is changed by that at the second
================
*/
int rand_pete()
{
    static int index1 = 0;
    static int index2 = 103;
    int r;                                      // our name

    r = rtable[index1] ^= rtable[index2];

    index1 = (index1 + 1) & 255;
    index2 = (index2 + 1) & 255;

    return r;
}

/*
================
func_0018CD38

The same as rand_pete. Nothing calls it
================
*/
int func_0018CD38()
{
    return rand_pete();
}

/*
================
func_0018CD58

The same as init_rand. Nothing calls it
================
*/
void func_0018CD58()
{
    init_rand();
}
