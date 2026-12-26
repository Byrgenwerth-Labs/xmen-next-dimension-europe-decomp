// framebuf.cpp -- the two frame buffers and the depth buffer in the GS's memory: the environments for showing and drawing them, and the sprites
// that copy one picture over another for the blur, the light from behind and the smoothing of edges (anti_alias_or_blur in ps2render.cpp).
//
// The picture is interlaced. In an odd frame (oddFrame) the first buffer, dispFBP, is shown and the second one, dispFBP1, is drawn; in an even one
// it's the other way round. Screen coordinates of the GS have four bits behind the point, and 0x8000 (2048) is the middle of the picture

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

int gClearBackgroundEachFrame;                  // 0: only the depth is cleared

// How far down the copies of the same frame begin in the texture, in 16ths of a pixel. gg_off1 is for SetCopySameFrameSprite in an odd frame and
// func_0019B9C0 in an even one, gg_off2 for the others
int gg_off1;
int gg_off2;

/*
================
CalcFrameBufferPositions

Where the two pictures and the depth buffer lie, in pages of 8192 bytes. Every pixel counts as 4 bytes, whatever dispPSM says
================
*/
void CalcFrameBufferPositions(dispDoubleBuff *buff, short dispW, short dispH, short dispPSM)
{
    int size = dispW * dispH * 4 + 8191;

    size /= 8192;

    buff->dispFBP = 0;
    buff->dispFBP1 = buff->dispFBP + size;

    buff->zFBP = buff->dispFBP1 + size;
}

/*
================
SetupDoubleBuffers

Prepares both buffers for a resolution. dispPSM and zPSM are the GS's pixel formats, ztest its depth test. clear: drawing begins with an empty
picture
================
*/
void SetupDoubleBuffers(dispDoubleBuff *buff, short dispW, short dispH, short dispPSM, short ztest, short zPSM,
        short clear)
{
    buff->dispW = dispW;
    buff->dispH = dispH;
    buff->dispPSM = dispPSM;
    buff->zPSM = zPSM;

    CalcFrameBufferPositions(buff, dispW, dispH, dispPSM);

    SetDrawBuffer(buff, dispW, dispH, dispPSM, buff->dispFBP, buff->dispFBP1, buff->zFBP, ztest, zPSM, clear);
}

/*
================
SetDispBuffer

Makes the two environments that show the buffers. Called again when the picture has been moved on the screen (dispX, dispY)
================
*/
void SetDispBuffer(dispDoubleBuff *buff)
{
    short x = buff->dispX;
    short y = buff->dispY;
    short w = buff->dispW;
    short h = buff->dispH;
    short psm = buff->dispPSM;
    short fbp = buff->dispFBP;
    short fbp1 = buff->dispFBP1;

    sceGsSetDefDispEnv((sceGsDispEnv *) &buff->disp, psm, w, h, x, y);
    buff->disp.dispfb.FBP = fbp;

    sceGsSetDefDispEnv((sceGsDispEnv *) &buff->disp1, psm, w, h, x, y);

    buff->disp1.dispfb.FBP = fbp1;
}

