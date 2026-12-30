#ifndef EE_H
#define EE_H

/* ee.h is our header name. Public EE and SIF types from the game's types.h. */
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

typedef struct {
    u_int psize : 8;
    u_int dsize : 24;
    u_int daddr;
    u_int fcode;
    u_int opt;
} sceSifCmdHdr;

enum { SIF_CMD_PKT_QWORDS = 7 };
/* Our view of a SIF command as a header or as complete DMA quadwords. */
typedef union {
    sceSifCmdHdr hdr;
    u_long128 words[SIF_CMD_PKT_QWORDS];
} SifCmdPacket;

typedef void (*sceSifCmdHandler)();

typedef struct {
    sceSifCmdHandler func;
    void *data;
} sceSifCmdData;

/* Command table fields from the sifcmd.c records in sif.h. */
typedef struct {
    void *cpbuffer;
    void *sbuffer;
    void *obuffer;
    sceSifCmdData *sysdata;
    int ssize;
    sceSifCmdData *userdata;
    int usize;
    u_int *sreg;
} sceSifCmdDataTable;

typedef struct {
    sceSifCmdHdr chdr;
    void *newaddr;
} sceSifCmdCSData;

typedef struct {
    sceSifCmdHdr chdr;
    int rno;
    u_int value;
} sceSifCmdSRData;

typedef struct {
    sceSifCmdHdr chdr;
    int size;
    int flag;
    char arg[80];
} sceSifCmdResetData;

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

/* Public file status and directory entry types from the game's types.h. */
struct sce_stat {
    u_int st_mode;
    u_int st_attr;
    u_int st_size;
    u_char st_ctime[8];
    u_char st_atime[8];
    u_char st_mtime[8];
    u_int st_hisize;
    u_int st_private[6];
};

struct sce_dirent {
    struct sce_stat d_stat;
    char d_name[256];
    void *d_private;
};

/* Type name is ours: unaligned head/tail DMA read edges. */
typedef struct {
    int firstSize, lastSize;
    u_char *firstDst, *lastDst;
    u_char first[64], last[64];
} SifReadEdges;

/* EE DMAC channel and status registers; type and field names are ours. */
typedef struct {
    u_int chcr;
} DmacChannelReg;

typedef struct {
    u_int stat;
} DmacStatReg;

#define NULL ((void *)0)
#define UNCACHED(p) ((void *)((u_int)(p) | 0x20000000))
#define D5_CHCR (((DmacChannelReg *)0x1000c000)->chcr)
#define D_STAT (((DmacStatReg *)0x1000e010)->stat)
#define DMAC_SIF0 5

/* EE assembly to sample a memory-mapped DMAC register. */
#define READ_DMAC(reg) \
    ({ u_int sample; \
       __asm__("lw %0,0(%1)" : "=&r"(sample) : "r"(&(reg)) : "memory"); \
       sample; })

#define EE_CACHE_LINE 64
#define DMA_ALIGN __attribute__((aligned(EE_CACHE_LINE)))
#define SIF_BIND_DELAY 0x100000
#define SIF_RPC_NOWAIT 1
#define WRITEBACK_DCACHE 0
#define INVALIDATE_ICACHE 2
#define INTC_VBLANK_E 3

/* Exit EE interrupt handler (sync + ei): original is assembly for special instructions. */
#define ExitHandler() __asm__("sync\n\tei" : : : "memory")

int DIntr(void);
int EIntr(void);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler(int channel, int (*handler)(), int next);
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
int _ExecPS2(void *entry, void *gp, int argc, char **argv);
int ExecPS2(void *entry, void *gp, int argc, char **argv);
void _LoadExecPS2(const char *filename, int argc, char **argv);
void LoadExecPS2(const char *filename, int argc, char **argv);
void _ExecOSD(int argc, char **argv);
void ExecOSD(int argc, char **argv);

/* TLB patch installer entry . */
struct SysEntry {
    int num;
    void *func;
};

/* Our name for the initsys.c record. The third field is a guess. */
typedef struct {
    int num;
    void *func;
    u_int reserved;
} InitSysEntry;

extern void **_SyscallEntry;
void setup(int num, void *func);
void InitTLBFunctions(void);

void sceSifInitCmd(void);
void sceSifInitRpc(u_int mode);
int sceSifBindRpc(sceSifClientData *client, u_int id, int mode);
int sceSifCallRpc(sceSifClientData *client, u_int func, int mode,
                  void *send, int ssize, void *recv, int rsize,
                  sceSifEndFunc end, void *param);
int sceSifCheckStatRpc(sceSifClientData *client);
void sceSifWriteBackDCache(const void *addr, int size);
u_int sceSifSetDma(sceSifDmaData *data, int count);
int sceSifDmaStat(u_int id);
void sceSifStopDma(void);
void sceSifAddCmdHandler(u_int cid, sceSifCmdHandler handler, void *harg);
void sceSifRemoveCmdHandler(u_int cid);
void sceSifSetDChain(void);
void isceSifSetDChain(void);
u_int sceSifGetReg(u_int reg);
int sceSifSetReg(u_int reg, u_int val);
u_int sceSifSendCmd(u_int cid, void *pkt, int pktsize, void *src, void *dest, int size);
int _sceSifLoadModuleBuffer(void *ptr, int args, const char *argp, int *result);
int sceSifStopModule(int id, int args, const char *argp, int *result);
int sceSifResetIop(const char *arg, int flag);
int sceSifSyncIop(void);

int sceRead(int fd, void *buf, int size);
int sceIoctl(int fd, int cmd, void *arg);

int printf(const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);
void scePrintf(const char *fmt, ...);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
char *strncpy(char *dst, const char *src, size_t n);
void *malloc(size_t size);
void free(void *ptr);

#endif
