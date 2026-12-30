/*
 * tlbfunc.c (original name from .mdebug)
 * PlayStation 2 libkernl EE TLB kernel patch and syscall registration.
 */

#include "sysentry.h"

enum {
    COPY_SLOT,
    LOOKUP_SLOT,
    EXIT_TLB_SLOT,
    FIRST_UNRESOLVED_SLOT
};

/* The copy, lookup and exit handlers are installed before the remaining
 * entry points can be resolved in the newly copied kernel image. */
static struct SysEntry SysEntry[] = {
    { ENTRY_COPY, kCopy },
    { ENTRY_LOOKUP, TLB_CODE },
    { ENTRY_EXIT_TLB, _kExitTLBHandler },
    { ENTRY_PUT_TLB, NULL },
    { ENTRY_SET_TLB, NULL },
    { ENTRY_GET_TLB, NULL },
    { ENTRY_PROBE_TLB, NULL },
    { ENTRY_EXPAND_SPAD, NULL }
};

/* Copy the TLB handler code into kernel memory, flush caches, and register TLB syscalls. */
void InitTLBFunctions(void)
{
    int i;

    setup(SysEntry[COPY_SLOT].num, SysEntry[COPY_SLOT].func);
    Copy(TLB_CODE, tlbsrc, sizeof(tlbsrc));
    FlushCache(WRITEBACK_DCACHE);
    FlushCache(INVALIDATE_ICACHE);
    setup(SysEntry[LOOKUP_SLOT].num, SysEntry[LOOKUP_SLOT].func);
    setup(SysEntry[EXIT_TLB_SLOT].num, SysEntry[EXIT_TLB_SLOT].func);
    for (i = FIRST_UNRESOLVED_SLOT; i < ENTRY_COUNT(SysEntry); i++) {
        setup(SysEntry[i].num, GetEntryAddress(SysEntry[i].num));
    }
}
