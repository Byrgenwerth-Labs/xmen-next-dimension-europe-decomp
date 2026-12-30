#ifndef EEIO_H
#define EEIO_H
#include "kernel.h"

/* EE hardware registers. The loads must issue on every poll, including reads
 * that consume FIFO data. Mark the asm itself as side-effecting to prevent
 * GCC from reusing an earlier value. Accessor names are ours. */
#define DGET_W(addr) ({ u_int word; \
    __asm__ volatile("lw %0,0(%1)" : "=r"(word) : "r"(addr)); word; })
#define DGET_D(addr) ({ u_long bits; \
    __asm__ volatile("ld %0,0(%1)" : "=r"(bits) : "r"(addr)); bits; })
#define DGET_Q(addr) ({ u_long128 quad; \
    __asm__ volatile("lq %0,0(%1)" : "=r"(quad) : "r"(addr)); quad; })
#define DPUT_W(addr, data) __asm__("sw %z1,0(%0)" : : "r"(addr), "rJ"((u_int)(data)))
#define DPUT_D(addr, data) __asm__("sd %z1,0(%0)" : : "r"(addr), "rJ"((u_long)(data)))
#define DPUT_Q(addr, data) __asm__("sq %z1,0(%0)" : : "r"(addr), "rJ"((u_long128)(data)))

#define D1_CHCR 0x10009000
#define D1_MADR 0x10009010
#define D1_QWC  0x10009020
#define D1_TADR 0x10009030
#define D2_CHCR 0x1000a000
#define D2_MADR 0x1000a010
#define D2_QWC  0x1000a020
#define D2_TADR 0x1000a030
#define VIF1_STAT 0x10003c00
#define VIF1_FBRST 0x10003c10
#define GIF_CTRL 0x10003000
#define GIF_STAT 0x10003020
#define VIF1_FIFO 0x10005000
#define GS_CSR 0x12001000
#define GS_BUSDIR 0x12001040
#define GS_PMODE 0x12000000
#define GS_BGCOLOR 0x120000e0
#define D_STADR 0x1000e060
#define D_ENABLER 0x1000f520
#define D_ENABLEW 0x1000f590
#define D3_CHCR 0x1000b000
#define D4_CHCR 0x1000b400
#define D3_QWC 0x1000b020
#define D4_QWC 0x1000b420
#endif
