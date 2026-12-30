#ifndef LIBMPEG_H
#define LIBMPEG_H

#include "ee.h"

/* Public libipu and libmpeg types from the game headers. */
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

typedef struct {
    u_short pix[256];
} sceIpuRGB16;

typedef struct {
    u_int d4madr;
    u_int d4tadr;
    u_int d4qwc;
    u_int d4chcr;
    u_int d3madr;
    u_int d3qwc;
    u_int d3chcr;
    u_int ipubp;
    u_int ipuctrl;
} sceIpuDmaEnv;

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

typedef int (*sceMpegCallback)();

/* EE DMAC / IPU MMIO register layout: type name is ours, addresses . */
typedef struct {
    u_int reg;
} EeReg32;

typedef struct {
    long reg;
} EeReg64;

/* EE IPU_BP bitfield layout (EE User's Manual): type name is ours. */
typedef struct {
    u_int bp : 7;
    u_int pad0 : 1;
    u_int ifc : 4;
    u_int pad1 : 4;
    u_int fp : 2;
    u_int pad2 : 14;
} IpuBpReg;

#define IPU_CMD     (((EeReg32 *)0x10002000)->reg)
#define IPU_CMD64   (((EeReg64 *)0x10002000)->reg)
#define IPU_CTRL    (((EeReg32 *)0x10002010)->reg)
#define IPU_BP      (((EeReg32 *)0x10002020)->reg)
#define IPU_BP_REG  ((IpuBpReg *)0x10002020)
#define IPU_TOP     (((EeReg64 *)0x10002030)->reg)
#define D3_CHCR     (((EeReg32 *)0x1000b000)->reg)
#define D3_MADR     (((EeReg32 *)0x1000b010)->reg)
#define D3_QWC      (((EeReg32 *)0x1000b020)->reg)
#define D4_CHCR     (((EeReg32 *)0x1000b400)->reg)
#define D4_MADR     (((EeReg32 *)0x1000b410)->reg)
#define D4_QWC      (((EeReg32 *)0x1000b420)->reg)
#define D4_TADR     (((EeReg32 *)0x1000b430)->reg)
#define D8_CHCR     (((EeReg32 *)0x1000d000)->reg)
#define D8_MADR     (((EeReg32 *)0x1000d010)->reg)
#define D8_QWC      (((EeReg32 *)0x1000d020)->reg)
#define D8_SADR     (((EeReg32 *)0x1000d080)->reg)
#define D9_CHCR     (((EeReg32 *)0x1000d400)->reg)
#define D9_MADR     (((EeReg32 *)0x1000d410)->reg)
#define D9_QWC      (((EeReg32 *)0x1000d420)->reg)
#define D9_TADR     (((EeReg32 *)0x1000d430)->reg)
#define D9_SADR     (((EeReg32 *)0x1000d480)->reg)
#define D_STAT      (((EeReg32 *)0x1000e010)->reg)
#define D_ENABLER   (((EeReg32 *)0x1000f520)->reg)
#define D_ENABLEW   (((EeReg32 *)0x1000f590)->reg)
#define IPU_BUSY    0x80000000
#define IPU_RESET   0x40000000
#define IPU_ECD     0x4000
#define IPU_BCLR    0
#define IPU_BDEC    0x20000000
#define IPU_VDEC    0x30000000
#define IPU_FDEC    0x40000000
#define IPU_SETIQ   0x50000000
#define IPU_SETNIQ  0x58000000
#define IPU_CSC     0x70000000
#define IPU_CMD_ID  28
#define IPU_PCT     24
#define IPU_QST     22
#define IPU_IVF     21
#define IPU_AS      20
#define IPU_IDP     16
#define MPEG_TIMEOUT 5000
#define DMA_SUSPEND 0x10000
#define DMA_START   0x100
#define DMA_TO_DEVICE 1
#define DMA_CHAIN   4
#define DMA_SPR     0x80000000
#define DMA_IPU_FROM 3
#define DMA_IPU_TO  4
#define DMA_REF     3
#define DMA_REFE    0
#define MAX_DMA_QWC 0xffff
#define MB_QWC      24
#define MB_RGB_QWC  64
#define CSC_MAX_MB  1023
#define ERROR_LENGTH 256
#define OUTPUT_DONE 2
#define FLAG_REPEAT    5
#define FLAG_TOP_FIRST 6
#define DISPLAY_MASK   0xf
#define SPR_BASE    0x70000000
#define WAIT_WHILE(test) do { while (test) { } } while (0)
#define DMA_TAG(addr, id, qwc) (((u_long)PHYS(addr) << 32) | ((u_long)(id) << 28) | (u_int)(qwc))

