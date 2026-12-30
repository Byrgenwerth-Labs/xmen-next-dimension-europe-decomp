/* .mdebug puts both VU0 memory accessors in devvu1.c. The libdev directory is a guess. */
#include "devvu.h"

/* VU0 assembly. Write the quadword at a1 to VU address a0.
 * Stage the two halves on an aligned stack slot for LQ. */
__asm__(
    ".text\n.set noreorder\n"
    ".globl sceVu0MemWriteQ\n.ent sceVu0MemWriteQ\n"
    "sceVu0MemWriteQ:\n"
    "    ld    $2,8($5)\n"
    "    addiu $sp,$sp,-16\n"
    "    ld    $3,0($5)\n"
    "    andi  $4,$4,0xffff\n"
    "    sd    $2,8($sp)\n"
    "    cfc2  $6,$vi1\n"
    "    sd    $3,0($sp)\n"
    "    qmfc2 $5,$vf1\n"
    "    lq    $2,0($sp)\n"
    "    qmtc2 $2,$vf1\n"
    "    ctc2  $4,$vi1\n"
    "    vsqi.xyzw $vf1,($vi1++)\n"
    /* Restore both borrowed registers. */
    "    ctc2  $6,$vi1\n"
    "    qmtc2 $5,$vf1\n"
    "    jr    $31\n"
    "     addiu $sp,$sp,16\n"
    ".end sceVu0MemWriteQ\n.set reorder\n"
);

/* VU0 assembly. Read VU address a1 into the two halves at a0.
 * Preserve VF1 and VI1, then return the destination pointer. */
__asm__(
    ".text\n.set noreorder\n"
    ".globl sceVu0MemReadQ\n.ent sceVu0MemReadQ\n"
    "sceVu0MemReadQ:\n"
    "    cfc2  $6,$vi1\n"
    "    qmfc2 $3,$vf1\n"
    "    addiu $sp,$sp,-16\n"
    "    andi  $5,$5,0xffff\n"
    "    ctc2  $5,$vi1\n"
    "    vlqi.xyzw $vf1,($vi1++)\n"
    "    qmfc2 $2,$vf1\n"
    "    ctc2  $6,$vi1\n"
    "    qmtc2 $3,$vf1\n"
    /* SQ requires alignment. Only the two SD operations touch a0. */
    "    sq    $2,0($sp)\n"
    "    move  $2,$4\n"
    "    ld    $3,0($sp)\n"
    "    ld    $5,8($sp)\n"
    "    sd    $3,0($4)\n"
    "    sd    $5,8($4)\n"
    "    jr    $31\n"
    "     addiu $sp,$sp,16\n"
    ".end sceVu0MemReadQ\n.set reorder\n"
);
