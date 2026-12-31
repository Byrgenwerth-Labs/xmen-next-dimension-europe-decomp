/*
 * initsys.c (original name from .mdebug)
 * PlayStation 2 libkernl syscall table discovery and kernel library initialization.
 */

#include "ee.h"

#define SYSCALL_SET 0x74
#define SYSCALL_FIND_ADDR 0x83
#define KERNEL_BASE 0x80000000U

extern void **FindAddress(void *target);
extern void supplement_crt0(void);
extern void InitAlarm(void);
extern void InitThread(void);
extern void InitExecPS2(void);

/* Scan kernel memory from 0x80000000 for target pointer and return its address (guess). */
static void *kFindAddress(void *target)
{
    void **addr = (void **)KERNEL_BASE;

    while (*addr != target) {
        addr++;
    }
    return addr;
}

/* The third word of this 12-byte record is zero. Its purpose is unknown. */
static InitSysEntry SysEntry = { SYSCALL_FIND_ADDR, kFindAddress, 0 };

/* Install kFindAddress as a temporary syscall to locate and return the kernel syscall table base. */
static void **GetSystemCallTableEntry(void)
{
    setup(SysEntry.num, SysEntry.func);
    return FindAddress(kFindAddress) - SYSCALL_FIND_ADDR;
}

/* Use the EE SetSyscall assembly veneer and return the installed slot. */
void **_setup(int num, void *func)
{
    __asm__(
        "addiu $3, $0, %2\n\t"
        "syscall"
        :
        : "r"(num), "r"(func), "I"(SYSCALL_SET)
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
