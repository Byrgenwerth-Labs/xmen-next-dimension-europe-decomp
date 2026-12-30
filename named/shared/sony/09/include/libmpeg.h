#include "libipu.h"

/* Public layouts from the game headers. */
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

#include "mpegvar.h"
enum { TOP_FIELD = 1, BOTTOM_FIELD, FRAME_PICTURE };
enum { I_TYPE = 1, P_TYPE, B_TYPE };
enum { PICTURE_START = 0x100, SLICE_FIRST, SLICE_LAST = 0x1af, USER_DATA = 0x1b2,
       SEQUENCE_HEADER, EXTENSION_START = 0x1b5, SEQUENCE_END = 0x1b7, GOP_START };
enum { MBAI_TABLE, MBTYPE_TABLE, MOTION_TABLE, DMV_TABLE };
enum { MOTION_FIELD = 1, MOTION_FRAME, MOTION_DMV };
#define MPEG_TIMEOUT 5000
#define MB_BYTES 384
#define MB_QWC 24
#define MB_RGB_QWC 64
#define MPEG_SYS(mp) ((MpegSystem *)(mp)->sys)

/* Internal names and interpretations ours (guess). Layout from sceMpegCreate,
 * callback dispatch and the output paths. */
typedef struct {
    sceIpuRAW8 *data;
    int width, height, widthMB, heightMB;
    long pts, dts;
    int valid, type, structure, progressiveSeq, progressiveFrame, topFirst, repeat;
    int centerX[3], centerY[3], displayWidth, displayHeight;
} RefImage;

typedef struct {
    int (*func)(sceMpeg *, sceMpegCbData *, void *);
    void *arg;
} MpegCB;
typedef struct {
    u_char *base, *current, *limit, *dynamic;
} MpegAlloc;
typedef struct {
    int state, mode, outputState;
    MpegCB callbacks[7];
    void *streams;
    int streamCount;
    sceIpuDmaEnv dma;
    int interpolate;
    long framePeriod;
    int prevPts;
    long fields;
    int halfTicks, decodeMode[3], decodedI, decodedP, decodedB;
    int firstOutput, convertRGB;
    int centerX[3], centerY[3], displayWidth, displayHeight;
    int firstStructure;
    void *output;
    int outWidth, outHeight, outBlocks, discontinuity;
    long pendingPts;
    int pending;
    sceIpuRAW8 *frames[3];
    MpegAlloc alloc;
} MpegSystem;

extern sceMpeg *_theSceMpeg;
extern RefImage *_forwFrame, *_backFrame, *_zFrame, *_curFrame;
extern RefImage *_forwTop, *_backTop, *_zTop, *_curTop;
extern RefImage *_forwBot, *_backBot, *_zBot, *_curBot;
extern RefImage _refFrame0, _refFrame1, _refFrame2;
extern RefImage _refTop0, _refTop1, _refTop2;
extern RefImage _refBot0, _refBot1, _refBot2;
extern int _isTop32dirty;
extern u_int _showCount[16];
extern u_char defIQM[64], defNIQM[64];
/* Our name for the 16-byte EE source-chain tag. In REF and REFE transfers
 * only the low half carries a descriptor. */
typedef struct {
    u_long descriptor;
    u_long data;
} MpegDmaTag;
extern MpegDmaTag *_sprtag;
extern void *_refBlockp;
extern int _dispatchMpegCallback(sceMpeg *, sceMpegCbData *);
extern int _dispatchMpegCbNodata(sceMpeg *);
extern void _alalcFree(MpegAlloc *);
extern void *_alalcAlloc(MpegAlloc *, int, int);
extern void _ipuSetMPEG1(int);
extern int _RefImageInit(RefImage *, int, int);
extern void _ErrMessage(char *);
void _Error(char *);
void _Error1(char *, int);
void _initSeq(sceMpeg *);
void _sequenceHeader(void);
void _sequenceExtension(void);
void _sequenceDisplayExtension(void);
void _sequenceScalableExtension(void);
void _unknown_extension(void);
void _pictureSpatialScalableExtension(void);
void _pictureTemporalScalableExtension(void);
void _pictureHeader(void);
void _pictureCodingExtension(void);
void _pictureDisplayExtension(void);
void _groupOfPicturesHeader(void);
void _quantMatrixExtension(void);
void _copyrightExtension(void);
void _extensionAndUserData(void);
void _extrainfo(void);
void _dispRefImage(RefImage *, int);
void _dispRefImageField(RefImage *, RefImage *, int);
void _csc_storeRefImage(RefImage *);
void _sendIpuCommand(u_int);
void _waitIpuIdle(void);
long _waitIpuIdle64(void);
int _ipuVdec(int);
u_int _peepBit(int);
u_int _nextBit(int);
void _flushBuf(int);
void _nextStartCode(void);
int _dmVector(void);
void _motionVector(int *, int *, int, int, int, int, int);
void _motionVectors(int [2][2][2], int *, int [2][2], int, int, int, int, int, int, int);
int _sliceB(void);

/* Motion prediction work area. Private fields are our guesses except for the assembler offsets.
 * Four luma and four chroma passes per macroblock, double buffered. */
typedef struct {
    void *c;
    int fx_int;
    int cu, cd, sadd;
    u_char *left, *right;
} RefArgs;
typedef void (*RefFunc)(RefArgs *);
typedef struct {
    u_char *scratch;
    sceIpuRAW16 *decoded;
    sceIpuRAW8 *left[4], *right[4];
    RefFunc luma[4], chroma[4];
    RefArgs y[4], uv[4];
    sceIpuRAW8 *dest;
    int count, intra, fieldDct, predict, skip;
} MBWork;
typedef struct {
    MBWork work[2];
    int index, pending;
} MBControl;
extern MBControl _mbcont;
#define MB (_mbcont.work[_mbcont.index])
#define DMA_TAG(addr,id,qwc) (((u_long)PHYS(addr) << 32) | ((u_long)(id) << 28) | (u_int)(qwc))

#define MB_INTRA 1
#define MB_PATTERN 2
#define MB_BACKWARD 4
#define MB_FORWARD 8
#define MB_QUANT 16
#define MB_STUFFING 34
#define MB_ESCAPE 35

/* Names ours. Predictors are indexed by vector, direction and component. */
typedef int Predictors[2][2][2];
typedef int FieldSelect[2][2];
enum { SLICE_DONE, SLICE_RETRY, SLICE_ERROR, SLICE_NEXT };
void _rix_000(RefArgs *);
void _rix_001(RefArgs *);
void _rix_010(RefArgs *);
void _rix_011(RefArgs *);
void _rix_100(RefArgs *);
void _rix_101(RefArgs *);
void _rix_110(RefArgs *);
void _rix_111(RefArgs *);
void _ri0_000(RefArgs *);
void _ri0_001(RefArgs *);
void _ri0_010(RefArgs *);
void _ri0_011(RefArgs *);
void _ri0_100(RefArgs *);
void _ri0_101(RefArgs *);
void _ri0_110(RefArgs *);
void _ri0_111(RefArgs *);
extern void _copyRefImage(sceIpuRAW8 *, void *);
extern void _copyAddRefImage(sceIpuRAW8 *, void *, sceIpuRAW16 *);
void _getAllRefs(int, int, int, int, Predictors, FieldSelect, int *);
void _getRef0(RefImage *, int, int, int, int, int, int, int, int, int, int);
void _dualPrimeVector(int [2][2], int *, int, int);
int _waitBdecOut(void);
int _mbAddressIncrement(void);
