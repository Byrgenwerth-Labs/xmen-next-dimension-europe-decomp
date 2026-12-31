/* VU1 control through COP2 and the VU0 memory window. Original devvu1.c. */
#include "devvu.h"

enum { FORCE_BREAK = 1 << VU1_SHIFT, RESET = 2 << VU1_SHIFT,
       D_BIT = VU1_SHIFT + 2, T_BIT = VU1_SHIFT + 3,
       D_ENABLE = 1 << D_BIT, T_ENABLE = 1 << T_BIT,
       STAT_BREAK = 2 << VU1_SHIFT, STAT_DSTOP = 4 << VU1_SHIFT,
       STAT_TSTOP = 8 << VU1_SHIFT };

/* Check the running fields of both units in VPU-STAT. */
int sceVuCheckBusy(void)
{
    u_int stat;
    READ_VI(29, stat);
    if ((stat & VU0_STATUS_MASK) == VU0_RUNNING_BIT)
        return 1;
    if ((stat & VU1_STATUS_MASK) == VU1_RUNNING_BIT)
        return 1;
    return 0;
}

/* VU macro assembly. Preserve VI1 and VF1 while storing one quadword. */
void sceVu0MemWriteQ(u_short addr, QWORD data)
{
    __asm__("cfc2 $5,$vi1\n"
            "qmfc2 $3,$vf1\n"
            "qmtc2 %0,$vf1\n"
            "ctc2 %1,$vi1\n"
            "vsqi.xyzw $vf1,($vi1++)\n"
            "ctc2 $5,$vi1\n"
            "qmtc2 $3,$vf1"
            : : "r"(data.q), "r"(addr) : "$3", "$5", "memory");
}

/* VU macro assembly. Read address $5, preserving VI1 and VF1. The EE
   structure return passes a result buffer in $4 (QWORD ABI is a guess). */
__asm__(
    ".text\n.p2align 3\n.set push\n.set noreorder\n"
    ".globl sceVu0MemReadQ\n.ent sceVu0MemReadQ\n"
    "sceVu0MemReadQ:\n"
    "    addiu $sp,$sp,-16\n"
    "    andi  $5,$5,0xffff\n"
    "    cfc2  $6,$vi1\n"
    "    qmfc2 $3,$vf1\n"
    "    ctc2  $5,$vi1\n"
    "    vlqi.xyzw $vf1,($vi1++)\n"
    "    qmfc2 $2,$vf1\n"
    "    ctc2  $6,$vi1\n"
    "    qmtc2 $3,$vf1\n"
    /* Stage the quadword on the aligned stack, then return both halves. */
    "    sq    $2,0($sp)\n"
    "    move  $2,$4\n"
    "    ld    $3,0($sp)\n"
    "    ld    $5,8($sp)\n"
    "    sd    $3,0($4)\n"
    "    sd    $5,8($4)\n"
    "    jr    $31\n"
    "     addiu $sp,$sp,16\n"
    ".end sceVu0MemReadQ\n.set pop\n"
);

/* Assert reset through the COP2 control register FBRST. */
void sceDevVu1Reset(void)
{
    REQUEST_FBRST(RESET);
}

/* Pause through COP2 FBRST. Treat idle and T-stop as success. */
int sceDevVu1Pause(void)
{
    int paused = 0;
    switch (sceDevVu1Sync()) {
    case VU_RUNNING:
        REQUEST_FBRST(FORCE_BREAK);
    case VU_IDLE:
    case VU_TSTOP:
        paused = 1;
        break;
    case VU_BREAK:
    case VU_DSTOP:
        break;
    }
    return paused;
}

/* Restart a stopped program at its saved microprogram counter. */
int sceDevVu1Continue(void)
{
    int resumed = 0;
    switch (sceDevVu1Sync()) {
    case VU_BREAK:
    case VU_DSTOP:
    case VU_TSTOP:
        sceDevVu1Exec(sceDevVu1GetTpc());
        resumed = 1;
        break;
    }
    return resumed;
}

