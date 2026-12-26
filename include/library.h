// The functions of the libraries that the game calls. Their files have no records, so the parameters are from general knowledge; written by hand
#ifndef LIBRARY_H
#define LIBRARY_H

#include "types.h"

#define FLT_MAX 3.40282347e+38f
#define FLT_EPSILON 1.19209290e-07F

extern "C" {
// C library
void __assert(const char *file, int line, const char *condition);    // what the assert() of assert.h calls
double atof(const char *s);
int abs(int n);
int atoi(const char *s);
void exit(int status);
void free(void *p);
char *index(const char *s, int c);
void *malloc(unsigned int size);
void *memalign(unsigned int alignment, unsigned int size);
int memcmp(const void *a, const void *b, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
void *memset(void *dst, int c, unsigned int n);
int printf(const char *format, ...);
void qsort(void *base, unsigned int n, unsigned int size, int (*compare)(const void *, const void *));
int rand();
int sprintf(char *buf, const char *format, ...);
int sscanf(const char *str, const char *format, ...);
int strcasecmp(const char *a, const char *b);
char *strcat(char *dst, const char *src);
char *strchr(const char *s, int c);
int strcmp(const char *a, const char *b);
char *strcpy(char *dst, const char *src);
unsigned int strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned int n);
char *strncpy(char *dst, const char *src, unsigned int n);
char *strrchr(const char *s, int c);
char *strstr(const char *s, const char *find);

// newlib's ctype.h, as far as the game uses it
extern const char _ctype_[];
#define _U 1
#define _L 2
#define islower(c) ((_ctype_ + 1)[(unsigned int) (c)] & _L)
#define toupper(c) ({ int __x = (c); islower(__x) ? (__x - 'a' + 'A') : __x; })

// Mathematics
float acosf(float x);
float asinf(float x);
float atan2f(float y, float x);
float ceilf(float x);
double cos(double x);
float cosf(float x);
double floor(double x);
float fmodf(float x, float y);
float logf(float x);
float powf(float x, float y);
double sin(double x);
float sinf(float x);
float sqrtf(float x);
float tanf(float x);

// Kernel
int AddDmacHandler(int channel, int (*handler)(int), int next);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int ChangeThreadPriority(int id, int priority);
int CreateSema(SemaParam *param);
int CreateThread(ThreadParam *param);
int DeleteSema(int id);
int DeleteThread(int id);
int DIntr();
int DisableDmac(int channel);
int DisableIntc(int cause);
int EIntr();
int EnableDmac(int channel);
int EnableIntc(int cause);
void FlushCache(int operation);
int GetThreadId();
unsigned long GsGetIMR();
unsigned long GsPutIMR(unsigned long imr);
int RemoveDmacHandler(int channel, int id);
int RemoveIntcHandler(int cause, int id);
int RotateThreadReadyQueue(int priority);
int SignalSema(int id);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int WaitSema(int id);

extern void *_gp;                               // the linker's: only its address means something, the middle of the small data. A thread starts with it in $gp

#define WRITEBACK_DCACHE 0                      // FlushCache
// AddIntcHandler: an interrupt of the GS, the start of the vertical blank, one of the interface of vector unit 1
#define INTC_GS 0
#define INTC_VBLANK_S 2
#define INTC_VIF1 5
#define DMAC_GIF 2                              // AddDmacHandler

#define SYNC() __asm__ __volatile__("sync.l")               // eekernel.h: waits until all writes to the memory are done
#define SYNC_P() __asm__ __volatile__("sync.p")             // the same for the instructions in front of it. Our name
#define ExitHandler() __asm__ __volatile__("sync.l; ei")    // eekernel.h: the end of an interrupt handler

// Files and disc
int sceCdGetError();
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdSeek(unsigned int lbn);
int sceCdStInit(unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr);
int sceCdStRead(unsigned int sectors, unsigned int *buf, unsigned int mode, unsigned int *err);
int sceCdStStart(unsigned int lbn, sceCdRMode *mode);
int sceCdStStop();
int sceCdSync(int mode);
int sceClose(int fd);
int sceFsReset();
int sceLseek(int fd, int offset, int where);
int sceOpen(const char *name, int flags, ...);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);

