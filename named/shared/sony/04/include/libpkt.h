/* Packet helpers. Command constants named here for the EE encodings. */
#ifndef LIBPKT_H
#define LIBPKT_H
#include "ee_types.h"
#define DMA_TAG_CNT 0x10000000
#define DMA_TAG_REF 0x30000000
#define DMA_TAG_END 0x70000000
#define DMA_ADDR_MASK 0x9fffffff
#define VIF_STCYCL 0x01000000
#define VIF_MAX_CYCLE 256
/* The pointer return is a guess based on the stores in End and Cnt. */
u_long128 *sceGifPkTerminate(sceGifPacket *);
/* Name ours. UNPACK words are little endian. */
typedef union {
    u_long128 quad;
    long halves[2];
} UnpackData;
#endif
