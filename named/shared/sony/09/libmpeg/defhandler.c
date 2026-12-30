#include "libmpeg.h"

/* Save the IPU and DMA state in the decoder's private area. */
void _defStopDMA(sceMpeg *mp, sceMpegCbData *cb, void *arg)
{
    sceIpuStopDMA(&MPEG_SYS(mp)->dma);
}

/* Restore the saved transfer state. */
void _defRestartDMA(sceMpeg *mp, sceMpegCbData *cb, void *arg)
{
    sceIpuRestartDMA(&MPEG_SYS(mp)->dma);
}