/*
================
SetDrawBuffer

Makes the packets that begin a frame, one for each buffer: the registers of both drawing contexts, and a sprite that clears the picture and the
depth. Without a depth test nothing is written into the depth buffer either
================
*/
void SetDrawBuffer(dispDoubleBuff *buff, short w, short h, short psm, short fbp, short fbp1, short zbp, short ztest,
        short zpsm, short clear)
{
    sceGsSetDefDrawEnv(&buff->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&buff->draw0_2, psm, w, h, ztest, zpsm);
    buff->draw0.frame1.FBP = fbp;

    if (ztest == 0)
    {
        *(u_long *) &buff->draw0.zbuf1 = SCE_GS_SET_ZBUF(zbp, zpsm & 0xF, 1);
    }
    else
    {
        *(u_long *) &buff->draw0.zbuf1 = SCE_GS_SET_ZBUF(zbp, zpsm & 0xF, 0);
    }

    // the second context gets the values of the first
    buff->draw0_2.frame2 = buff->draw0.frame1;
    buff->draw0_2.zbuf2 = buff->draw0.zbuf1;
    buff->draw0_2.xyoffset2 = buff->draw0.xyoffset1;
    buff->draw0_2.scissor2 = buff->draw0.scissor1;
    buff->draw0_2.prmodecont = buff->draw0.prmodecont;
    buff->draw0_2.colclamp = buff->draw0.colclamp;
    buff->draw0_2.dthe = buff->draw0.dthe;
    buff->draw0_2.test2 = buff->draw0.test1;

    // 16 registers of the two contexts, and 6 for clearing
    *(u_long128 *) &buff->giftagDrawSmall = 0;
    buff->giftagDrawSmall.NLOOP = clear ? 22 : 16;
    buff->giftagDrawSmall.EOP = 1;
    buff->giftagDrawSmall.NREG = 1;
    buff->giftagDrawSmall.REGS0 = SCE_GIF_PACKED_AD;

    sceGsSetDefClear(&buff->clearSmall, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, gBackgroundClear_R, gBackgroundClear_G,
            gBackgroundClear_B, 0, 0);

    sceGsSetDefDrawEnv(&buff->draw1, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&buff->draw1_2, psm, w, h, ztest, zpsm);
    buff->draw1.frame1.FBP = fbp1;

    if (ztest == 0)
    {
        *(u_long *) &buff->draw1.zbuf1 = SCE_GS_SET_ZBUF(zbp, zpsm & 0xF, 1);
    }
    else
    {
        *(u_long *) &buff->draw1.zbuf1 = SCE_GS_SET_ZBUF(zbp, zpsm & 0xF, 0);
    }

    buff->draw1_2.frame2 = buff->draw1.frame1;
    buff->draw1_2.zbuf2 = buff->draw1.zbuf1;
    buff->draw1_2.xyoffset2 = buff->draw1.xyoffset1;
    buff->draw1_2.scissor2 = buff->draw1.scissor1;
    buff->draw1_2.prmodecont = buff->draw1.prmodecont;
    buff->draw1_2.colclamp = buff->draw1.colclamp;
    buff->draw1_2.dthe = buff->draw1.dthe;
    buff->draw1_2.test2 = buff->draw1.test1;

    *(u_long128 *) &buff->giftagDrawSmall1 = 0;
    buff->giftagDrawSmall1.NLOOP = clear ? 22 : 16;
    buff->giftagDrawSmall1.EOP = 1;
    buff->giftagDrawSmall1.NREG = 1;
    buff->giftagDrawSmall1.REGS0 = SCE_GIF_PACKED_AD;

    sceGsSetDefClear(&buff->clearSmall1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, gBackgroundClear_R, gBackgroundClear_G,
            gBackgroundClear_B, 0, 0);
}

/*
================
PutDispBuffer

Shows one of the buffers
================
*/
void PutDispBuffer(dispDoubleBuff *buff, int oddFrame)
{
    if (oddFrame)
    {
        sceGsPutDispEnv((sceGsDispEnv *) &buff->disp);
    }
    else
    {
        sceGsPutDispEnv((sceGsDispEnv *) &buff->disp1);
    }
}

