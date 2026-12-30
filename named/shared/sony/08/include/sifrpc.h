#ifndef SIFRPC_H
#define SIFRPC_H
/* Public layouts from the game project (types.h, SLES_501.82). */
#include "kernel.h"
typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    unsigned int daddr;
    unsigned int fcode;
    unsigned int opt;
} sceSifCmdHdr;
typedef void (*sceSifCmdHandler)();
typedef struct {
    sceSifCmdHandler func;
    void *data;
} sceSifCmdData;
typedef struct {
    sceSifCmdHdr chdr;
    void *newaddr;
} sceSifCmdCSData;
typedef struct {
    sceSifCmdHdr chdr;
    int rno;
    unsigned int value;
} sceSifCmdSRData;
typedef struct {
    sceSifCmdHdr chdr;
    int size;
    int flag;
    char arg[80];
} sceSifCmdResetData;
typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;
struct _sif_rpc_data {
    void *paddr;
    unsigned int pid;
    int tid;
    unsigned int mode;
};
typedef struct _sif_rpc_data sceSifRpcData;
typedef void (*sceSifEndFunc)();
struct _sif_client_data {
    struct _sif_rpc_data rpcd;
    unsigned int command;
    void *buff;
    void *cbuff;
    sceSifEndFunc func;
    void *para;
    struct _sif_serve_data *serve;
};
typedef struct _sif_client_data sceSifClientData;
struct _sif_receive_data {
    struct _sif_rpc_data rpcd;
    void *src;
    void *dest;
    int size;
};
typedef struct _sif_receive_data sceSifReceiveData;
typedef void *(*sceSifRpcFunc)();
struct _sif_serve_data {
    unsigned int command;
    sceSifRpcFunc func;
    void *buff;
    int size;
    sceSifRpcFunc cfunc;
    void *cbuff;
    int csize;
    sceSifClientData *client;
    void *paddr;
    unsigned int fno;
    void *receive;
    int rsize;
    int rmode;
    unsigned int rid;
    struct _sif_serve_data *link;
    struct _sif_serve_data *next;
    struct _sif_queue_data *base;
};
typedef struct _sif_serve_data sceSifServeData;
struct _sif_queue_data {
    int key;
    int active;
    struct _sif_serve_data *link;
    struct _sif_serve_data *start;
    struct _sif_serve_data *end;
    struct _sif_queue_data *next;
};
typedef struct _sif_queue_data sceSifQueueData;
void sceSifInitRpc(unsigned int mode);
int sceSifCheckStatRpc(sceSifClientData *);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifDmaStat(unsigned int id);
unsigned int sceSifSendCmd(unsigned int command, void *packet, int size, void *from, void *to, int length);
void sceSifAddCmdHandler(unsigned int command, sceSifCmdHandler handler, void *data);
void sceSifSetCmdBuffer(sceSifCmdData *buffer, int size);
int sceSifGetSreg(int number);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifInitIopHeap(void);
void *sceSifAllocIopHeap(unsigned int size);
int sceSifFreeIopHeap(void *addr);
int sceSifLoadFileReset(void);
int sceSifLoadModule(const char *name, int args, const char *argp);
unsigned int isceSifSendCmd(unsigned int, void *, int, void *, void *, int);
void sceSifInitCmd(void);
u_int sceSifGetReg(u_int);
void sceSifSetReg(u_int, u_int);
void sceSifWriteBackDCache(void *, int);
int sceSifCallRpc(sceSifClientData *, u_int, u_int, void *, int, void *, int, sceSifEndFunc, void *);
int sceSifBindRpc(sceSifClientData *, u_int, u_int);
enum { SIF_NOWAIT = 1, SIF_NOCACHE = 2 };
void sceSifExitRpc(void);
void sceSifStopDma(void);
void sceTtyInit(void);
int memcmp(const void *, const void *, size_t);

/* Reconstructed entry points. Signatures without game declarations are guesses. */
int sceSifResetIop(const char *arg, int flag);
int sceSifLoadModuleBuffer(void *module, int args, const char *argp);
void sceSifSetRpcQueue(sceSifQueueData *queue, int key);
void sceSifRegisterRpc(sceSifServeData *server, u_int command, sceSifRpcFunc func,
                       void *buff, sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *queue);
sceSifServeData *sceSifRemoveRpc(sceSifServeData *server, sceSifQueueData *queue);
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *queue);
sceSifServeData *sceSifGetNextRequest(sceSifQueueData *queue);
void sceSifExecRequest(sceSifServeData *server);
#endif
