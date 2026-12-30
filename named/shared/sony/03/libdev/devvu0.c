/* VU0 control through COP2. Original devvu0.c. */
#include "devvu.h"

enum { FORCE_BREAK = 1 << VU0_SHIFT, RESET = 2 << VU0_SHIFT,
       D_BIT = VU0_SHIFT + 2, T_BIT = VU0_SHIFT + 3,
       D_ENABLE = 1 << D_BIT, T_ENABLE = 1 << T_BIT,
       STAT_BREAK = 2 << VU0_SHIFT, STAT_DSTOP = 4 << VU0_SHIFT,
       STAT_TSTOP = 8 << VU0_SHIFT };

/* COP2 assembly reads the VU0 status nibble. Only running without a stop bit is busy. */
int sceDevVu0CheckBusy(void)
{
    u_int stat;
    __asm__(VU_BEGIN "cfc2 %0,$vi29\n\tandi %0,%0,15" VU_END : "=r"(stat));
    return stat == VU0_RUNNING_BIT;
}

/* Assert reset through the COP2 control register FBRST. */
void sceDevVu0Reset(void)
{
    REQUEST_FBRST(RESET);
}

/* Pause through COP2 FBRST. Treat idle and T-stop as success. */
int sceDevVu0Pause(void)
{
    int paused = 0;
    switch (sceDevVu0Sync()) {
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
int sceDevVu0Continue(void)
{
    int resumed = 0;
    switch (sceDevVu0Sync()) {
    case VU_BREAK:
    case VU_DSTOP:
    case VU_TSTOP:
        sceDevVu0Exec(sceDevVu0GetTpc());
        resumed = 1;
        break;
    }
    return resumed;
}

/* Set the D-bit enable in COP2 FBRST. */
void sceDevVu0PutDBit(int enable)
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
void sceDevVu0PutTBit(int enable)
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
int sceDevVu0GetDBit(void)
{
    u_int control;
    READ_FBRST_BIT(D_BIT, control);
    return control & 1;
}

/* Read the T-bit enable from COP2 FBRST. */
int sceDevVu0GetTBit(void)
{
    u_int control;
    READ_FBRST_BIT(T_BIT, control);
    return control & 1;
}

/* Read COP2 VPU-STAT and give forced break priority. */
int sceDevVu0Sync(void)
{
    u_int stat, brk;
    READ_VPU_BREAK(STAT_BREAK, stat, brk);
    if (brk)
        return VU_BREAK;
    if (stat & STAT_DSTOP)
        return VU_DSTOP;
    if (stat & STAT_TSTOP)
        return VU_TSTOP;
    return (stat & VU0_RUNNING_BIT) ? VU_RUNNING : VU_IDLE;
}

/* Start VU0 using CMSAR0 and the VCALLMSR instruction. */
void sceDevVu0Exec(u_short address)
{
    WRITE_VI(27, address);
    __asm__("vcallmsr $vi27");
}

/* Read TPC from VI26. */
u_short sceDevVu0GetTpc(void)
{
    u_int tpc;
    READ_VI(26, tpc);
    return tpc;
}

/* The scalar transfers use $2 as scratch between COP2 and memory. */
#define SAVE_VI(reg, field, op) \
    __asm__(VU_BEGIN "cfc2 $2,$vi" #reg "\n\t" #op " $2,%0" VU_END \
            : "=m"(cnd->field) : : "$2", "memory")
#define LOAD_VI(reg, field, op) \
    __asm__(#op " $2,%0\n\tctc2 $2,$vi" #reg : : "m"(cnd->field) : "$2")

/* Save VU0 registers using COP2 assembly. */
int sceDevVu0GetCnd(sceDevVu0Cnd *cnd)
{
    u_long128 *vf = cnd->vf;
    if (sceDevVu0CheckBusy())
        return 0;
    __asm__(
        "sqc2 $vf0,0(%0)\n"
        "sqc2 $vf1,16(%0)\n"
        "sqc2 $vf2,32(%0)\n"
        "sqc2 $vf3,48(%0)\n"
        "sqc2 $vf4,64(%0)\n"
        "sqc2 $vf5,80(%0)\n"
        "sqc2 $vf6,96(%0)\n"
        "sqc2 $vf7,112(%0)\n"
        "sqc2 $vf8,128(%0)\n"
        "sqc2 $vf9,144(%0)\n"
        "sqc2 $vf10,160(%0)\n"
        "sqc2 $vf11,176(%0)\n"
        "sqc2 $vf12,192(%0)\n"
        "sqc2 $vf13,208(%0)\n"
        "sqc2 $vf14,224(%0)\n"
        "sqc2 $vf15,240(%0)\n"
        "sqc2 $vf16,256(%0)\n"
        "sqc2 $vf17,272(%0)\n"
        "sqc2 $vf18,288(%0)\n"
        "sqc2 $vf19,304(%0)\n"
        "sqc2 $vf20,320(%0)\n"
        "sqc2 $vf21,336(%0)\n"
        "sqc2 $vf22,352(%0)\n"
        "sqc2 $vf23,368(%0)\n"
        "sqc2 $vf24,384(%0)\n"
        "sqc2 $vf25,400(%0)\n"
        "sqc2 $vf26,416(%0)\n"
        "sqc2 $vf27,432(%0)\n"
        "sqc2 $vf28,448(%0)\n"
        "sqc2 $vf29,464(%0)\n"
        "sqc2 $vf30,480(%0)\n"
        "sqc2 $vf31,496(%0)\n"
        : : "r"(vf) : "memory");
    SAVE_VI(16, status, sw);
    SAVE_VI(17, mac, sw);
    SAVE_VI(18, clipping, sw);
    SAVE_VI(20, r, sw);
    SAVE_VI(21, i, sw);
    SAVE_VI(22, q, sw);
    SAVE_VI(0, vi[0], sh);
    SAVE_VI(1, vi[1], sh);
    SAVE_VI(2, vi[2], sh);
    SAVE_VI(3, vi[3], sh);
    SAVE_VI(4, vi[4], sh);
    SAVE_VI(5, vi[5], sh);
    SAVE_VI(6, vi[6], sh);
    SAVE_VI(7, vi[7], sh);
    SAVE_VI(8, vi[8], sh);
    SAVE_VI(9, vi[9], sh);
    SAVE_VI(10, vi[10], sh);
    SAVE_VI(11, vi[11], sh);
    SAVE_VI(12, vi[12], sh);
    SAVE_VI(13, vi[13], sh);
    SAVE_VI(14, vi[14], sh);
    SAVE_VI(15, vi[15], sh);
    return 1;
}

/* Restore VU0 registers using COP2 assembly except for the read-only MAC flags. */
int sceDevVu0PutCnd(sceDevVu0Cnd *cnd)
{
    u_long128 *vf = cnd->vf;
    if (sceDevVu0CheckBusy())
        return 0;
    __asm__(
        "lqc2 $vf0,0(%0)\n"
        "lqc2 $vf1,16(%0)\n"
        "lqc2 $vf2,32(%0)\n"
        "lqc2 $vf3,48(%0)\n"
        "lqc2 $vf4,64(%0)\n"
        "lqc2 $vf5,80(%0)\n"
        "lqc2 $vf6,96(%0)\n"
        "lqc2 $vf7,112(%0)\n"
        "lqc2 $vf8,128(%0)\n"
        "lqc2 $vf9,144(%0)\n"
        "lqc2 $vf10,160(%0)\n"
        "lqc2 $vf11,176(%0)\n"
        "lqc2 $vf12,192(%0)\n"
        "lqc2 $vf13,208(%0)\n"
        "lqc2 $vf14,224(%0)\n"
        "lqc2 $vf15,240(%0)\n"
        "lqc2 $vf16,256(%0)\n"
        "lqc2 $vf17,272(%0)\n"
        "lqc2 $vf18,288(%0)\n"
        "lqc2 $vf19,304(%0)\n"
        "lqc2 $vf20,320(%0)\n"
        "lqc2 $vf21,336(%0)\n"
        "lqc2 $vf22,352(%0)\n"
        "lqc2 $vf23,368(%0)\n"
        "lqc2 $vf24,384(%0)\n"
        "lqc2 $vf25,400(%0)\n"
        "lqc2 $vf26,416(%0)\n"
        "lqc2 $vf27,432(%0)\n"
        "lqc2 $vf28,448(%0)\n"
        "lqc2 $vf29,464(%0)\n"
        "lqc2 $vf30,480(%0)\n"
        "lqc2 $vf31,496(%0)\n"
        : : "r"(vf) : "memory");
    LOAD_VI(16, status, lw);
    LOAD_VI(18, clipping, lw);
    LOAD_VI(20, r, lw);
    LOAD_VI(21, i, lw);
    LOAD_VI(22, q, lw);
    LOAD_VI(0, vi[0], lhu);
    LOAD_VI(1, vi[1], lhu);
    LOAD_VI(2, vi[2], lhu);
    LOAD_VI(3, vi[3], lhu);
    LOAD_VI(4, vi[4], lhu);
    LOAD_VI(5, vi[5], lhu);
    LOAD_VI(6, vi[6], lhu);
    LOAD_VI(7, vi[7], lhu);
    LOAD_VI(8, vi[8], lhu);
    LOAD_VI(9, vi[9], lhu);
    LOAD_VI(10, vi[10], lhu);
    LOAD_VI(11, vi[11], lhu);
    LOAD_VI(12, vi[12], lhu);
    LOAD_VI(13, vi[13], lhu);
    LOAD_VI(14, vi[14], lhu);
    LOAD_VI(15, vi[15], lhu);
    return 1;
}
