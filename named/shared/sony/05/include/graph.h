#ifndef EE_GRAPH_H
#define EE_GRAPH_H

#include "kernel.h"

/* Layout from the game's types.h. */
typedef struct {
    u_long NLOOP:15, EOP:1, pad16:16, id:14, PRE:1, PRIM:11, FLG:2, NREG:4;
    u_long REGS0:4, REGS1:4, REGS2:4, REGS3:4, REGS4:4, REGS5:4, REGS6:4, REGS7:4;
    u_long REGS8:4, REGS9:4, REGS10:4, REGS11:4, REGS12:4, REGS13:4, REGS14:4, REGS15:4;
} __attribute__((aligned(16))) sceGifTag;

int sceGsPutDrawEnv(sceGifTag *giftag);
int scePrintf(const char *fmt, ...);

#endif
