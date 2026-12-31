/* FileIO private interface. Header name is ours. */
#ifndef FSPRIV_H
#define FSPRIV_H

#include "ee.h"

/* Our names for the FileIO wire commands, queue status and errors. */
enum {
    FS_READ = 2,
    FS_IOCTL = 5,
    FS_DREAD = 11,
    FS_GETSTAT = 12,
    FS_DEVCTL = 23,
    FS_READLINK = 25,
    FS_IOCTL2 = 26,
    FS_POWEROFF = 27,
    FS_INIT = 0xff,
    FS_MAX = 32,
    FS_Q_MAX = 32,
    FS_VERSION_SIZE = 4,
    FS_IOCTL_MAX = 0x400,
    FS_FREE = -1,
    FS_SEND_SIZE = 49 * EE_CACHE_LINE,
    FS_REPLY_SIZE = 17 * EE_CACHE_LINE,
    FS_NOWAIT = 0x8000,
    FS_NOWBDC = 0x20000000,
    FS_QUEUE_STATUS = 1,
    FS_IOCTL_GETRET = 2,
    FS_IOCTL_GETRET64 = 3,
    FS_EBADF = -9,
    FS_EAGAIN = -11,
    FS_ERPC = -0x10001
};

#define FS_SERVICE 0x80000001
#define FS_REPLY_CMD 0x80000011
#define FS_POWER_CMD 0x80000013

typedef void (*scePowerOffHandlerFunc)(void *);

/* Descriptor, callback and request fields from the filestub.c records
 * in fspriv.h. EE addresses occupy one 32-bit word on the wire. */
typedef struct {
    int i_fd;
    u_int i_flag;
    int i_errno;
    void *i_private;
} _sceFsIob;

typedef struct {
    scePowerOffHandlerFunc sceFsPoffCbfunc;
    void *sceFsPoffCbdata;
} _sceFsPoffData;

typedef struct {
    int ee_semid;
    u_int ee_retadr, ee_retsiz;
    int fd;
    u_int addr;
    int size;
    u_int intr_addr;
    int ee_fds;
} _sceFsReadData;

typedef struct {
    int ee_semid;
    u_int ee_retadr, ee_retsiz;
    int fd, cmd;
    u_char arg[FS_IOCTL_MAX];
    void *ret_argadr;
    int ret_argsiz, arglen;
} _sceFsIoctlData;

/* Our names for the common prefix and the overlapping command replies.
 * The result starts at byte 16. A read has a 32-bit result and two DMA
 * fragments, while the 64-bit seek result uses both words at that offset. */
typedef struct {
    int semid;
    int type;
    void *dst;
    u_int size;
} FsReplyHeader;

typedef struct {
    FsReplyHeader hdr;
    int result;
    SifReadEdges edges;
} FsReadReply;

typedef union {
    FsReplyHeader hdr;
    struct {
        FsReplyHeader hdr;
        int result;
    } status;
    struct {
        FsReplyHeader hdr;
        long result;
    } seek;
    FsReadReply read;
    struct {
        FsReplyHeader hdr;
        int result;
        struct sce_dirent *dst;
        struct sce_dirent data;
    } dread;
    struct {
        FsReplyHeader hdr;
        int result;
        struct sce_stat *dst;
        struct sce_stat data;
    } getstat;
    struct {
        FsReplyHeader hdr;
        int result;
        void *dst;
        u_int len;
        u_char data[FS_IOCTL_MAX];
    } ioctl;
    u_char bytes[FS_REPLY_SIZE];
} FsRcvCmd;

/* The other routines in filestub.c own the lock and initialization state. */
extern int _fs_init;
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
_sceFsIob *get_iob(int fd);
void _sceFsIobSemaMK(void);
int _sceFsWaitS(int cmd);
void _sceFsSigSema(void);

extern int _sceFs_q[FS_Q_MAX];
int sceFsInit(void);
int *scePowerOffHandler(scePowerOffHandlerFunc func, void *arg);

#endif