/*
================
PutDrawBuffer

Begins drawing into the first buffer (oddFrame) or the second. ps2render.cpp passes the opposite of its own oddFrame, so that the buffer drawn
isn't the one shown. noZnoClear: don't clear anything, and leave the depth buffer alone. noHalfOffset: don't move the second buffer's picture by
half a line
================
*/
void PutDrawBuffer(dispDoubleBuff *buff, int oddFrame, int noZnoClear, int noHalfOffset)
{
    if (gClearBackgroundEachFrame)
    {
        if (noHalfOffset == 0)
        {
            *(u_long *) &buff->draw0.xyoffset1 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, (2048 - (buff->dispH >> 1)) << 4);

            *(u_long *) &buff->draw0_2.xyoffset2 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, (2048 - (buff->dispH >> 1)) << 4);

            // the offset is subtracted, so this picture lies half a line higher: the other half of the interlaced one
            *(u_long *) &buff->draw1.xyoffset1 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, ((2048 - (buff->dispH >> 1)) << 4) + 8);

            *(u_long *) &buff->draw1_2.xyoffset2 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, ((2048 - (buff->dispH >> 1)) << 4) + 8);
        }
        else
        {
            *(u_long *) &buff->draw0.xyoffset1 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, (2048 - (buff->dispH >> 1)) << 4);

            *(u_long *) &buff->draw0_2.xyoffset2 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, (2048 - (buff->dispH >> 1)) << 4);

            *(u_long *) &buff->draw1.xyoffset1 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, (2048 - (buff->dispH >> 1)) << 4);

            *(u_long *) &buff->draw1_2.xyoffset2 = SCE_GS_SET_XYOFFSET((2048 - (buff->dispW >> 1)) << 4, (2048 - (buff->dispH >> 1)) << 4);
        }
    }

    if (gClearBackgroundEachFrame)
    {
        buff->clearSmall.testa.ATE = 0;
        buff->clearSmall.testa.ATST = 0;
        buff->clearSmall.testa.AFAIL = 2;

        buff->clearSmall1.testa.ATE = 0;
        buff->clearSmall1.testa.ATST = 0;
        buff->clearSmall1.testa.AFAIL = 2;
    }
    else
    {
        // the alpha test never passes, and then only the depth is written
        buff->clearSmall.testa.ATE = 1;
        buff->clearSmall.testa.ATST = 0;
        buff->clearSmall.testa.AFAIL = 2;

        buff->clearSmall1.testa.ATE = 1;
        buff->clearSmall1.testa.ATST = 0;
        buff->clearSmall1.testa.AFAIL = 2;
    }

    if (noZnoClear)
    {
        buff->giftagDrawSmall.NLOOP = 16;
        buff->giftagDrawSmall1.NLOOP = 16;

        *(u_long *) &buff->draw0.zbuf1 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 1);
        *(u_long *) &buff->draw1.zbuf1 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 1);
        *(u_long *) &buff->draw0_2.zbuf2 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 1);
        *(u_long *) &buff->draw1_2.zbuf2 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 1);
    }
    else
    {
        buff->giftagDrawSmall.NLOOP = 22;
        buff->giftagDrawSmall1.NLOOP = 22;

        *(u_long *) &buff->draw0.zbuf1 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 0);
        *(u_long *) &buff->draw1.zbuf1 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 0);
        *(u_long *) &buff->draw0_2.zbuf2 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 0);
        *(u_long *) &buff->draw1_2.zbuf2 = SCE_GS_SET_ZBUF(buff->zFBP, buff->zPSM & 0xF, 0);
    }

    if (oddFrame)
    {
        sceGsPutDrawEnv(&buff->giftagDrawSmall);
    }
    else
    {
        sceGsPutDrawEnv(&buff->giftagDrawSmall1);
    }
}

/*
================
PutCopySprite

Sends one of the sprites below, or any packet that is a single GIF tag with registers, by itself. It waits for the channel first, and complains
when that takes long
================
*/
void PutCopySprite(sceGifTag *spriteTag)
{
    u_int vcnt = 0;
    int i;                                      // unused

    FlushCache(0);

    while (*D2_CHCR & 0x100)
    {
        if (vcnt++ > 0x1000000)
        {
            printf("SPRITE:Error starting DMA: DMA Ch.2 does not terminate\r\n");
        }
    }

    *D2_QWC = spriteTag->NLOOP + 1;

    // the DMA controller wants bit 31 for an address in the scratchpad
    if (((int) spriteTag & 0x70000000) == 0x70000000)
    {
        *D2_MADR = ((int) spriteTag & 0xFFFFFFF) | 0x80000000;
    }
    else
    {
        *D2_MADR = (int) spriteTag & 0xFFFFFFF;
    }

    *D2_CHCR = 0x101;
}

// Where the copies of the picture are drawn: the depth, and the middle of the screen
int gTest_anti_z = 33554431;
int gTest_anti_x = 32767;
int gTest_anti_y = 32767;
int gTest_anti_date = 1;    // our name: they leave out the points whose alpha in the frame buffer has its highest bit set

