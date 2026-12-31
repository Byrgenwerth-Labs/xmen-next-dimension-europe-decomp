#ifndef MPEGPRIV_H
#define MPEGPRIV_H
#include "libmpeg.h"

/* Private names and field meanings are ours (guess). */
enum { MAX_STREAMS = 64, TOP_FIELD = 1, BOTTOM_FIELD, FRAME_PICTURE,
       DECODE_ALL = -1, MB_SIZE = 16 };
typedef struct {
    u_int base, size, next, dynamic;
} MpegArena;
typedef struct {
    sceMpegCallback func;
    void *arg;
} MpegHandler;
typedef struct {
    u_long id, mask;
    sceMpegCallback func;
    void *arg;
} MpegStream;
typedef struct {
    int end, frames, started;
    MpegHandler callback[7];
    MpegStream *streams;
    int nstreams;
    u_int reserved[9];
    int useGap;
    long gap;
    int lastIndex;
    long lastPts;
    int flags;
    int ni, np, nb, icount, pcount, bcount;
    int skipped, rgb;
    int center[6];
    int dispWidth, dispHeight, structure;
    void *image;
    int width, height, mbcount;
    int brokenLink;
    long ptm;
    int usePtm, sequence[3];
    MpegArena arena;
} MpegSystem;
typedef struct {
    u_int storage[10];
    int valid;
    u_int tail[15];
} MpegReference;

extern MpegReference *_forwFrame, *_forwTop, *_forwBot;
extern MpegReference *_backFrame, *_backTop, *_backBot;
extern MpegReference *_zFrame, *_zTop, *_zBot;
extern MpegReference _refFrame0, _refFrame1, _refFrame2;
extern MpegReference _refTop0, _refTop1, _refTop2, _refBot0, _refBot1, _refBot2;
extern int _totalFrames, _picture_structure, _isSecondField, _isOutputPicture;
extern sceMpeg *_theSceMpeg;
extern u_char *_bsDatap;
extern int _bsDataSize;
void sceIpuInit(void);
void _alalcInit(MpegArena *, u_char *, int);
int _alalcSetDynamic(MpegArena *);
void _alalcFree(MpegArena *);
void *_alalcAlloc(MpegArena *, u_int, u_int);
u_int _alalcRest(MpegArena *);
void _Error(const char *);
void _Error1(const char *, void *);
int _defStopDMA(), _defRestartDMA();
int _dispatchMpegCallback(sceMpeg *, sceMpegCbData *);
int _dispatchMpegCbNodata(sceMpeg *);
void _sendDataToIPU(u_char *, int);
void _clearOnce(void), _clearEach(void);
void _initSeqAgain(void);
int _nextHeader(void);
void _lastFrame(int);
int _updateRefImage(int);
int _decPicture(int, int);
void _outputFrame(int, int);
int _sceMpegFlush(sceMpeg *);
#endif
