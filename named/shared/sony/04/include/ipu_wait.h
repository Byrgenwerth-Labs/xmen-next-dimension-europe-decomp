/* ipu_wait.h (name ours). Common IPU wait paths inlined in the decoder. */
#ifndef IPU_WAIT_H
#define IPU_WAIT_H
#include "mpeg.h"
#include "ipu.h"

/* Stop both IPU channels under DMA suspension and reset the IPU. */
static inline void stopIpu(void)
{
    int intr = DIntr();
    D_ENABLEW = D_ENABLER | D_SUSPEND;
    TO_IPU_CHCR = 0;
    FROM_IPU_CHCR = 0;
    D_ENABLEW = D_ENABLER & ~D_SUSPEND;
    if (intr) EIntr();
    FROM_IPU_QWC = 0;
    TO_IPU_QWC = 0;
    IPU_CTRL = IPU_RESET;
}

/* Read as long as the IPU is busy without reporting a decode error. */
#define IPU_RUNNING() ((IPU_CTRL & (IPU_BUSY | IPU_ECD)) == IPU_BUSY)
#endif