/*
================
ClearFrameDestinationAlpha

A sprite over the whole picture that sets the alpha in the frame buffer to 0. The colours stay when the blending is (Cs - Cd) * As + Cd, because
the sprite's own alpha is 0. After it the depth test lets nothing through
================
*/
void ClearFrameDestinationAlpha(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame)
{
    short width;                                // unused
    short height;                               // unused
    short bufferWidth;                          // unused
    short shift = 0;                            // nothing reads it
    short lineWidth;
    short offset;

    offset = oddFrame == 0;

    *(u_long128 *) &spriteStruct->giftag0 = 0;
    spriteStruct->giftag0.NLOOP = 10;
    spriteStruct->giftag0.EOP = 1;
    spriteStruct->giftag0.PRIM = 0;
    spriteStruct->giftag0.PRE = 0;
    spriteStruct->giftag0.NREG = 1;
    spriteStruct->giftag0.FLG = 0;
    spriteStruct->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    spriteStruct->testaaddr = SCE_GS_TEST_1;
    spriteStruct->tex1addr = SCE_GS_TEX1_1;
    spriteStruct->tex0addr = SCE_GS_TEX0_1;
    spriteStruct->primaddr = SCE_GS_PRIM;
    spriteStruct->uv0addr = SCE_GS_UV;
    spriteStruct->rgbaq0addr = SCE_GS_RGBAQ;
    spriteStruct->xyz0addr = SCE_GS_XYZ2;
    spriteStruct->uv1addr = SCE_GS_UV;
    spriteStruct->xyz1addr = SCE_GS_XYZ2;
    spriteStruct->testbaddr = SCE_GS_TEST_1;

    *(long *) &spriteStruct->testa = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    *(long *) &spriteStruct->testb = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 0);

    if (oddFrame)
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 0, 1,
                0, 0, 0, 0, 0);
    }
    else
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 0, 1,
                0, 0, 0, 0, 0);
    }

    *(long *) &spriteStruct->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);
    *(long *) &spriteStruct->prim = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 0, 0);
    *(long *) &spriteStruct->rgbaq0 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x00, 0x3F800000);

    *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(0x8000 - (buff->dispW << 3), 0x8000 - (buff->dispH << 3), 10000);
    *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ((buff->dispW << 3) + 0x8000, (buff->dispH << 3) + 0x8000, 10000);

    lineWidth = 16;
    offset *= lineWidth;

    *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(8, offset);
    *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV((buff->dispW << 4) + 8, (buff->dispH << 4) + offset);

    FlushCache(0);
}

/*
================
SetDrawWhiteAtDepthWithAlpha

A white sprite over the whole picture, at the depth zdepth, so that it only covers what lies farther away. It leaves its alpha, 0x3C, in the frame
buffer: SetCopySameFrameSpriteUseAlpha takes it from there
================
*/
void SetDrawWhiteAtDepthWithAlpha(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, short oddFrame, int zdepth)
{
    short width;                                // unused
    short height;                               // unused
    short bufferWidth;                          // unused
    short shift = 0;                            // nothing reads it
    short lineWidth;
    short offset;

    offset = oddFrame == 0;

    *(u_long128 *) &spriteStruct->giftag0 = 0;
    spriteStruct->giftag0.NLOOP = 10;
    spriteStruct->giftag0.EOP = 1;
    spriteStruct->giftag0.PRIM = 0;
    spriteStruct->giftag0.PRE = 0;
    spriteStruct->giftag0.NREG = 1;
    spriteStruct->giftag0.FLG = 0;
    spriteStruct->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    spriteStruct->testaaddr = SCE_GS_TEST_1;

    spriteStruct->tex1addr = SCE_GS_TEX1_1;
    spriteStruct->tex0addr = SCE_GS_TEX0_1;
    spriteStruct->primaddr = SCE_GS_PRIM;

    spriteStruct->uv0addr = SCE_GS_UV;
    spriteStruct->rgbaq0addr = SCE_GS_RGBAQ;
    spriteStruct->xyz0addr = SCE_GS_XYZ2;

    spriteStruct->uv1addr = SCE_GS_UV;
    spriteStruct->xyz1addr = SCE_GS_XYZ2;

    spriteStruct->testbaddr = SCE_GS_TEST_1;

    *(long *) &spriteStruct->testa = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    *(long *) &spriteStruct->testb = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);

    if (oddFrame)
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 0, 0,
                0, 0, 0, 0, 0);
    }
    else
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 0, 0,
                0, 0, 0, 0, 0);
    }

    *(long *) &spriteStruct->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);
    *(long *) &spriteStruct->prim = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 0, 0);
    *(long *) &spriteStruct->rgbaq0 = SCE_GS_SET_RGBAQ(0xFF, 0xFF, 0xFF, 0x3C, 0x3F800000);

    *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(0x8000 - (buff->dispW << 3), 0x8000 - (buff->dispH << 3), zdepth);
    *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ((buff->dispW << 3) + 0x8000, (buff->dispH << 3) + 0x8000, zdepth);

    lineWidth = 16;
    offset *= lineWidth;

    *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(8, offset);
    *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV((buff->dispW << 4) + 8, (buff->dispH << 4) + offset);

    FlushCache(0);
}

