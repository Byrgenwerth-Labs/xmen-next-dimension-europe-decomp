/* memset.c (wrapper name ours). In sony/08 the same code belongs to
 * newlib/libc/machine/r5900/memset.S. */

/* Assembly in the original. Fill $6 bytes at $4 with the low byte of $5.
 * Preserve $4 for the result. $3 is the byte cursor except during the
 * aligned fill, where $7 is the cursor and $3 holds the repeated byte. */
__asm__(
    ".text\n"
    ".set noreorder\n"
    ".globl memset\n"
    ".ent memset\n"
    "memset:\n"
    "    sltiu  $2,$6,8\n"
    "    bnez   $2,.Lbytes\n"
    "     move  $3,$4\n"
    "    andi   $2,$4,15\n"
    "    bnez   $2,.Lbytes\n"
    "     move  $7,$4\n"

    /* Build a halfword and broadcast it into a doubleword. */
    "    andi   $9,$5,0xff\n"
    "    sltiu  $10,$6,32\n"
    "    move   $8,$9\n"
    "    dsll   $3,$8,8\n"
    "    or     $8,$3,$9\n"
    "    pcpyh  $3,$8\n"
    "    bnez   $10,.Ltest8\n"
    "     sltiu $2,$6,8\n"

    /* Replicate once more for two quadword stores per iteration. */
    "    pcpyld $8,$3,$3\n"
    ".Lfill32:\n"
    "    sq     $8,0($7)\n"
    "    addiu  $6,$6,-32\n"
    "    addiu  $7,$7,16\n"
    "    sltiu  $2,$6,32\n"
    "    sq     $8,0($7)\n"
    "    beqz   $2,.Lfill32\n"
    "     addiu $7,$7,16\n"
    "    b      .Ltest8\n"
    "     sltiu $2,$6,8\n"

    /* The branch-likely slot stores only when at least eight bytes remain.
     * Keep the EE loop spacing of the original. */
    ".Ladvance8:\n"
    "    addiu  $6,$6,-8\n"
    "    addiu  $7,$7,8\n"
    "    sltiu  $2,$6,8\n"
    ".Ltest8:\n"
    "    nop\n"
    "    nop\n"
    "    beql   $2,$0,.Ladvance8\n"
    "     sd    $3,0($7)\n"
    "    move   $3,$7\n"

    /* Unaligned buffers and the final 0..7 bytes use count--. */
    ".Lbytes:\n"
    "    lui    $2,0xffff\n"
    "    addiu  $6,$6,-1\n"
    "    ori    $2,$2,0xffff\n"
    "    beq    $6,$2,.Ldone\n"
    "     nop\n"
    "    lui    $2,0xffff\n"
    "    ori    $2,$2,0xffff\n"
    ".Lfill1:\n"
    "    sb     $5,0($3)\n"
    "    addiu  $6,$6,-1\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    bne    $6,$2,.Lfill1\n"
    "     addiu $3,$3,1\n"
    ".Ldone:\n"
    "    jr     $31\n"
    "     move  $2,$4\n"
    ".end memset\n"
    ".set reorder\n"
);