// How sceOpen opens a file, and where sceLseek counts from
#define SCE_RDONLY 0x0001
#define SCE_RDWR 0x0003
#define SCE_CREAT 0x0200
#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2

// sceCdInit; sceCdMmode; and the members spindlctrl and datapattern of sceCdRMode. SCECdSpinStm is from general knowledge of libcdvd, the others stand in the sources of related games
#define SCECdINIT 0
#define SCECdCD 1
#define SCECdSpinStm 0
#define SCECdSecS2048 0
#define STMBLK 1                                // sceCdStRead: wait for the data

// Memory card, pad and sound
int sceMcChdir(int port, int slot, const char *name, char *pwd);
int sceMcClose(int fd);
int sceMcFormat(int port, int slot);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcInit();
int sceMcMkdir(int port, int slot, const char *name);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcRead(int fd, void *buf, int size);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcUnformat(int port, int slot);
int sceMcWrite(int fd, const void *buf, int size);

// The kind of a memory card that sceMcGetInfo gives, and the results of its commands and of sceMcInit (libmc.h)
#define sceMcTypePS2 2
#define sceMcResSucceed 0
#define sceMcResChangedCard -1
#define sceMcResNoFormat -2
#define sceMcResFullDevice -3
#define sceMcResNoEntry -4
#define sceMcResDeniedPermit -5
#define sceMcResUpLimitHandle -7
#define sceMcResFailReplace -8
#define sceMcIniSucceed 0
#define sceMcIniErrKernel -101
#define sceMcIniErrOldMcserv -120
#define sceMcIniErrOldMcman -121

