#ifndef LIBMPEG_H
#define LIBMPEG_H

#include "libipu.h"

/* Public libmpeg types from the game headers. */
typedef enum {
    sceMpegStrM2V = 0,
    sceMpegStrIPU = 1,
    sceMpegStrPCM = 2,
    sceMpegStrADPCM = 3,
    sceMpegStrDATA = 4
} sceMpegStrType;

typedef enum {
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6
} sceMpegCbType;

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

typedef int (*sceMpegCallback)(sceMpeg *, sceMpegCbData *, void *);

#define MPEG_TIMEOUT 5000
#define MB_QWC      24
#define MB_RGB_QWC  64
#define CSC_MAX_MB  1023
#define ERROR_LENGTH 256
#define OUTPUT_DONE 2
#define FLAG_STRUCTURE 3
#define FLAG_REPEAT    5
#define FLAG_TOP_FIRST 6
#define FLAG_PROGRESSIVE_FRAME 7
#define FLAG_PROGRESSIVE_SEQ   8
#define DISPLAY_MASK   0xf
#define SPR_BASE    0x70000000

/* Chained CSC DMA channel-3 handler state: type and field names are ours. */
typedef struct {
    int count;
    int error;
    int mbc;
    u_int madr;
    int total;
} CscDmaState;

/* Chained DMA channel-4 handler state: type and field names are ours. */
typedef struct {
    u_int qwc;
    u_int madr;
} Ch4DmaState;

/* Internal libmpeg constants: names are ours. */
enum {
    TOP_FIELD = 1,
    BOTTOM_FIELD = 2,
    FRAME_PICTURE = 3
};

enum {
    END_SEQUENCE = 0,
    I_PICTURE = 1,
    P_PICTURE = 2,
    B_PICTURE = 3,
    D_PICTURE = 4
};

enum {
    MBAI_TABLE = 0,
    MBTYPE_TABLE = 1,
    MOTION_TABLE = 2,
    DMV_TABLE = 3
};

enum {
    MOTION_FIELD = 1,
    MOTION_FRAME = 2,
    MOTION_16X8 = 2,
    MOTION_DMV = 3
};

enum {
    MV_FIELD = 0,
    MV_FRAME = 1
};

enum {
    PICTURE_START = 0x100,
    SLICE_FIRST = 0x101,
    SLICE_LAST = 0x1af,
    SEQUENCE_HEADER = 0x1b3,
    SEQUENCE_END = 0x1b7,
    GOP_START = 0x1b8
};

enum {
    PTM_PENDING = 1,
    PTM_READY = 2
};

enum {
    SLICE_DONE = 0,
    SLICE_RETRY = 1,
    SLICE_ERROR = 2,
    SLICE_NEXT = 3
};

#define TEMPORAL_BITS 10
#define MB_WIDTH 16
#define MB_HEIGHT 16
#define FIELD_ROWS 8
#define C_WIDTH 8
#define Y_SIZE (MB_WIDTH * MB_HEIGHT)
#define MB_SIZE sizeof(sceIpuRAW8)
#define MB_INTRA    1
#define MB_PATTERN  2
#define MB_BACKWARD 4
#define MB_FORWARD  8
#define MB_QUANT    16
#define MB_STUFFING 34
#define MB_ESCAPE   35

#define HALF_MV(x)      (((x) > 0 ? (x) + 1 : (x)) >> 1)
#define THREE_HALVES(x) (((x) * 3 + ((x) > 0 ? 1 : 0)) >> 1)
#define MB(sys)         ((sys)->mbcont.work[(sys)->mbcont.index])

/* Motion predictor and field selector array names are ours. */
typedef int Predictors[2][2][2];
typedef int FieldSelect[2][2];

#define DECODE_ALL (-1)
#define NO_PTS     (-1L)
#define STREAM_COUNT 64
#define IPU_SCRATCH  ((void *)0x70003600)
#define MB_SCRATCH_BYTES 0x1800
#define MB_AREA_BYTES    0x1b00
#define MAX_DMA_CHUNK    0xfff40
#define MAX_VERTICAL_SIZE 2800
#define CHROMA_420       1
#define DEFAULT_MATRIX_COEFF 5
#define PROFILE_MAIN_HIGH   0x44
#define PROFILE_MAIN_MAIN   0x48
#define PROFILE_SIMPLE_MAIN 0x58
#define QM_QWC           4

