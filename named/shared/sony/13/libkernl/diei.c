/* diei.c (original name from .mdebug), EE interrupt control. */
#include "ee.h"

/* EE COP0 assembly. Return the previous interrupt enable state and
 * repeat DI until the EIE bit in Status stays clear after SYNC.P. */
__asm__(
    ".text\n"
    ".set push\n"
    ".set noreorder\n"
    ".equ EIE_HI, 1\n"            /* EIE is bit 16 of COP0 Status. */
    ".p2align 3\n"
    ".globl DIntr\n"
    ".ent DIntr\n"
    "DIntr:\n"
    "    mfc0  $3, $12\n"
    "    lui   $2, EIE_HI\n"
    "    and   $3, $3, $2\n"
    "    beqz  $3, .Ldisabled\n"
    "     sltu $4, $0, $3\n"      /* Preserve the old state across retries. */
    ".p2align 3\n"
    ".Ldisable:\n"
    "    di\n"
    "    sync.p\n"
    "    mfc0  $2, $12\n"
    "    lui   $3, EIE_HI\n"
    "    and   $2, $2, $3\n"
    "    bnez  $2, .Ldisable\n"
    "     nop\n"
    "    jr    $31\n"
    "     move $2, $4\n"
    ".Ldisabled:\n"
    "    move  $4, $0\n"
    "    jr    $31\n"
    "     move $2, $4\n"
    ".end DIntr\n"
    ".set pop\n"
);
