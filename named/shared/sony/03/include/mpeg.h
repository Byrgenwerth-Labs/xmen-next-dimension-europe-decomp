/* Header name ours. Public types from the game types.h. */
#ifndef MPEG_H
#define MPEG_H
#include "ee.h"
typedef struct {
    u_char y[256];
    u_char cb[64];
    u_char cr[64];
} sceIpuRAW8;
typedef struct {
    short y[256];
    short cb[64];
    short cr[64];
} sceIpuRAW16;
typedef struct {
    u_int pix[256];
} sceIpuRGB32;
typedef enum { sceMpegStrM2V = 0, sceMpegStrIPU = 1, sceMpegStrPCM = 2, sceMpegStrADPCM = 3, sceMpegStrDATA = 4 } sceMpegStrType;
typedef enum { sceMpegCbError = 0, sceMpegCbNodata = 1, sceMpegCbStopDMA = 2, sceMpegCbRestartDMA = 3, sceMpegCbBackground = 4, sceMpegCbTimeStamp = 5, sceMpegCbStr = 6 } sceMpegCbType;
typedef struct {
    sceMpegCbType type;
    char *errMessage;
} sceMpegCbDataError;
typedef struct {
    sceMpegCbType type;
    long pts;
    long dts;
} sceMpegCbDataTimeStamp;
typedef struct {
    sceMpegCbType type;
    u_char *header;
    u_char *data;
    u_int len;
    long pts;
    long dts;
} sceMpegCbDataStr;
typedef union {
    sceMpegCbType type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData;
typedef struct {
    int width;
    int height;
    int frameCount;
    long pts;
    long dts;
    u_long flags;
    long pts2nd;
    long dts2nd;
    u_long flags2nd;
    void *sys;
} sceMpeg;
typedef int (*sceMpegCallback)();

/* Private type and field names are ours. Field meanings are guesses based on use. */
typedef struct MpegSys MpegSys;
typedef struct {
    u_char *base;
    u_int size;
    u_char *next, *dynamic;
} MpegArena;
void _alalcInit(MpegArena *, u_char *, u_int);
void _alalcSetDynamic(MpegArena *);
void _alalcFree(MpegArena *);
void *_alalcAlloc(MpegSys *, MpegArena *, u_int, u_int);
u_int _alalcRest(MpegArena *);
void _Error(MpegSys *, const char *, ...);
typedef struct {
    sceMpegCallback func;
    void *data, *gp;
} MpegHook;
typedef struct {
    u_long id, mask;
    MpegHook hook;
} MpegStream;
enum { STREAM_COUNT = 64, DECODE_ALL = -1, NO_PTS = -1,
       TOP_FIELD = 1, BOTTOM_FIELD = 2, FRAME = 3,
       END_SEQUENCE = 0, I_PICTURE, P_PICTURE, B_PICTURE, D_PICTURE };
typedef struct {
    u_char unknown[40];
    int valid;
    u_char rest[60];
} MpegRef;
typedef struct {
    MpegRef *first, *second;
    void *unknown;
    MpegRef *frame;
} MpegRefSet;

/* Offsets verified by accesses in the creation, reset and picture paths.
   Unknown ranges are opaque, including the decoder state following the frames. */
struct MpegSys {
    int end, pending, started;
    MpegHook callbacks[7];
    MpegStream *streams;
    int nstreams;
    u_char unknown68[36];
    int useGap;
    long gap;
    int lastFrame;
    long time;
    int timeValid;
    int ni, np, nb;
    int countI, countP, countB, frameBase;
    int rgb;
    int center[6];
    int width, height, firstField;
    void *image;
    int outputWidth, outputHeight, blocks;
    int broken;
    long ptm;
    int hasPtm;
    int unknown114[3];
    MpegArena arena;
    int frameCount, unknown134, secondField;
    u_char unknown13c[80];
    int pictureStructure;
    u_char unknown190[64];
    MpegRefSet refs[3];
    MpegRef pictures[9];
    u_char unknown5a8[0x834 - 0x5a8];
    void *scratch;
    int outputReady;
    u_char unknown83c[36];
    int fieldMode;
    int unknown864, unknown868, unknown86c;
    sceMpeg *owner;
    u_char unknown874[0x10a0 - 0x874];
    int abort;
    u_char unknown10a4[28];
};
void _Error1(MpegSys *, const char *, u_int);
void _clearOnce(MpegSys *);
void _clearEach(MpegSys *);
void _initSeqAgain(MpegSys *);
int _defStopDMA();
int _defRestartDMA();
void _sendDataToIPU(MpegSys *, u_char *, int);
int sceMpegReset(sceMpeg *);
int sceMpegClearRefBuff(sceMpeg *);
int _nextHeader(MpegSys *);
int _updateRefImage(MpegSys *, int);
int _decPicture(MpegSys *);
void _outputFrame(MpegSys *, int, int);
void _lastFrame(MpegSys *);
int _dispatchMpegCbNodata(sceMpeg *);
int _sceMpegFlush(sceMpeg *);
#endif