/* PSS start codes and default stream key: names are ours (guess for default key). */
#define PSS_START_PREFIX 0x000001
#define PSS_END_CODE     0x000001b9
#define PSS_PACK_CODE    0x000001ba
#define PSS_DEFAULT_STREAM_ID 0x000000bdff000000UL

/* Internal libmpeg structures: type and field names are ours. */
typedef struct {
    sceIpuRAW8 *data;
    int width;
    int height;
    int widthMB;
    int heightMB;
    long pts;
    long dts;
    int valid;
    int type;
    int structure;
    int progressiveSeq;
    int progressiveFrame;
    int topFirst;
    int repeat;
    int centerX[3];
    int centerY[3];
    int displayWidth;
    int displayHeight;
} RefImage;

typedef struct {
    RefImage *forw;
    RefImage *back;
    RefImage *z;
    RefImage *cur;
} MpegRefSet;

typedef struct {
    sceMpegCallback func;
    void *arg;
} MpegCB;

typedef struct {
    u_long id;
    u_long mask;
    sceMpegCallback func;
    void *arg;
} MpegStream;

typedef struct {
    u_char *base;
    u_char *current;
    u_char *limit;
    u_char *dynamic;
} MpegAlloc;

/* Motion prediction work area : type and field names are ours. */
typedef struct {
    short *c;
    int fx_int;
    int cu;
    int cd;
    int sadd;
    u_char *left;
    u_char *right;
} RefArgs;

typedef void (*RefFunc)(RefArgs *);

typedef struct {
    u_char *scratch;
    sceIpuRAW16 *decoded;
    sceIpuRAW8 *left[4];
    sceIpuRAW8 *right[4];
    RefFunc luma[4];
    RefFunc chroma[4];
    RefArgs y[4];
    RefArgs uv[4];
    sceIpuRAW8 *dest;
    int count;
    int intra;
    int pattern;
    int predict;
    int skip;
} MBWork;

typedef struct {
    MBWork work[2];
    int index;
    int pending;
} MBControl;

