#ifndef EE_H
#define EE_H

/* Public EE and SIF types from the game's types.h. */
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int size_t;
typedef int long128 __attribute__((mode(TI)));
typedef unsigned int u_long128 __attribute__((mode(TI)));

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

typedef void (*sceSifCmdHandler)();

struct _sif_rpc_data {
    void *paddr;
    u_int pid;
    int tid;
    u_int mode;
};
typedef struct _sif_rpc_data sceSifRpcData;

typedef void (*sceSifEndFunc)();

struct _sif_serve_data;

struct _sif_client_data {
    struct _sif_rpc_data rpcd;
    u_int command;
    void *buff;
    void *cbuff;
    sceSifEndFunc func;
    void *para;
    struct _sif_serve_data *serve;
};
typedef struct _sif_client_data sceSifClientData;

typedef struct {
    u_int data;
    u_int addr;
    u_int size;
    u_int mode;
} sceSifDmaData;

/* Type name is ours: unaligned head/tail DMA read edges. */
typedef struct {
    int firstSize, lastSize;
    u_char *firstDst, *lastDst;
    u_char first[64], last[64];
} SifReadEdges;

#define NULL ((void *)0)
#define PHYS(p) ((u_int)(p) & 0x0fffffff)
#define UNCACHED(p) ((void *)((u_int)(p) | 0x20000000))
#define DMA_ALIGN __attribute__((aligned(64)))
#define SIF_BIND_DELAY 0x100000
#define SIF_RPC_NOWAIT 1
#define WRITEBACK_DCACHE 0
#define INTC_VBLANK_E 3

/* EE integer varargs occupy consecutive 64-bit slots; type name is ours. */
typedef struct {
    int word;
    int hi;
} EeVaSlot;

typedef EeVaSlot *va_list;
#define EE_ARG_REGS 8
#define va_start(ap, last) \
    ((ap) = (va_list)__builtin_next_arg(last) - (EE_ARG_REGS - __builtin_args_info(2)))
#define va_arg(ap, type) ((type)((ap)++, (ap)[-1].word))
#define va_end(ap) ((void)0)

/* EE sync instruction: original code uses assembly here for DMA tag ordering. */
#define SYNC() __asm__("sync" : : : "memory")

/* Memory-mapped 32-bit EE port. */
#define EE_REG32(addr) (*(u_int *)(addr))

/* Our C accessors for repeated device reads and ordered DMA handoffs. */
u_int eeRead32(const u_int *port);
long eeRead64(const long *port);
void eeWrite32(u_int *port, u_int value);

/* Exit EE interrupt handler (sync + ei): assembly for special instructions. */
#define ExitHandler() __asm__("sync\n\tei" : : : "memory")

int DIntr(void);
int EIntr(void);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler2(int channel, int (*handler)(), int next, void *arg);
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);
void FlushCache(int operation);
int CreateSema(struct SemaParam *param);
int DeleteSema(int sid);
int SignalSema(int sid);
int iSignalSema(int sid);
int WaitSema(int sid);
int PollSema(int sid);
int GetThreadId(void);
int SleepThread(void);
int iWakeupThread(int tid);
int SetAlarm(u_short time, void (*handler)(int, u_short, void *), void *arg);
void ExitDeleteThread(void);
int ReferThreadStatus(int tid, struct ThreadParam *param);
void SyncDCache(void *start, void *end);

void sceSifInitRpc(u_int mode);
int sceSifBindRpc(sceSifClientData *client, u_int id, int mode);
int sceSifCallRpc(sceSifClientData *client, u_int func, int mode,
                  void *send, int ssize, void *recv, int rsize,
                  sceSifEndFunc end, void *param);
int sceSifCheckStatRpc(sceSifClientData *client);
void sceSifWriteBackDCache(const void *addr, int size);
u_int sceSifSetDma(sceSifDmaData *data, int count);
int sceSifDmaStat(u_int id);
void sceSifAddCmdHandler(u_int cid, sceSifCmdHandler handler, void *harg);
void sceSifRemoveCmdHandler(u_int cid);

int printf(const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);
void scePrintf(const char *fmt, ...);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
char *strncpy(char *dst, const char *src, size_t n);
void *malloc(size_t size);
void free(void *ptr);

#endif
