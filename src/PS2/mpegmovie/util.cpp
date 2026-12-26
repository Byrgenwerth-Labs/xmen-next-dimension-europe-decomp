// util.cpp -- addresses for the DMA controller and past the data cache (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
DmaAddr

The address as the DMA controller takes it
================
*/
void *DmaAddr(void *val)
{
    return (void *) ((u_int) val & 0x0FFFFFFF);
}

/*
================
UncAddr

The same memory, past the data cache
================
*/
void *UncAddr(void *val)
{
    return (void *) (((u_int) val & 0x0FFFFFFF) | 0x20000000);
}
