// ScreenCapture.cpp -- copies the two frame buffers into the main memory, for a program on the development computer

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"
#include "header_inline.h"

/*
================
PS2_SCWait

Keeps the addresses of the two pictures in the registers a2 and a3, and turns in a loop until register a1 has the value SC_SET_DATA. Nothing in the
game sets it, guess: a debugger on the development computer fetches the pictures and then sets it. Always returns true
================
*/
static bool PS2_SCWait(unsigned char *pBuffer, unsigned char *pBuffer2)
{
    __asm__ __volatile__(
        "lw   $6, 0(%0)\n"
        "lw   $7, 0(%1)\n"
        "lq   $3, SC_SET_DATA\n"
        "sub  $5, $0, $0\n"
        "start:\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "bne  $5, $3, start\n"
        ".data\n"
        ".align 4\n"
        "SC_SET_DATA: .word 0xA0A0A0A0, 0xA0A0A0A0, 0xA0A0A0A0, 0xA0A0A0A0\n"
        ".text\n"
        : : "r" (&pBuffer), "r" (&pBuffer2) : "$3", "$5", "$6", "$7");

    return true;
}

/*
================
PS2_ScreenCapture

Fetches both frame buffers from the GS's memory into free memory, the one that is shown first, and hands them to PS2_SCWait, which doesn't return
until somebody has taken them. screen_capture (ps2render.cpp) calls it
================
*/
void PS2_ScreenCapture()
{
    int ii;                                     // unused
    sceGsStoreImage GSStoreImage;
    u_long128 *p1;
    u_long128 *p2;

    WaitPipelineInactive();

    ASSERT(Memory_Available( LOW_MEM ) > 800000, 110);

    if (oddFrame == 1)
    {
        p1 = (u_long128 *) Memory_CurrentBlock(LOW_MEM);
        p2 = &p1[400000];
    }
    else
    {
        p2 = (u_long128 *) Memory_CurrentBlock(LOW_MEM);
        p1 = &p2[400000];
    }

    sceGsSetDefStoreImage(&GSStoreImage, 0, SCREEN_WIDTH / 64, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    FlushCache(0);

    sceGsExecStoreImage(&GSStoreImage, p1);

    sceGsSyncPath(0, 0);

    // the second buffer begins right behind the first one
    sceGsSetDefStoreImage(&GSStoreImage, SCREEN_WIDTH * SCREEN_HEIGHT / 64, SCREEN_WIDTH / 64, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    FlushCache(0);

    sceGsExecStoreImage(&GSStoreImage, p2);

    sceGsSyncPath(0, 0);

    PS2_SCWait((unsigned char *) p1, (unsigned char *) p2);

    UpdatePadInfo();
}
