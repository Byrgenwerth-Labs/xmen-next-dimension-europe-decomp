/* PlayStation 2 controller (libpad) EE client routines. File name is ours. */
#include "libpad.h"

extern PadSlot PadInfo[PAD_PORTS][PAD_SLOTS];
extern int isWarning;

/* Transfers the pending pad command packet for (port, slot) to IOP via SIF DMA. */
int _send_to_iop(int port, int slot)
{
    sceSifDmaData dma[PAD_DMA_ENTRIES];
    PadOutput *out = PadInfo[port][slot].output;
    PadOutput *dest;
    u_int id = PadInfo[port][slot].dmaId;

    if (id && sceSifDmaStat(id) >= 0) {
        if (isWarning) {
            printf("libpad: sceSifSetDma faild\n");
        }
        return 0;
    }
    out->frame++;
    dest = &PadInfo[port][slot].iop[out->frame & 1];
    SyncDCache(out, out + 1);
    dma[0].addr = (u_int)dest;
    dma[0].data = (u_int)out;
    dma[0].size = sizeof(*out);
    dma[0].mode = 0;
    id = sceSifSetDma(dma, 1);
    if (!id) {
        if (isWarning) {
            printf("libpad: sceSifSetDma faild\n");
        }
        return 0;
    }
    PadInfo[port][slot].dmaId = id;
    return 1;
}

/* Synchronizes D-cache for the double-buffered pad DMA area and returns the newer frame. */
PadDma *scePadGetDmaStr(int port, int slot)
{
    PadDma *p = PadInfo[port][slot].input;
    int index;

    SyncDCache(p, p + PAD_FRAMES);
    index = p[0].frame < p[1].frame;
    return &p[index];
}

/* Reads the latest controller data for an open (port, slot) into rdata and returns its byte length. */
int scePadRead(int port, int slot, u_char *rdata)
{
    PadDma *frame;

    if (!PadInfo[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    memcpy(rdata, frame->data, frame->length);
    return frame->length;
}
