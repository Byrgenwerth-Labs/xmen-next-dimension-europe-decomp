#ifndef LIBMC_H
#define LIBMC_H
#include "ee.h"

/* RPC packet types and constant names are ours. */
enum {
    MC_GET_INFO = 1, MC_OPEN, MC_CLOSE, MC_SEEK, MC_READ, MC_WRITE,
    MC_FLUSH = 10, MC_CHDIR = 12, MC_GET_DIR, MC_SET_INFO, MC_DELETE,
    MC_FORMAT, MC_UNFORMAT, MC_ENT_SPACE, MC_RENAME, MC_PRIORITY,
    MC_SLOT_MAX, MC_INIT = 254
};
enum {
    MC_POLL_DELAY = 100000, MC_PATH = 1024, MC_INLINE = 16, MC_INFO_MASK = 7, MC_NEW_NAME = 16,
    MC_UNBOUND = -100, MC_OLD_SERV = -120, MC_OLD_MAN = -121,
    MC_SERV_VERSION = 0x20a, MC_MAN_VERSION = 0x20e
};
#define MC_SERVER 0x80000400

typedef struct {
    int fd, port, slot, size, offset;
    unsigned int mode;
    const void *buffer;
    void *next;
    unsigned char data[MC_INLINE];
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
    unsigned char packet[192];
} McNext;

int sceMcInit(void);
sceSifClientData *_lmcGetClientPtr(int **result, int **cmd);
int sceMcChangeThreadPriority(int priority);
int sceMcGetSlotMax(int port);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int origin);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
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
