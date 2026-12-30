#ifndef LIBCDVD_H
#define LIBCDVD_H

#include "ee.h"

/* Public libcdvd types from the game's types.h. */
typedef void (*CdlCB)();

typedef struct {
    u_char trycount;
    u_char spindlctrl;
    u_char datapattern;
    u_char pad;
} sceCdRMode;

typedef struct {
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} sceCdlLOCCD;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    u_char stat;
    u_char second;
    u_char minute;
    u_char hour;
    u_char pad;
    u_char day;
    u_char month;
    u_char year;
} sceCdCLOCK;

/* Constants and RPC packet type name are ours. */
#define CD_SEARCH_SERVER 0x80000597
#define CD_DISKREADY_SERVER 0x8000059a
#define CD_POFF_CMD 0x80000012
#define CD_CB_EXIT (-1)
#define CD_CMD_SEARCH 1
#define CD_POLL 1
#define CD_NOT_READY 6
#define CD_DISKREADY_RETRY 8 /* guess: mode returning -1 when busy/failed */
#define CD_SYNC_WAIT 60
#define CD_RPC_MMODE 0x22
#define CD_PATH 256
#define CD_SECTOR_SIZE 2048
#define CD_STREAM_READ 2
#define CD_ST_WAIT 8 /* guess: H-sync delay ticks when stream buffer has no sectors */

typedef struct {
    sceCdlFILE file;
    char name[CD_PATH];
    sceCdlFILE *dest;
} CdSearch;

void sceCdDelayThread(u_short time);
CdlCB sceCdCallback(CdlCB func);
void _Cdvd_cbLoop(void);
void _sceCd_cd_read_intr(SifReadEdges *edges);
CdlCB sceCdPOffCallback(CdlCB func, void *data);
int sceCdSearchFile(sceCdlFILE *file, const char *name);

int sceCdSync(int mode);
int sceCdSyncS(int mode);
int sceCdDiskReady(int mode);
int sceCdMmode(int media);
void cmd_sem_init(void);
int _sceCd_scmd_prechk(int command);
void _sceCd_cd_callback(int *cb_num);
int sceCdStream(u_int lbn, u_int sectors, void *buf, u_int command, sceCdRMode *mode);
int sceCdStRead(u_int sectors, u_int *buf, u_int mode, u_int *err);

extern int SCE_CD_debug;
extern int _sceCd_ncmd_semid;
extern int _sceCd_scmd_semid;
extern int _sceCd_c_cb_sem;
extern int _sceCd_ee_read_mode;
extern int sceCdCbfunc_num;
extern int sceCdCbfunc_number;
extern sceSifClientData _sceCd_cd_ncmd;
extern sceSifClientData _sceCd_cd_scmd;
extern int _sceCd_scmdsdata[258];
extern int _sceCd_scmdrdata[264];

#endif
