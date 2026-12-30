#ifndef LIBMC_H
#define LIBMC_H

#include "ee.h"

/* RPC packet types and constant names are ours. */
enum {
    MC_GET_INFO = 1,
    MC_OPEN = 2,
    MC_CLOSE = 3,
    MC_SEEK = 4,
    MC_READ = 5,
    MC_WRITE = 6,
    MC_FLUSH = 10,
    MC_CHDIR = 12,
    MC_GET_DIR = 13,
    MC_SET_INFO = 14,
    MC_DELETE = 15,
    MC_FORMAT = 16,
    MC_UNFORMAT = 17,
    MC_ENT_SPACE = 18,
    MC_RENAME = 19,
    MC_PRIORITY = 20,
    MC_SLOT_MAX = 21,
    MC_NEW_CARD = 53,
    MC_INIT = 254
};

enum {
    MC_SYNC_DELAY = 60,
    MC_PATH = 1024,
    MC_INLINE = 16,
    MC_INFO_MASK = 7,
    MC_NEW_NAME = 16,
    MC_UNBOUND = -100,
    MC_OLD_SERV = -120,
    MC_OLD_MAN = -121,
    MC_BUSY = -200,
    MC_BAD_NAME = -210,
    MC_SERV_VERSION = 0x20a,
    MC_MAN_VERSION = 0x20e
};

#define MC_SERVER 0x80000400

typedef struct {
    int fd, port, slot, size, offset;
    u_int mode;
    const void *buffer;
    void *next;
    u_char data[MC_INLINE];
} McOrd;

typedef struct {
    int port, slot, mode, maxent;
    void *table;
    char name[MC_PATH];
} McFname;

typedef union {
    SifReadEdges edges;
    struct {
        int type, freeBlocks;
        int reserved[34];
        int format;
    } info;
    u_char packet[192];
} McNext;

/* Public type from the game's types.h. */
typedef struct {
    struct {
        u_char Resv2;
        u_char Sec;
        u_char Min;
        u_char Hour;
        u_char Day;
        u_char Month;
        u_short Year;
    } _Create;
    struct {
        u_char Resv2;
        u_char Sec;
        u_char Min;
        u_char Hour;
        u_char Day;
        u_char Month;
        u_short Year;
    } _Modify;
    u_int FileSizeByte;
    u_short AttrFile;
    u_short Reserve1;
    u_int Reserve2;
    u_int PdaAplNo;
    u_char EntryName[32];
} __attribute__((aligned(64))) sceMcTblGetDir;

void mceIntrReadFixAlign(void *arg);
void mceGetInfoApdx(void *arg);
void mceStorePwd(void *arg);

int sceMcInit(void);
int sceMcEnd(void);
int sceMcChangeThreadPriority(int priority);
int sceMcGetSlotMax(int port);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int origin);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
void mcHearAlarm(int id, u_short time, void *arg);
void mcDelayThread(u_short time);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcUdCheckNewCard(void);
int sceMcGetDir(int port, int slot, const char *name, u_int mode,
                int maxent, sceMcTblGetDir *table);
int sceMcChdir(int port, int slot, const char *name, char *pwd);
int sceMcFormat(int port, int slot);
int sceMcDelete(int port, int slot, const char *name);
int sceMcFlush(int fd);
int sceMcSetFileInfo(int port, int slot, const char *name,
                     const void *info, int flags);
int sceMcRename(int port, int slot, const char *name, const char *newName);
int sceMcUnformat(int port, int slot);
int sceMcGetEntSpace(int port, int slot, const char *name);

#endif