/*
================
SetCopySameFrameSpriteUseAlpha

A sprite that copies the picture that is being drawn onto itself, moved by xoff and yoff (16ths of a pixel). The alpha that the picture has in the
frame buffer says how strong; it isn't changed
================
*/
void SetCopySameFrameSpriteUseAlpha(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame, int xoff,
        int yoff)
{
    short offset;

    offset = oddFrame == 0 ? 8 : 0;

    *(u_long128 *) &spriteStruct->giftag0 = 0;
    spriteStruct->giftag0.NLOOP = 10;
    spriteStruct->giftag0.EOP = 1;
    spriteStruct->giftag0.PRIM = 0;
    spriteStruct->giftag0.PRE = 0;
    spriteStruct->giftag0.NREG = 1;
    spriteStruct->giftag0.FLG = 0;
    spriteStruct->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    spriteStruct->testaaddr = SCE_GS_TEST_1;

    spriteStruct->tex1addr = SCE_GS_TEX1_1;
    spriteStruct->tex0addr = SCE_GS_TEX0_1;
    spriteStruct->primaddr = SCE_GS_PRIM;

    spriteStruct->uv0addr = SCE_GS_UV;
    spriteStruct->rgbaq0addr = SCE_GS_RGBAQ;
    spriteStruct->xyz0addr = SCE_GS_XYZ2;

    spriteStruct->uv1addr = SCE_GS_UV;
    spriteStruct->xyz1addr = SCE_GS_XYZ2;

    spriteStruct->testbaddr = SCE_GS_TEST_1;

    // the alpha test never passes, and then only the colour is written
    *(long *) &spriteStruct->testa = SCE_GS_SET_TEST(1, 0, 0, 3, 0, 0, 1, 3);
    *(long *) &spriteStruct->testb = SCE_GS_SET_TEST(1, 0, 0, 3, 0, 0, 1, 3);

    if (oddFrame == 0)
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 0,
                0, 0, 0, 0, 0);
    }
    else
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 0,
                0, 0, 0, 0, 0);
    }

    *(long *) &spriteStruct->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);
    *(long *) &spriteStruct->prim = SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0);
    *(long *) &spriteStruct->rgbaq0 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x14, 0x3F800000);

    *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(gTest_anti_x - (buff->dispW << 3) + xoff, gTest_anti_y - (buff->dispH << 3) + yoff, gTest_anti_z);
    *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ(gTest_anti_x + (buff->dispW << 3) + xoff, gTest_anti_y + (buff->dispH << 3) + yoff, gTest_anti_z);

    *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(0, offset);
    *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV(buff->dispW << 4, (buff->dispH << 4) + offset);

    FlushCache(0);
}

/*
================
SetCopyPreviousFrameSprite

A sprite that copies the picture shown now over the one that is being drawn. enlarge above 0 cuts that much off each edge, so that the picture
grows; below 0 it is drawn that much smaller. In 16ths of a pixel
================
*/
void SetCopyPreviousFrameSprite(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame, short enlarge)
{
    short lineWidth;
    short offset;
    short shrink;

    offset = oddFrame != 0;

    if (enlarge < 0)
    {
        shrink = -enlarge;
        enlarge = 0;
    }
    else
    {
        shrink = 0;
    }

    *(u_long128 *) &spriteStruct->giftag0 = 0;
    spriteStruct->giftag0.NLOOP = 10;
    spriteStruct->giftag0.EOP = 1;
    spriteStruct->giftag0.PRIM = 0;
    spriteStruct->giftag0.PRE = 0;
    spriteStruct->giftag0.NREG = 1;
    spriteStruct->giftag0.FLG = 0;
    spriteStruct->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    spriteStruct->testaaddr = SCE_GS_TEST_1;

    spriteStruct->tex1addr = SCE_GS_TEX1_1;
    spriteStruct->tex0addr = SCE_GS_TEX0_1;
    spriteStruct->primaddr = SCE_GS_PRIM;

    spriteStruct->uv0addr = SCE_GS_UV;
    spriteStruct->rgbaq0addr = SCE_GS_RGBAQ;
    spriteStruct->xyz0addr = SCE_GS_XYZ2;

    spriteStruct->uv1addr = SCE_GS_UV;
    spriteStruct->xyz1addr = SCE_GS_XYZ2;

    spriteStruct->testbaddr = SCE_GS_TEST_1;

    // the alpha test never passes, and then only the frame buffer is written, not the depth
    *(long *) &spriteStruct->testa = SCE_GS_SET_TEST(1, 0, 0, 1, gTest_anti_date, 0, 1, 2);
    *(long *) &spriteStruct->testb = SCE_GS_SET_TEST(1, 0, 0, 1, gTest_anti_date, 0, 1, 2);

    if (oddFrame)
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1,
                0, 0, 0, 0, 0);
    }
    else
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1,
                0, 0, 0, 0, 0);
    }

    *(long *) &spriteStruct->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);
    *(long *) &spriteStruct->prim = SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0);
    *(long *) &spriteStruct->rgbaq0 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);

    *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(gTest_anti_x - (buff->dispW << 3) + shrink,
            gTest_anti_y - (buff->dispH << 3) + shrink, gTest_anti_z);
    *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ(gTest_anti_x + (buff->dispW << 3) - shrink,
            gTest_anti_y + (buff->dispH << 3) - shrink, gTest_anti_z);

    lineWidth = 16;
    offset *= lineWidth;

    *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(enlarge + 8, enlarge + offset);
    *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV(-enlarge + (buff->dispW << 4) + 8, -enlarge + ((buff->dispH - 1) << 4) + offset);

    FlushCache(0);
}

