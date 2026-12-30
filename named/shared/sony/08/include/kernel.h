#ifndef KERNEL_H
#define KERNEL_H
/* Public layouts from the game project (types.h, SLES_501.82). */
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int size_t;
typedef unsigned int u_long128 __attribute__((mode(TI)));
#define NULL ((void *)0)
#define UNCACHED(p) ((void *)((u_int)(p) | 0x20000000))
struct ThreadParam {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u_int attr;
    u_int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

/* Callback type name and signature are ours (guess). */
typedef void (*AlarmHandler)(int, u_short, void *);
int AddIntcHandler(int cause, int (*handler)(), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler(int channel, int (*handler)(), int next);
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);
int CreateSema(struct SemaParam *param);
int DeleteSema(int id);
int SignalSema(int id);
int WaitSema(int id);
int CreateThread(struct ThreadParam *param);
int DeleteThread(int id);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int ChangeThreadPriority(int id, int priority);
int RotateThreadReadyQueue(int priority);
int GetThreadId(void);
int SleepThread(void);
int WakeupThread(int id);
int iWakeupThread(int id);
int SuspendThread(int id);
int iSuspendThread(int id);
int ResumeThread(int id);
extern int _gp;
int iSignalSema(int id);
int PollSema(int id);
int ReferThreadStatus(int tid, struct ThreadParam *info);
void FlushCache(int operation);
int printf(const char *, ...);
int scePrintf(const char *, ...);
void *memcpy(void *, const void *, size_t);
void *memset(void *, int, size_t);
size_t strlen(const char *);
char *strncpy(char *, const char *, size_t);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);

/* EE interrupt masking must retry until COP0 Status.EIE clears. */
#define DI() do { \
    u_int status; \
    do { \
        __asm__("di"); \
        __asm__("sync.p"); \
        __asm__ volatile("mfc0 %0, $12" : "=r"(status)); \
    } while (status & 0x10000); \
} while (0)
#define EI() __asm__("ei")

/* Reconstructed entry points. Signatures without game declarations are guesses. */
int SetAlarm(u_short ticks, AlarmHandler handler, void *arg);
int ReleaseAlarm(int id);
int iSetAlarm(u_short ticks, AlarmHandler handler, void *arg);
int iReleaseAlarm(int id);
int InitThread(void);
int iRotateThreadReadyQueue(int priority);
#endif
