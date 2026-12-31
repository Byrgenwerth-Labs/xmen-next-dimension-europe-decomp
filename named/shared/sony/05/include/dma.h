#ifndef EE_DMA_H
#define EE_DMA_H

#include "kernel.h"

#define D3_CHCR (*(u_int *)0x1000b000)
#define D3_QWC  (*(u_int *)0x1000b020)
#define D4_CHCR (*(u_int *)0x1000b400)
#define D4_TADR (*(u_int *)0x1000b430)
#define D4_QWC  (*(u_int *)0x1000b420)
#define D8_CHCR (*(u_int *)0x1000d000)
#define D8_MADR (*(u_int *)0x1000d010)
#define D8_QWC  (*(u_int *)0x1000d020)
#define D8_SADR (*(u_int *)0x1000d080)
#define D9_CHCR (*(u_int *)0x1000d400)
#define D9_MADR (*(u_int *)0x1000d410)
#define D9_QWC  (*(u_int *)0x1000d420)
#define D9_TADR (*(u_int *)0x1000d430)
#define D9_SADR (*(u_int *)0x1000d480)
#define D_ENABLER (*(u_int *)0x1000f520)
#define D_ENABLEW (*(u_int *)0x1000f590)
#define TAG_REF 3
#define TAG_REFE 0
#define QWORD_BYTES 16
#define DMA_SUSPEND 0x10000
#define DMA_START 0x100
#define DMA_FROM_MEM 1
#define DMA_CHAIN 4
#define IPU_CTRL (*(u_int *)0x10002010)
#define IPU_RESET 0x40000000

/* Order MMIO writes with EE assembly. CHCR must follow the addresses
   and transfer count even when no interrupt needs to be restored. */
#define WRITE_DMA(reg, value) \
    __asm__("sw %z1,0(%2)" : "=m"(reg) : "rJ"(value), "r"(&(reg)) : "memory")

/* Launch an EE scratchpad transfer with the address and length visible
   to the channel before the start bit is set. */
#define START_SPR(channel, address, count, control) {      \
    WRITE_DMA(channel##_SADR, 0);                         \
    WRITE_DMA(channel##_MADR, address);                   \
    WRITE_DMA(channel##_QWC, count);                      \
    WRITE_DMA(channel##_CHCR, control);                   \
}

#endif