/* Set the D-bit enable in COP2 FBRST. */
void sceDevVu1PutDBit(int enable)
{
    u_int control;
    READ_VI(28, control);
    if (enable == 1)
        control |= D_ENABLE;
    else
        control &= ~D_ENABLE;
    WRITE_VI(28, control);
}

/* Set the T-bit enable in COP2 FBRST. */
void sceDevVu1PutTBit(int enable)
{
    u_int control;
    READ_VI(28, control);
    if (enable == 1)
        control |= T_ENABLE;
    else
        control &= ~T_ENABLE;
    WRITE_VI(28, control);
}

/* Read the D-bit enable from COP2 FBRST. */
int sceDevVu1GetDBit(void)
{
    u_int control;
    READ_FBRST_BIT(D_BIT, control);
    return control & 1;
}

/* Read the T-bit enable from COP2 FBRST. */
int sceDevVu1GetTBit(void)
{
    u_int control;
    READ_FBRST_BIT(T_BIT, control);
    return control & 1;
}

/* Read COP2 VPU-STAT and give forced break priority. */
int sceDevVu1Sync(void)
{
    u_int stat, brk;
    int state;
    READ_VPU_BREAK(STAT_BREAK, stat, brk);
    if (brk)
        state = VU_BREAK;
    else if (stat & STAT_DSTOP)
        state = VU_DSTOP;
    else if (stat & STAT_TSTOP)
        state = VU_TSTOP;
    else
        state = (stat & VU1_RUNNING_BIT) ? VU_RUNNING : VU_IDLE;
    return state;
}

/* Start VU1 using CMSAR1. */
void sceDevVu1Exec(u_short address)
{
    WRITE_VI(31, address);
}

/* Read TPC through the VU0 memory window. */
u_short sceDevVu1GetTpc(void)
{
    return sceVu0MemReadQ(VU1_TPC).s[0];
}

/* Save the VU1 register file through the VU0 data-memory window. */
int sceDevVu1GetCnd(sceDevVu1Cnd *cnd)
{
    u_int i;
    if (sceVuCheckBusy())
        return 0;
    for (i = 0; i < 32; ++i) {
        QWORD data = sceVu0MemReadQ(VU1_VF + i);
        cnd->vf[i] = data.q;
    }
    cnd->status = sceVu0MemReadQ(VU1_STATUS).i[0];
    cnd->mac = sceVu0MemReadQ(VU1_MAC).i[0];
    cnd->clipping = sceVu0MemReadQ(VU1_CLIP).i[0];
    cnd->r = sceVu0MemReadQ(VU1_R).i[0];
    cnd->i = sceVu0MemReadQ(VU1_I).i[0];
    cnd->q = sceVu0MemReadQ(VU1_Q).i[0];
    cnd->p = sceVu0MemReadQ(VU1_P).i[0];
    for (i = 0; i < 16; ++i)
        cnd->vi[i] = sceVu0MemReadQ(VU1_VI + i).s[0];
    return 1;
}

/* Restore the VU1 register file with zero extension of the scalar registers. */
int sceDevVu1PutCnd(sceDevVu1Cnd *cnd)
{
    QWORD data;
    u_int i;
    if (sceVuCheckBusy())
        return 0;
    for (i = 0; i < 32; ++i) {
        data.q = cnd->vf[i];
        sceVu0MemWriteQ(VU1_VF + i, data);
    }
    data.q = 0;
    data.l[0] = cnd->status;
    sceVu0MemWriteQ(VU1_STATUS, data);
    data.l[0] = cnd->mac;
    sceVu0MemWriteQ(VU1_MAC, data);
    data.l[0] = cnd->clipping;
    sceVu0MemWriteQ(VU1_CLIP, data);
    data.l[0] = cnd->r;
    sceVu0MemWriteQ(VU1_R, data);
    data.l[0] = cnd->i;
    sceVu0MemWriteQ(VU1_I, data);
    data.l[0] = cnd->q;
    sceVu0MemWriteQ(VU1_Q, data);
    data.l[0] = cnd->p;
    sceVu0MemWriteQ(VU1_P, data);
    for (i = 0; i < 16; ++i) {
        data.l[0] = cnd->vi[i];
        sceVu0MemWriteQ(VU1_VI + i, data);
    }
    return 1;
}
