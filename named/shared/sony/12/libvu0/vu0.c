/* Vector Unit 0 vector/matrix routines. File name is ours. */
#include "libvu0.h"

/*
 * sceVu0Normalize: normalizes the xyz components of a 4-float vector using VU0
 * macro-mode instructions and clears w to 0. Original is VU0 assembly.
 */
__asm__(
    ".text\n\t"
    ".p2align 2\n\t"
    ".set push\n\t"
    ".set noreorder\n\t"
    ".globl sceVu0Normalize\n\t"
    ".ent sceVu0Normalize\n"
    "sceVu0Normalize:\n\t"
    "lqc2 $vf4, 0($5)\n\t"
    "vmul.xyz $vf5, $vf4, $vf4\n\t"
    "vaddy.x $vf5, $vf5, $vf5y\n\t"
    "vaddz.x $vf5, $vf5, $vf5z\n\t"
    "vsqrt Q, $vf5x\n\t"
    "vwaitq\n\t"
    "vaddq.x $vf5, $vf0, Q\n\t"
    "vnop\n\t"
    "vnop\n\t"
    "vdiv Q, $vf0w, $vf5x\n\t"
    "vsub.xyzw $vf6, $vf0, $vf0\n\t"
    "vwaitq\n\t"
    "vmulq.xyz $vf6, $vf4, Q\n\t"
    "jr $31\n\t"
    "sqc2 $vf6, 0($4)\n\t"
    ".end sceVu0Normalize\n\t"
    ".set pop\n"
);
