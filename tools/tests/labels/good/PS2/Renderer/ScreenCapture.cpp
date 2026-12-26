// ScreenCapture.cpp -- example for compare.py and match: a label of data that an assembly body sets aside, as in the original. It must not be reported
#include "types.h"
#include "header_inline.h"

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
