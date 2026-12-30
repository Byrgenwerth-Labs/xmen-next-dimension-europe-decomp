#ifndef MPEG_BIT_H
#define MPEG_BIT_H

#include "kernel.h"

/* Our name and fields for the system stream's ring-buffer reader. */
typedef struct {
    u_long bits;
    u_char *start;
    u_char *next;
    u_int available;
    long position;
    u_char *base;
    u_char *end;
    int size;
} SysBit;

#endif
