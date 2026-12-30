/*
 * sifcmd.c (original name from .mdebug)
 * PlayStation 2 libkernl SIF command initialization and DMAC SIF0 interrupt handler.
 */

#include "ee.h"

enum {
    SIF_CHANGE_SADDR = 0,
    SIF_SET_SREG = 1,
    SIF_SYS_CMD_MAX = 32,
    SIF_QWORD_SIZE = 16,
    SIF_SREG_MAX = 32,
    SIF_REG_SUBADDR = 2,
    SIF_REG_SMFLAG = 4,
    SIF_STAT_CMDINIT = 0x20000,
    D_STAT_CIS5 = 1 << DMAC_SIF0,
    D_CHCR_STR = 0x100
};

#define SIF_SYS_CMD 0x80000000U
#define SIF_REG_CMD_IOPBUF 0x80000000U
#define SIF_REG_CMD_ENV 0x80000001U
#define SIF_CMD_CHANGE_SADDR (SIF_SYS_CMD | SIF_CHANGE_SADDR)
#define SIF_CMD_INIT 0x80000002U

static int _cmd_init_check = 0;
static u_long128 _pckt_buffer[8] DMA_ALIGN;
static u_long128 _send_buffer[4] DMA_ALIGN;
static sceSifCmdCSData _csdata;
static int sif0_handleid;
static sceSifCmdDataTable _data_table;
static sceSifCmdData _sys_buffer[SIF_SYS_CMD_MAX] DMA_ALIGN;
static u_int soft_reg[SIF_SREG_MAX];

extern void _change_addr(void *pkt, void *data);
extern void _set_sreg(void *pkt, void *data);

static int _sceSifCmdIntrHdlr(int channel);

/* Initialize SIF0 and exchange command buffers with the IOP.
 * The assembly accesses the DMAC status and channel control registers. */
void sceSifInitCmd(void)
{
    int i;

    DIntr();
    if (_cmd_init_check) {
        EIntr();
        return;
    }

    _cmd_init_check = 1;
    _data_table.cpbuffer = UNCACHED(_pckt_buffer);
    _data_table.sbuffer = UNCACHED(_send_buffer);
    _data_table.obuffer = NULL;
    _data_table.sysdata = _sys_buffer;
    _data_table.ssize = SIF_SYS_CMD_MAX;
    _data_table.userdata = NULL;
    _data_table.usize = 0;
    _data_table.sreg = soft_reg;

    for (i = 0; i < SIF_SYS_CMD_MAX; i++) {
        _sys_buffer[i].func = NULL;
        _sys_buffer[i].data = NULL;
    }
    for (i = SIF_SREG_MAX - 1; i >= 0; i--) {
        soft_reg[i] = 0;
    }

    _sys_buffer[SIF_CHANGE_SADDR].func = _change_addr;
    _sys_buffer[SIF_CHANGE_SADDR].data = &_data_table;
    _sys_buffer[SIF_SET_SREG].func = _set_sreg;
    _sys_buffer[SIF_SET_SREG].data = &_data_table;

    EIntr();
    /* Acknowledge only the SIF0 interrupt, by writing a one to its bit. */
    i = D_STAT_CIS5;
    FlushCache(WRITEBACK_DCACHE);
    if (READ_DMAC(D_STAT) & i) {
        __asm__("sw %0,%1" : : "r"(i), "i"(&D_STAT) : "memory");
    }
    if (!(READ_DMAC(D5_CHCR) & D_CHCR_STR)) {
        sceSifSetDChain();
    }

    sif0_handleid = AddDmacHandler(DMAC_SIF0, _sceSifCmdIntrHdlr, 0);
    EnableDmac(DMAC_SIF0);

    _data_table.obuffer = (void *)sceSifGetReg(SIF_REG_CMD_IOPBUF);
    if (_data_table.obuffer != NULL) {
        _csdata.newaddr = _pckt_buffer;
        sceSifSendCmd(SIF_CMD_CHANGE_SADDR, &_csdata, sizeof(_csdata),
                      NULL, NULL, 0);
        return;
    }

    while ((sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_CMDINIT) == 0) {
    }
    _data_table.obuffer = (void *)sceSifGetReg(SIF_REG_SUBADDR);
    sceSifSetReg(SIF_REG_CMD_IOPBUF, (u_int)_data_table.obuffer);
    sceSifSetReg(SIF_REG_CMD_ENV, (u_int)&_data_table);
    _csdata.newaddr = _pckt_buffer;
    _csdata.chdr.opt = 0;
    sceSifSendCmd(SIF_CMD_INIT, &_csdata, sizeof(_csdata),
                  NULL, NULL, 0);
}

/* Copy the SIF0 command before restarting DMA and calling its handler.
 * The EE interrupt exit sequence uses SYNC and EI in assembly. */
static int _sceSifCmdIntrHdlr(int channel)
{
    SifCmdPacket buffer;
    sceSifCmdHdr *hdr;
    sceSifCmdDataTable *env = &_data_table;
    sceSifCmdHandler handler;
    u_long128 *src;
    int size, i;
    int cid;

    EIntr();
    /* Round the incoming byte count up to whole quadwords for the copy. */
    src = env->cpbuffer;
    hdr = env->cpbuffer;
    size = hdr->psize;
    if (!size) {
        return 0;
    }
    size = (size + SIF_QWORD_SIZE - 1) / SIF_QWORD_SIZE;
    hdr->psize = 0;
    for (i = 0; i < size; i++) {
        buffer.words[i] = *src++;
    }
    isceSifSetDChain();

    hdr = &buffer.hdr;
    if (hdr->fcode & SIF_SYS_CMD) {
        cid = hdr->fcode & ~SIF_SYS_CMD;
        if (cid < env->ssize && (handler = env->sysdata[cid].func)) {
            handler(&buffer, env->sysdata[cid].data);
        }
    } else {
        cid = hdr->fcode;
        if (cid < env->usize && (handler = env->userdata[cid].func)) {
            handler(&buffer, env->userdata[cid].data);
        }
    }

    ExitHandler();
    return 0;
}