/*
================
func_0019ADD8

SetCopyPreviousFrameSprite for the packet of the frame that is being built: adds the sprite that copies the picture shown now over the one that is
being drawn. Does nothing when no packet has been begun
================
*/
void func_0019ADD8(dispDoubleBuff *buff, int oddFrame, short enlarge)    // buff, oddFrame, enlarge: our names
{
    short offset;    // our name
    short shrink;    // our name

    offset = oddFrame == 0;

    if (VifPacketStatus.started_packet_f)
    {
        if (enlarge < 0)
        {
            shrink = -enlarge;
            enlarge = 0;
        }
        else
        {
            shrink = 0;
        }

        offset *= 16;

        unsigned long giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };    // our name

        sceVif1PkCnt(&vif_matrix_pkt, 0);
        sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag);

        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEXFLUSH, 0);
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
        // the alpha test never passes, and then only the frame buffer is written, not the depth
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 0, 1, gTest_anti_date, 0, 1, 2));

        if (oddFrame == 0)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX0_1,
                    SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1, 0, 0, 0, 0, 0));
        }
        else
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX0_1,
                    SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1, 0, 0, 0, 0, 0));
        }

        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1));
        sceVif1PkCloseGifTag(&vif_matrix_pkt);

        // PRIM, RGBAQ, and UV and XYZ2 for both corners
        unsigned long giftag2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 6), 0x535310 };    // our name

        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag2);
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000));

        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_UV(enlarge + 8, enlarge + offset));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_XYZ(gTest_anti_x - (buff->dispW << 3) + shrink,
                gTest_anti_y - (buff->dispH << 3) + shrink, gTest_anti_z));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_UV(-enlarge + (buff->dispW << 4) + 8, -enlarge + ((buff->dispH - 1) << 4) + offset));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_XYZ(gTest_anti_x + (buff->dispW << 3) - shrink,
                gTest_anti_y + (buff->dispH << 3) - shrink, gTest_anti_z));

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }
}

