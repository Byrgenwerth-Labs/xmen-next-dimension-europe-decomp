#ifndef EE_H
#define EE_H
/* EE types as in the game's types.h. */
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef int long128 __attribute__((mode(TI)));

#define PHYS(p) ((u_int)(p) & 0x0fffffff)
#define UNCACHED 0x20000000
#define REG32(addr) (*(u_int *)(addr))
#define REG64(addr) (*(u_long *)(addr))
#define SIO_ISR REG32(0x1000f130)
#define SIO_TXFIFO (*(u_char *)0x1000f180)
#define SIO_TX_FULL 0x8000
#define INTC_STAT REG32(0x1000f000)
#define INTC_VBLANK_S 4
#define STATUS_EIE 0x10000

/* EE CP0 assembly. Read the interrupt enable bit in Status. The second
 * output holds the EIE mask while AND extracts the saved state. */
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
    __asm__(".set push\n\t.set noreorder\n"
            "1:\tdi\n\tsync.p\n\tmfc0 $2,$12\n\tlui $3,1\n\t"
            "and $2,$2,$3\n\tbnez $2,1b\n\tnop\n\t.set pop"
            ::: "$2", "$3", "memory");
}

/* Compiler fence only. Hardware can change a port or a DMA buffer between
 * two accesses. This emits no EE instructions. */

/* EE COP0 assembly. Poll EIE after DI and synchronize the pipeline. */
#define DI() __asm__( \
    ".set push\n\t.set noreorder\n\t.p2align 3\n" \
    "1: di\n\tsync.p\n\tmfc0 $2,$12\n\tand $2,$2,%0\n\t" \
    "nop\n\tbnez $2,1b\n\tnop\n\t.set pop" : : "r"(STATUS_EIE) : "$2","memory")
#define EI() __asm__("ei" : : : "memory")

int printf(const char *, ...);
int sprintf(char *, const char *, ...);

extern void printfloat(double);

extern void _sceSDC(void *, void *);
extern void _sceIDC(void *, void *);

extern int AddDmacHandler(int, int (*)(int), int);
extern int RemoveDmacHandler(int, int);
extern int EnableDmac(int);
extern int DisableDmac(int);
#endif