typedef struct {
    int end;                    /* 0x000 */
    int pending;                /* 0x004 */
    int started;                /* 0x008 */
    MpegCB callbacks[7];        /* 0x00c */
    MpegStream *streams;        /* 0x044 */
    int nstreams;               /* 0x048 */
    sceIpuDmaEnv dma;           /* 0x04c */
    int interpolatePts;         /* 0x070 */
    long framePeriod;           /* 0x078 */
    int previousPts;            /* 0x080 */
    long displayFields;         /* 0x088 */
    int halfTicks;              /* 0x090 */
    int ni;                     /* 0x094 */
    int np;                     /* 0x098 */
    int nb;                     /* 0x09c */
    int countI;                 /* 0x0a0 */
    int countP;                 /* 0x0a4 */
    int countB;                 /* 0x0a8 */
    int frameBase;              /* 0x0ac */
    int rgb;                    /* 0x0b0 */
    int center[6];              /* 0x0b4 */
    int width;                  /* 0x0cc */
    int height;                 /* 0x0d0 */
    int firstField;             /* 0x0d4 */
    void *image;                /* 0x0d8 */
    int outputWidth;            /* 0x0dc */
    int outputHeight;           /* 0x0e0 */
    int blocks;                 /* 0x0e4 */
    int broken;                 /* 0x0e8 */
    long ptm;                   /* 0x0f0 */
    int hasPtm;                 /* 0x0f8 */
    sceIpuRAW8 *frames[3];      /* 0x0fc */
    MpegAlloc arena;            /* 0x108 */
    int frameCount;             /* 0x118 */
    int isError;                /* 0x11c */
    int secondField;            /* 0x120 */
    int horizontalSize;         /* 0x124 */
    int verticalSize;           /* 0x128 */
    int widthMB;                /* 0x12c */
    int heightMB;               /* 0x130 */
    int bitRate;                /* 0x134 */
    int vbvBufferSize;          /* 0x138 */
    int progressiveSequence;    /* 0x13c */
    int chromaFormat;           /* 0x140 */
    int matrixCoefficients;     /* 0x144 */
    int displayHorizontalSize;  /* 0x148 */
    int displayVerticalSize;    /* 0x14c */
    int pictureCodingType;      /* 0x150 */
    int fullPelForward;         /* 0x154 */
    int forwardFCode;           /* 0x158 */
    int fullPelBackward;        /* 0x15c */
    int backwardFCode;          /* 0x160 */
    int fCode[2][2];            /* 0x164 */
    int pictureStructure;       /* 0x174 */
    int topFieldFirst;          /* 0x178 */
    int framePredFrameDct;      /* 0x17c */
    int concealmentMotionVectors; /* 0x180 */
    int repeatFirstField;       /* 0x184 */
    int progressiveFrame;       /* 0x188 */
    int frameCenterX[3];        /* 0x18c */
    int frameCenterY[3];        /* 0x198 */
    int closedGop;              /* 0x1a4 */
    int brokenLink;             /* 0x1a8 */
    int temporalIndex;          /* 0x1ac */
    int resetDC;                /* 0x1b0 */
    int quantScale;             /* 0x1b4 */
    MpegRefSet refs[3];         /* 0x1b8 */
    RefImage pictures[9];       /* 0x1e8 */
    MBControl mbcont;           /* 0x590 */
    int isTop32dirty;           /* 0x818 */
    sceIpuRAW16 *scratch;       /* 0x81c */
    int outputReady;            /* 0x820 */
    long pts;                   /* 0x828 */
    long dts;                   /* 0x830 */
    u_int top32;                /* 0x838 */
    int top32len;               /* 0x83c */
    int loadIntraQM;            /* 0x840 */
    int loadNonIntraQM;         /* 0x844 */
    int mpeg2;                  /* 0x848 */
    int temporalBase;           /* 0x84c */
    int maxTemporalIndex;       /* 0x850 */
    int newGop;                 /* 0x854 */
    sceMpeg *owner;             /* 0x858 */
    u_char pad85c[0x24];        /* 0x85c */
    u_char dmaTagBuf[0x840];    /* 0x880 */
} MpegSys;

/* Internal PSS demuxer state: type and field names are ours (guess). */
typedef struct {
    u_long cache;
    u_char *start;
    u_char *current;
    int validBits;
    u_long bits;
    u_char *base;
    u_char *limit;
    int size;
} MpegSysBit;

typedef struct {
    u_long id;
    u_int packetLength;
    u_int flags;
    long pts;
    long dts;
    int dataOff;
    u_int len;
    int headerOff;
    u_char pad2c[0x0c];
} MpegPes;

typedef struct {
    u_char pad00[0x18];
    MpegPes pes;
} MpegPack;

/* Public libmpeg entry points. */
void sceMpegInit(void);
int sceMpegCreate(sceMpeg *mp, u_char *work, int size);
void sceMpegAddBs(sceMpeg *mp, u_char *data, int size);
void sceMpegReset(sceMpeg *mp);
int sceMpegClearRefBuff(sceMpeg *mp);
void sceMpegSetImageBuff(sceMpeg *mp, void *image);
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *base, int bsize);

/* Internal libmpeg helpers across object files. */
extern u_char _defIQM[64];
extern u_char _defNIQM[64];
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
extern int _isDirty[10];
extern u_int _showCount[16];

void _sysbitInit(MpegSysBit *sb, u_char *pss, u_char *base, int bsize);
u_int _sysbitNext(MpegSysBit *sb, int bits);
u_char *_sysbitPtr(MpegSysBit *sb, int offset);
void _pack_header(MpegSysBit *sb, MpegPack *pack);
int _PES_packet(MpegSys *sys, MpegSysBit *sb, MpegPes *pes);