/* 128-bit EE DMA tag written via lower 64 bits: type name is ours. */
typedef struct {
    u_long lo;
    u_long hi;
} DmaTag;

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
    void *c;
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
    int fieldDct;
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
    int useGap;                 /* 0x070 */
    long gap;                   /* 0x078 */
    int lastFrame;              /* 0x080 */
    long time;                  /* 0x088 */
    int timeValid;              /* 0x090 */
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
    int isOutputPicture;        /* 0x1b0: DC reset flag (kept as isOutputPicture for existing mpeg.c) */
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
    int fieldMode;              /* 0x848: MPEG-2 flag (kept as fieldMode for existing mpeg.c) */
    int unknown84c;             /* 0x84c: temporal reference base (kept as unknown84c for existing mpeg.c) */
    int unknown850;             /* 0x850: max temporal index (kept as unknown850 for existing mpeg.c) */
    int unknown854;             /* 0x854: new GOP flag (kept as unknown854 for existing mpeg.c) */
    sceMpeg *owner;             /* 0x858 */
    u_char pad85c[0x24];        /* 0x85c */
    u_char dmaTagBuf[0x840];    /* 0x880 */
} MpegSys;

/* Internal PSS demuxer state: type and field names are ours (guess). */
typedef struct {
    u_char pad00[0x18];
    u_long bits;
    u_char pad20[0x10];
} MpegSysBit;

typedef struct {
    u_long id;
    u_long pad08;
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

/* Public libmpeg and libipu entry points. */
void sceIpuInit(void);
int sceIpuSync(int mode, int timeout);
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
extern RefFunc _rix[8];
extern RefFunc _ri0[8];
extern int _isDirty[16];
extern u_int _showCount[16];

void _sysbitInit(MpegSysBit *sb, u_char *pss, u_char *base, int bsize);
u_int _sysbitNext(MpegSysBit *sb, int bits);
u_char *_sysbitPtr(MpegSysBit *sb, int offset);
void _pack_header(MpegSysBit *sb, MpegPack *pack);
void _PES_packet(MpegSys *sys, MpegSysBit *sb, MpegPes *pes);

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
void _setDefaultQM(MpegSys *sys, u_int cmd, u_char *qm);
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
void _updateTempTackData(MpegSys *sys, int temporal);
void _groupOfPicturesHeader(MpegSys *sys);
void _quantMatrixExtension(MpegSys *sys);
void _pictureDisplayExtension(MpegSys *sys);
void _motionVectors(MpegSys *sys, Predictors pmv, int *dmv, FieldSelect select,
                    int s, int count, int format, int hCode, int vCode, int dual, int scale);
void _motionVector(MpegSys *sys, int *pmv, int *dmv, int hCode, int vCode,
                   int dual, int scale, int fullPel);
void receiveDataFromIPU(void *dst, int size);
int _pictureData0(MpegSys *sys);
void _extensionAndUserData(MpegSys *sys);
int _nextHeader(MpegSys *sys);
int _updateRefImage(MpegSys *sys, int isSecond);
int _decPicture(MpegSys *sys);
void _outputFrame(MpegSys *sys, int frameCount, int pending);
void _dispRefImage(MpegSys *sys, RefImage *img, int frame);
void _dispRefImageField(MpegSys *sys, RefImage *top, RefImage *bot, int frame);
void dmaRefImage(MpegSys *sys);
void _doCSC(MpegSys *sys, void *dst, int mbc);
void _doCSC2(MpegSys *sys, void *dst, int mbc);
int _ch4dma(int ch, void *arg, void *addr);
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
