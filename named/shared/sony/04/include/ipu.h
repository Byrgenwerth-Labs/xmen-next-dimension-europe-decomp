/* EE IPU command words and DMA ports. Names are ours. */
#ifndef IPU_H
#define IPU_H
#include "ee_regs.h"
#define IPU_CMD EE_IO(u_int, 0x10002000)
#define IPU_CMD64 EE_IO(long, 0x10002000)
/* Configuration is read and updated as a single word. Polls of the
 * status bits and hardware reset requests must reach the device. */
#define IPU_CTRL_ADDR 0x10002010
#define IPU_CONFIG EE_REG(u_int, IPU_CTRL_ADDR)
#define IPU_CTRL EE_IO(u_int, IPU_CTRL_ADDR)
#define IPU_BP EE_IO(u_int, 0x10002020)
#define IPU_TOP EE_REG(long, 0x10002030)
#define FROM_IPU_CHCR EE_IO(u_int, 0x1000b000)
#define FROM_IPU_QWC EE_IO(u_int, 0x1000b020)
#define TO_IPU_CHCR EE_IO(u_int, 0x1000b400)
#define TO_IPU_QWC EE_IO(u_int, 0x1000b420)
#define TO_SPR_CHCR EE_IO(u_int, 0x1000d400)
#define IPU_BUSY 0x80000000
#define IPU_ECD 0x4000
#define IPU_RESET 0x40000000
#define IPU_BDEC 0x20000000
#define IPU_VDEC 0x30000000
#define IPU_FDEC 0x40000000
#define IPU_CMD_ID 28
#define IPU_MPEG1 23
#define IPU_PCT 24
#define IPU_IDP 16
#define IPU_QST 22
#define IPU_IVF 21
#define IPU_AS 20
#define IPU_POLL_LIMIT 5000
#endif