// The pads
int scePadEnterPressMode(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadGetState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadInfoPressMode(int port, int slot);
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadRead(int port, int slot, unsigned char *rdata);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadSetActDirect(int port, int slot, const unsigned char *data);
int scePadSetMainMode(int port, int slot, int offs, int lock);

// What scePadGetState and scePadGetReqState give, and what scePadInfoMode is asked for (libpad.h)
#define scePadStateDiscon 0                     // no pad
#define scePadStateFindCTP1 2                   // a pad that has no modes
#define scePadStateStable 6                     // ready
#define scePadReqStateComplete 0
#define scePadReqStateFaild 1                   // Sony's spelling
#define InfoModeCurID 1
#define InfoModeCurExID 2
#define InfoModeIdTable 4

// The buttons of a pad, by the names of Sony's libpad.h. The game keeps both bytes of buttons in one word: padd, raw, debounced and repeat have these bits
#define SCE_PADL2       0x0001
#define SCE_PADR2       0x0002
#define SCE_PADL1       0x0004
#define SCE_PADR1       0x0008
#define SCE_PADRup      0x0010                  // triangle
#define SCE_PADRright   0x0020                  // circle
#define SCE_PADRdown    0x0040                  // cross
#define SCE_PADRleft    0x0080                  // square
#define SCE_PADselect   0x0100
#define SCE_PADi        0x0200                  // the left stick, pressed
#define SCE_PADj        0x0400                  // the right stick, pressed
#define SCE_PADstart    0x0800
#define SCE_PADLup      0x1000
#define SCE_PADLright   0x2000
#define SCE_PADLdown    0x4000
#define SCE_PADLleft    0x8000

void *sceSdCallBack(void *function);
int sceSdRemote(int mode, ...);
int sceSdRemoteInit();
int sceSdTransToIOP(void *data, void *iop_address, int size, int mode);

// Which function of the sound library sceSdRemote calls: it sets a register of the sound chip, moves samples into its memory (VoiceTrans), or plays them from the
// main memory (BlockTrans). The ones with Status ask how far that is
#define rSdSetParam 0x8010
#define rSdVoiceTrans 0x80D0
#define rSdBlockTrans 0x80E0
#define rSdVoiceTransStatus 0x80F0
#define rSdBlockTransStatus 0x8100
#define SD_TRANS_MODE_STOP 2
#define SD_TRANS_MODE_WRITE_FROM 3
#define SD_BLOCK_LOOP 0x10
#define SD_P_BVOLL 0xF80                        // rSdSetParam: the volume of what rSdBlockTrans plays, left and right
#define SD_P_BVOLR 0x1080

// The second processor
void *sceSifAllocIopHeap(unsigned int size);
int sceSifBindRpc(sceSifClientData *client, unsigned int id, unsigned int mode);
int sceSifCallRpc(sceSifClientData *client, unsigned int function, unsigned int mode, void *send, int ssize, void *receive, int rsize, sceSifEndFunc end, void *end_param);
int sceSifCheckStatRpc(sceSifRpcData *cd);
int sceSifDmaStat(unsigned int id);
int sceSifFreeIopHeap(void *addr);
int sceSifGetSreg(int number);
int sceSifInitIopHeap();
void sceSifInitRpc(unsigned int mode);
int sceSifLoadModule(const char *name, int args, const char *argp);
int sceSifRebootIop(const char *image);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifSyncIop();

// Graphics and DMA
int sceDevVif0Reset();
int sceDevVif1Reset();
int sceDevVu0Reset();
int sceDevVu1Reset();
sceDmaChan *sceDmaGetChan(int id);
int sceDmaReset(int mode);
void sceDmaSend(sceDmaChan *d, void *tag);
void sceDmaSendN(sceDmaChan *d, void *addr, int size);
int sceDmaSync(sceDmaChan *d, int mode, int timeout);
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr);
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr);
int sceGsPutDispEnv(sceGsDispEnv *disp);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsResetPath();
int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int z);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefDrawEnv2(sceGsDrawEnv2 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSwapDBuff(sceGsDBuff *dp, int id);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
int scePcStart(int ctrl, int counter0, int counter1);
int scePcStop();

// sceDmaGetChan: the channels to the two vector units, and the one to the GS, the graphics chip
#define SCE_DMA_VIF0 0
#define SCE_DMA_VIF1 1
#define SCE_DMA_GIF 2

// sceGsResetGraph: interlaced; the television standard; and frame mode, in which each half picture is made from all lines of the buffer
#define SCE_GS_INTERLACE 1
#define SCE_GS_NTSC 2
#define SCE_GS_PAL 3
#define SCE_GS_FRAME 1

#define SCE_GS_CLEAR 1                          // sceGsSetDefDBuff: clear the picture first

// How the GS stores the pixels of a texture or picture
#define SCE_GS_PSMCT32 0
#define SCE_GS_PSMCT24 1
#define SCE_GS_PSMCT16 2
#define SCE_GS_PSMCT16S 10
#define SCE_GS_PSMT8 19
#define SCE_GS_PSMT4 20
#define SCE_GS_PSMT8H 27
#define SCE_GS_PSMT4HL 36
#define SCE_GS_PSMT4HH 44
#define SCE_GS_PSMZ32 48
#define SCE_GS_PSMZ24 49
#define SCE_GS_PSMZ16 50
#define SCE_GS_PSMZ16S 58

// The numbers of the GS's registers (eestruct.h). In a packet each value is followed by the number of its register
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_ST 0x02
#define SCE_GS_UV 0x03
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_TEXA 0x3B
#define SCE_GS_FOGCOL 0x3D
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_SIGNAL 0x60
#define SCE_GIF_PACKED_AD 0x0E                  // in the tag of a packet: such pairs follow

// The value of a register, or the first half of a packet's tag, put together from its fields
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u_long) (nloop) | ((u_long) (eop) << 15) | ((u_long) (pre) << 46) | ((u_long) (prim) << 47) | ((u_long) (flg) << 58) | ((u_long) (nreg) << 60))
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u_long) (prim) | ((u_long) (iip) << 3) | ((u_long) (tme) << 4) | ((u_long) (fge) << 5) | ((u_long) (abe) << 6) | ((u_long) (aa1) << 7) \
            | ((u_long) (fst) << 8) | ((u_long) (ctxt) << 9) | ((u_long) (fix) << 10))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16) | ((u_long) (a) << 24) | ((u_long) (q) << 32))
