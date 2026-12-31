#include "graphpriv.h"

/* Build the eight A+D writes for drawing context 2. */
int sceGsSetDefDrawEnv2(sceGsDrawEnv2 *env, short psm, short w, short h,
                        short ztest, short zpsm)
{
    env->frame2addr = GS_FRAME_2;
    GS_BITS(env->frame2) = ((u_long)((w >> 6) & 63) << 16) | ((u_long)(psm & 15) << 24);
    env->zbuf2addr = GS_ZBUF_2;
    if (!ztest) {
        GS_BITS(env->zbuf2) = (u_long)sceGszbufaddr(psm, w, h) |
            ((u_long)(zpsm & 15) << 24) | (1UL << 32);
    } else {
        GS_BITS(env->zbuf2) = (u_long)sceGszbufaddr(psm, w, h) | ((u_long)(zpsm & 15) << 24);
    }
    env->xyoffset2addr = GS_XYOFFSET_2;
    GS_BITS(env->xyoffset2) = GS_COORD(GS_CENTER - (long)(short)(w >> 1)) |
        (GS_COORD(GS_CENTER - (long)(short)(h >> 1)) << 32);
    env->scissor2addr = GS_SCISSOR_2;
    GS_BITS(env->scissor2) = ((u_long)(w - 1) << 16) | ((u_long)(h - 1) << 48);
    env->prmodecontaddr = GS_PRMODECONT;
    env->prmodecont.AC = 1;
    env->colclampaddr = GS_COLCLAMP;
    env->colclamp.CLAMP = 1;
    env->dtheaddr = GS_DTHE;
    if (psm & 2) {
        env->dthe.DTHE = 1;
    } else {
        env->dthe.DTHE = 0;
    }
    env->test2addr = GS_TEST_2;
    if (ztest) {
        GS_BITS(env->test2) = (1UL << 16) | ((u_long)(ztest & 3) << 17);
    } else {
        GS_BITS(env->test2) = 3UL << 16;
    }
    SYNC();
    return 8;
}