/*
================
func_0019B0F0

A strip of two triangles that copies the picture shown now over the one that is being drawn, turned around its middle by angle (radians). enlarge as
in SetCopyPreviousFrameSprite
================
*/
void func_0019B0F0(dispDoubleBuff *buff, gsDrawDecalQuad *spriteStruct, int oddFrame, short enlarge, float angle)    // all five: our names
{
    pxVec4f rot;            // from here on: our names
    pxVec4f v0;
    pxVec4f v1;
    pxVec4f v2;
    pxVec4f v3;
    pxMatrix44 matRot;
    short offset;
    short shrink;

    offset = oddFrame != 0;

    if (enlarge < 0)
    {
        shrink = -enlarge;
        enlarge = 0;
    }
    else
    {
        shrink = 0;
    }

    // The corners of a square, which is turned lying in the plane of x and z and then pressed to the height of the picture
    pxMath_SetFVector(v0, shrink - (buff->dispW << 3), 0.0f, shrink - (buff->dispW << 3), 1.0f);
    pxMath_SetFVector(v1, (buff->dispW << 3) - shrink, 0.0f, shrink - (buff->dispW << 3), 1.0f);
    pxMath_SetFVector(v2, shrink - (buff->dispW << 3), 0.0f, (buff->dispW << 3) - shrink, 1.0f);
    pxMath_SetFVector(v3, (buff->dispW << 3) - shrink, 0.0f, (buff->dispW << 3) - shrink, 1.0f);

    pxMath_SetFVector(rot, 0.0f, angle, 0.0f, 1.0f);
    pxMath_RotMatrix(matRot, g_matUnit, rot);

    pxMath_ApplyMatrix(v0, matRot, v0);
    pxMath_ApplyMatrix(v1, matRot, v1);
    pxMath_ApplyMatrix(v2, matRot, v2);
    pxMath_ApplyMatrix(v3, matRot, v3);

    *(u_long128 *) &spriteStruct->giftag0 = 0;
    spriteStruct->giftag0.NLOOP = 14;
    spriteStruct->giftag0.EOP = 1;
    spriteStruct->giftag0.PRIM = 0;
    spriteStruct->giftag0.PRE = 0;
    spriteStruct->giftag0.NREG = 1;
    spriteStruct->giftag0.FLG = 0;
    spriteStruct->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    spriteStruct->testaaddr = SCE_GS_TEST_1;

    spriteStruct->tex1addr = SCE_GS_TEX1_1;
    spriteStruct->tex0addr = SCE_GS_TEX0_1;
    spriteStruct->primaddr = SCE_GS_PRIM;

    spriteStruct->uv0addr = SCE_GS_UV;
    spriteStruct->rgbaq0addr = SCE_GS_RGBAQ;
    spriteStruct->xyz0addr = SCE_GS_XYZ2;

    spriteStruct->uv1addr = SCE_GS_UV;
    spriteStruct->xyz1addr = SCE_GS_XYZ2;

    spriteStruct->uv2addr = SCE_GS_UV;
    spriteStruct->xyz2addr = SCE_GS_XYZ2;

    spriteStruct->uv3addr = SCE_GS_UV;
    spriteStruct->xyz3addr = SCE_GS_XYZ2;

    spriteStruct->testbaddr = SCE_GS_TEST_1;

    // the alpha test never passes, and then only the frame buffer is written, not the depth
    *(long *) &spriteStruct->testa = SCE_GS_SET_TEST(1, 0, 0, 1, 0, 0, 1, 2);
    *(long *) &spriteStruct->testb = SCE_GS_SET_TEST(1, 0, 0, 1, 0, 0, 1, 2);

    if (oddFrame)
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1,
                0, 0, 0, 0, 0);
    }
    else
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1,
                0, 0, 0, 0, 0);
    }

    *(long *) &spriteStruct->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);
    *(long *) &spriteStruct->prim = SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 1, 0, 0);
    *(long *) &spriteStruct->rgbaq0 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);

    *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(gTest_anti_x + (int) v0[0],
            gTest_anti_y + (int) v0[2] * buff->dispH / buff->dispW, gTest_anti_z);
    *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ(gTest_anti_x + (int) v1[0],
            gTest_anti_y + (int) v1[2] * buff->dispH / buff->dispW, gTest_anti_z);
    *(long *) &spriteStruct->xyz2 = SCE_GS_SET_XYZ(gTest_anti_x + (int) v2[0],
            gTest_anti_y + (int) v2[2] * buff->dispH / buff->dispW, gTest_anti_z);
    *(long *) &spriteStruct->xyz3 = SCE_GS_SET_XYZ(gTest_anti_x + (int) v3[0],
            gTest_anti_y + (int) v3[2] * buff->dispH / buff->dispW, gTest_anti_z);

    *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(enlarge + 8, enlarge + offset);
    *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV(-enlarge + (buff->dispW << 4) + 8, enlarge + offset);
    *(long *) &spriteStruct->uv2 = SCE_GS_SET_UV(enlarge + 8, -enlarge + ((buff->dispH - 1) << 4) + offset);
    *(long *) &spriteStruct->uv3 = SCE_GS_SET_UV(-enlarge + (buff->dispW << 4) + 8, -enlarge + ((buff->dispH - 1) << 4) + offset);

    FlushCache(0);
}

