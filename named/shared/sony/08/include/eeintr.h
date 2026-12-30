#ifndef EEINTR_H
#define EEINTR_H
/* Private header name is ours. EIE is the master enable in CP0 Status. */
#include "kernel.h"
#define EIE 0x10000

/* EE interrupt masking must retry until COP0 Status.EIE clears. */
static __inline__ void DI(void)
{
    u_int status;
    do {
        __asm__("di");
        __asm__("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & EIE);
}

/* Re-enable interrupts with the EE instruction. */
#define EI() __asm__("ei")

#endif
