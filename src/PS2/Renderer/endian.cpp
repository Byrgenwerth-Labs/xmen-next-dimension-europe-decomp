// endian.cpp -- the byte order of numbers in files that weren't made for this machine

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
swap_u_int_4

Turns the four bytes of a number round, in place: PNG files have the highest byte first
================
*/
void swap_u_int_4(unsigned int *tni4)
{
    *tni4 = ((*tni4 >> 24) & 0xFF) | ((*tni4 & 0xFF) << 24) | ((*tni4 >> 8) & 0xFF00) | ((*tni4 & 0xFF00) << 8);
}