/*
================
SetCopySameFrameSprite

A sprite that copies the picture that is being drawn onto itself, moved by xoff and yoff (16ths of a pixel). Downwards it is drawn from the lower
right corner, guess: so that no line is overwritten before it has been copied
================
*/
void SetCopySameFrameSprite(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame, int xoff, int yoff)
{
    short offset;

    offset = oddFrame ? gg_off1 : gg_off2;

    *(u_long128 *) &spriteStruct->giftag0 = 0;
    spriteStruct->giftag0.NLOOP = 10;
    spriteStruct->giftag0.EOP = 1;
    spriteStruct->giftag0.PRIM = 0;
    spriteStruct->giftag0.PRE = 0;
    spriteStruct->giftag0.NREG = 1;
    spriteStruct->giftag0.FLG = 0;
    spriteStruct->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    spriteStruct->testaaddr = SCE_GS_TEST_1;

    spriteStruct->tex1addr = SCE_GS_TEX1_1;
    spriteStruct->tex0addr = SCE_GS_TEX0_1;
    spriteStruct->primaddr = SCE_GS_PRIM;

    spriteStruct->uv0addr = SCE_GS_UV;

    spriteStruct->rgbaq0addr = SCE_GS_RGBAQ;
    spriteStruct->xyz0addr = SCE_GS_XYZ2;

    spriteStruct->uv1addr = SCE_GS_UV;

    spriteStruct->xyz1addr = SCE_GS_XYZ2;

    spriteStruct->testbaddr = SCE_GS_TEST_1;

    // the alpha test never passes, and then only the frame buffer is written, not the depth
    *(long *) &spriteStruct->testa = SCE_GS_SET_TEST(1, 0, 0, 1, gTest_anti_date, 0, 1, 1);
    *(long *) &spriteStruct->testb = SCE_GS_SET_TEST(1, 0, 0, 1, gTest_anti_date, 0, 1, 1);

    if (oddFrame == 0)
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1,
                0, 0, 0, 0, 0);
    }
    else
    {
        *(long *) &spriteStruct->tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1,
                0, 0, 0, 0, 0);
    }

    *(long *) &spriteStruct->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);
    *(long *) &spriteStruct->prim = SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0);
    *(long *) &spriteStruct->rgbaq0 = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);

    if (yoff > 0)
    {
        *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ(gTest_anti_x - (buff->dispW << 3) + xoff,
                gTest_anti_y - (buff->dispH << 3) + yoff, gTest_anti_z);
        *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(gTest_anti_x + (buff->dispW << 3) + xoff,
                gTest_anti_y + (buff->dispH << 3) + yoff, gTest_anti_z);

        *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV(0, offset);
        *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(buff->dispW << 4, (buff->dispH << 4) + offset);
    }
    else
    {
        *(long *) &spriteStruct->xyz0 = SCE_GS_SET_XYZ(gTest_anti_x - (buff->dispW << 3) + xoff,
                gTest_anti_y - (buff->dispH << 3) + yoff + offset, gTest_anti_z);
        *(long *) &spriteStruct->xyz1 = SCE_GS_SET_XYZ(gTest_anti_x + (buff->dispW << 3) + xoff,
                gTest_anti_y + (buff->dispH << 3) + yoff + offset, gTest_anti_z);

        *(long *) &spriteStruct->uv0 = SCE_GS_SET_UV(0, offset);
        *(long *) &spriteStruct->uv1 = SCE_GS_SET_UV(buff->dispW << 4, (buff->dispH << 4) + offset);
    }

    FlushCache(0);
}

/*
================
func_0019B9C0

Adds to the packet of the frame that is being built a sprite over the whole picture, moved by xoff and yoff (16ths of a pixel). It takes its colours
from the copy of the picture that func_001A0D80 has put where the depth was. Does nothing when no packet has been begun
================
*/
void func_0019B9C0(dispDoubleBuff *buff, int oddFrame, int xoff, int yoff)    // all four: our names
{
    short offset;    // our name

    offset = oddFrame == 0 ? gg_off1 : gg_off2;

    if (VifPacketStatus.started_packet_f)
    {
        unsigned long giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };    // our name

        sceVif1PkCnt(&vif_matrix_pkt, 0);
        sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag);

        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEXFLUSH, 0);
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
        // the alpha test never passes, and then only the frame buffer is written, not the depth
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 0, 1, gTest_anti_date, 0, 1, 1));
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX0_1,
                SCE_GS_SET_TEX0(buff->zFBP * 32, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 1, 1, 0, 0, 0, 0, 0));
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1));
        sceVif1PkCloseGifTag(&vif_matrix_pkt);

        // PRIM, RGBAQ, and UV and XYZ2 for both corners
        unsigned long giftag2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 6), 0x535310 };    // our name

        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag2);
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000));

        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_UV(0, offset));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_XYZ(gTest_anti_x - (buff->dispW << 3) + xoff,
                gTest_anti_y - (buff->dispH << 3) + yoff, gTest_anti_z));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_UV(buff->dispW << 4, (buff->dispH << 4) + offset));
        sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_XYZ(gTest_anti_x + (buff->dispW << 3) + xoff,
                gTest_anti_y + (buff->dispH << 3) + yoff, gTest_anti_z));

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }
}
