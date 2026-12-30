/*
 * File name is ours: src/libkernl/initsys.c
 * PlayStation 2 libkernl syscall table discovery and kernel library initialization.
 */

#include "ee.h"

#define SYSCALL_FIND_ADDR 0x83

/* Syscall installation entry (number and handler); type and field names are ours (guess). */
typedef struct {
    int num;
    void *func;
} SysEntryInfo;

extern SysEntryInfo SysEntry;
extern void **_SyscallEntry;

extern void setup(int num, void *func);
extern void **FindAddress(void *target);
/* Without a name in this program (gcc2_compiled. at 0x22f4c8); this one isn't the program's. */
extern void supplement_crt0(void);
extern void InitAlarm(void);
extern void InitThread(void);
extern void InitExecPS2(void);
extern void InitTLBFunctions(void);

/* Scan kernel memory from 0x80000000 for target pointer and return its address (guess). */
void *kFindAddress(void *target)
{
    void **addr = (void **)0x80000000;

    while (*addr != target) {
        addr++;
    }
    return addr;
}

/* Install kFindAddress as a temporary syscall to locate and return the kernel syscall table base. */
void **GetSystemCallTableEntry(void)
{
    setup(SysEntry.num, SysEntry.func);
    return FindAddress(kFindAddress) - SYSCALL_FIND_ADDR;
}

/* Invoke SetSyscall (0x74) to register a syscall handler and return its table slot address. */
void **_setup(int num, void *func)
{
    /* Syscall 0x74 (SetSyscall) requires assembly. */
    __asm__(
        "addiu $3, $0, 0x74\n\t"
        "syscall"
        :
        : "r"(num), "r"(func)
        : "memory"
    );
    return _SyscallEntry + num;
}

/* Initialize EE kernel library subsystems during crt0 startup. */
void _InitSys(void)
{
    supplement_crt0();
    GetSystemCallTableEntry();
    InitAlarm();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
}
