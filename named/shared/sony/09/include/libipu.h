#include "ee.h"

/* Public layouts from the game headers. */
typedef struct {
    u_char y[256];
    u_char cb[64];
    u_char cr[64];
} sceIpuRAW8;
typedef struct {
    short y[256];
    short cb[64];
    short cr[64];
} sceIpuRAW16;
typedef struct {
    u_int pix[256];
} sceIpuRGB32;
typedef struct {
    u_short pix[256];
} sceIpuRGB16;
typedef struct {
    u_int d4madr;
    u_int d4tadr;
    u_int d4qwc;
    u_int d4chcr;
    u_int d3madr;
    u_int d3qwc;
    u_int d3chcr;
    u_int ipubp;
    u_int ipuctrl;
} sceIpuDmaEnv;

#define IPU_CMD REG32(0x10002000)
#define IPU_CMD64 REG64(0x10002000)
#define IPU_CTRL REG32(0x10002010)
#define IPU_BP REG32(0x10002020)
#define IPU_TOP REG64(0x10002030)
#define IPU_BUSY 0x80000000
#define IPU_RESET 0x40000000
#define IPU_CMD_SHIFT 28
#define IPU_CTRL_IDP 16
#define IPU_CTRL_AS 20
#define IPU_CTRL_IVF 21
#define IPU_CTRL_QST 22
#define IPU_CTRL_PCT 24
#define IPU_BP_MASK 127
#define IPU_VDEC_TABLE_SHIFT 26
#define IPU_BDEC_MBI 27
#define IPU_BDEC_DCR 26
#define IPU_BDEC_DT 25
#define IPU_BDEC_QSC 16
#define IPU_ECD 0x4000
#define IPU_SCD 0x8000
#define IPU_BCLR 0
#define IPU_BDEC 0x20000000
#define IPU_VDEC 0x30000000
#define IPU_FDEC 0x40000000
#define IPU_SETIQ 0x50000000
#define IPU_SETNIQ 0x58000000
#define IPU_SETVQ 0x60000000
#define IPU_CSC 0x70000000

#define D3_CHCR REG32(0x1000b000)
#define D3_MADR REG32(0x1000b010)
#define D3_QWC REG32(0x1000b020)
#define D4_CHCR REG32(0x1000b400)
#define D4_MADR REG32(0x1000b410)
#define D4_QWC REG32(0x1000b420)
#define D4_TADR REG32(0x1000b430)
#define D8_CHCR REG32(0x1000d000)
#define D8_MADR REG32(0x1000d010)
#define D8_QWC REG32(0x1000d020)
#define D8_SADR REG32(0x1000d080)
#define D9_CHCR REG32(0x1000d400)
#define D9_MADR REG32(0x1000d410)
#define D9_QWC REG32(0x1000d420)
#define D9_TADR REG32(0x1000d430)
#define D9_SADR REG32(0x1000d480)
#define D_STAT REG32(0x1000e010)
#define D_ENABLER REG32(0x1000f520)
#define D_ENABLEW REG32(0x1000f590)
#define DMA_SUSPEND 0x10000
#define DMA_START 0x100
#define DMA_SCRATCHPAD 0x80000000
#define DMA_FROM_DEVICE 0
#define DMA_TO_DEVICE 1
#define DMA_CHAIN 4
#define DMA_IPU_FROM 3
#define DMA_REF 3
#define DMA_REFE 0
#define SPR_BASE 0x70000000
/* Read the device even on the first iteration after a write to the same port. */
#define WAIT_WHILE(test) do { } while (test)
void sceIpuStopDMA(sceIpuDmaEnv *);
void sceIpuRestartDMA(sceIpuDmaEnv *);
int sceIpuSync(int, int);

#define IPU_OF_COUNT 0xf0
#define IPU_SETH 0x90000000
#define IPU_IN_FIFO (*(u_long128 *)0x10007010)

/* COP0 interrupt control protects changes to channel state while the
 * DMA controller is suspended. Read back enable state before resuming. */
static __inline__ void setChannelControl(u_int *channel, u_int value)
{
    DI();
    D_ENABLEW = D_ENABLER | DMA_SUSPEND;
    *channel = value;
    D_ENABLEW = D_ENABLER & ~DMA_SUSPEND;
    EI();
}

/* IPU_CTRL.BUSY is the sign bit of the control word. */
#define WAIT_IPU() WAIT_WHILE((int)IPU_CTRL < 0)

/* Make the address and count visible before starting DMA. Keep any
 * subsequent IPU command after the channel start. */
static __inline__ void startDMA(u_int *channel, u_int mode)
{
    *channel = DMA_START | mode;
}
