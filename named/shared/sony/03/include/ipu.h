/* File and register shorthand names ours. */
#ifndef IPU_H
#define IPU_H
#include "hw.h"
#define IPU_CMD ((u_int *)0x10002000)
#define IPU_CTRL ((u_int *)0x10002010)
#define IPU_IN ((u_long128 *)0x10007010)
#define IPU_RESET 0x40000000
#define IPU_BCLR 0
#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NONINTRA 0x58000000
#define IPU_SETVQ 0x60000000
#define IPU_SETTH 0x90000000
#define DMA_TO_IPU 1
void sceIpuInit(void);
#endif
