/*
 * File name is ours: src/libkernl/iopreset.c
 * PlayStation 2 libkernl IOP reset and reboot synchronization routines.
 */

#include "ee.h"

enum {
    SIF_REG_SMFLAG = 4,
    SIF_STAT_ALIVE = 0x10000,
    SIF_STAT_READY = 0x20000,
    SIF_STAT_BOOTEND = 0x40000,
    SIF_DMA_CMD = 0x44
};

#define SIF_REG_CMD_ADDR 0x80000000U
#define SIF_REG_RPC_ADDR 0x80000002U
#define SIF_CMD_RESET 0x80000003U

extern sceSifCmdResetData rdata DMA_ALIGN;

/* Without a name in this program (gcc2_compiled. at 0x227860); this one isn't the program's. */
extern void sceResetttyinit(void);

/* Send a SIF reset packet to reboot the IOP with the given argument string and flags. */
int sceSifResetIop(const char *arg, int flag)
{
    sceSifDmaData dma;
    u_int dest;
    int i;

    sceSifStopDma();
    dest = sceSifGetReg(SIF_REG_CMD_ADDR);
    rdata.flag = flag;
    for (i = 0; arg[i]; i++) {
        rdata.arg[i] = arg[i];
    }
    rdata.size = i;
    rdata.chdr.daddr = 0;
    rdata.chdr.dsize = 0;
    rdata.chdr.fcode = SIF_CMD_RESET;
    rdata.chdr.psize = sizeof(rdata);

    dma.data = (u_int)&rdata;
    dma.addr = dest;
    dma.size = sizeof(rdata);
    dma.mode = SIF_DMA_CMD;

    sceSifWriteBackDCache(&rdata, sizeof(rdata));
    sceSifSetReg(SIF_REG_SMFLAG, SIF_STAT_BOOTEND);
    if (sceSifSetDma(&dma, 1)) {
        sceSifSetReg(SIF_REG_SMFLAG, SIF_STAT_ALIVE);
        sceSifSetReg(SIF_REG_SMFLAG, SIF_STAT_READY);
        sceSifSetReg(SIF_REG_RPC_ADDR, 0);
        sceSifSetReg(SIF_REG_CMD_ADDR, 0);
        return 1;
    }
    return 0;
}

/* Check whether an IOP reset has completed and reinitialize TTY state when ready. */
int sceSifSyncIop(void)
{
    if (sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_BOOTEND) {
        sceResetttyinit();
        return 1;
    }
    return 0;
}
