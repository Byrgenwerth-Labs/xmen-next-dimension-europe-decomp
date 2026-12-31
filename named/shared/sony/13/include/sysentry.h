/* TLB patch interface. Header name is ours. */
#ifndef SYSENTRY_H
#define SYSENTRY_H

#include "ee.h"

#define TLB_CODE ((u_int *)0x80075000)
#define TLB_SRC_WORDS (0x328 / sizeof(u_int))
#define ENTRY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Kernel entry numbers shared by the patch installers. */
#define ENTRY_COPY          0x5a
#define ENTRY_LOOKUP        0x5b
#define ENTRY_EXIT_TLB      0x54
#define ENTRY_PUT_TLB       0x55
#define ENTRY_SET_TLB       0x56
#define ENTRY_GET_TLB       0x57
#define ENTRY_PROBE_TLB     0x58
#define ENTRY_EXPAND_SPAD   0x59

extern u_int tlbsrc[TLB_SRC_WORDS];
void _kExitTLBHandler(void);
int kCopy(u_int *dst, u_int *src, u_int size);
int Copy(u_int *dst, u_int *src, u_int size);
void *GetEntryAddress(int num);

#endif
