// ps2math.cpp -- example for compare.py and match: the same jump, but its label stands one instruction further on. The jump and the label must be reported.
// The body is made up: only the jump and its labels stand where the original has them, and the rest are nops
#include "types.h"

void pxMath_RotMatrixX(float (*m0)[4], float rx)
{
    __asm__ __volatile__(
        ".set noreorder\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "j MB_ROTMATRIX_X_02\n"
        "nop\n"
    "MB_ROTMATRIX_X_01:\n"
        "nop\n"
        "nop\n"
        "nop\n"
    "MB_ROTMATRIX_X_02:\n"    //! DECLARE MB_ROTMATRIX_X_02: the original has no label of this name at 0x1CAC54
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        ".set reorder\n");
}

// The label S5432 stands twice in the original, in Sony's library and in this function: neither has this number
extern "C" void _sceVu0ecossin(float t)
{
    __asm__ __volatile__(
        ".data\n"
        ".align 4\n"
        // near 1/9!, -1/7!, 1/5! and -1/3!: the factors of the series
    "S5432: .word 0x362E9C14, 0xB94FB21F, 0x3C08873E, 0xBE2AAAA5\n"    //! DECLARE S5432: the original has no such name here
        ".text\n"
        "la           $8, S5432\n"
        "lqc2         vf5, 0x0($8)\n"
        "vmr32.w      vf6, vf6\n"
        "vaddx.x      vf4, vf0, vf6x\n"
        "vmul.x       vf6, vf6, vf6\n"
        "vmulx.yzw    vf4, vf4, vf0x\n"
        "vmulw.xyzw   vf8, vf5, vf6w\n"
        "vsub.xyzw    vf5, vf0, vf0\n"
        "vmulx.xyzw   vf8, vf8, vf6x\n"
        "vmulx.xyz    vf8, vf8, vf6x\n"
        "vaddw.x      vf4, vf4, vf8w\n"
        "vmulx.xy     vf8, vf8, vf6x\n"
        "vaddz.x      vf4, vf4, vf8z\n"
        "vmulx.x      vf8, vf8, vf6x\n"
        "vaddy.x      vf4, vf4, vf8y\n"
        "vaddx.x      vf4, vf4, vf8x\n"
        "vaddx.xy     vf4, vf5, vf4x\n"
        "vmul.x       vf7, vf4, vf4\n"
        "vsubx.w      vf7, vf0, vf7x\n"
        "vsqrt        Q, vf7w\n"
        "vwaitq\n"
        "vaddq.x      vf7, vf0, Q\n"
        "bnez         $7, _ecossin_01\n"
        "vaddx.x      vf4, vf5, vf7x\n"
        "b            _ecossin_02\n"
    "_ecossin_01:\n"
        "vsubx.x      vf4, vf5, vf7x\n"
    "_ecossin_02:\n"
        : : : "$8");
}
