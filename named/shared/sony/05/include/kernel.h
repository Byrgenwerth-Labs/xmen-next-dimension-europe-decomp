#ifndef EE_KERNEL_H
#define EE_KERNEL_H

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;

#define UNCACHED_SEG 0x20000000
#define T3_MODE (*(u_int *)0x10001810)
#define T_MODE_CMPE 0x100

/* Sample an EE hardware register. Keep its address available for polling.
   The memory operand describes the register being sampled. */
static __inline__ u_int readEEReg(const u_int *addr)
{
    u_int value;
    __asm__("lw %0,0(%1)" : "=&r"(value) : "r"(addr), "m"(*addr) : "memory");
    return value;
}

/* Write an EE hardware register through its register address. */
static __inline__ void writeEEReg(u_int *addr, u_int value)
{
    __asm__("sw %z1,0(%2)" : "=m"(*addr) : "rJ"(value), "r"(addr));
}

void FlushCache(int mode);
enum { WRITEBACK_DCACHE = 0, INVALIDATE_ICACHE = 2 };
int Deci2Call(int request, u_int *args);
int DIntr(void);
int EIntr(void);
void SetVSyncFlag(int *flag, long *csr);
int sceTtyInit(void);
int sceTtyWrite(char *buf, int nbytes);
int sceTtyRead(char *buf, int nbytes);
char *EndOfHeap(void);
void Exit(int status);

#define STATUS_EIE 0x10000

/* Read the EE interrupt enable bit in CP0 Status. */
static __inline__ u_int interrupt_state(void)
{
    u_int stat, mask;
    __asm__("mfc0 %0,$12\n\tlui %1,1\n\tand %0,%0,%1"
            : "=r"(stat), "=r"(mask) :: "memory");
    return stat;
}

/* Original EE CP0 assembly: disable interrupts, sync pipeline, and poll EIE. */
static __inline__ void disable_interrupts(void)
{
    u_int stat, mask;
    __asm__(".set push\n\t.set noreorder\n"
            "1:\tdi\n\t"
            "sync.p\n\t"
            "mfc0 %0,$12\n\t"
            "lui %1,1\n\t"
            "and %0,%0,%1\n\t"
            "bnez %0,1b\n\t"
            "nop\n\t.set pop"
            : "=&r"(stat), "=&r"(mask) :: "memory");
}

/* Restore interrupts after an EE critical section. */
static __inline__ void enable_interrupts(void)
{
    __asm__("ei" ::: "memory");
}

#endif
