/*
 * File name is ours: src/libkernl/tlbfunc.c
 * PlayStation 2 libkernl EE TLB kernel patch and syscall registration.
 */

#include "ee.h"

#define TLB_CODE ((void *)0x80075000)
#define TLB_SRC_WORDS (0x328 / sizeof(u_int))
#define TLB_SYS_ENTRY_COUNT 8
#define ENTRY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Syscall installation entry (number and handler); type and field names are ours (guess). */
typedef struct {
    int num;
    void *func;
} SysEntryInfo;

extern SysEntryInfo SysEntry[TLB_SYS_ENTRY_COUNT];
extern u_int tlbsrc[TLB_SRC_WORDS];

extern void Copy(void *dst, void *src, int size);
extern void *GetEntryAddress(int num);
extern void setup(int num, void *func);

/* Copy the TLB handler code into kernel memory, flush caches, and register TLB syscalls. */
void InitTLBFunctions(void)
{
    int i;

    setup(SysEntry[0].num, SysEntry[0].func);
    Copy(TLB_CODE, tlbsrc, sizeof(tlbsrc));
    FlushCache(WRITEBACK_DCACHE);
    FlushCache(INVALIDATE_ICACHE);
    setup(SysEntry[1].num, SysEntry[1].func);
    setup(SysEntry[2].num, SysEntry[2].func);
    for (i = 3; i < ENTRY_COUNT(SysEntry); i++) {
        setup(SysEntry[i].num, GetEntryAddress(SysEntry[i].num));
    }
}
