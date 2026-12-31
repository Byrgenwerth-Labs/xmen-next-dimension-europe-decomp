/* Header name ours. Public types from the game types.h. */
#ifndef DEVVU_H
#define DEVVU_H
#include "ee.h"
typedef struct {
    u_long128 vf[32];
    u_int status;
    u_int mac;
    u_int clipping;
    u_int r;
    u_int i;
    u_int q;
    u_short vi[16];
} sceDevVu0Cnd;
typedef struct {
    u_long128 vf[32];
    u_int status;
    u_int mac;
    u_int clipping;
    u_int r;
    u_int i;
    u_int q;
    u_int p;
    u_short vi[16];
} sceDevVu1Cnd;

/* Control names ours. VI addresses are in quadwords.
   The by-value QWORD interface is a guess based on the EE calling convention. */
enum { VU_IDLE, VU_BREAK, VU_DSTOP, VU_TSTOP, VU_RUNNING };
enum { VU1_VF = 0x400, VU1_VI = 0x420, VU1_TPC = 0x43a };

/* Each unit has its own group of control and status bits in FBRST and VPU-STAT. */
#define VU0_SHIFT 0
#define VU1_SHIFT 8
#define VU0_STATUS_MASK 15
#define VU1_STATUS_MASK 0xf00
#define VU0_RUNNING_BIT 1
#define VU1_RUNNING_BIT 0x100

/* COP2 control registers visible through the VU1 data window. */
#define VU1_STATUS (VU1_VI + 16)
#define VU1_MAC    (VU1_VI + 17)
#define VU1_CLIP   (VU1_VI + 18)
#define VU1_R      (VU1_VI + 20)
#define VU1_I      (VU1_VI + 21)
#define VU1_Q      (VU1_VI + 22)
#define VU1_P      (VU1_VI + 23)

/* The EE uses the result of CFC2 immediately. Keep the assembler from
   inserting a generic coprocessor delay after a VU control transfer. */
#define VU_BEGIN ".set push\n\t.set noreorder\n\t"
#define VU_END   "\n\t.set pop"
#define READ_VI(reg, dst) \
    __asm__("cfc2 %0,$vi" #reg : "=r"(dst))
#define WRITE_VI(reg, src) __asm__("ctc2 %0,$vi" #reg : : "r"(src))

/* FBRST is a shared COP2 register. Keep each request together and preserve
   the settings of the other unit. Use $2 as scratch for the transfer. */
#define REQUEST_FBRST(mask) \
    __asm__(VU_BEGIN "cfc2 $2,$vi28\n\tori $2,$2,%0\n\tctc2 $2,$vi28" VU_END \
            : : "i"(mask) : "$2")

/* Bring the requested FBRST enable down to bit zero. */
#define READ_FBRST_BIT(bit, value) \
    __asm__(VU_BEGIN "cfc2 %0,$vi28\n\tsrl %0,%0,%1" VU_END \
            : "=r"(value) : "i"(bit))

/* Sample the forced-break flag with the rest of VPU-STAT. */
#define READ_VPU_BREAK(mask, stat, brk) \
    __asm__(VU_BEGIN "cfc2 %0,$vi29\n\tandi %1,%0,%2" VU_END \
            : "=r"(stat), "=r"(brk) : "i"(mask))

int sceDevVu0Sync(void);
int sceDevVu1Sync(void);
void sceDevVu0Exec(u_short);
void sceDevVu1Exec(u_short);
u_short sceDevVu0GetTpc(void);
u_short sceDevVu1GetTpc(void);
int sceVuCheckBusy(void);
void sceVu0MemWriteQ(u_short, QWORD);
QWORD sceVu0MemReadQ(u_short);
#endif