#define SCE_GS_SET_UV(u, v) ((u_long) (u) | ((u_long) (v) << 16))
#define SCE_GS_SET_XYZ(x, y, z) ((u_long) (x) | ((u_long) (y) << 16) | ((u_long) (z) << 32))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long) (tbp) | ((u_long) (tbw) << 14) | ((u_long) (psm) << 20) | ((u_long) (tw) << 26) | ((u_long) (th) << 30) | ((u_long) (tcc) << 34) \
            | ((u_long) (tfx) << 35) | ((u_long) (cbp) << 37) | ((u_long) (cpsm) << 51) | ((u_long) (csm) << 55) | ((u_long) (csa) << 56) \
            | ((u_long) (cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long) (lcm) | ((u_long) (mxl) << 2) | ((u_long) (mmag) << 5) | ((u_long) (mmin) << 6) | ((u_long) (mtba) << 9) | ((u_long) (l) << 19) \
            | ((u_long) (k) << 32))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long) (wms) | ((u_long) (wmt) << 2) | ((u_long) (minu) << 4) | ((u_long) (maxu) << 14) | ((u_long) (minv) << 24) | ((u_long) (maxv) << 34))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u_long) (ta0) | ((u_long) (aem) << 15) | ((u_long) (ta1) << 32))
#define SCE_GS_SET_FOGCOL(fcr, fcg, fcb) ((u_long) (fcr) | ((u_long) (fcg) << 8) | ((u_long) (fcb) << 16))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long) (ofx) | ((u_long) (ofy) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) ((u_long) (scax0) | ((u_long) (scax1) << 16) | ((u_long) (scay0) << 32) | ((u_long) (scay1) << 48))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk) ((u_long) (fbp) | ((u_long) (fbw) << 16) | ((u_long) (psm) << 24) | ((u_long) (fbmsk) << 32))
#define SCE_GS_SET_MIPTBP1(tbp1, tbw1, tbp2, tbw2, tbp3, tbw3) \
    ((u_long) (tbp1) | ((u_long) (tbw1) << 14) | ((u_long) (tbp2) << 20) | ((u_long) (tbw2) << 34) | ((u_long) (tbp3) << 40) | ((u_long) (tbw3) << 54))
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u_long) (a) | ((u_long) (b) << 2) | ((u_long) (c) << 4) | ((u_long) (d) << 6) | ((u_long) (fix) << 32))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long) (ate) | ((u_long) (atst) << 1) | ((u_long) (aref) << 4) | ((u_long) (afail) << 12) | ((u_long) (date) << 14) | ((u_long) (datm) << 15) \
            | ((u_long) (zte) << 16) | ((u_long) (ztst) << 17))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u_long) (zbp) | ((u_long) (psm) << 24) | ((u_long) (zmsk) << 32))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long) (sbp) | ((u_long) (sbw) << 16) | ((u_long) (spsm) << 24) | ((u_long) (dbp) << 32) | ((u_long) (dbw) << 48) | ((u_long) (dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long) (ssax) | ((u_long) (ssay) << 16) | ((u_long) (dsax) << 32) | ((u_long) (dsay) << 48) | ((u_long) (dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long) (rrw) | ((u_long) (rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long) (xdr))

// Codes for the unit that feeds the second vector processor
#define SCE_VIF1_SET_MSCNT(irq) (((u_int) 0x17 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_STMASK(irq) (((u_int) 0x20 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_DIRECT(count, irq) ((u_int) (count) | ((u_int) 0x50 << 24) | ((u_int) (irq) << 31))     // what follows goes to the GS

// Packets
void sceGifPkAddGsAD(sceGifPacket *packet, unsigned int address, unsigned long data);
void sceGifPkAddGsData(sceGifPacket *packet, unsigned long data);
void sceGifPkCloseGifTag(sceGifPacket *packet);
void sceGifPkCnt(sceGifPacket *packet, unsigned int word0, unsigned int word1, unsigned int flag);
void sceGifPkEnd(sceGifPacket *packet, unsigned int word0, unsigned int word1, unsigned int flag);
void sceGifPkInit(sceGifPacket *packet, u_long128 *base);
void sceGifPkOpenGifTag(sceGifPacket *packet, u_long128 giftag);
void sceGifPkRef(sceGifPacket *packet, u_long128 *addr, unsigned int size, unsigned int word0, unsigned int word1, unsigned int flag);
unsigned int *sceGifPkReserve(sceGifPacket *packet, unsigned int n);
void sceGifPkReset(sceGifPacket *packet);
unsigned int sceGifPkSize(sceGifPacket *packet);
void sceGifPkTerminate(sceGifPacket *packet);
void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
void sceVif1PkAddData(sceVif1Packet *packet, unsigned int data);
void sceVif1PkAddGsAD(sceVif1Packet *packet, unsigned int address, unsigned long data);
void sceVif1PkAddGsData(sceVif1Packet *packet, unsigned long data);
void sceVif1PkAddUpkData128(sceVif1Packet *packet, u_long128 data);
void sceVif1PkAddUpkData128N(sceVif1Packet *packet, u_long128 *data, unsigned int n);
void sceVif1PkAddUpkData32(sceVif1Packet *packet, unsigned int data);
void sceVif1PkAlign(sceVif1Packet *packet, unsigned int bit, unsigned int position);
void sceVif1PkCall(sceVif1Packet *packet, void *chain, unsigned int flag);
void sceVif1PkCloseDirectCode(sceVif1Packet *packet);
void sceVif1PkCloseGifTag(sceVif1Packet *packet);
void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
void sceVif1PkCnt(sceVif1Packet *packet, unsigned int flag);
void sceVif1PkEnd(sceVif1Packet *packet, unsigned int flag);
void sceVif1PkInit(sceVif1Packet *packet, u_long128 *base);
void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flag);
void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 giftag);
void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned int address, unsigned int command, unsigned int cl, unsigned int wl);
void sceVif1PkRef(sceVif1Packet *packet, void *data, unsigned int n, unsigned int code1, unsigned int code2, unsigned int flag);
void sceVif1PkRefMpg(sceVif1Packet *packet, unsigned int vu_address, void *program, unsigned int size, unsigned int flag);
void sceVif1PkReset(sceVif1Packet *packet);
void sceVif1PkRet(sceVif1Packet *packet, unsigned int flag);
unsigned int sceVif1PkSize(sceVif1Packet *packet);
unsigned int *sceVif1PkTerminate(sceVif1Packet *packet);

