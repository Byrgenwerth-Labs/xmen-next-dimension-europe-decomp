#ifndef DEVVU_H
#define DEVVU_H
#include "kernel.h"

/* Names are ours (guess). The memory interface passes a pair of 64-bit halves. */
typedef struct { u_long lo, hi; } VuQuad;
typedef struct {
    float vf[32][4] __attribute__((aligned(16)));
    u_int status, mac, clip, r, i, q;
    u_short vi[16];
} VuCondition;

int sceDevVu0CheckBusy(void);
int sceDevVu0GetCnd(VuCondition *);
int sceDevVu0PutCnd(VuCondition *);
void sceVu0MemWriteQ(u_short, VuQuad *);
VuQuad *sceVu0MemReadQ(VuQuad *, u_short);
#endif
