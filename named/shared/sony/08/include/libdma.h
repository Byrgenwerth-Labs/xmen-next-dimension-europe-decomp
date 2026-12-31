#ifndef LIBDMA_H
#define LIBDMA_H
/* Public layouts from the game project (types.h, SLES_501.82). */
#include "kernel.h"
typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
    unsigned int p1 : 7;
    unsigned int TAG : 16;
} tD_CHCR;
struct _sceDmaTag {
    u_short qwc;
    u_char mark;
    u_char id;
    struct _sceDmaTag *next;
    u_int p[2];
};
typedef struct _sceDmaTag sceDmaTag;
typedef struct {
    u_char sts;
    u_char std;
    u_char mfd;
    u_char rcycle;
    u_short express;
    u_short notify;
    u_short sqwc;
    u_short tqwc;
    void *rbadr;
    u_int rbmsk;
} sceDmaEnv;
typedef struct {
    tD_CHCR chcr;
    u_int p0[3];
    void *madr;
    u_int p1[3];
    u_int qwc;
    u_int p2[3];
    sceDmaTag *tadr;
    u_int p3[3];
    void *as0;
    u_int p4[3];
    void *as1;
    u_int p5[3];
    u_int p6[4];
    u_int p7[4];
    void *sadr;
    u_int p8[3];
} sceDmaChan;
extern int sceDmaDebugMode;
sceDmaChan *sceDmaGetChan(int id);

/* Reconstructed entry points. Signatures without game declarations are guesses. */
int sceDmaDebug(int mode);
u_int sceDmaPutStallAddr(u_int addr);
void sceDmaSend(sceDmaChan *d, void *tag);
void sceDmaSendN(sceDmaChan *d, void *addr, int size);
void sceDmaSendI(sceDmaChan *d, void *addr, int size);
void sceDmaRecv(sceDmaChan *d);
void sceDmaRecvN(sceDmaChan *d, void *addr, int size);
void sceDmaRecvI(sceDmaChan *d, void *addr, int size);
void sceDmaSendM(void);
int sceDmaSync(sceDmaChan *d, int mode, int timeoutCount);
int sceDmaWatch(sceDmaChan *d, void *addr, int mode, int limit);
int sceDmaSyncN(void);
void sceDmaLastSyncTime(void);
int sceDmaPause(sceDmaChan *d);
int sceDmaRestart(sceDmaChan *d);
int sceDmaCallback(void);
#endif