void _alalcInit(MpegAlloc *arena, u_char *buf, u_int size);
void _alalcSetDynamic(MpegAlloc *arena);
void _alalcFree(MpegAlloc *arena);
void *_alalcAlloc(MpegSys *sys, MpegAlloc *arena, int size, int align);

void _ErrMessage(char *msg);
void _Error(MpegSys *sys, char *msg);
void _Error1(MpegSys *sys, char *fmt, u_int arg);
void _sendDataToIPU(MpegSys *sys, u_char *data, int size);
void _clearOnce(MpegSys *sys);
void _clearEach(MpegSys *sys);
void _initSeqAgain(MpegSys *sys);
void _lastFrame(MpegSys *sys);
int _sceMpegFlush(sceMpeg *mp);
int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata);
int _dispatchMpegCbNodata(sceMpeg *mp);
void _ipuSetMPEG1(int isMpeg1);

void _sequenceHeader(MpegSys *sys);
void _initSeq(sceMpeg *mp);
void _initRefImages(RefImage *f0, RefImage *f1, RefImage *f2,
                    RefImage *t0, RefImage *t1, RefImage *t2,
                    RefImage *b0, RefImage *b1, RefImage *b2,
                    sceIpuRAW8 *buf0, sceIpuRAW8 *buf1, sceIpuRAW8 *buf2,
                    int width, int height);
int _RefImageInit(RefImage *img, int width, int height);
void _sequenceExtension(MpegSys *sys);
void _sequenceDisplayExtension(MpegSys *sys);

u_int _nextBit(MpegSys *sys, int bits);
u_int _peepBit(MpegSys *sys, int bits);
void _flushBuf(MpegSys *sys, int bits);
int _ipuVdec(MpegSys *sys, int table);
void _waitIpuIdle(MpegSys *sys);
long _waitIpuIdle64(MpegSys *sys);
void _sendIpuCommand(MpegSys *sys, u_int cmd);
void _nextStartCode(MpegSys *sys);
int _sliceB(MpegSys *sys);
void _extrainfo(MpegSys *sys);
void _pictureHeader(MpegSys *sys);
void _pictureCodingExtension(MpegSys *sys);
void _groupOfPicturesHeader(MpegSys *sys);
void _quantMatrixExtension(MpegSys *sys);
void _pictureDisplayExtension(MpegSys *sys);
void _motionVectors(MpegSys *sys, Predictors pmv, int *dmv, FieldSelect select,
                    int s, int count, int format, int hCode, int vCode, int dual, int scale);
void _motionVector(MpegSys *sys, int *pmv, int *dmv, int hCode, int vCode,
                   int dual, int scale, int fullPel);
int _pictureData0(MpegSys *sys);
void _extensionAndUserData(MpegSys *sys);
int _nextHeader(MpegSys *sys);
int _updateRefImage(MpegSys *sys, int isSecond);
int _decPicture(MpegSys *sys);
void _outputFrame(MpegSys *sys, int frameCount, int pending);
void _dispRefImage(MpegSys *sys, RefImage *img, int frame);
void _dispRefImageField(MpegSys *sys, RefImage *top, RefImage *bot, int frame);
void _cpr8(MpegSys *sys, RefImage *image);
void _csc_storeRefImage(MpegSys *sys, RefImage *image);
void _copyRefImage(sceIpuRAW8 *dst, void *src);
void _copyAddRefImage(sceIpuRAW8 *dst, void *src, sceIpuRAW16 *res);

void _getAllRefs(MpegSys *sys, int bx, int by, int mbType, int motionType,
                 Predictors pmv, FieldSelect motionVertFieldSel, int *dmvector);
void _getRef0(MpegSys *sys, RefImage *ref, int sfield, int dfield,
              int yoff, int h, int bx, int by,
              int dx, int dy, int fieldFlag, int averageFlag);
int _waitBdecOut(MpegSys *sys);
void _dualPrimeVector(MpegSys *sys, int derived[2][2], int *dmv, int x, int y);
int _mbAddressIncrement(MpegSys *sys);

int _defStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);
int _defRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);

#endif