// Vectors
void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a);
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);
void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1, int mode);
void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float scale);
void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);

// Films
int sceIpuInit();
void sceIpuRestartDMA(sceIpuDmaEnv *env);
void sceIpuStopDMA(sceIpuDmaEnv *env);
int sceIpuSync(int mode, unsigned short timeout);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback callback, void *anyData);
sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, sceMpegStrType type, int ch, sceMpegCallback callback, void *anyData);
int sceMpegCreate(sceMpeg *mp, unsigned char *work, int size);
int sceMpegDelete(sceMpeg *mp);
int sceMpegDemuxPssRing(sceMpeg *mp, unsigned char *pss, int size, unsigned char *top, int ring_size);
int sceMpegGetPicture(sceMpeg *mp, sceIpuRGB32 *rgb32, int mbcount);
int sceMpegInit();
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
int sceMpegReset(sceMpeg *mp);
int sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb);

// minilzo, public source; its own header has these. wrkmem isn't used for unpacking
int __lzo_init2(lzo_uint32 v, int s1, int s2, int s3, int s4, int s5, int s6, int s7, int s8, int s9);
int lzo1x_1_compress(const unsigned char *src, lzo_uint src_len, unsigned char *dst, lzo_uint *dst_len, void *wrkmem);
int lzo1x_decompress(const unsigned char *src, lzo_uint src_len, unsigned char *dst, lzo_uint *dst_len, void *wrkmem);
}

