/* libvifpk.c. VIF1 command and payload construction. */
#include "libpkt.h"

/* Open an UNPACK and remember its vector length and write cycle. */
void sceVif1PkOpenUpkCode(sceVif1Packet *packet, u_int address, u_int command,
                          u_int cl, u_int wl)
{
    u_int bits, cycle, write, vectors;
    *packet->pCurrent++ = (wl << 8) | VIF_STCYCL | cl;
    packet->pVifCode = packet->pCurrent;
    *packet->pCurrent++ = (command << 24) | (address & 0xffff);
    bits = (32 >> (command & 3)) * (((command >> 2) & 3) + 1);
    cycle = cl ? cl : VIF_MAX_CYCLE;
    write = wl ? wl : VIF_MAX_CYCLE;
    if (cycle >= write) {
        vectors = 1 << 16;
    } else {
        bits *= cycle;
        vectors = write << 16;
    }
    packet->numlen = vectors | bits;
}

/* Rewind the buffer and forget the open DMA tag. */
void sceVif1PkReset(sceVif1Packet *packet)
{
    packet->pCurrent = (u_int *)packet->pBase;
    packet->pDmaTag = 0;
}

/* Append a series of words. */
void sceVif1PkAddDataN(sceVif1Packet *packet, u_int *data, u_int n)
{
    while (n--) {
        *packet->pCurrent++ = *data++;
    }
}

/* Patch the DIRECT length in quadwords, excluding the command itself. */
void sceVif1PkCloseDirectCode(sceVif1Packet *packet)
{
    u_int *last = packet->pCurrent - 1;
    u_int *code = packet->pVifCode;
    packet->pVifCode = 0;
    *code += (u_int)(last - code) >> 2;
}

/* Append a word of UNPACK data. */
void sceVif1PkAddUpkData32(sceVif1Packet *packet, u_int data)
{
    *packet->pCurrent++ = data;
}

/* Append the low and high words without requiring 64-bit alignment.
 * The arithmetic shift suggests a signed long (guess). */
void sceVif1PkAddUpkData64(sceVif1Packet *packet, long data)
{
    *packet->pCurrent++ = (int)data;
    *packet->pCurrent++ = data >> 32;
}

/* Append a VIF command. */
void sceVif1PkAddCode(sceVif1Packet *packet, u_int code)
{
    *packet->pCurrent++ = code;
}

/* Emit the four words of an unaligned quadword payload. */
void sceVif1PkAddUpkData128(sceVif1Packet *packet, u_long128 data)
{
    UnpackData payload;
    long low, high;
    payload.quad = data;
    low = payload.halves[0];
    high = payload.halves[1];
    *packet->pCurrent++ = (int)low;
    *packet->pCurrent++ = low >> 32;
    *packet->pCurrent++ = (int)high;
    *packet->pCurrent++ = high >> 32;
}
