/* graphdev.c - separately linked routines from libgraph. */
#include "libgraph.h"

enum {
    GS_PRIM = 0, GS_RGBAQ = 1, GS_XYZ2 = 5, GS_XYOFFSET_1 = 0x18,
    GS_PRMODECONT = 0x1a, GS_SCISSOR_1 = 0x40, GS_DTHE = 0x45,
    GS_COLCLAMP = 0x46, GS_TEST_1 = 0x47, GS_FRAME_1 = 0x4c,
    GS_ZBUF_1 = 0x4e
};
enum { GS_SPRITE = 6, GS_PSMCT16 = 2, GS_ALWAYS = 1, GS_CENTER = 2048 };
#define PACKED(reg) (*(unsigned long *)&(reg))
#define ZTEST(mode) (1UL << 16 | (unsigned long)((mode) & 3) << 17)
#define ZBUF(addr, psm, mask) ((unsigned long)(addr) | \
    (unsigned long)((psm) & 15) << 24 | (unsigned long)(mask) << 32)
#define XYZ(x, y, z) ((unsigned long)((x) << 4) | \
    (unsigned long)((y) << 4) << 16 | (unsigned long)(z) << 32)
#define Q_ONE 0x3f800000UL

/* Build the eight A+D writes for drawing in context 1.
 * The original ends the packet stores with the EE sync instruction. */
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h,
                       short ztest, short zpsm)
{
    short half_width, half_height;

    draw->frame1addr = GS_FRAME_1;
    PACKED(draw->frame1) = (unsigned long)(((w + 63) >> 6) & 63) << 16 |
                           (unsigned long)(psm & 15) << 24;
    draw->zbuf1addr = GS_ZBUF_1;
    if (!ztest)
        PACKED(draw->zbuf1) = ZBUF(sceGszbufaddr(psm, w, h), zpsm, 1);
    else
        PACKED(draw->zbuf1) = ZBUF(sceGszbufaddr(psm, w, h), zpsm, 0);

    half_width = w >> 1;
    half_height = h >> 1;
    draw->xyoffset1addr = GS_XYOFFSET_1;
    PACKED(draw->xyoffset1) = (GS_CENTER - (unsigned long)half_width) << 4 |
                              (GS_CENTER - (unsigned long)half_height) << 36;
    draw->scissor1addr = GS_SCISSOR_1;
    PACKED(draw->scissor1) = (unsigned long)(w - 1) << 16 |
                             (unsigned long)(h - 1) << 48;
    draw->prmodecontaddr = GS_PRMODECONT;
    draw->prmodecont.AC = 1;
    draw->colclampaddr = GS_COLCLAMP;
    draw->colclamp.CLAMP = 1;
    draw->dtheaddr = GS_DTHE;
    if (psm & GS_PSMCT16)
        draw->dthe.DTHE = 1;
    else
        draw->dthe.DTHE = 0;
    draw->test1addr = GS_TEST_1;
    if (ztest)
        PACKED(draw->test1) = ZTEST(ztest);
    else
        PACKED(draw->test1) = ZTEST(GS_ALWAYS);
    __asm__("sync");
    return 8;
}

/* Emit a solid sprite with unconditional Z writes and restore the test.
 * As above, sync is the original EE memory barrier. */
int sceGsSetDefClear(sceGsClear *clear, short ztest, short x, short y,
                     short w, short h, unsigned char r, unsigned char g,
                     unsigned char b, unsigned char a, unsigned int z)
{
    clear->testaaddr = GS_TEST_1;
    PACKED(clear->testa) = ZTEST(GS_ALWAYS);
    clear->primaddr = GS_PRIM;
    PACKED(clear->prim) = GS_SPRITE;
    clear->rgbaqaddr = GS_RGBAQ;
    PACKED(clear->rgbaq) = (unsigned long)r | (unsigned long)g << 8 |
                           (unsigned long)b << 16 | (unsigned long)a << 24 |
                           Q_ONE << 32;
    clear->xyz2aaddr = GS_XYZ2;
    PACKED(clear->xyz2a) = XYZ(x, y, z);
    clear->xyz2baddr = GS_XYZ2;
    PACKED(clear->xyz2b) = XYZ(x + w, y + h, z);
    clear->testbaddr = GS_TEST_1;
    if (ztest)
        PACKED(clear->testb) = ZTEST(ztest);
    else
        PACKED(clear->testb) = ZTEST(GS_ALWAYS);
    __asm__("sync");
    return 6;
}
