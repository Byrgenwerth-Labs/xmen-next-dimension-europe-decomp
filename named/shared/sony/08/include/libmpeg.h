#ifndef LIBMPEG_H
#define LIBMPEG_H
/* Public layouts from the game project (types.h, SLES_501.82). */
#include "kernel.h"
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
    u_int pix[32];
} sceIpuINDX4;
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
/* Guess from the generated returns and callers that ignore the result.
 * Init, Reset and SetDecodeMode are declared void here. */
void sceMpegInit(void);
int sceMpegCreate(sceMpeg *mp, u_char *work, int size);
int sceMpegDelete(sceMpeg *mp);
void sceMpegReset(sceMpeg *mp);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
int sceMpegGetPicture(sceMpeg *mp, sceIpuRGB32 *rgb32, int mbcount);
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb);
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *top, int ring_size);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback callback, void *anyData);
sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, sceMpegStrType type, int ch, sceMpegCallback callback, void *anyData);

/* Reconstructed entry points. Signatures without game declarations are guesses. */
void sceMpegAddBs(sceMpeg *mp, u_char *data, int size);
int sceMpegGetPictureRAW8(sceMpeg *mp, sceIpuRAW8 *raw, int mbcount);
int sceMpegGetPictureRAW8xy(sceMpeg *mp, sceIpuRAW8 *raw, int x, int y);
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb);
int sceMpegClearRefBuff(sceMpeg *mp);
void sceMpegSetDefaultPtsGap(sceMpeg *mp, long gap);
void sceMpegResetDefaultPtsGap(sceMpeg *mp);
void sceMpegSetImageBuff(void *image);
int sceMpegDispWidth(sceMpeg *mp);
int sceMpegDispHeight(sceMpeg *mp);
int *sceMpegDispCenterOffX(sceMpeg *mp);
int *sceMpegDispCenterOffY(sceMpeg *mp);
int sceSetBrokenLink(sceMpeg *mp, int broken);
void sceSetPtm(sceMpeg *mp, long ptm);
#endif