// The hardware registers that the game uses, by the names of Sony's manual. Channel 1 of the DMA controller feeds the vector units, 2 the graphics chip; 3 comes from
// the film decoder, 4 goes to it, 9 goes to the scratchpad
#define T0_COUNT    ((volatile unsigned int *) 0x10000000)
#define T0_MODE     ((volatile unsigned int *) 0x10000010)
#define IPU_CMD     ((volatile unsigned int *) 0x10002000)
#define IPU_CTRL    ((volatile unsigned int *) 0x10002010)
#define IPU_BP      ((volatile unsigned int *) 0x10002020)
#define GIF_STAT    ((volatile unsigned int *) 0x10003020)
#define VIF1_STAT   ((volatile unsigned int *) 0x10003C00)
#define D1_CHCR     ((volatile unsigned int *) 0x10009000)
#define D1_TADR     ((volatile unsigned int *) 0x10009030)
#define D2_CHCR     ((volatile unsigned int *) 0x1000A000)
#define D2_MADR     ((volatile unsigned int *) 0x1000A010)
#define D2_QWC      ((volatile unsigned int *) 0x1000A020)
#define D2_TADR     ((volatile unsigned int *) 0x1000A030)
#define D3_CHCR     ((volatile unsigned int *) 0x1000B000)
#define D3_MADR     ((volatile unsigned int *) 0x1000B010)
#define D3_QWC      ((volatile unsigned int *) 0x1000B020)
#define D4_CHCR     ((volatile unsigned int *) 0x1000B400)
#define D4_MADR     ((volatile unsigned int *) 0x1000B410)
#define D4_QWC      ((volatile unsigned int *) 0x1000B420)
#define D4_TADR     ((volatile unsigned int *) 0x1000B430)
#define D9_CHCR     ((volatile unsigned int *) 0x1000D400)
#define D9_MADR     ((volatile unsigned int *) 0x1000D410)
#define D9_QWC      ((volatile unsigned int *) 0x1000D420)
#define D9_SADR     ((volatile unsigned int *) 0x1000D480)
#define D_CTRL      ((volatile unsigned int *) 0x1000E000)
#define D_STAT      ((volatile unsigned int *) 0x1000E010)
#define D_PCR       ((volatile unsigned int *) 0x1000E020)
#define D_ENABLER   ((volatile unsigned int *) 0x1000F520)
#define D_ENABLEW   ((volatile unsigned int *) 0x1000F590)
#define GS_CSR      ((volatile unsigned long *) 0x12001000)
#define GS_SIGLBLID ((volatile unsigned long *) 0x12001080)

// Memory_AllocBlock with the place of the call, which the game keeps for its lists of blocks. line: the original's line, which the code contains; ours differ
// our name
#define MEMORY_ALLOC(type, size, line) Memory_AllocBlock((type), (size), __FILE__, __FUNCTION__, (line))

// Its counterpart for Memory_FreeBlock
// our name
#define MEMORY_FREE(type, size, line) Memory_FreeBlock((type), (size), __FILE__, __FUNCTION__, (line))

