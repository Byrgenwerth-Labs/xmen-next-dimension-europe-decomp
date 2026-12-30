#ifndef LIBPAD_H
#define LIBPAD_H

#include "ee.h"

/* Private PADMAN layouts and constants: names are ours. */
enum {
    PAD_PORTS = 2,
    PAD_SLOTS = 4,
    PAD_FRAMES = 2,
    PAD_DMA_ENTRIES = 16
};

typedef struct {
    u_char data[32];
    u_char reserved[16];
    struct {
        u_char function, sub, size, current;
    } actuator[4];
    struct {
        u_char count, index[3];
    } combination[4];
    u_short modeTable[4];
    int frame, reservedFrame, length;
    u_char modeConfig, modeId, model, correction;
    u_char modeCount, modeOffset, actCount, combCount;
    u_char pad[4];
    u_char state, reqState, task;
    u_char reservedState[6], mask[4], tail[3];
} PadDma;

/* Type name is ours: 32-byte EE-to-IOP pad command packet. */
typedef struct {
    u_int frame;
    u_char data[28]; /* guess: command payload */
} PadOutput;

/* Type name is ours: per-port/slot state record in PadInfo. */
typedef struct {
    PadDma *input;
    PadOutput *output;
    PadOutput *iop;
    u_int dmaId;
    int open;
    int port; /* guess */
    int slot; /* guess */
} PadSlot;

int _send_to_iop(int port, int slot);
PadDma *scePadGetDmaStr(int port, int slot);
int scePadRead(int port, int slot, u_char *rdata);

#endif
