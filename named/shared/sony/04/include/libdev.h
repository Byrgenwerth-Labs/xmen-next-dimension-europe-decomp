/* VIF register numbers and status names are ours. */
#ifndef LIBDEV_H
#define LIBDEV_H
#include "ee_regs.h"

#define VIF0_BASE 0x10003800
#define VIF1_BASE 0x10003c00
#define VIF0_FIFO EE_REG(u_long128, 0x10004000)
#define VIF1_FIFO_ADDR 0x10005000
#define VIF1_FIFO EE_REG(u_long128, VIF1_FIFO_ADDR)
/* FIFO reads consume data. Consecutive reset writes must both reach the port. */
#define VIF1_FIFO_IO EE_IO(u_long128, VIF1_FIFO_ADDR)
#define VIF_STAT(base)  EE_IO(u_int, base)
#define VIF_FBRST(base) EE_IO(u_int, (base) + 0x10)
#define VIF_ERR_ADDR(base) ((base) + 0x20)
#define VIF_ERR(base) EE_REG(u_int, VIF_ERR_ADDR(base))
/* A snapshot must read the full port, even though cnd->error is a byte. */
#define VIF_ERR_SAMPLE(base) EE_IO(u_int, VIF_ERR_ADDR(base))
#define VIF_MARK(base)  EE_IO(u_int, (base) + 0x30)
#define VIF_CYCLE(base) EE_IO(u_int, (base) + 0x40)
#define VIF_MODE(base)  EE_IO(u_int, (base) + 0x50)
#define VIF_NUM(base)   EE_IO(u_int, (base) + 0x60)
#define VIF_MASK(base)  EE_IO(u_int, (base) + 0x70)
#define VIF_CODE(base)  EE_IO(u_int, (base) + 0x80)
#define VIF_ITOPS(base) EE_IO(u_int, (base) + 0x90)
#define VIF_BASE(base)  EE_IO(u_int, (base) + 0xa0)
#define VIF_OFST(base)  EE_IO(u_int, (base) + 0xb0)
#define VIF_TOPS(base)  EE_IO(u_int, (base) + 0xc0)
#define VIF_ITOP(base)  EE_IO(u_int, (base) + 0xd0)
#define VIF_TOP(base)   EE_IO(u_int, (base) + 0xe0)
#define VIF_ROW(base,i) EE_IO(u_int, (base) + 0x100 + 16*(i))
#define VIF_COL(base,i) EE_IO(u_int, (base) + 0x140 + 16*(i))

enum { VIF_IDLE, VIF_STOPPED, VIF_WAIT, VIF_ERROR, VIF_BUSY };
enum { VIF_RESET = 1, VIF_BREAK = 2, VIF_STOP = 4, VIF_RESUME = 8 };
#define VIF_ERR_MASK 6
#define VIF_VPS 3
#define VIF_STALL 0x700
#define VIF_WAIT_BITS 0xc
#define VIF_ERR_BITS 0x3000
#define VIF_FULL 0x10000000
#define VIF1_FQC 0x1f000000
int sceDevVif0Reset(void);
int sceDevVif1Reset(void);
#endif