// The game's asserts. They print where and what when the condition doesn't hold, and go on. The code works the condition out twice, and the text that it prints is the condition
// as it stood in the source: both come from a macro. PX_ASSERT keeps the result in bPxAssertion as well. In the optimised files the libraries have a function for it, px_assert
// (PxDebug.h)
// our names
#define PX_ASSERT(c, line) { bPxAssertion = (c); if (!(c)) assert_m(#c, __FILE__, __FUNCTION__, (line)); }
#define ASSERT(c, line) ((c) ? (void) 0 : __assert(__FILE__, (line), #c))    // not the game's own: assert() of the C library, which ends the program
#define ASSERT_M(c, line) if (!(c)) assert_m(#c, __FILE__, __FUNCTION__, (line))

// A line of a debug menu: MENU_LINE((stringBuffer, "speed %d", speed)); writes the text into stringBuffer and prints it, brighter and with a ">" when it is the chosen one, and
// goes on to the next line. The original has all seven statements on one line of the source, in 270 places. It uses the function's line, index and y. MENU_LINE_SMALL is
// the same in the small letters of particle_menu
// our names
#define MENU_LINE(text) { int col = 84; if (line == index) { col = 128; PrintString(16, line * 20 + y, col, 1, ">"); } sprintf text; \
    PrintString(40, line * 20 + y, col, 1, stringBuffer); line++; }
#define MENU_LINE_SMALL(text) { int col = 84; if (line == index) { col = 128; PrintString(16, y + 3 + line * 10, col, 0, ">"); } sprintf text; \
    PrintString(24, y + 3 + line * 10, col, 0, stringBuffer); line++; }

// A value of a debug menu that has left the range from lo to hi goes on at the other end. The original has the whole expression on one line of the source, in about 90 places. x is worked
// out up to three times, so it must have no side effect
// our name
#define WRAP(x, lo, hi) ((x) < (lo) ? (hi) : ((x) > (hi) ? (lo) : (x)))

// Angles and places of the animations, for pxAnimate.cpp. The original has all statements of one use on one line of the source. Angles are in units of a 4096th of a full turn
// our names
#define ABS(x) ((x) < 0 ? -(x) : (x))

// brings three angles to no more than half a turn
#define WRAP_ANGLES(x, y, z) { \
    if ((x) > 2048) (x) -= 4096; else if ((x) < -2048) (x) += 4096; \
    if ((y) > 2048) (y) -= 4096; else if ((y) < -2048) (y) += 4096; \
    if ((z) > 2048) (z) -= 4096; else if ((z) < -2048) (z) += 4096; }

// the same for one angle of a tween, which has 16 more bits
#define WRAP_TWEEN_ANGLE(a) { if ((a) > 0x8000000) (a) -= 0x10000000; else if ((a) < -0x8000000) (a) += 0x10000000; }

// takes three angles of 10 bits each out of a word, and changes the word
#define UNPACK_ANGLES(word, x, y, z) { (word) <<= 2; (x) = (word) >> 22 << 2; (word) <<= 10; (y) = (word) >> 22 << 2; (word) <<= 10; (z) = (word) >> 22 << 2; }

// takes a place out of a word: 11 bits, 10 and 11
#define UNPACK_PLACE(word, x, y, z) { (x) = (((word) >> 21) - 1024) << 1; (y) = -(((int) (word) >> 11) & 0x3FF) << 1; (z) = (((word) & 0x7FF) - 1024) << 1; }

// A number with its four bytes in the other order; the heads of the sound files have them so. For PS2Sound.cpp
// our name
#define SWAP_BYTES(x) ((((x) & 0xFF) << 24) | (((x) & 0xFF00) << 8) | (((x) & 0xFF0000) >> 8) | (((x) & 0xFF000000) >> 24))

// Prints a message when G_Message_Level is at least `level`: DEBUG_PRINT(2, ("%s\n", name)). For Gameload.cpp. The original jumps over an empty first arm
// our name
#define DEBUG_PRINT(level, arguments) if (G_Message_Level < (level)) ; else printf arguments

#endif
