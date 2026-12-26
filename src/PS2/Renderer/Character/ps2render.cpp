// ps2render.cpp -- draws the models: the packets for vector unit 1, lights, shadows, the camera, and what the game calls to draw everything else

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../Maths/ps2math.h"
#include "../ps2Timer.h"
#include "ps2render.h"

// The start of the scratchpad, where SetAmountAlpha builds its packet
#define SPR_PACKET ((u_long *) 0x70000000)    // our name

union { sceGifTag strct; u_long128 l128; } MainGifTag2;
struct {
    RENDER_TYPE type;                               // 0x0
    int poly_total;                                 // 0x4
    int total;                                      // 0x8
    int nonclipped;                                 // 0xC
    int clipped;                                    // 0x10
    int shadow;                                     // 0x14
} gRTestRenderedPolyTypes[16];
struct {
    RENDER_TYPE type;                               // 0x0
    int poly_total;                                 // 0x4
    int total;                                      // 0x8
    int nonclipped;                                 // 0xC
    int clipped;                                    // 0x10
    int shadow;                                     // 0x14
} gTestRenderedPolyTypes[16];
struct {
    int used : 1;                                   // 0x0
    int pass1_palette : 1;                          // 0x0
    int pass1_main : 1;                             // 0x0
    int pass1_mipmap : 1;                           // 0x0
    int pass2_palette : 1;                          // 0x0
    int pass2_main : 1;                             // 0x0
    int pass2_mipmap : 1;                           // 0x0
} gLast_Uploaded_Textures[400];
volatile struct {
    int character;                                  // 0x0
    int character_shadow;                           // 0x4
    int background;                                 // 0x8
    int background_transparency;                    // 0xC
    int end;                                        // 0x10
} GS_Time;    // volatile: GS_Callback, an interrupt handler, writes it; each store works out the address of the member anew
struct {
    int number;                                     // 0x0
    int number_type[7];                             // 0x4
    RENDER_OBJECT *last_p_type[7];                  // 0x20
    RENDER_OBJECT *first_p_type[7];                 // 0x3C
} RenderObjectTracker;
int gTest_no_half_pixel_dest = 1;
float ASPECT_RATIO_X;
float ASPECT_RATIO_Y;
dispDoubleBuff gDblBuff;
float g_matUnit[4][4];
int gTest_no_half_pixel_source;
float cur_alias;
s_time gTimings;
int gTest_Hide_Alpha_Objects;
sceDmaChan *g_pDMAGIF;
sceDmaChan *g_pDMAVIF1;
int Visibility_Sub_Number;
int Update_Position_Count;
int gPrevious_Render_flag;
int gPrevious_Shad_Render_flag;
int gTestAllTextures;
int gRTestAllTextures;
int gTestUpTextures;
int gRTestUpTextures;
int g_nTex;
int g_nSnowTex;
int g_nHitTex;
int gSubAlpha;
pxVec4f normal_light_vecs[4];
float normal_light_mtx[4][4];
float lightcolour_fast_int[4][4];
float local2light[4][4] __attribute__((aligned(16)));
float local2camera[4][4];
MODEL_HIERARCHY_STRUCT hierarchies[2325];
MODEL_TWEEN_STRUCT pmds[2325];
MODEL_TEXTURES_STRUCT ModelTextureInfo[7300];
pxVec4f ambient_fast_int;
float shadow_color[4][4];
float gShadow_Alpha;
float gShadow_Alpha_Plus_y;
float gShadow_Stretch;
float World2ShadowScreen[4][4];
float World2ShadowWorld[4][4];
float World2ShadowClipCh[4][4];
float work[4][4];
float local2clip[4][4];
float local2objectclip[4][4];
float local2totalclip[4][4];
Camera_Mats_t grCamera;
dispDoubleBuff *pgDblBuff;
gsDrawDecalSprite copySprite;
gsDrawDecalSprite *pCopySprite;
sceVif1Packet vif_matrix_pkt;
Fog_Struct *gFog_p;
char vifbuf1[550000];
char vifbuf2[550000];
int nloop;
int nreg;
int prim;
int eop;
int pre;
int regs[16];
matrix_type show_matrix;
struct {
    int TotalCycles;                                // 0x0
    int PercentageFrame;                            // 0x4
    int Loads;                                      // 0x8
    int DCacheMisses;                               // 0xC
    int DCacheCyclesLow;                            // 0x10
    int DCacheCyclesHigh;                           // 0x14
    int ICacheMisses;                               // 0x18
    int InstructionsDone;                           // 0x1C
    int DualInstructions;                           // 0x20
} TimerCycles;
CycleTimer gCycleTimer;
int gTestMaxCacheUsed;
int gTestRenderedPolyTotal;
int gTestRenderedVertexTotal;
MODEL_HIERARCHY_TYPE *hier_stack[30];
pxVec4f ps2light_pos[16][3];
pxVec4f ps2light_rgb[16][3];
float ps2light_falloff_start[16][3];
float ps2light_falloff_end[16][3];
int ps2light_priority[3];
MODEL_SECTION_TYPE *sorted_sections[2825];
MODEL_SECTION_TYPE *trans_sections[2825];
int gTransparent_sections_count;
int n_blocking_sections;
int gTestActive;
int gTestInActive;
int gTestFull;
int gTest_Off_Sprite;
static float old_camera_x;
static float old_camera_y;
static float old_camera_z;
static float old_camera_xr;
static float old_camera_yr;
static float old_camera_zr;
int gTest_anti_expand;
int gTest_num_textures_uploaded;
int gTest_backlight;
_gBurrEffect gBlurEffect;
float gShadow_d;
unsigned long long awork[400];
sceGifPacket packetGS2;
struct {
    pxVec4f s1;                                     // 0x0
    pxVec4f e1;                                     // 0x10
    pxVec4f s2;                                     // 0x20
    pxVec4f e2;                                     // 0x30
} gTLine2Line;
int cloth_vert_count;
int gNoShadows;
int previous_stack;
int gTest_no_trans;
static float gFov;
int LoadingScreenCallbackHID;
int LoadScreenUpdates;
int reg_save[200];
unsigned long GS_signal;

/*
================
wait_dma_to_spr

Waits until the transfer to the scratchpad that dma_to_spr has started is over, and clears its flag
================
*/
void wait_dma_to_spr()
{
    __asm__ __volatile__(
    "_DMACTIVEW:\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "bc0f         _DMACTIVEW\n"
        "nop\n");

    *D_STAT = 0x200;
}

int gTest_use_main_model_as_shadow = 1;

int gTest_Update_Textures = 1;

int gScreenCapture_f = 0;

int gPacketInvalidate = 0;

int SCREEN_WIDTH = 640;

int SCREEN_HEIGHT = 224;

float SCREEN_Z = 700.0f;

int gBackgroundClear_R = 0;

int gBackgroundClear_G = 0;

int gBackgroundClear_B = 0;

int gReflection_f = 1;

unsigned int frame_cnt = 0;

pxVec4f zero_vector = { 0.0f };

pxVec4f ambient = { 32.0f, 32.0f, 32.0f };

pxVec4f ambient2 = { 255.0f };

pxVec4f shadow_delta = { 0.0f };

sceDmaChan *dmaGIF = NULL;

sceDmaChan *dmaVIF0 = NULL;

sceDmaChan *dmaVIF1 = NULL;

sceDmaChan *dmaFromSPR = NULL;

Fog_Struct gFog_Monk[5] = {
    { 72, 79, 83, 14515, 26505, 0, 188 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 }
};

Fog_Struct gFog[5] = {
    { 9, 9, 9, 10505, 26505, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 }
};

Fog_Struct gFog_Danger[5] = {
    { 9, 9, 9, 10505, 26505, 0, 0 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 }
};

Fog_Struct gFog_Savage[5] = {
    { 100, 110, 120, 8605, 26505, 0, 85 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 },
    { 33, 50, 33, 3500, 1000, 0, 255 }
};

Fog_Struct gFog_Morlock[5] = {
    { 0, 0, 0, 25000, 50000, 0, 255 },
    { 0, 0, 0, 12605, 126505, 0, 255 },
    { 0, 0, 0, 12605, 126505, 0, 255 },
    { 0, 0, 0, 12605, 126505, 0, 255 }
};

struct_G_Flag G_Flags = {
    2, 1, 1, 0, 0, 1, 1, 20000000.0f, 1, 1, 60, 2, 280, 0, 207, 30000, 0, 0, 0, 0, 0,
    { 1, 1, 1, 0, 0, 0, 1, 10000000.0f, -7000000.0f, 1000000.0f }, { 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 1 }, 1, 1, 1, 2,
    1.0f, 0.992f
};

struct_G_Flag G_Flags_Limits = {
    2, 1, 1, 1, 1, 1, 1, 100000000.0f, 1, 1, 127, 3, 100000, 3, 100000, 1000000, 1000000, 1, 1, 2, 1,
    { 1, 1, 1, 0, 0, 0, 1, 100000000.0f, -7000000.0f, 1000000.0f }, { 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 1 }, 1, 1, 1,
    2, 1.0f, 0.993f
};

/*
================
tgtSet_Mip_Values

Sets how the mipmaps are chosen: G_Flags' K of the level, and the depths from which the smaller pictures are sent
================
*/
void tgtSet_Mip_Values(int mip_k, int download_main_below_z, int download_mip_above_z)
{
    G_Flags.mip_log_k = mip_k;
    G_Flags.level1_depth = download_main_below_z;
    G_Flags.level2_depth = download_mip_above_z;
}

int gTest_tex_switch = 0;

int TimerControl = 0;

/*
================
StartCycleTimer

Starts the counters of the processor for the profile
================
*/
void StartCycleTimer()
{
    TimerControl = 0x80034190;
    DIntr();
    scePcStart(TimerControl, 0, 0);
    EIntr();
}

const int CycleTimer::m_TimerCyclesControl[3] = { 0x80034030, 0x800640D0, 0x800141F0 };

/*
================
ps2Init_Shadow

The shadows' matrix of light colours: all black
================
*/
void ps2Init_Shadow()
{
    sceVu0LightColorMatrix(shadow_color, zero_vector, zero_vector, zero_vector, zero_vector);
}

/*
================
tgtSet_Resolution
================
*/
void tgtSet_Resolution(int width, int height)
{
    SCREEN_WIDTH = width;
    SCREEN_HEIGHT = height;

    SetupDoubleBuffers(pgDblBuff, SCREEN_WIDTH, SCREEN_HEIGHT, SCE_GS_PSMCT32, 3, SCE_GS_PSMZ32, SCE_GS_CLEAR);
}

/*
================
tgtInitGraphics

Sets up the DMA channels, the GS for the kind of television, the buffers of the picture, and what else the drawing needs
================
*/
void tgtInitGraphics()
{
    dmaVIF0 = sceDmaGetChan(SCE_DMA_VIF0);
    dmaVIF0->chcr.MOD = 0;
    dmaVIF0->chcr.ASP = 0;
    dmaVIF0->chcr.TTE = 1;
    dmaVIF0->chcr.TIE = 0;
    send_Vu0_code(vu0_micro);

    dmaVIF1 = sceDmaGetChan(SCE_DMA_VIF1);
    dmaVIF1->chcr.MOD = 1;
    dmaVIF1->chcr.ASP = 0;
    dmaVIF1->chcr.TTE = 1;
    dmaVIF1->chcr.TIE = 0;

    dmaGIF = sceDmaGetChan(SCE_DMA_GIF);

    if (G_Pal_Flag)
    {
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, SCE_GS_FRAME);
    }
    else
    {
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    }

    // 0x20000000: the same memory without the cache
    pgDblBuff = (dispDoubleBuff *) ((unsigned int) &gDblBuff | 0x20000000);
    pCopySprite = (gsDrawDecalSprite *) ((unsigned int) &copySprite | 0x20000000);

    FlushCache(WRITEBACK_DCACHE);
    PutDispBuffer(pgDblBuff, 0);
    while (!sceGsSyncV(0))
    {
    }
    FlushCache(WRITEBACK_DCACHE);

    ps2Init_Shadow();
    pxMath_UnitMatrix(g_matUnit);
    AddGSCallback(GS_Callback);
}

/*
================
tgtSetScreenPos

Moves the picture on the television
================
*/
void tgtSetScreenPos(short x, short y)
{
    pgDblBuff->dispX = x;
    pgDblBuff->dispY = y;
    SetDispBuffer(pgDblBuff);
    FlushCache(WRITEBACK_DCACHE);
}

/*
================
RalphsSpriteInitialise
================
*/
void RalphsSpriteInitialise()
{
    g_pDMAGIF = sceDmaGetChan(SCE_DMA_GIF);
    g_pDMAGIF->chcr.TTE = 1;

    MeshAnim_Initialize();
}

/*
================
TO_PSX_ANGLE

An angle in units of a 4096th of a full turn, from -2048 to 2047, as the PlayStation had them
================
*/
int TO_PSX_ANGLE(float a)
{
    int tt = (int) (a * 4096.0f / 6.2831855f);

    if (tt >= 2048)
    {
        tt -= 4096;
    }
    if (tt <= -2048)
    {
        tt += 4096;
    }
    return tt;
}

/*
================
ps2Init_Camera

Works out all matrices of the camera from its place and its angles
================
*/
void ps2Init_Camera()
{
    float work[4][4];
    pxVec4f obj_rotation;
    pxVec4f obj_translation;

    ps2Init_View();

    obj_rotation[0] = -(G_Camera.xr * 6.2831855f / 4096.0f);
    obj_rotation[1] = -(G_Camera.yr * 6.2831855f / 4096.0f);
    obj_rotation[2] = -(G_Camera.zr * 6.2831855f / 4096.0f);
    obj_rotation[3] = 0.0f;

    obj_translation[0] = -G_Camera.x;
    obj_translation[1] = -G_Camera.y;
    obj_translation[2] = -G_Camera.z;
    obj_translation[3] = 0.0f;

    pxMath_UnitMatrix(work);
    pxMath_RotMatrix(grCamera.World2CameraView, work, obj_rotation);
    pxMath_ApplyMatrix(obj_translation, grCamera.World2CameraView, obj_translation);
    SetTransMatrix(grCamera.World2CameraView, obj_translation);

    pxMath_MulMatrix(grCamera.World2Screen, grCamera.CameraView2Screen, grCamera.World2CameraView);
    pxMath_MulMatrix(grCamera.World2Clip, grCamera.CameraView2Clip, grCamera.World2CameraView);
    pxMath_MulMatrix(grCamera.World2ObjectClip, grCamera.CameraView2ObjectClip, grCamera.World2CameraView);
    pxMath_MulMatrix(grCamera.World2TotalClip, grCamera.CameraView2TotalClip, grCamera.World2CameraView);
    pxMath_MulMatrix(grCamera.World2TotalClipCh, grCamera.CameraView2TotalClipCh, grCamera.World2CameraView);
    pxMath_MulMatrix(grCamera.World2ShadowClip, grCamera.CameraView2ShadowClip, grCamera.World2CameraView);

    Update_Cam_Vectors();
    tgtGet_Camera_Vectors();
}

/*
================
Draw_Sprite

Does nothing
================
*/
void Draw_Sprite(GS_OBJECT_STRUCT *object_p)
{
}

/*
================
tgtTransMatrixW

m0 = m1 moved by tv; w is added as well
================
*/
void tgtTransMatrixW(float (*m0)[4], float (*m1)[4], float *tv)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%2)\n"
        "lqc2         vf5, 0x30(%1)\n"
        "lq           $7, 0x0(%1)\n"
        "lq           $8, 0x10(%1)\n"
        "lq           $9, 0x20(%1)\n"
        "vadd.xyzw    vf5, vf5, vf4\n"
        "sq           $7, 0x0(%0)\n"
        "sq           $8, 0x10(%0)\n"
        "sq           $9, 0x20(%0)\n"
        "sqc2         vf5, 0x30(%0)\n"
        : : "r"(m0), "r"(m1), "r"(tv) : "$7", "$8", "$9");
}

/*
================
SetMatrixVifStart

Begins the packet of a frame in the one of the two buffers that isn't being drawn
================
*/
void SetMatrixVifStart()
{
    // the address without the cache: 0x30000000 is the memory's accelerated uncached view
    if (VifPacketStatus.swapbuff == 0)
    {
        sceVif1PkInit(&vif_matrix_pkt, (u_long128 *) (((unsigned int) vifbuf1 & 0x0FFFFFFF) | 0x30000000));
    }
    else
    {
        sceVif1PkInit(&vif_matrix_pkt, (u_long128 *) (((unsigned int) vifbuf2 & 0x0FFFFFFF) | 0x30000000));
    }
    sceVif1PkReset(&vif_matrix_pkt);

    VifPacketStatus.started_packet_f = 1;
}

/*
================
SetMatrixVifEnd

Ends the packet of the frame, keeps the greatest size so far, and changes to the other buffer
================
*/
void SetMatrixVifEnd()
{
    int size;    // our name

    sceVif1PkEnd(&vif_matrix_pkt, 0);
    sceVif1PkTerminate(&vif_matrix_pkt);

    size = sceVif1PkSize(&vif_matrix_pkt) * sizeof(u_long128);
    if (size > gTestMaxCacheUsed)
    {
        gTestMaxCacheUsed = size;
    }

    ASSERT_M(sceVif1PkSize(&vif_matrix_pkt)* sizeof(u_long128) < MAX_VIF_PKT, 1911);

    VifPacketStatus.swapbuff = 1 - VifPacketStatus.swapbuff;
    VifPacketStatus.started_packet_f = 0;
}

/*
================
AddCallUpload

Adds the call of a piece of packet that sends a texture
================
*/
void AddCallUpload(char *data_p)
{
    sceVif1PkCall(&vif_matrix_pkt, (u_long128 *) data_p, 0);
}

struct { int theints[4]; } unpack_data = { { 0, 0, 0x01000404, 0x6C040000 } };    // the codes STCYCL, and UNPACK for four quadwords

/*
================
AddMatrixData    // our name

Adds a matrix without a code of its own to the packet of the frame
================
*/
inline void AddMatrixData(float (*matrix_p)[4])
{
    __asm__ __volatile__(
        "lq           $6, 0x0(%1)\n"
        "lq           $7, 0x10(%1)\n"
        "lq           $8, 0x20(%1)\n"
        "lq           $9, 0x30(%1)\n"
        "sq           $6, 0x0(%0)\n"
        "sq           $7, 0x10(%0)\n"
        "sq           $8, 0x20(%0)\n"
        "sq           $9, 0x30(%0)\n"
        : : "r"(vif_matrix_pkt.pCurrent), "r"(matrix_p) : "$6", "$7", "$8", "$9");

    vif_matrix_pkt.pCurrent += 16;
}

/*
================
AddMatrixUnpack    // our name

Adds a matrix to the packet of the frame with the code in front of it that brings it to address in the memory of vector unit 1
================
*/
inline void AddMatrixUnpack(int address, float (*matrix_p)[4])
{
    // the address is in the lowest bits of the UNPACK code, the fourth word of unpack_data
    __asm__ __volatile__(
        "lq           $5, 0x0(%1)\n"
        "lq           $6, 0x0(%2)\n"
        "lq           $7, 0x10(%2)\n"
        "lq           $8, 0x20(%2)\n"
        "lq           $9, 0x30(%2)\n"
        "pextlw       $4, %3, $0\n"
        "pextlw       $4, $4, $0\n"
        "por          $5, $5, $4\n"
        "sq           $5, 0x0(%0)\n"
        "sq           $6, 0x10(%0)\n"
        "sq           $7, 0x20(%0)\n"
        "sq           $8, 0x30(%0)\n"
        "sq           $9, 0x40(%0)\n"
        : : "r"(vif_matrix_pkt.pCurrent), "r"(&unpack_data), "r"(matrix_p), "r"(address) : "$4", "$5", "$6", "$7", "$8", "$9");

    vif_matrix_pkt.pCurrent += 20;
}

/*
================
old_SetMatrixVifNonBlock

The older form of SetMatrixVifNonBlock, which can also draw the volume of a shadow (0xE00000). ps2DrawBasicModel calls it when each section is sent by
itself
================
*/
void old_SetMatrixVifNonBlock(MODEL_SECTION_TYPE *section_p, MODEL_TYPE *model_p, unsigned int *code_p, int flag)
{
    MODEL_HIERARCHY_TYPE *hier1_p;
    MODEL_HIERARCHY_TYPE *hier2_p;
    MODEL_HIERARCHY_TYPE *hier3_p;
    MODEL_HIERARCHY_TYPE *hier4_p;
    int part1;
    int part2;
    int part3;
    int part4;
    unsigned int *data_p;
    unsigned int code_offset;
    unsigned long giftg2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), 0xEEEEEE };

    if (flag & 0xE00000)
    {
        ASSERT_M(model_p->shadow_data, 2012);
        data_p = model_p->shadow_data;
    }
    else if (flag & 0x20)
    {
        data_p = section_p->data2;
        if (!data_p)
        {
            data_p = section_p->data;
        }
    }
    else
    {
        data_p = section_p->data;
    }

    // the unit counts its program in instructions of 8 bytes
    code_offset = (int) code_p >> 3;
    if (section_p)
    {
        part1 = section_p->bone1;
        hier1_p = &model_p->hier_p[part1];
    }

    sceVif1PkCall(&vif_matrix_pkt, (u_long128 *) data_p, 0);
    sceVif1PkAlign(&vif_matrix_pkt, 2, 0);

    if (flag & 0xE00000)
    {
        float Position[4][4];
        float CharToScreen[4][4];

        // the volume of a shadow hangs on the first bone's place only
        sceVif1PkOpenUpkCode(&vif_matrix_pkt, 0, 0x6C, 4, 4);
        pxMath_UnitMatrix(Position);
        Position[3][0] = model_p->hier_p->world_translation[0];
        Position[3][1] = model_p->hier_p->world_translation[1];
        Position[3][2] = model_p->hier_p->world_translation[2];
        pxMath_MulMatrix(CharToScreen, grCamera.World2Screen, Position);
        sceVif1PkAddUpkData128N(&vif_matrix_pkt, (u_long128 *) CharToScreen, 4);
        if (flag & 0x200000)
        {
            float FanStartPositions[2][4] = {
                { 0.0f, -85.0f, 0.0f, 1.0f },
                { 0.0f, 3415.0f, 0.0f, 1.0f }
            };

            sceVif1PkAddUpkData128N(&vif_matrix_pkt, (u_long128 *) FanStartPositions, 2);
        }
        else
        {
            float FanStartPositions[2][4] = {
                { 0.0f, 3415.0f, 0.0f, 1.0f },
                { 0.0f, -85.0f, 0.0f, 1.0f }
            };

            sceVif1PkAddUpkData128N(&vif_matrix_pkt, (u_long128 *) FanStartPositions, 2);
        }
        sceVif1PkCloseUpkCode(&vif_matrix_pkt);
    }
    else if (!(flag & 0x1C))
    {
        AddMatrixUnpack(0, hier1_p->local2screen);
        if (flag & 0x1000000)
        {
            pxVec4f CameraPos = { 0.0f, 0.0f, 0.0f, 1.0f };

            pxMath_ApplyMatrix(CameraPos, grCamera.CameraView2Screen, CameraPos);
            sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 4, 0x6C, 4, 4);
            sceVif1PkAddUpkData128N(&vif_matrix_pkt, (u_long128 *) CameraPos, 1);
            sceVif1PkCloseUpkCode(&vif_matrix_pkt);
        }
    }

    // the fog: how it grows with the depth, and its limits
    if (flag & 0x80)
    {
        pxVec4f fog_fa;
        pxVec4f fog_fb;
        float Fmax = 255.0f;

        fog_fa[3] = (((float) gFog_p->iFar + (float) gFog_p->iNear) * -255.0f / ((float) gFog_p->iFar - (float) gFog_p->iNear) + Fmax) * 0.5f;
        fog_fb[3] = (float) gFog_p->iFar * (float) gFog_p->iNear * Fmax / ((float) gFog_p->iFar - (float) gFog_p->iNear);
        fog_fa[0] = Fmax - gFog_p->iMax;
        fog_fa[1] = Fmax - gFog_p->iMin;

        sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
        sceVif1PkOpenUpkCode(&vif_matrix_pkt, 4, 0x6C, 4, 4);
        sceVif1PkAddUpkData128(&vif_matrix_pkt, *(u_long128 *) fog_fa);
        sceVif1PkAddUpkData128(&vif_matrix_pkt, *(u_long128 *) fog_fb);
        sceVif1PkCloseUpkCode(&vif_matrix_pkt);
    }

    if (flag & 2)
    {
        if (flag & 0x100000)
        {
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 16, 0x6C, 4, 4);
            sceVif1PkAddUpkData128N(&vif_matrix_pkt, (u_long128 *) local2light, 3);
            sceVif1PkCloseUpkCode(&vif_matrix_pkt);
        }
        else
        {
            AddMatrixUnpack(4, local2light);
            AddMatrixUnpack(8, lightcolour_fast_int);
        }
    }

    if (flag & 1)
    {
        AddMatrixUnpack(12, local2clip);
    }

    if (flag & 0x1C)
    {
        pxVec4f trans_diff;
        pxVec4f trans1;
        pxVec4f trans2;
        pxVec4f trans3;
        pxVec4f trans4;
        float local_work[4][4];

        part2 = section_p->bone2;
        part3 = section_p->bone3;
        part4 = section_p->bone4;
        hier2_p = &model_p->hier_p[part2];
        hier3_p = &model_p->hier_p[part3];
        hier4_p = &model_p->hier_p[part4];

        AddMatrixUnpack(0, hier1_p->local2screen);

        // the vertices are given from the first bone, so the others' matrices have to start there as well
        pxMath_CopyVector(trans1, hier1_p->abs_bone);
        pxMath_CopyVector(trans2, hier2_p->abs_bone);
        pxMath_SubVector(trans_diff, trans1, trans2);
        pxMath_ApplyMatrix(trans_diff, hier2_p->local2screen, trans_diff);
        tgtTransMatrixW(local_work, hier2_p->local2screen, trans_diff);
        sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
        if (flag & 0x100000)
        {
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 4, 0x6C, 4, 4);
        }
        else
        {
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 16, 0x6C, 4, 4);
        }
        AddMatrixData(local_work);

        if (flag & 0x18)
        {
            pxMath_CopyVector(trans3, hier3_p->abs_bone);
            pxMath_SubVector(trans_diff, trans1, trans3);
            pxMath_ApplyMatrix(trans_diff, hier3_p->local2screen, trans_diff);
            tgtTransMatrixW(local_work, hier3_p->local2screen, trans_diff);
            AddMatrixData(local_work);

            if (flag & 0x10)
            {
                // the fourth matrix follows the others only when the section is drawn twice
                if (!(flag & 0x100000))
                {
                    sceVif1PkCloseUpkCode(&vif_matrix_pkt);
                    sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
                    sceVif1PkOpenUpkCode(&vif_matrix_pkt, 12, 0x6C, 4, 4);
                }
                pxMath_CopyVector(trans4, hier4_p->abs_bone);
                pxMath_SubVector(trans_diff, trans1, trans4);
                pxMath_ApplyMatrix(trans_diff, hier4_p->local2screen, trans_diff);
                tgtTransMatrixW(local_work, hier4_p->local2screen, trans_diff);
                AddMatrixData(local_work);
            }
        }
        sceVif1PkCloseUpkCode(&vif_matrix_pkt);
    }

    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH

    // the GS keeps its settings while sections of the same kind follow each other
    if (flag != gPrevious_Render_flag)
    {
        int flags_changed;

        if (gPrevious_Render_flag == -1)
        {
            flags_changed = -1;
        }
        else
        {
            flags_changed = flag ^ gPrevious_Render_flag;
        }
        gPrevious_Render_flag = flag;

        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);

        if (flags_changed & 0x400)
        {
            if (flag & 0x400)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
            }
            else
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 0);
            }
        }

        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEXA, SCE_GS_SET_TEXA(128, 0, 1));
        if (flag & 0x100000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 255, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
        }
        else if (flag & 0x4000000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 5, 1, 0, 0, 0, 0, 1));
            flags_changed &= ~0xC800;
        }
        else
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2));
        }

        if (flag & 0x200)
        {
            if (flag & 0x10000)
            {
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 0, 1, 4, 0, 0, -G_Flags.mip_log_k));
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
            }
            else if (flag & 0x20000)
            {
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 2, 1, 3, 0, G_Flags.inc_mip_l, -G_Flags.inc_mip_log_k));
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
            }
            else
            {
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 2, 1, 3, 0, G_Flags.mip_l, -G_Flags.mip_log_k));
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
            }

            if (flags_changed & 0x3000)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(!(flag & 0x1000), !(flag & 0x2000), 0, 0, 0, 0));
            }

            if (flag & 0x100000)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
                sceVif1PkAddGsData(&vif_matrix_pkt, 0);
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_2);
            }

            if (flags_changed & 0xC900)
            {
                if (flag & 0x100)
                {
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 3));
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 2, 1, gSubAlpha));
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
                }
                else
                {
                    if (flag & 0x800)
                    {
                        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 0, 1, 1, 1, 1, 3));
                    }
                    else
                    {
                        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 6, 0x50, 1, 0, 0, 1, 3));
                    }

                    if (flag & 0x4000)
                    {
                        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0));
                    }
                    else if (flag & 0x8000)
                    {
                        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 0, 0, 1, 0));
                    }
                    else
                    {
                        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
                    }
                }
            }
        }
        else
        {
            if (flag & 0x800)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 1, 1, 1, 3));
            }
            else
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3));
            }
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128));

            if (flag & 0x100000)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
                sceVif1PkAddGsData(&vif_matrix_pkt, 0);
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_2);
            }
            sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 0, 1, 2, 0, 0, 0));
            sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
        }

        if (flag & 0x80)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FOGCOL, SCE_GS_SET_FOGCOL(gFog_p->r, gFog_p->g, gFog_p->b));
        }

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }

    if (flag & 0x3E00000)
    {
        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);

        if (flag & 0x1000000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 0, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 1, 1, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 0);
        }
        else if (flag & 0x2000000)
        {
            unsigned char alpha = section_p->model_color[3];    // our name

            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ,
                    SCE_GS_SET_RGBAQ(section_p->model_color[0], section_p->model_color[1], section_p->model_color[2], 255, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha >> 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 1, 1, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha >> 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_2, SCE_GS_SET_TEST(1, 1, 0, 0, 1, 1, 1, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_2, 1);
        }
        else if (flag & 0x200000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 128, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 1, 1, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else if (flag & 0x800000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 0, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 1, 1, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 0, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else if (flag & 0x400000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(1, 2, 2, 2, 64));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 1, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else
        {
            ASSERT_M(0, 2702);
        }

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }

    // where the two halves of the unit's buffer lie
    if (flag & 0x3F00000)
    {
        sceVif1PkAddData(&vif_matrix_pkt, 0x03000020);    // BASE
        sceVif1PkAddData(&vif_matrix_pkt, 0x020001F0);    // OFFSET
    }
    else
    {
        sceVif1PkAddData(&vif_matrix_pkt, 0x03000018);
        sceVif1PkAddData(&vif_matrix_pkt, 0x020001F4);
    }
    sceVif1PkAddData(&vif_matrix_pkt, code_offset | 0x14000000);    // MSCAL
}

/*
================
SetMatrixVifNonBlock

Adds what draws a section of a model to the packet of the frame: its matrices and the fog, the settings of the GS where they change, and the call of
the program for vector unit 1
code_p: where that program starts
flag: which kind of section it is; 0x1C: the vertices hang on two to four bones, 0x100000: it is drawn twice, 0xE00000: it is the volume of a shadow,
0x1000000 and 0x2000000: the two stages of a volume of light
================
*/
void SetMatrixVifNonBlock(MODEL_SECTION_TYPE *section_p, MODEL_TYPE *model_p, unsigned int *code_p, int flag)
{
    MODEL_HIERARCHY_TYPE *hier1_p;
    MODEL_HIERARCHY_TYPE *hier2_p;
    MODEL_HIERARCHY_TYPE *hier3_p;
    MODEL_HIERARCHY_TYPE *hier4_p;
    int part1;
    int part2;
    int part3;
    int part4;
    unsigned int *data_p;
    unsigned int code_offset;
    unsigned long giftg2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), 0xEEEEEE };

    if (flag & 0xE00000)
    {
        ASSERT_M(model_p->shadow_data, 2756);
        data_p = model_p->shadow_data;
    }
    else if (flag & 0x20)
    {
        data_p = section_p->data2;
    }
    else
    {
        data_p = section_p->data;
    }

    // the unit counts its program in instructions of 8 bytes
    code_offset = (int) code_p >> 3;
    part1 = section_p->bone1;
    hier1_p = &model_p->hier_p[part1];

    sceVif1PkCall(&vif_matrix_pkt, (u_long128 *) data_p, 0);
    sceVif1PkAlign(&vif_matrix_pkt, 2, 0);

    if (!(flag & 0x1C))
    {
        if (flag & 0x1000000)
        {
            pxVec4f CameraPos = { 0.0f, 0.0f, 0.0f, 1.0f };

            pxMath_ApplyMatrix(CameraPos, grCamera.CameraView2Screen, CameraPos);
            sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 4, 0x6C, 4, 4);
            sceVif1PkAddUpkData128N(&vif_matrix_pkt, (u_long128 *) CameraPos, 1);
            sceVif1PkCloseUpkCode(&vif_matrix_pkt);
        }
        AddMatrixUnpack(0, hier1_p->local2screen);
    }

    // the fog: how it grows with the depth, and its limits
    if (flag & 0x80)
    {
        pxVec4f fog_fa;
        pxVec4f fog_fb;
        float Fmax = 255.0f;

        fog_fa[3] = (((float) gFog_p->iFar + (float) gFog_p->iNear) * -255.0f / ((float) gFog_p->iFar - (float) gFog_p->iNear) + Fmax) * 0.5f;
        fog_fb[3] = (float) gFog_p->iFar * (float) gFog_p->iNear * Fmax / ((float) gFog_p->iFar - (float) gFog_p->iNear);
        fog_fa[0] = Fmax - gFog_p->iMax;
        fog_fa[1] = Fmax - gFog_p->iMin;

        sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
        sceVif1PkOpenUpkCode(&vif_matrix_pkt, 4, 0x6C, 4, 4);
        sceVif1PkAddUpkData128(&vif_matrix_pkt, *(u_long128 *) fog_fa);
        sceVif1PkAddUpkData128(&vif_matrix_pkt, *(u_long128 *) fog_fb);
        sceVif1PkCloseUpkCode(&vif_matrix_pkt);
    }

    if (flag & 2)
    {
        if (flag & 0x100000)
        {
            AddMatrixUnpack(16, local2light);
        }
        else
        {
            AddMatrixUnpack(4, local2light);
            AddMatrixUnpack(8, lightcolour_fast_int);
        }
    }

    if (flag & 1)
    {
        AddMatrixUnpack(12, local2clip);
    }

    if (flag & 0x1C)
    {
        pxVec4f trans_diff;
        pxVec4f trans1;
        pxVec4f trans2;
        pxVec4f trans3;
        pxVec4f trans4;
        float local_work[4][4];

        part2 = section_p->bone2;
        part3 = section_p->bone3;
        part4 = section_p->bone4;
        hier2_p = &model_p->hier_p[part2];
        hier3_p = &model_p->hier_p[part3];
        hier4_p = &model_p->hier_p[part4];

        AddMatrixUnpack(0, hier1_p->local2screen);

        // the vertices are given from the first bone, so the others' matrices have to start there as well
        pxMath_CopyVector(trans1, hier1_p->abs_bone);
        pxMath_CopyVector(trans2, hier2_p->abs_bone);
        pxMath_SubVector(trans_diff, trans1, trans2);
        pxMath_ApplyMatrix(trans_diff, hier2_p->local2screen, trans_diff);
        tgtTransMatrixW(local_work, hier2_p->local2screen, trans_diff);
        sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
        if (flag & 0x100000)
        {
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 4, 0x6C, 4, 4);
        }
        else
        {
            sceVif1PkOpenUpkCode(&vif_matrix_pkt, 16, 0x6C, 4, 4);
        }
        AddMatrixData(local_work);

        if (flag & 0x18)
        {
            pxMath_CopyVector(trans3, hier3_p->abs_bone);
            pxMath_SubVector(trans_diff, trans1, trans3);
            pxMath_ApplyMatrix(trans_diff, hier3_p->local2screen, trans_diff);
            tgtTransMatrixW(local_work, hier3_p->local2screen, trans_diff);
            AddMatrixData(local_work);

            if (flag & 0x10)
            {
                // the fourth matrix follows the others only when the section is drawn twice
                if (!(flag & 0x100000))
                {
                    sceVif1PkCloseUpkCode(&vif_matrix_pkt);
                    sceVif1PkAlign(&vif_matrix_pkt, 2, 2);
                    sceVif1PkOpenUpkCode(&vif_matrix_pkt, 12, 0x6C, 4, 4);
                }
                pxMath_CopyVector(trans4, hier4_p->abs_bone);
                pxMath_SubVector(trans_diff, trans1, trans4);
                pxMath_ApplyMatrix(trans_diff, hier4_p->local2screen, trans_diff);
                tgtTransMatrixW(local_work, hier4_p->local2screen, trans_diff);
                AddMatrixData(local_work);
            }
        }
        sceVif1PkCloseUpkCode(&vif_matrix_pkt);
    }

    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH

    // the GS keeps its settings while sections of the same kind follow each other
    if (flag != gPrevious_Render_flag || (flag & 0x100))
    {
        int flags_changed;

        if (gPrevious_Render_flag == -1)
        {
            flags_changed = -1;
        }
        else
        {
            flags_changed = flag ^ gPrevious_Render_flag;
        }
        gPrevious_Render_flag = flag;

        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);

        if (flags_changed & 0x400)
        {
            if (flag & 0x400)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
            }
            else
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 0);
            }
        }

        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEXA, SCE_GS_SET_TEXA(128, 0, 1));
        if (flag & 0x100000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 255, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0));
        }
        else if (flag & 0x4000000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 5, 1, 0, 0, 0, 0, 1));
            flags_changed &= ~0xC800;
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
        }
        else
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 5, 0x50, 3, 0, 0, 1, 3));
        }

        if (flag & 0x200)
        {
            int variable_mip = -G_Flags.mip_log_k;

            if (flag & 0x10000)
            {
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 0, 1, 4, 0, 0, variable_mip));
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
            }
            else if (flag & 0x20000)
            {
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 2, 1, 3, 0, G_Flags.inc_mip_l, -G_Flags.inc_mip_log_k));
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
            }
            else
            {
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 2, 1, 5, 0, G_Flags.mip_l, variable_mip));
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
            }

            if (flags_changed & 0x3000)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(!(flag & 0x1000), !(flag & 0x2000), 0, 0, 0, 0));
            }

            if (flag & 0x100000)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
                sceVif1PkAddGsData(&vif_matrix_pkt, 0);
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_2);
            }

            if (flag & 0x100)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 1, 3, 0, 0, 1, 3));
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 2, 1, gSubAlpha));
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            }

            if ((flags_changed & 0xC800) && !(flag & 0x100))
            {
                if (flag & 0x800)
                {
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 0, 1, 1, 1, 1, 3));
                }
                else
                {
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 6, 0x50, 1, 0, 0, 1, 3));
                }

                if (flag & 0x4000)
                {
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0));
                }
                else if (flag & 0x8000)
                {
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 0, 0, 1, 0));
                }
                else
                {
                    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
                }
            }
        }
        else
        {
            if (flag & 0x800)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 1, 1, 1, 3));
            }
            else if (!(flag & 0x4000000))
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3));
            }
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128));

            if (flag & 0x100000)
            {
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
                sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
                sceVif1PkAddGsData(&vif_matrix_pkt, 0);
                sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_2);
            }
            sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_SET_TEX1(0, 0, 1, 2, 0, 0, 0));
            sceVif1PkAddGsData(&vif_matrix_pkt, SCE_GS_TEX1_1);
        }

        if (flag & 0x80)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FOGCOL, SCE_GS_SET_FOGCOL(gFog_p->r, gFog_p->g, gFog_p->b));
        }

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }

    if (flag & 0x3E00000)
    {
        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);

        if (flag & 0x1000000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 0, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 1, 1, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else if (flag & 0x2000000)
        {
            unsigned char alpha = section_p->model_color[3];    // our name

            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ,
                    SCE_GS_SET_RGBAQ(section_p->model_color[0], section_p->model_color[1], section_p->model_color[2], 255, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha >> 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 1, 1, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha >> 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_2, SCE_GS_SET_TEST(1, 1, 0, 0, 1, 1, 1, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_2, 1);
        }
        else if (flag & 0x200000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 128, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 1, 1, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else if (flag & 0x800000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(255, 255, 255, 0, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 1, 1, 0));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 0, 1));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else if (flag & 0x400000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0x3F800000));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(1, 2, 2, 2, 64));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 1, 0, 0, 1, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        else
        {
            ASSERT_M(0, 3517);
        }

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }

    // where the two halves of the unit's buffer lie
    if (flag & 0x3F00000)
    {
        sceVif1PkAddData(&vif_matrix_pkt, 0x03000020);    // BASE
        sceVif1PkAddData(&vif_matrix_pkt, 0x020001F0);    // OFFSET
    }
    else
    {
        sceVif1PkAddData(&vif_matrix_pkt, 0x03000018);
        sceVif1PkAddData(&vif_matrix_pkt, 0x020001F4);
    }
    sceVif1PkAddData(&vif_matrix_pkt, code_offset | 0x14000000);    // MSCAL
}

/*
================
SetShadowVIFPkt

Adds what draws the shadow or the reflection of a section to the packet of the frame: its matrices, and the call of the program for vector unit 1
code_p: where that program starts
flag: which kind of section it is; 0x1C: the vertices hang on two to four bones
================
*/
void SetShadowVIFPkt(MODEL_SECTION_TYPE *section_p, MODEL_TYPE *model_p, unsigned int *code_p, int flag)
{
    MODEL_HIERARCHY_TYPE *hier1_p;
    MODEL_HIERARCHY_TYPE *hier2_p;
    MODEL_HIERARCHY_TYPE *hier3_p;
    MODEL_HIERARCHY_TYPE *hier4_p;
    int part1;
    int part2;
    int part3;
    int part4;
    unsigned int code_offset;
    unsigned int *data_p;
    unsigned long giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 4), 0xEEEE };

    if (flag & 0x20)
    {
        data_p = section_p->data2;
    }
    else
    {
        data_p = section_p->data;
    }

    // the unit counts its program in instructions of 8 bytes
    code_offset = (int) code_p >> 3;
    part1 = section_p->bone1;
    hier1_p = &model_p->hier_p[part1];

    sceVif1PkCall(&vif_matrix_pkt, (u_long128 *) data_p, 0);
    sceVif1PkAlign(&vif_matrix_pkt, 2, 0);

    AddMatrixUnpack(0, hier1_p->local2shadowscreen);
    AddMatrixUnpack(4, local2light);
    if (gReflection_f)
    {
        AddMatrixUnpack(8, lightcolour_fast_int);
    }
    else
    {
        AddMatrixUnpack(8, shadow_color);
    }

    if (flag & 1)
    {
        AddMatrixUnpack(12, local2clip);
    }

    if (flag & 0x1C)
    {
        pxVec4f trans_diff;
        pxVec4f trans1;
        pxVec4f trans2;
        pxVec4f trans3;
        pxVec4f trans4;
        float local_work[4][4];

        part2 = section_p->bone2;
        part3 = section_p->bone3;
        part4 = section_p->bone4;
        hier2_p = &model_p->hier_p[part2];
        hier3_p = &model_p->hier_p[part3];
        hier4_p = &model_p->hier_p[part4];

        // the vertices are given from the first bone, so the others' matrices have to start there as well
        pxMath_CopyVector(trans1, hier1_p->abs_bone);
        pxMath_CopyVector(trans2, hier2_p->abs_bone);
        pxMath_SubVector(trans_diff, trans1, trans2);
        pxMath_ApplyMatrix(trans_diff, hier2_p->local2shadowscreen, trans_diff);
        tgtTransMatrixW(local_work, hier2_p->local2shadowscreen, trans_diff);
        AddMatrixUnpack(16, local_work);

        if (flag & 0x18)
        {
            pxMath_CopyVector(trans3, hier3_p->abs_bone);
            pxMath_SubVector(trans_diff, trans1, trans3);
            pxMath_ApplyMatrix(trans_diff, hier3_p->local2shadowscreen, trans_diff);
            tgtTransMatrixW(local_work, hier3_p->local2shadowscreen, trans_diff);
            AddMatrixUnpack(20, local_work);

            if (flag & 0x10)
            {
                pxMath_CopyVector(trans4, hier4_p->abs_bone);
                pxMath_SubVector(trans_diff, trans1, trans4);
                pxMath_ApplyMatrix(trans_diff, hier4_p->local2shadowscreen, trans_diff);
                tgtTransMatrixW(local_work, hier4_p->local2shadowscreen, trans_diff);
                AddMatrixUnpack(12, local_work);
            }
        }
    }

    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH

    // the GS keeps its settings while sections of the same kind follow each other
    if (flag != gPrevious_Shad_Render_flag)
    {
        // guess: that this test was here, as in SetMatrixVifNonBlock, which uses what has changed
        int flags_changed;    // never read

        if (gPrevious_Shad_Render_flag == -1)
        {
            flags_changed = -1;
        }
        else
        {
            flags_changed = flag ^ gPrevious_Shad_Render_flag;
        }
        gPrevious_Shad_Render_flag = flag;

        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag);

        if (flag & 0x40000)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128));
        }
        else
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 0, 1, 1, 0, 1, 3));
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 2, 1, (int) gShadow_Alpha_Plus_y));
        }
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FOGCOL, 0);

        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }

    sceVif1PkAddData(&vif_matrix_pkt, code_offset | 0x14000000);    // MSCAL
}

/*
================
ClearVRAM

Fills the GS's memory with one colour, by a sprite of 1024 by 1024 points
================
*/
void ClearVRAM(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    sceGifPacket gif_pkt;

    sceGifPkInit(&gif_pkt, (u_long128 *) vifbuf1);
    sceGifPkReset(&gif_pkt);

    sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(9, 1, 0, 0, 0, 1));
    sceGifPkAddGsData(&gif_pkt, SCE_GIF_PACKED_AD);

    sceGifPkAddGsData(&gif_pkt, 1);
    sceGifPkAddGsData(&gif_pkt, SCE_GS_PRMODECONT);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_FRAME(0, 1024 / 64, SCE_GS_PSMCT32, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_FRAME_1);

    sceGifPkAddGsData(&gif_pkt, 0);
    sceGifPkAddGsData(&gif_pkt, SCE_GS_XYOFFSET_1);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_SCISSOR(0, 1024, 0, 1024));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_SCISSOR_1);

    sceGifPkAddGsData(&gif_pkt, 0);
    sceGifPkAddGsData(&gif_pkt, SCE_GS_TEST_1);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_PRIM);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_RGBAQ);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_XYZ(0, 0, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_XYZF2);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_XYZ(1024 << 4, 1024 << 4, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_XYZF2);

    sceGifPkTerminate(&gif_pkt);

    FlushCache(WRITEBACK_DCACHE);
    sceDmaSendN(dmaGIF, (void *) ((unsigned int) gif_pkt.pBase & 0x0FFFFFFF), sceGifPkSize(&gif_pkt));
    sceGsSyncPath(0, 0);
}

int oddFrame = 0;

/*
================
SetPacketClearStencil

Adds a sprite over the whole picture that sets the highest bit of the alpha of every point, or takes it away: the mask for shadows and light.
clear: whether it is taken away
================
*/
void SetPacketClearStencil(dispDoubleBuff *buff, int oddframe, bool clear)
{
    long tex0;
    unsigned long giftag2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };

    if (oddFrame)
    {
        tex0 = SCE_GS_SET_TEX0(buff->dispFBP >> 5, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 0, 1, 0, 0, 0, 0, 0);
    }
    else
    {
        tex0 = SCE_GS_SET_TEX0(buff->dispFBP1 >> 5, (buff->dispW >> 6) & 0x3F, buff->dispPSM, 10, 10, 0, 1, 0, 0, 0, 0, 0);
    }

    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
    sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag2);

    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0));

    // FBA: the GS writes a set highest bit whatever the alpha is
    if (clear)
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 0);
    }
    else
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 1);
    }

    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 0, 0, 1, 0, 0, 1, 1));
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FOGCOL, 0);
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX0_1, tex0);
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1));

    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_PRIM, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 0, 0));
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(128, 128, 128, 0, 0x3F800000));

    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_UV, SCE_GS_SET_UV(0, 0));
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_UV, SCE_GS_SET_UV(0, 4));

    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_XYZ2, SCE_GS_SET_XYZ((2048 << 4) - (buff->dispW << 3), (2048 << 4) - (buff->dispH << 3), 10000));
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_XYZ2, SCE_GS_SET_XYZ((2048 << 4) + (buff->dispW << 3), (2048 << 4) + (buff->dispH << 3), 10000));

    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3));
    if (!clear)
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FBA_1, 0);
    }

    sceVif1PkCloseGifTag(&vif_matrix_pkt);
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);
}

/*
================
SetAmountAlpha

Sets at once how the GS mixes what it draws with what is there, by a small packet in the scratchpad. alpha: 128 takes what is drawn as it is.
mode: 0 only its colour times alpha, 1 this added to the picture, 2 a mixture of both
================
*/
void SetAmountAlpha(int alpha, int mode)
{
    sceDmaChan *dmaChan;
    unsigned int numRegs = 1;
    short MUL_FIXED = 2;    // the C of the GS's formula: the number that stands in the register itself

    SPR_PACKET[3] = SCE_GS_ALPHA_1;

    if (mode == 2)
    {
        SPR_PACKET[2] = SCE_GS_SET_ALPHA(0, 1, MUL_FIXED, 1, alpha);
    }
    if (mode == 0)
    {
        SPR_PACKET[2] = SCE_GS_SET_ALPHA(0, 2, MUL_FIXED, 2, alpha);
    }
    if (mode == 1)
    {
        SPR_PACKET[2] = SCE_GS_SET_ALPHA(0, 2, MUL_FIXED, 1, alpha);
    }

    SPR_PACKET[5] = SCE_GS_TEXA;
    SPR_PACKET[4] = SCE_GS_SET_TEXA(128, 0, 128);

    SPR_PACKET[7] = SCE_GS_PABE;
    SPR_PACKET[6] = 0;

    SPR_PACKET[9] = SCE_GS_FBA_1;
    SPR_PACKET[8] = 0;

    SPR_PACKET[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, numRegs);
    SPR_PACKET[1] = 0xEEEEE;    // SCE_GIF_PACKED_AD; the tag uses only the first

    dmaChan = sceDmaGetChan(SCE_DMA_GIF);
    dmaChan->chcr.TTE = 0;

    // the highest bit says that the address is one of the scratchpad
    sceDmaSendN(dmaChan, (void *) ((unsigned int) SPR_PACKET | 0x80000000), 5);
    sceGsSyncPath(0, 0);
}

/*
================
SetTransMatrix
================
*/
void SetTransMatrix(float (*mat)[4], float *translation)
{
    mat[3][0] = translation[0];
    mat[3][1] = translation[1];
    mat[3][2] = translation[2];
}

/*
================
GetTransMatrix
================
*/
void GetTransMatrix(float *translation, float (*mat)[4])
{
    translation[0] = mat[3][0];
    translation[1] = mat[3][1];
    translation[2] = mat[3][2];
}

char *gDebugPartNames[18] = {
    "pelvis", "rt_thigh", "rt_calf", "rt_foot", "lf_thigh", "lf_calf", "lf_foot", "torso", "lf_bicep",
    "lf_forearm", "lf_hand", "rt_bicep", "rt_forearm", "rt_hand", "head", "", "", ""
};

/*
================
Update_Position

Works out where all parts of a model are in the world, those that have to be done again and everything that hangs on them.
transformed_f: 0 to be done, 1 done, -1 never
================
*/
void Update_Position(MODEL_TYPE *model_p)
{
    int flag;
    int body_parts;
    int part;
    MODEL_HIERARCHY_TYPE *first_seg_p;
    MODEL_HIERARCHY_TYPE *seg_p;

    if (!G_Flags.UpdatePositions)
    {
        return;
    }

    Update_Position_Count++;

    model_p->base_hierarchy.transformed_f = 1;

    body_parts = model_p->nhier;
    first_seg_p = model_p->hier_p;

    // a part below one that has to be done has to be done as well
    do
    {
        flag = 0;
        seg_p = first_seg_p;
        for (part = 0; part < body_parts; part++, seg_p++)
        {
            if (seg_p->transformed_f == -1)
            {
                continue;
            }
            if (seg_p->transformed_f == 1 && seg_p->parent_p->transformed_f == 0)
            {
                seg_p->transformed_f = 0;
                flag = 1;
            }
        }
    }
    while (flag);

    // each part after the one above it
    do
    {
        flag = 0;
        seg_p = first_seg_p;
        for (part = 0; part < body_parts; part++, seg_p++)
        {
            if (seg_p->transformed_f == -1)
            {
                continue;
            }
            if (seg_p->transformed_f == 0 && seg_p->parent_p->transformed_f == 1)
            {
                seg_p->transformed_f = 1;
                flag = 1;
                SetTransMatrix(seg_p->parent_p->world_rotation, seg_p->parent_p->world_translation);
                SetTransMatrix(seg_p->local_rotation, seg_p->local_translation);
                pxMath_MulMatrix(seg_p->world_rotation, seg_p->parent_p->world_rotation, seg_p->local_rotation);
                GetTransMatrix(seg_p->world_translation, seg_p->world_rotation);
            }
        }
    }
    while (flag);
}

/*
================
Update_Sub_Position_Forced

Works out where one part of a model is in the world, from the top down along the row of parts on which it hangs
================
*/
void Update_Sub_Position_Forced(tgt_Object_Type *object_p, int sub_num)
{
    int depth;
    MODEL_TYPE *model_p;
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_HIERARCHY_TYPE *base_seg_p;

    if (!G_Flags.UpdatePositions)
    {
        return;
    }

    model_p = Get_Instance_Model(object_p);
    base_seg_p = &model_p->base_hierarchy;
    seg_p = &model_p->hier_p[sub_num];

    base_seg_p->transformed_f = 1;

    depth = 0;
    do
    {
        hier_stack[depth] = seg_p;
        seg_p = seg_p->parent_p;
        depth++;
        ASSERT_M(depth<MAX_HIERARCHY_DEPTH, 4381);
    }
    while (seg_p != base_seg_p);

    depth--;
    while (depth >= 0)
    {
        seg_p = hier_stack[depth];

        seg_p->transformed_f = 1;
        SetTransMatrix(seg_p->parent_p->world_rotation, seg_p->parent_p->world_translation);
        SetTransMatrix(seg_p->local_rotation, seg_p->local_translation);
        pxMath_MulMatrix(seg_p->world_rotation, seg_p->parent_p->world_rotation, seg_p->local_rotation);
        GetTransMatrix(seg_p->world_translation, seg_p->world_rotation);

        depth--;
    }
}

/*
================
Update_Sub_Position

The same as Update_Sub_Position_Forced, but leaves out the parts that are done already
================
*/
void Update_Sub_Position(tgt_Object_Type *object_p, int sub_num)
{
    int depth;
    MODEL_TYPE *model_p;
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_HIERARCHY_TYPE *base_seg_p;

    if (!G_Flags.UpdatePositions)
    {
        return;
    }

    model_p = Get_Instance_Model(object_p);
    base_seg_p = &model_p->base_hierarchy;
    seg_p = &model_p->hier_p[sub_num];

    base_seg_p->transformed_f = 1;

    depth = 0;
    do
    {
        hier_stack[depth] = seg_p;
        seg_p = seg_p->parent_p;
        depth++;
        ASSERT_M(depth<MAX_HIERARCHY_DEPTH, 4431);
    }
    while (seg_p != base_seg_p);

    depth--;
    while (depth >= 0)
    {
        seg_p = hier_stack[depth];

        if (!seg_p->transformed_f)
        {
            seg_p->transformed_f = 1;
            SetTransMatrix(seg_p->parent_p->world_rotation, seg_p->parent_p->world_translation);
            SetTransMatrix(seg_p->local_rotation, seg_p->local_translation);
            pxMath_MulMatrix(seg_p->world_rotation, seg_p->parent_p->world_rotation, seg_p->local_rotation);
            GetTransMatrix(seg_p->world_translation, seg_p->world_rotation);
        }

        depth--;
    }
}

/*
================
camera_vector

The direction in which the camera looks
================
*/
void camera_vector(float *vec)
{
    float rotx[4][4];
    float roty[4][4];
    float work[4][4];
    pxVec4f tmp;

    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[2] = 1.0f;
    tmp[3] = 1.0f;

    pxMath_RotMatrixX(rotx, g_matUnit, G_Camera.xr * 6.2831855f / 4096.0f);
    pxMath_RotMatrixY(roty, g_matUnit, G_Camera.yr * 6.2831855f / 4096.0f);
    pxMath_MulMatrix(work, roty, rotx);
    pxMath_ApplyMatrix(vec, work, tmp);
    pxMath_Normalize(vec, vec);
}

float gFalloff_start = 10000000.0f;

float gFalloff_end = 25000000.0f;

float gShadFalloff_start = 2000000.0f;

float gShadFalloff_end = 20000000.0f;

pxVec4f colour_to_fast_int = { 8388608.0f, 8388608.0f, 8388608.0f, 8388608.0f };

/*
================
set_nearest_lights

Gives a character its three lights: the two nearest lights of the arena, and the third nearest if it is near enough, else the sun
================
*/
void set_nearest_lights(int ch, MODEL_HIERARCHY_TYPE *seg_p)
{
    int ii;
    int light_no[3] = { 0 };
    float lowest[3] = { 0.0f };
    float dist;
    pxVec4f light_delta = { 0.0f };

    if (!G_Flags.Shadows.find_nearest)
    {
        return;
    }

    lowest[0] = lowest[1] = lowest[2] = 1.0e30f;

    for (ii = 0; ii < gArena_Light_Defs.numOmnis; ii++)
    {
        pxMath_SubVector(light_delta, seg_p->world_translation, gArena_Light_Defs.omniLights[ii].pos);
        pxMath_MulVector(light_delta, light_delta, light_delta);
        dist = light_delta[0] + light_delta[1] + light_delta[2];

        if (dist < lowest[2])
        {
            if (dist < lowest[1])
            {
                if (dist < lowest[0])
                {
                    lowest[2] = lowest[1];
                    light_no[2] = light_no[1];
                    lowest[1] = lowest[0];
                    light_no[1] = light_no[0];
                    lowest[0] = dist;
                    light_no[0] = ii;
                }
                else
                {
                    lowest[2] = lowest[1];
                    light_no[2] = light_no[1];
                    lowest[1] = dist;
                    light_no[1] = ii;
                }
            }
            else
            {
                lowest[2] = dist;
                light_no[2] = ii;
            }
        }
    }

    if (gArena_Light_Defs.numOmnis)
    {
        int lnum;

        lnum = 0;
        ps2light_pos[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].pos;
        ps2light_rgb[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].rgb;
        ps2light_falloff_start[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].falloff_start;
        ps2light_falloff_end[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].falloff_end;

        lnum = 1;
        ps2light_pos[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].pos;
        ps2light_rgb[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].rgb;
        ps2light_falloff_start[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].falloff_start;
        ps2light_falloff_end[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].falloff_end;

        lnum = 2;
        // BUG: the second factor should be the same light's: ii is the number of lights here, so it is what stands behind the last one
        if (lowest[lnum] < gArena_Light_Defs.omniLights[light_no[lnum]].falloff_end * gArena_Light_Defs.omniLights[ii].falloff_end)
        {
            ps2light_pos[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].pos;
            ps2light_rgb[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].rgb;
            ps2light_falloff_start[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].falloff_start;
            ps2light_falloff_end[ch][lnum] = gArena_Light_Defs.omniLights[light_no[lnum]].falloff_end;
        }
        else
        {
            ps2light_pos[ch][lnum][0] = seg_p->world_translation[0] + G_Lights[Background_Sub_Number].x1 * 10000.0f;
            ps2light_pos[ch][lnum][1] = seg_p->world_translation[1] + G_Lights[Background_Sub_Number].y1 * 10000.0f;
            ps2light_pos[ch][lnum][2] = seg_p->world_translation[2] + G_Lights[Background_Sub_Number].z1 * 10000.0f;

            ps2light_rgb[ch][lnum][0] = G_Lights[Background_Sub_Number].r1;
            ps2light_rgb[ch][lnum][1] = G_Lights[Background_Sub_Number].g1;
            ps2light_rgb[ch][lnum][2] = G_Lights[Background_Sub_Number].b1;

            ps2light_falloff_start[ch][lnum] = 0.0f;
            ps2light_falloff_end[ch][lnum] = 1.0e10f;
        }
    }
    else
    {
        int lnum;    // guess: a variable stands here as well, and is only ever 2

        // an arena without lights: two dark ones over the character, and the sun
        ps2light_pos[ch][0][0] = seg_p->world_translation[0];
        ps2light_pos[ch][0][1] = seg_p->world_translation[1] - 10000.0f;
        ps2light_pos[ch][0][2] = seg_p->world_translation[2];

        ps2light_pos[ch][1][0] = seg_p->world_translation[0] + 5000.0f;
        ps2light_pos[ch][1][1] = seg_p->world_translation[1] - 10000.0f;
        ps2light_pos[ch][1][2] = seg_p->world_translation[1];    // BUG: [2] was meant

        ps2light_rgb[ch][0][0] = 0.0f;
        ps2light_rgb[ch][0][1] = 0.0f;
        ps2light_rgb[ch][0][2] = 0.0f;

        ps2light_rgb[ch][1][0] = 0.0f;
        ps2light_rgb[ch][1][1] = 0.0f;
        ps2light_rgb[ch][1][2] = 0.0f;

        ps2light_falloff_start[ch][0] = 0.0f;
        ps2light_falloff_start[ch][1] = 0.0f;

        ps2light_falloff_end[ch][0] = 1.0e10f;
        ps2light_falloff_end[ch][1] = 1.0e10f;

        lnum = 2;
        ps2light_pos[ch][lnum][0] = seg_p->world_translation[0] + G_Lights[Background_Sub_Number].x1 * 10000.0f;
        ps2light_pos[ch][lnum][1] = seg_p->world_translation[1] + G_Lights[Background_Sub_Number].y1 * 10000.0f;
        ps2light_pos[ch][lnum][2] = seg_p->world_translation[2] + G_Lights[Background_Sub_Number].z1 * 10000.0f;

        ps2light_rgb[ch][lnum][0] = G_Lights[Background_Sub_Number].r1;
        ps2light_rgb[ch][lnum][1] = G_Lights[Background_Sub_Number].g1;
        ps2light_rgb[ch][lnum][2] = G_Lights[Background_Sub_Number].b1;

        ps2light_falloff_start[ch][lnum] = 0.0f;
        ps2light_falloff_end[ch][lnum] = 1.0e10f;
    }
}

/*
================
tgtSet_Background_Lighting_On_Characters

Chooses the nearest lights for every character that is drawn
================
*/
void tgtSet_Background_Lighting_On_Characters()
{
    int i;
    int ntype = RenderObjectTracker.number_type[2];
    RENDER_OBJECT *renderobj_p = RenderObjectTracker.first_p_type[2];
    MODEL_TYPE *model_p;

    for (i = 0; i < ntype; i++)
    {
        model_p = (MODEL_TYPE *) renderobj_p->model_data;

        set_nearest_lights(i, model_p->hier_p);
        renderobj_p = renderobj_p->next;
    }
}

/*
================
tgtOverride_Character_Lighting

Puts a light of its own on both characters, unless this one of the three lights has one of the same or a higher priority in this frame
================
*/
void tgtOverride_Character_Lighting(int priority, int light_no, float *pos, float r, float g, float b, float start_falloff, float end_falloff)
{
    int ch;

    ASSERT_M(light_no<3, 4736);

    if (ps2light_priority[light_no] < priority)
    {
        for (ch = 0; ch < 2; ch++)
        {
            ps2light_priority[light_no] = priority;
            ps2light_pos[ch][light_no][0] = pos[0];
            ps2light_pos[ch][light_no][1] = pos[1];
            ps2light_pos[ch][light_no][2] = pos[2];

            ps2light_rgb[ch][light_no][0] = r;
            ps2light_rgb[ch][light_no][1] = g;
            ps2light_rgb[ch][light_no][2] = b;

            ps2light_falloff_start[ch][light_no] = start_falloff;
            ps2light_falloff_end[ch][light_no] = end_falloff;
        }
    }
}

/*
================
set_local2light_and_lightcolour

Works out the two matrices with which vector unit 1 lights a part of a character: the directions of its three lights, and their colours, less the
further away they are
================
*/
void set_local2light_and_lightcolour(int ch, MODEL_HIERARCHY_TYPE *seg_p, int area, SetLightFunction function)
{
    pxVec4f tps2color[3];
    pxVec4f tps2light[3];
    float AttenuationParams[3];
    float val;
    int i;
    pxVec4f brightness;
    pxVec4f cam_vec;
    float dist;    // our name
    pxVec4f light_delta = { 0.0f };

    pxMath_CopyVector(normal_light_vecs[3], zero_vector);

    for (i = 0; i < 3; i++)
    {
        pxMath_SubVector(light_delta, seg_p->world_translation, ps2light_pos[ch][i]);

        // between the two distances the light goes from whole to nothing
        pxMath_MulVector(brightness, light_delta, light_delta);
        dist = sqrtf(brightness[0] + brightness[1] + brightness[2]);
        if (dist >= ps2light_falloff_end[ch][i])
        {
            val = 0.0f;
        }
        else if (dist <= ps2light_falloff_start[ch][i])
        {
            val = 1.0f;
        }
        else
        {
            val = (ps2light_falloff_end[ch][i] - dist) / (ps2light_falloff_end[ch][i] - ps2light_falloff_start[ch][i]);
        }

        if (gHighlights)
        {
            // the fourth number is the highlight, and only the nearest light has one
            if (i == 0)
            {
                tps2color[i][3] = G_Flags.Highlight * val;
            }
            else
            {
                tps2color[i][3] = 0.0f;
            }
            tps2color[i][0] = ps2light_rgb[ch][i][0] * val;
            tps2color[i][1] = ps2light_rgb[ch][i][1] * val;
            tps2color[i][2] = ps2light_rgb[ch][i][2] * val;
        }
        else
        {
            tps2color[i][0] = ps2light_rgb[ch][i][0] * val;
            tps2color[i][1] = ps2light_rgb[ch][i][1] * val;
            tps2color[i][2] = ps2light_rgb[ch][i][2] * val;
            tps2color[i][3] = 25.0f;
        }

        pxMath_Normalize(tps2light[i], light_delta);
        if (function == SET_LIGHT_CEL_SHADING_VECTORS)
        {
            AttenuationParams[i] = val;
        }
    }

    ambient[0] = G_Lights[Background_Sub_Number].ra;
    ambient[1] = G_Lights[Background_Sub_Number].ga;
    ambient[2] = G_Lights[Background_Sub_Number].ba;
    pxMath_AddVector(ambient_fast_int, ambient, colour_to_fast_int);
    sceVu0LightColorMatrix(lightcolour_fast_int, tps2color[0], tps2color[1], tps2color[2], ambient_fast_int);

    if (function == SET_LIGHT_CEL_SHADING_VECTORS)
    {
        // drawn like a cartoon: the lights as the camera sees them
        pxMath_ApplyMatrix(tps2light[0], grCamera.World2CameraView, tps2light[0]);
        pxMath_ApplyMatrix(tps2light[1], grCamera.World2CameraView, tps2light[1]);
        pxMath_ApplyMatrix(tps2light[2], grCamera.World2CameraView, tps2light[2]);
        pxMath_Normalize(tps2light[0], tps2light[0]);
        pxMath_Normalize(tps2light[1], tps2light[1]);
        pxMath_Normalize(tps2light[2], tps2light[2]);

        pxMath_ScaleVector(normal_light_vecs[0], tps2light[0], -0.375f);
        pxMath_ScaleVector(normal_light_vecs[1], tps2light[1], -1.0f);
        pxMath_ScaleVector(normal_light_vecs[2], tps2light[2], -1.0f);

        normal_light_vecs[3][0] = AttenuationParams[0];
        normal_light_vecs[3][1] = 1.0f;
        normal_light_vecs[3][2] = AttenuationParams[2];
    }
    else
    {
        pxMath_ScaleVector(normal_light_vecs[0], tps2light[0], -1.0f);
        pxMath_ScaleVector(normal_light_vecs[1], tps2light[1], -1.0f);
        pxMath_ScaleVector(normal_light_vecs[2], tps2light[2], -1.0f);

        // the highlight: halfway between the lights and the camera
        pxMath_CopyVector(normal_light_vecs[3], tps2light[0]);
        pxMath_AddVector(normal_light_vecs[3], normal_light_vecs[3], tps2light[1]);
        pxMath_Normalize(normal_light_vecs[3], normal_light_vecs[3]);
        pxMath_Normalize(normal_light_vecs[3], normal_light_vecs[3]);
        camera_vector(cam_vec);
        pxMath_AddVector(normal_light_vecs[3], normal_light_vecs[3], cam_vec);
        pxMath_Normalize(normal_light_vecs[3], normal_light_vecs[3]);
        pxMath_ScaleVector(normal_light_vecs[3], normal_light_vecs[3], -1.0f);

        normal_light_vecs[3][0] *= G_Flags.Highlight2;
        normal_light_vecs[3][1] *= G_Flags.Highlight2;
        normal_light_vecs[3][2] *= G_Flags.Highlight2;
        normal_light_vecs[3][3] = 1.0f;
    }

    *(u_long128 *) normal_light_mtx[0] = *(u_long128 *) normal_light_vecs[0];
    *(u_long128 *) normal_light_mtx[1] = *(u_long128 *) normal_light_vecs[1];
    *(u_long128 *) normal_light_mtx[2] = *(u_long128 *) normal_light_vecs[2];
    *(u_long128 *) normal_light_mtx[3] = *(u_long128 *) normal_light_vecs[3];
    pxMath_TransposeMatrix(normal_light_mtx, normal_light_mtx);
}

int test_sec_limit = 10000;

int test_block_clip = 1;

/*
================
compare_section_z_blockers

For qsort: the sections with the greater depth value first
================
*/
int compare_section_z_blockers(const void *p1, const void *p2)
{
    MODEL_SECTION_TYPE *pa = *(MODEL_SECTION_TYPE **) p1;
    MODEL_SECTION_TYPE *pb = *(MODEL_SECTION_TYPE **) p2;

    if (pa->scr_z < pb->scr_z)
    {
        return 1;
    }
    else if (pa->scr_z > pb->scr_z)
    {
        return -1;
    }
    return 0;
}

/*
================
compare_section_z_alpha

For qsort: the sections with the greater depth value first, the same as compare_section_z_blockers
================
*/
int compare_section_z_alpha(const void *p1, const void *p2)
{
    MODEL_SECTION_TYPE *pa = *(MODEL_SECTION_TYPE **) p1;
    MODEL_SECTION_TYPE *pb = *(MODEL_SECTION_TYPE **) p2;

    if (pa->scr_z < pb->scr_z)
    {
        return 1;
    }
    else if (pa->scr_z > pb->scr_z)
    {
        return -1;
    }
    return 0;
}

/*
================
send_render_code

Sends a program to vector unit 1 at once. The packet begins with its length in units of 16 bytes
================
*/
void send_render_code(void *microcode)
{
    int code_length;

    sceGsSyncPath(0, 0);
    sceDmaSend(dmaVIF1, (void *) ((unsigned int) microcode & 0x0FFFFFFF));

    code_length = *(unsigned short *) microcode;
    code_length *= 16;
    ASSERT_M(code_length<16*1024, 5109);
}

/*
================
send_Vu0_code

Sends a program to vector unit 0, and waits until it is there
================
*/
void send_Vu0_code(void *microcode)
{
    int code_length;

    sceDmaSync(dmaVIF0, 0, 0);
    sceDmaSend(dmaVIF0, (void *) ((unsigned int) microcode & 0x0FFFFFFF));

    code_length = *(unsigned short *) microcode;
    code_length *= 16;
    ASSERT_M(code_length<16*1024, 5123);

    sceDmaSync(dmaVIF0, 0, 0);
}

/*
================
send_render_code_pkt

Adds the program for vector unit 1 to the packet of the frame, behind a command that waits until the last one has ended
================
*/
void send_render_code_pkt(void *microcode)
{
    sceVif1PkAddCode(&vif_matrix_pkt, 0x10000000);
    sceVif1PkAlign(&vif_matrix_pkt, 1, 1);
    sceVif1PkRefMpg(&vif_matrix_pkt, 0, microcode, 1024, 0);
}

/*
================
tgtClearRenderPipline
================
*/
void tgtClearRenderPipline()
{
    vif_matrix_pkt.pBase = (u_long128 *) vif_matrix_pkt.pCurrent;
}

/*
================
sendvifpacket
================
*/
void sendvifpacket()
{
    if ((char *) vif_matrix_pkt.pCurrent - (char *) vif_matrix_pkt.pBase < 32)
    {
        return;
    }

    if (G_Flags.NoRender)
    {
        return;
    }

    FlushCache(0);
    *D_PCR = 2;
    *D1_TADR = (unsigned int) vif_matrix_pkt.pBase & 0xFFFFFFF;
    *D_STAT = 2;
    *D1_CHCR = 0x145;
    SYNC();
    VifPacketStatus.DmaActive_f = 1;
}

/*
================
tgtDraw_Object

Adds an object to what is drawn in this frame, to the list of its kind
================
*/
void tgtDraw_Object(tgt_Object_Type *object_p)
{
    RENDER_OBJECT *renderobj_p;
    int obj;
    int type;

    if (!object_p)
    {
        return;
    }

    if (object_p->hidden_f)
    {
        return;
    }

    obj = object_p->object_number;

    ASSERT_M(obj<MAX_RENDER_OBJECTS, 5330);
    renderobj_p = &gRenderObjects[obj];
    renderobj_p->game_data = object_p;
    type = renderobj_p->type;
    if (type == 4)
    {
        // a test: sprites end at once
        if (gTest_Off_Sprite)
        {
            object_p->header.free = 1;
        }
    }

    if (RenderObjectTracker.last_p_type[type])
    {
        RenderObjectTracker.last_p_type[type]->next = renderobj_p;
    }

    if (!RenderObjectTracker.first_p_type[type])
    {
        RenderObjectTracker.first_p_type[type] = renderobj_p;
    }

    RenderObjectTracker.last_p_type[type] = renderobj_p;
    RenderObjectTracker.number_type[type]++;
    RenderObjectTracker.number++;

    ASSERT_M(RenderObjectTracker.number<MAX_RENDER_OBJECTS, 5353);
}

/*
================
ps2CreateModelPackets

Adds everything that is drawn in this frame to its packet. Three passes: 0 the solid parts, 1 the transparent ones, 2 the volumes of light
================
*/
void ps2CreateModelPackets()
{
    int i;
    int ntype;
    int pass;
    RENDER_OBJECT *renderobj_p;

    if (G_Flags.NonBlockVif == 2)
    {
        SetMatrixVifStart();
    }

    G_Flags.Clip.Unclipped = 0;
    G_Flags.Clip.Polyclipped = 0;

    EnableAlphaWritePkt();
    SetPacketClearStencil(pgDblBuff, oddFrame, true);
    DisableAlphaWritePkt();

    for (pass = 0; pass < 3; pass++)
    {
        if (pass == 2)
        {
            ntype = RenderObjectTracker.number_type[1];
            renderobj_p = RenderObjectTracker.first_p_type[1];
            for (i = 0; i < ntype; i++)
            {
                ps2DrawLightVolumes((tgt_Object_Type *) renderobj_p->game_data, (MODEL_STRUCT *) renderobj_p->model_data,
                        (MODEL_STRUCT *) renderobj_p->instance_data, pass);
                renderobj_p = renderobj_p->next;
            }
        }
        else
        {
            // the arenas
            ntype = RenderObjectTracker.number_type[1];
            renderobj_p = RenderObjectTracker.first_p_type[1];
            for (i = 0; i < ntype; i++)
            {
                ps2DrawBasicModel((tgt_Object_Type *) renderobj_p->game_data, (MODEL_STRUCT *) renderobj_p->model_data,
                        (MODEL_STRUCT *) renderobj_p->instance_data, pass);
                renderobj_p = renderobj_p->next;
            }

            ntype = RenderObjectTracker.number_type[4];
            renderobj_p = RenderObjectTracker.first_p_type[4];
            g_pSpriteMan->RenderAll2DSprites(renderobj_p, ntype, pass, NOTHING_SET);

            // the characters
            EnableAlphaWritePkt();
            ntype = RenderObjectTracker.number_type[2];
            renderobj_p = RenderObjectTracker.first_p_type[2];
            for (i = 0; i < ntype; i++)
            {
                ps2DrawBasicModel((tgt_Object_Type *) renderobj_p->game_data, (MODEL_STRUCT *) renderobj_p->model_data,
                        (MODEL_STRUCT *) renderobj_p->instance_data, pass);
                renderobj_p = renderobj_p->next;
            }
            DisableAlphaWritePkt();

            ntype = RenderObjectTracker.number_type[3];
            renderobj_p = RenderObjectTracker.first_p_type[3];
            g_pMeshManager->RenderAllMeshes(renderobj_p, ntype, pass);
        }
    }

    ntype = RenderObjectTracker.number_type[4];
    renderobj_p = RenderObjectTracker.first_p_type[4];
    g_pSpriteMan->RenderAll2DSprites(renderobj_p, ntype, 0, POST_CHARACTER);

    gTestRenderedPolyTotal = 0;
    gTestRenderedVertexTotal = 0;
    for (i = 0; i < 16; i++)
    {
        gTestRenderedVertexTotal += gTestRenderedPolyTypes[i].total;
        gTestRenderedPolyTotal += gTestRenderedPolyTypes[i].poly_total;
    }

    tgtDraw_All_Particles();
    tgtDraw_All_Beams();
}

/*
================
AddGS_Signal

Adds a SIGNAL to the packet of the frame: when the GS comes to it, it interrupts the processor with this number
================
*/
void AddGS_Signal(int signal)
{
    unsigned long giftg2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), 0xEEEEEE };

    sceVif1PkAlign(&vif_matrix_pkt, 2, 0);
    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
    sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);
    sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_SIGNAL, signal + (0xFFFFFFFFL << 32));
    sceVif1PkCloseGifTag(&vif_matrix_pkt);
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);
}

/*
================
tgtEnd_Draw

Ends the list of what is to be drawn in this frame, and makes the models' packets
================
*/
void tgtEnd_Draw()
{
    ps2Init_Camera();
    if (!G_Flags.Only_Render)
    {
        ps2CreateModelPackets();
    }

    memset(ps2light_priority, 0, sizeof(ps2light_priority));
    scePcStop();
}

/*
================
camera_change

How much an object has moved and turned since the last call, the turns ten times
================
*/
float camera_change(tgt_Object_Type *object_p)
{
    float total = 0.0f;

    total += fabsf(old_camera_x - object_p->x);
    total += fabsf(old_camera_y - object_p->y);
    total += fabsf(old_camera_z - object_p->z);

    total += fabsf(old_camera_xr - object_p->xr) * 10.0f;
    total += fabsf(old_camera_yr - object_p->yr) * 10.0f;
    total += fabsf(old_camera_zr - object_p->zr) * 10.0f;

    old_camera_x = object_p->x;
    old_camera_y = object_p->y;
    old_camera_z = object_p->z;

    old_camera_xr = object_p->xr;
    old_camera_yr = object_p->yr;
    old_camera_zr = object_p->zr;

    return total;
}

/*
================
Update_Textures

Moves on the textures of a model that change: their pictures, and their place on the model
================
*/
void Update_Textures(RENDER_OBJECT *renderobj_p)
{
    MODEL_TYPE *model_p;
    tgt_Object_Type *object_p;
    MODEL_SECTION_TYPE *section_p;
    int ii;
    short scroll16;

    object_p = (tgt_Object_Type *) renderobj_p->game_data;
    if (object_p->hidden_f)
    {
        return;
    }

    model_p = (MODEL_TYPE *) renderobj_p->model_data;

    for (ii = 0, section_p = model_p->top_sections_p; ii < model_p->nsections; ii++, section_p++)
    {
        // only what can be seen, except in arena 5
        if (Background_Number != 5)
        {
            if (!section_p->clip_type)
            {
                continue;
            }
        }

        if (section_p->tex_animate_speed)
        {
            section_p->tex_animate_total += section_p->tex_animate_speed;
            if ((int) section_p->tex_animate_total >= section_p->num_textures)
            {
                section_p->tex_animate_total -= section_p->num_textures;
            }
        }

        // the places in the texture have 12 bits behind the point; after two whole textures they go back
        if (section_p->uscroll)
        {
            scroll16 = (short) (section_p->uscroll * 4096.0f + 0.5f);
            section_p->uscroll_total += scroll16;
            if (section_p->uscroll_total > 8192)
            {
                section_p->uscroll_total -= 8192;
                scroll16 -= 8192;
                UVScroll_Sub_Object(model_p, ii, scroll16, 0);
            }
            else if (section_p->uscroll_total < -8192)
            {
                section_p->uscroll_total += 8192;
                scroll16 += 8192;
                UVScroll_Sub_Object(model_p, ii, scroll16, 0);
            }
            else
            {
                UVScroll_Sub_Object(model_p, ii, scroll16, 0);
            }
        }

        if (section_p->vscroll)
        {
            scroll16 = (short) (section_p->vscroll * 4096.0f + 0.5f);
            section_p->vscroll_total += scroll16;
            if (section_p->vscroll_total > 8192.0f)
            {
                section_p->vscroll_total += -8192.0f;
                scroll16 -= 8192;
                UVScroll_Sub_Object(model_p, ii, 0, scroll16);
            }
            else if (section_p->vscroll_total < -8192.0f)
            {
                section_p->vscroll_total += 8192.0f;
                scroll16 += 8192;
                UVScroll_Sub_Object(model_p, ii, 0, scroll16);
            }
            else
            {
                UVScroll_Sub_Object(model_p, ii, 0, scroll16);
            }
        }
    }
}

/*
================
CountDcacheMissForOneLq

A test: loads one quadword from each of three places, eight times one behind the other, and prints what the performance counter has counted for each
time
================
*/
void CountDcacheMissForOneLq(u_long128 *ptr, u_long128 *ptr1, u_long128 *ptr2, int control, char *str)
{
    int i;
    u_long128 tmp;
    u_long128 tmp1;
    u_long128 tmp2;
    int counter0start;    // our name
    int counter1start;
    int c0[8];
    int c1[8];

    for (i = 0; i < 8; i++)
    {
        scePcStart(control, 0, 0);
        counter0start = ReadPC0();

        __asm__ __volatile__(
            "lq           %0, 0x0(%3)\n"
            "lq           %1, 0x0(%4)\n"
            "lq           %2, 0x0(%5)\n"
            "sync.l\n"
            : "=r"(tmp), "=r"(tmp1), "=r"(tmp2) : "r"(ptr), "r"(ptr1), "r"(ptr2));

        c0[i] = ReadPC0() - counter0start;
        c1[i] = -counter1start;    // BUG: it has no value, and the second counter is never read
        ptr++;
    }

    for (i = 0; i < 8; i++)
    {
        printf("%s: %2d,  D$ miss: %2d\n", str, c0[i], c1[i]);
    }
}

int g_xoff = 2;

int g_yoff = 5;

int gTest_hair_on = 1;

int gTest_backlight_z = 2000;

int gTest_backlight_blur_dist = 2;

int gTest_text_on = 1;

/*
================
anti_alias_or_blur

Works on the finished picture: light from behind that spreads over the edges, then either smoothing, more of it the less the camera moves, or the
effect that mixes in the picture before
================
*/
void anti_alias_or_blur()
{
    int anti_z_temp;

    anti_z_temp = gTest_anti_z;

    if (gTest_backlight)
    {
        CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
        CStateManager::SetState(SCE_GS_FBA_1, 0);

        ClearFrameDestinationAlpha(pgDblBuff, pCopySprite, oddFrame);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);

        CStateManager::SetState(SCE_GS_FBA_1, 0);
        SetDrawWhiteAtDepthWithAlpha(pgDblBuff, pCopySprite, oddFrame, gTest_backlight_z);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);

        CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0));
        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, 0, gTest_backlight_blur_dist * 10);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);
        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, 0, gTest_backlight_blur_dist * 20);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);
        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, 0, gTest_backlight_blur_dist * 30);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);
        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, 0, gTest_backlight_blur_dist * 70);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);

        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, -20, gTest_backlight_blur_dist * 20);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);
        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, -20, gTest_backlight_blur_dist * 40);
        PutCopySprite(&pCopySprite->giftag0);

        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, 20, gTest_backlight_blur_dist * 20);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);
        SetCopySameFrameSpriteUseAlpha(pgDblBuff, pCopySprite, oddFrame, 20, gTest_backlight_blur_dist * 40);
        PutCopySprite(&pCopySprite->giftag0);
    }

    if (G_Flags.anti_alias && !gBlurEffect.active_f)
    {
        float alias;
        float alias_same;
        float alias_back;
        int i;

        i = 0;

        // how far the camera has moved, smoothed over the frames
        alias = camera_change(&G_Camera);
        if (alias > 128.0f)
        {
            alias = 128.0f;
        }
        cur_alias = cur_alias * 0.9f + alias * 0.1f;

        // much movement mixes the picture with itself, little movement with the one before
        alias_same = cur_alias - 10.0f;
        alias_back = 128.0f - cur_alias;

        if (alias_same > 0.0f)
        {
            alias_same *= G_Flags.anti_alias;
            alias_same /= 128.0f;

            for (i = 0; i < 2; i++)
            {
                SetAmountAlpha((int) alias_same / 3, 2);
                SetCopySameFrameSprite(pgDblBuff, pCopySprite, oddFrame, g_xoff, g_yoff + i * 16);
                PutCopySprite(&pCopySprite->giftag0);
                sceGsSyncPath(0, 0);
            }
            SetAmountAlpha((int) alias_same / 3, 1);
            SetCopySameFrameSprite(pgDblBuff, pCopySprite, oddFrame, g_xoff, g_yoff + i * 16);
            PutCopySprite(&pCopySprite->giftag0);
            sceGsSyncPath(0, 0);
        }

        if (alias_back > 0.0f)
        {
            alias_back *= G_Flags.anti_alias;
            alias_back /= 128.0f;

            SetAmountAlpha((int) alias_back, 2);
            SetCopyPreviousFrameSprite(pgDblBuff, pCopySprite, oddFrame, gTest_anti_expand);
            PutCopySprite(&pCopySprite->giftag0);
            sceGsSyncPath(0, 0);

            gTest_anti_z = 1000000;

            gg_off1 = 16;
            gg_off2 = 16;
            g_xoff = 16;
            g_yoff = 8;
            SetAmountAlpha(G_Flags.anti_alias, 2);
            SetCopySameFrameSprite(pgDblBuff, pCopySprite, oddFrame, g_xoff, g_yoff);
            PutCopySprite(&pCopySprite->giftag0);
            sceGsSyncPath(0, 0);

            gg_off1 = 16;
            gg_off2 = 16;
            g_xoff = -16;
            g_yoff = 8;
            SetAmountAlpha(G_Flags.anti_alias, 2);
            SetCopySameFrameSprite(pgDblBuff, pCopySprite, oddFrame, g_xoff, g_yoff);
            PutCopySprite(&pCopySprite->giftag0);
            sceGsSyncPath(0, 0);
        }
    }

    if (gBlurEffect.active_f)
    {
        gTest_anti_z = 1000000;

        // it grows for count frames, then it goes away again
        gBlurEffect.count--;
        if (gBlurEffect.count <= 0)
        {
            gBlurEffect.alpha -= gBlurEffect.speed;
        }
        else
        {
            gBlurEffect.alpha += gBlurEffect.speed;
            if (gBlurEffect.alpha > gBlurEffect.max_alpha)
            {
                gBlurEffect.alpha = gBlurEffect.max_alpha;
            }
        }

        if (gBlurEffect.alpha < 0.0f)
        {
            gBlurEffect.active_f = false;
            gBlurEffect.alpha = 0.0f;
        }

        SetAmountAlpha((int) gBlurEffect.alpha, 2);
        SetCopyPreviousFrameSprite(pgDblBuff, pCopySprite, oddFrame, gBlurEffect.expand);
        PutCopySprite(&pCopySprite->giftag0);
        sceGsSyncPath(0, 0);
    }

    gTest_anti_z = anti_z_temp;
}

/*
================
screen_capture

Writes the picture into a file when that was asked for. The frame is drawn five times and mixed with itself, which makes its edges smooth
================
*/
void screen_capture()
{
    int pass;

    if (gScreenCapture_f && !gPacketInvalidate)
    {
        int anti_z_temp;

        anti_z_temp = gTest_anti_z;
        gTest_anti_z = 1000000;

        ResetPC0();
        scePcStop();

        for (int mm = 0; mm < 5; mm++)
        {
            ps2Init_Camera();
            ps2CreateModelPackets();
            if (VifPacketStatus.started_packet_f)
            {
                SetMatrixVifEnd();
            }
            WaitPipelineInactive();
            PutDrawBuffer(pgDblBuff, oddFrame, 0, gTest_no_half_pixel_dest);

            WaitPipelineInactive();
            sendvifpacket();
            WaitPipelineInactive();

            for (pass = 0; pass < 2; pass++)
            {
                g_pSpriteMan->RenderAll25DSprites(RenderObjectTracker.first_p_type[5], RenderObjectTracker.number_type[5], pass);
            }
            tgtTR_Draw_Trails();

            WaitPipelineInactive();
            tgtRenderText();
            WaitPipelineInactive();

            oddFrame = 1 - oddFrame;

            // the picture over itself, once moved to each side
            gg_off1 = 16;
            gg_off2 = 16;
            g_xoff = 16;
            g_yoff = 8;
            SetAmountAlpha(G_Flags.anti_alias, 2);
            SetCopySameFrameSprite(pgDblBuff, pCopySprite, oddFrame, g_xoff, g_yoff);
            PutCopySprite(&pCopySprite->giftag0);
            sceGsSyncPath(0, 0);

            SetAmountAlpha(G_Flags.anti_alias, 2);
            SetCopySameFrameSprite(pgDblBuff, pCopySprite, oddFrame, -g_xoff, g_yoff);
            PutCopySprite(&pCopySprite->giftag0);
            sceGsSyncPath(0, 0);

            gg_off1 = 0;
            gg_off2 = 0;

            if (mm == 2)
            {
                gTest_anti_z = 10000000;
                PutDrawBuffer(pgDblBuff, 1 - oddFrame, 0, gTest_no_half_pixel_dest);
                SetAmountAlpha(128, 0);
                SetCopyPreviousFrameSprite(pgDblBuff, pCopySprite, oddFrame, 0);
                PutCopySprite(&pCopySprite->giftag0);
                sceGsSyncPath(0, 0);
            }
        }

        WaitPipelineInactive();
        gTest_anti_z = anti_z_temp;
        sceGsSyncV(0);

        PS2_ScreenCapture();

        if (gScreenCapture_f == 1)
        {
            gScreenCapture_f = 0;
        }
        gPacketInvalidate = 1;
    }
}

/*
================
tgtStart_Draw

Ends the picture that was drawn while the game worked out this frame, shows it, and starts to draw the packet of this frame
================
*/
void tgtStart_Draw()
{
    int i;
    int ntype;
    int pass;
    RENDER_OBJECT *renderobj_p;
    char string_buf[64];            // unused
    static int worst_fps;           // unused
    static int old_worst_fps;       // unused
    static int worst_fps_count;     // unused

    if (G_Flags.Only_Render == 2)
    {
        WaitPipelineInactive();
        sendvifpacket();
    }

    Update_Position_Count = 0;

    tgtReadTimer();
    WaitPipelineInactive();
    tgtReadTimer();

    if (gTest_hair_on && !paused_f)
    {
        // now and then another wind
        if (!(loop & 15))
        {
            gCloth_rand_wind = (rand_pete() & 255) + 128;
        }

        // the characters
        ntype = RenderObjectTracker.number_type[2];
        renderobj_p = RenderObjectTracker.first_p_type[2];
        for (i = 0; i < ntype; i++)
        {
            Update_Cloak((tgt_Object_Type *) renderobj_p->game_data);
            renderobj_p = renderobj_p->next;
        }
    }

    if (gTest_Update_Textures && !paused_f)
    {
        // the arena
        ntype = RenderObjectTracker.number_type[1];
        renderobj_p = RenderObjectTracker.first_p_type[1];
        if (ntype)
        {
            Update_Textures(renderobj_p);
        }
    }

    for (pass = 0; pass < 2; pass++)
    {
        g_pSpriteMan->RenderAll25DSprites(RenderObjectTracker.first_p_type[5], RenderObjectTracker.number_type[5], pass);
    }

    if (!paused_f)
    {
        tgtTR_Draw_Trails();
    }

    WaitPipelineInactive();
    CStateManager::SetState(SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3));
    CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 2, 2, 128));
    anti_alias_or_blur();

    // the numbers of this frame are complete
    memcpy(gRTestRenderedPolyTypes, gTestRenderedPolyTypes, sizeof(gRTestRenderedPolyTypes));
    gRTestUpTextures = gTestUpTextures;
    gRTestAllTextures = gTestAllTextures;

    tgtReadTimer();

    if (gTest_text_on)
    {
        tgtRenderText();
    }

    if (G_Flags.lock)
    {
        WaitPipelineInactive();
        if (tgtReadTimer() < 260)
        {
            oddFrame = sceGsSyncV(0) ^ 1;
        }
        else
        {
            // too late for this picture: which half comes next can't be told from the wait
            sceGsSyncV(0);
            oddFrame = 1 - oddFrame;
        }
    }
    else
    {
        oddFrame = 1 - oddFrame;
    }

    tgtStartTimer();
    screen_capture();
    tgtResetText();

    PutDispBuffer(pgDblBuff, oddFrame);
    PutDrawBuffer(pgDblBuff, !oddFrame, 0, gTest_no_half_pixel_dest);
    sceGsSyncPath(0, 0);

    for (pass = 0; pass < 2; pass++)
    {
        g_pSpriteMan->RenderAllBackgrndSprites(RenderObjectTracker.first_p_type[4], RenderObjectTracker.number_type[4], pass, NOTHING_SET);
    }

    frame_cnt++;

    // the programs of vector unit 1, then the packet that ps2CreateModelPackets has built
    send_render_code(vu1_micro);

    if (!gPacketInvalidate)
    {
        if (G_Flags.Only_Render)
        {
            if (VifPacketStatus.started_packet_f)
            {
                SetMatrixVifEnd();
            }
            WaitPipelineInactive();
            sendvifpacket();
        }
        else
        {
            if (G_Flags.NonBlockVif == 2 && VifPacketStatus.started_packet_f)
            {
                SetMatrixVifEnd();
                WaitPipelineInactive();
                sendvifpacket();
            }
        }
    }
    else
    {
        WaitPipelineInactive();
    }

    if (gPacketInvalidate)
    {
        gPacketInvalidate--;
    }

    // everything is empty for the next frame
    RenderObjectTracker.number = 0;
    for (i = 0; i < 7; i++)
    {
        RenderObjectTracker.first_p_type[i] = NULL;
        RenderObjectTracker.last_p_type[i] = NULL;
        RenderObjectTracker.number_type[i] = 0;
    }

    for (i = 0; i < 16; i++)
    {
        gTestRenderedPolyTypes[i].poly_total = 0;
        gTestRenderedPolyTypes[i].total = 0;
        gTestRenderedPolyTypes[i].clipped = 0;
        gTestRenderedPolyTypes[i].nonclipped = 0;
        gTestRenderedPolyTypes[i].type = (RENDER_TYPE) i;
    }

    gTestUpTextures = 0;
    gTestAllTextures = 0;

    tgtReset_Texture();
}

float sh_offset = 1.0f;

int gNearestShadow = 1;

/*
================
shadow_update

Works out the matrices that throw a character's shadow on the floor, or, where the floor reflects, the ones that turn the character upside down below
it
================
*/
void shadow_update(int ch, float *obj_translation, float floor_height)
{
    pxVec4f tvec;
    float tmatrix[4][4];

    if (gReflection_f)
    {
        // mirrored at the height of the floor
        pxMath_UnitMatrix(World2ShadowWorld);
        World2ShadowWorld[1][1] = -1.0f;

        pxMath_UnitMatrix(tmatrix);
        tvec[0] = 0.0f;
        tvec[1] = -floor_height;
        tvec[2] = 0.0f;
        pxMath_TransMatrix(tmatrix, tmatrix, tvec);
        pxMath_MulMatrix(World2ShadowWorld, World2ShadowWorld, tmatrix);

        pxMath_UnitMatrix(tmatrix);
        tvec[0] = 0.0f;
        tvec[1] = floor_height;
        tvec[2] = 0.0f;
        pxMath_TransMatrix(tmatrix, tmatrix, tvec);
        pxMath_MulMatrix(World2ShadowWorld, tmatrix, World2ShadowWorld);

        pxMath_MulMatrix(World2ShadowScreen, grCamera.World2Screen, World2ShadowWorld);
        gShadow_Alpha = 100.0f;
        World2ShadowScreen[3][2] += -20000000.0;
    }
    else
    {
        pxMath_CopyVector(shadow_delta, zero_vector);
        gShadow_Alpha = 0.0f;

        // from the last of the character's three lights
        pxMath_SubVector(shadow_delta, obj_translation, ps2light_pos[ch][2]);
        gShadow_Alpha = 60.0f;
        shadow_delta[3] = 1.0f;
        pxMath_Normalize(shadow_delta, shadow_delta);
        DropShadowMatrix(World2ShadowWorld, shadow_delta, 0.0f, 1.0f, 0.0f, 0);

        // the floor isn't at height 0
        pxMath_UnitMatrix(tmatrix);
        tvec[0] = 0.0f;
        tvec[1] = -floor_height;
        tvec[2] = 0.0f;
        pxMath_TransMatrix(tmatrix, tmatrix, tvec);
        pxMath_MulMatrix(World2ShadowWorld, World2ShadowWorld, tmatrix);

        pxMath_UnitMatrix(tmatrix);
        tvec[0] = 0.0f;
        tvec[1] = floor_height;
        tvec[2] = 0.0f;
        pxMath_TransMatrix(tmatrix, tmatrix, tvec);
        pxMath_MulMatrix(World2ShadowWorld, tmatrix, World2ShadowWorld);

        pxMath_MulMatrix(World2ShadowScreen, grCamera.World2Screen, World2ShadowWorld);

        gShadow_Stretch = sqrtf(World2ShadowWorld[1][0] * World2ShadowWorld[1][0] + World2ShadowWorld[1][2] * World2ShadowWorld[1][2]);
        if (gShadow_Stretch > 1.0f)
        {
            gShadow_Stretch = 1.0f;
        }
        World2ShadowScreen[3][2] += G_Flags.Shadows.sort_adjust;
    }
}

/*
================
DrawLines

Draws a red line through points of the world at once. A line of points that leave the screen ends there
================
*/
void DrawLines(float *linesf_p, int npoints)
{
    int i;
    int unclipped;
    int ipoint[4];
    int idata[4];

    ASSERT_M(npoints>1, 6951);
    sceGsSyncPath(0, 0);

    MainGifTag2.strct.NLOOP = 0;
    MainGifTag2.strct.NREG = 2;
    MainGifTag2.strct.PRE = 1;
    MainGifTag2.strct.PRIM = SCE_GS_SET_PRIM(2, 0, 0, 0, 0, 0, 0, 0, 0);
    MainGifTag2.strct.EOP = 1;
    MainGifTag2.strct.REGS0 = SCE_GS_RGBAQ;
    MainGifTag2.strct.REGS1 = SCE_GS_XYZ2;

    g_pDMAGIF = sceDmaGetChan(SCE_DMA_GIF);
    g_pDMAGIF->chcr.TTE = 1;

    sceGifPkInit(&packetGS2, (u_long128 *) awork);
    sceGifPkReset(&packetGS2);
    sceGifPkCnt(&packetGS2, 0, 0, 0);
    sceGifPkOpenGifTag(&packetGS2, MainGifTag2.l128);

    unclipped = 0;
    for (i = 0; i < npoints; i++, linesf_p += 4)
    {
        sceVu0RotTransPers(ipoint, grCamera.World2Screen, linesf_p, 1);

        if (ipoint[0] > 0 && ipoint[0] < 0xFFF0 && ipoint[1] > 0 && ipoint[1] < 0xFFF0 && ipoint[2] > 100)
        {
            idata[0] = 255;
            idata[1] = 0;
            idata[2] = 0;
            idata[3] = 255;
            sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[0]);
            sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[2]);

            sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[0]);
            sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[2]);
            unclipped++;
        }
        else
        {
            if (unclipped)
            {
                break;
            }
        }
    }

    sceGifPkCloseGifTag(&packetGS2);
    sceGifPkEnd(&packetGS2, 0, 0, 0);
    sceGifPkTerminate(&packetGS2);

    ASSERT_M(sceGifPkSize( &packetGS2 )<MAX_SIZE_LINE_BUFF, 7012);

    if (unclipped > 1)
    {
        FlushCache(WRITEBACK_DCACHE);
        sceDmaSend(g_pDMAGIF, packetGS2.pBase);
        sceGsSyncPath(0, 0);
    }
}

/*
================
Draw2DLinesRGBA

Draws a line through points of the screen at once, each point with its own colour. A line of points that leave the screen ends there
================
*/
void Draw2DLinesRGBA(float *linesf_p, int *rgba_p, int npoints)
{
    int i;
    int unclipped;
    int ipoint[4];
    int idata[4];

    ASSERT_M(npoints>1, 7031);
    sceGsSyncPath(0, 0);

    MainGifTag2.strct.NLOOP = 0;
    MainGifTag2.strct.NREG = 2;
    MainGifTag2.strct.PRE = 1;
    MainGifTag2.strct.PRIM = SCE_GS_SET_PRIM(2, 0, 0, 0, 0, 0, 0, 0, 0);
    MainGifTag2.strct.EOP = 1;
    MainGifTag2.strct.REGS0 = SCE_GS_RGBAQ;
    MainGifTag2.strct.REGS1 = SCE_GS_XYZ2;

    g_pDMAGIF = sceDmaGetChan(SCE_DMA_GIF);
    g_pDMAGIF->chcr.TTE = 1;

    sceGifPkInit(&packetGS2, (u_long128 *) awork);
    sceGifPkReset(&packetGS2);
    sceGifPkCnt(&packetGS2, 0, 0, 0);
    sceGifPkOpenGifTag(&packetGS2, MainGifTag2.l128);

    unclipped = 0;
    for (i = 0; i < npoints; i++, linesf_p += 4, rgba_p += 4)
    {
        // the middle of the GS's coordinates is 2048; a picture has only half the lines
        ipoint[0] = ((int) linesf_p[0] + 2048 - 320) << 4;
        ipoint[1] = ((int) linesf_p[1] / 2 + 2048 - 120) << 4;
        if (G_Pal_Flag)
        {
            ipoint[1] = ((int) linesf_p[1] / 2 + 2048 - 128) << 4;
        }
        else
        {
            ipoint[1] = ((int) linesf_p[1] / 2 + 2048 - 120) << 4;
        }
        ipoint[2] = 0xFFFFFF;

        if (ipoint[0] > 0 && ipoint[0] < 0xFFF0 && ipoint[1] > 0 && ipoint[1] < 0xFFF0)
        {
            idata[0] = rgba_p[0];
            idata[1] = rgba_p[1];
            idata[2] = rgba_p[2];
            idata[3] = rgba_p[3];
            sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[0]);
            sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[2]);

            sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[0]);
            sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[2]);
            unclipped++;
        }
        else
        {
            if (unclipped)
            {
                break;
            }
        }
    }

    sceGifPkCloseGifTag(&packetGS2);
    sceGifPkEnd(&packetGS2, 0, 0, 0);
    sceGifPkTerminate(&packetGS2);

    ASSERT_M(sceGifPkSize( &packetGS2 )<MAX_SIZE_LINE_BUFF, 7104);

    if (unclipped > 1)
    {
        FlushCache(WRITEBACK_DCACHE);
        sceDmaSend(g_pDMAGIF, packetGS2.pBase);
        WaitPipelineInactive();
    }
}

/*
================
DrawLinesRGBA

Does nothing. In the original its body has 82 lines, which left only the two arrays and the name of the function for an assert (config/lost_texts.csv)
================
*/
void DrawLinesRGBA(float *linesf_p, int *rgba_p, int npoints)
{
    int ipoint[4];    // unused
    int idata[4];     // unused
}

/*
================
Draw_2D_Bar_RGBA

Draws a filled rectangle over the picture at once
================
*/
void Draw_2D_Bar_RGBA(int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
    int ipoint[4];
    int idata[4];

    // the middle of the GS's coordinates
    x1 += 2048;
    y1 += 2048;
    x2 += 2048;
    y2 += 2048;

    sceGsSyncPath(0, 0);

    MainGifTag2.strct.NLOOP = 0;
    MainGifTag2.strct.NREG = 2;
    MainGifTag2.strct.PRE = 1;
    MainGifTag2.strct.PRIM = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0);
    MainGifTag2.strct.EOP = 1;
    MainGifTag2.strct.REGS0 = SCE_GS_RGBAQ;
    MainGifTag2.strct.REGS1 = SCE_GS_XYZ2;

    g_pDMAGIF = sceDmaGetChan(SCE_DMA_GIF);
    g_pDMAGIF->chcr.TTE = 1;

    sceGifPkInit(&packetGS2, (u_long128 *) awork);
    sceGifPkReset(&packetGS2);
    sceGifPkCnt(&packetGS2, 0, 0, 0);
    sceGifPkOpenGifTag(&packetGS2, MainGifTag2.l128);

    idata[0] = r;
    idata[1] = g;
    idata[2] = b;
    idata[3] = a;

    ipoint[0] = x1 << 4;
    ipoint[1] = y1 << 4;
    ipoint[2] = 10000000;
    ipoint[3] = 0;

    sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[0]);
    sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[2]);

    sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[0]);
    sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[2]);

    ipoint[0] = x2 << 4;
    ipoint[1] = y2 << 4;
    ipoint[2] = 10000000;
    ipoint[3] = 0;

    sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[0]);
    sceGifPkAddGsData(&packetGS2, *(u_long *) &idata[2]);

    sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[0]);
    sceGifPkAddGsData(&packetGS2, *(u_long *) &ipoint[2]);

    sceGifPkCloseGifTag(&packetGS2);
    sceGifPkEnd(&packetGS2, 0, 0, 0);
    sceGifPkTerminate(&packetGS2);

    ASSERT_M(sceGifPkSize( &packetGS2 )<MAX_SIZE_LINE_BUFF, 7273);

    FlushCache(WRITEBACK_DCACHE);
    sceDmaSend(g_pDMAGIF, packetGS2.pBase);
    sceGsSyncPath(0, 0);
}

/*
================
DrawStencilBox

Draws a strip over the picture from the line between two points of the world to the line where their shadows are. offset: is added to the shadows'
depth
================
*/
void DrawStencilBox(float *point1, float *point2, float offset)
{
    sceVif1Packet packet;
    sceDmaChan *dmaVif;
    int ipoint[4][4];
    unsigned long setpoint_giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 2), SCE_GS_PRIM | (SCE_GS_RGBAQ << 4) };
    unsigned long addpoint_giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 1), SCE_GS_XYZF2 };

    World2ShadowScreen[3][2] += offset;

    pxMath_RotTransPers(ipoint[0], grCamera.World2Screen, point1, 1);
    pxMath_RotTransPers(ipoint[1], World2ShadowScreen, point1, 1);
    pxMath_RotTransPers(ipoint[2], grCamera.World2Screen, point2, 1);
    pxMath_RotTransPers(ipoint[3], World2ShadowScreen, point2, 1);

    if (abs(ipoint[0][0] - 0x8000) <= 0x7FF0 && abs(ipoint[0][1] - 0x8000) <= 0x7FF0
            && abs(ipoint[2][0] - 0x8000) <= 0x7FF0 && abs(ipoint[2][1] - 0x8000) <= 0x7FF0)
    {
        // a shadow outside the screen comes nearer by halves until it is inside
        while (abs(ipoint[1][0] - 0x8000) > 0x7FF0 || abs(ipoint[1][1] - 0x8000) > 0x7FF0)
        {
            ipoint[1][0] = ipoint[0][0] + (ipoint[1][0] - ipoint[0][0]) / 2;
            ipoint[1][1] = ipoint[0][1] + (ipoint[1][1] - ipoint[0][1]) / 2;
        }

        while (abs(ipoint[3][0] - 0x8000) > 0x7FF0 || abs(ipoint[3][1] - 0x8000) > 0x7FF0)
        {
            ipoint[3][0] = ipoint[2][0] + (ipoint[3][0] - ipoint[2][0]) / 2;
            ipoint[3][1] = ipoint[2][1] + (ipoint[3][1] - ipoint[2][1]) / 2;
        }

        dmaVif = sceDmaGetChan(SCE_DMA_VIF1);
        dmaVif->chcr.TTE = 1;

        sceVif1PkInit(&packet, (u_long128 *) SPR_PACKET);
        sceVif1PkReset(&packet);
        sceVif1PkCnt(&packet, 0);
        sceVif1PkOpenDirectCode(&packet, 0);

        sceVif1PkOpenGifTag(&packet, *(u_long128 *) setpoint_giftag);
        sceVif1PkAddGsData(&packet, SCE_GS_SET_PRIM(4, 0, 0, 0, 1, 0, 1, 0, 0));
        sceVif1PkAddGsData(&packet, SCE_GS_SET_RGBAQ(30, 30, 30, 90, 0x3F800000));
        sceVif1PkCloseGifTag(&packet);

        sceVif1PkOpenGifTag(&packet, *(u_long128 *) addpoint_giftag);
        sceVif1PkAddGsData(&packet, SCE_GS_SET_XYZ(ipoint[0][0], ipoint[0][1], ipoint[0][2]));
        sceVif1PkAddGsData(&packet, SCE_GS_SET_XYZ(ipoint[1][0], ipoint[1][1], ipoint[1][2]));
        sceVif1PkAddGsData(&packet, SCE_GS_SET_XYZ(ipoint[2][0], ipoint[2][1], ipoint[2][2]));
        sceVif1PkAddGsData(&packet, SCE_GS_SET_XYZ(ipoint[3][0], ipoint[3][1], ipoint[3][2]));
        sceVif1PkCloseGifTag(&packet);

        sceVif1PkCloseDirectCode(&packet);
        sceVif1PkEnd(&packet, 0);
        sceVif1PkTerminate(&packet);

        // the highest bit says that the address is one of the scratchpad
        sceDmaSend(dmaVif, (void *) (((unsigned int) packet.pBase & 0x3FF0) | 0x80000000));

        World2ShadowScreen[3][2] -= offset;    // BUG: only here, so the offset stays when a point is outside the screen
    }
}

/*
================
DrawStencilBacks

Draws one strip between two points at a character's pelvis and their places on the floor (DrawStencilBox)
================
*/
void DrawStencilBacks(MODEL_STRUCT *model_p)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    pxVec4f point[4];

    WaitPipelineInactive();

    point[0][0] = 0.0f;
    point[0][1] = -300.0f;
    point[0][2] = -70.0f;
    point[0][3] = 1.0f;

    point[1][0] = 0.0f;
    point[1][1] = 90.0f;
    point[1][2] = -80.0f;
    point[1][3] = 1.0f;

    World2ShadowScreen[3][2] -= G_Flags.Shadows.sort_adjust;

    seg_p = model_p->hier_p;
    pxMath_ApplyMatrix(point[0], seg_p->world_rotation, point[0]);
    pxMath_ApplyMatrix(point[1], seg_p->world_rotation, point[1]);

    if (G_Flags.Shadows.special)
    {
        WaitPipelineInactive();
        CStateManager::SetState(SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3));
        CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(2, 2, 2, 1, 0));
        CStateManager::SetState(SCE_GS_FBA_1, 0);
        DrawStencilBox(point[0], point[1], 5000000.0f);

        WaitPipelineInactive();
        CStateManager::SetState(SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 1, 0, 1, 3));
        CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
        WaitPipelineInactive();
    }
    else
    {
        WaitPipelineInactive();
        if (G_Flags.Shadows.show)
        {
            CStateManager::SetState(SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3));
        }
        else
        {
            CStateManager::SetState(SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 1, 1, 1, 3));
        }
        CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
        DrawStencilBox(point[0], point[1], 0.0f);
        WaitPipelineInactive();
    }
}

/*
================
WaitForAFrame
================
*/
void WaitForAFrame()
{
    sceGsSyncV(0);
}

/*
================
Vu0GetScreenBounds

The smallest and largest place on the screen that the eight corners of a box reach
================
*/
void Vu0GetScreenBounds(float (*xlocal2screen)[4], BOUNDS_TYPE *bounds_p)
{
    init_screen_bounds(bounds_p);

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%0)\n"
        "lqc2         vf5, 0x10(%0)\n"
        "lqc2         vf6, 0x20(%0)\n"
        "lqc2         vf7, 0x30(%0)\n"
        "lqc2         vf12, 0x0(%1)\n"
        "lqc2         vf13, 0x10(%1)\n"
        "lqc2         vf8, 0x0(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf9w\n"
        "lqc2         vf8, 0x10(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf10, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vmini.xyz    vf12, vf9, vf12\n"
        "vmax.xyz     vf13, vf9, vf13\n"
        "vdiv         Q, vf0w, vf10w\n"
        "lqc2         vf8, 0x20(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf11, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf10, vf10, Q\n"
        "vmini.xyz    vf12, vf10, vf12\n"
        "vmax.xyz     vf13, vf10, vf13\n"
        "vdiv         Q, vf0w, vf11w\n"
        "lqc2         vf8, 0x30(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf11, vf11, Q\n"
        "vmini.xyz    vf12, vf11, vf12\n"
        "vmax.xyz     vf13, vf11, vf13\n"
        "vdiv         Q, vf0w, vf9w\n"
        "lqc2         vf8, 0x40(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf10, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vmini.xyz    vf12, vf9, vf12\n"
        "vmax.xyz     vf13, vf9, vf13\n"
        "vdiv         Q, vf0w, vf10w\n"
        "lqc2         vf8, 0x50(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf11, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf10, vf10, Q\n"
        "vmini.xyz    vf12, vf10, vf12\n"
        "vmax.xyz     vf13, vf10, vf13\n"
        "vdiv         Q, vf0w, vf11w\n"
        "lqc2         vf8, 0x60(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf11, vf11, Q\n"
        "vmini.xyz    vf12, vf11, vf12\n"
        "vmax.xyz     vf13, vf11, vf13\n"
        "vdiv         Q, vf0w, vf9w\n"
        "lqc2         vf8, 0x70(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf10, vf7, vf8w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vmini.xyz    vf12, vf9, vf12\n"
        "vmax.xyz     vf13, vf9, vf13\n"
        "vdiv         Q, vf0w, vf10w\n"
        "vwaitq\n"
        "vmulq.xyz    vf10, vf10, Q\n"
        "vmini.xyz    vf12, vf10, vf12\n"
        "vmax.xyz     vf13, vf10, vf13\n"
        "sqc2         vf12, 0x0(%1)\n"
        "sqc2         vf13, 0x10(%1)\n"
        : : "r"(xlocal2screen), "r"(bounds_p->screen_mins), "r"(bounds_p->vecs));
}

/*
================
ps2DrawLightVolumes

Adds the volumes of light of an arena to the packet of the frame. Each one is drawn in two stages: first into the mask, then its light where the mask
is set
================
*/
void ps2DrawLightVolumes(tgt_Object_Type *object_p, MODEL_STRUCT *modelshared_p, MODEL_STRUCT *model_p, int pass)
{
    MODEL_SECTION_TYPE *section_p;
    int background_object_f;
    MODEL_HIERARCHY_TYPE *seg_p;
    int main_bone;
    int sec;
    unsigned int *code_p;    // our name

    if (object_p->hidden_f)
    {
        return;
    }

    if (gTest_Hide_Alpha_Objects && pass)
    {
        return;
    }

    gPrevious_Render_flag = -1;
    gPrevious_Shad_Render_flag = -1;

    if (object_p->object_number == 0)
    {
        background_object_f = 1;
        if (pass == 0)
        {
            memset(gLast_Uploaded_Textures, 0, sizeof(gLast_Uploaded_Textures));
        }
    }
    else
    {
        background_object_f = 0;
    }

    if (G_Flags.alpha_off)
    {
        return;
    }

    for (sec = 0, section_p = model_p->top_sections_p; sec < model_p->nsections; sec++, section_p++)
    {
        if (section_p->render_type == RENDER_LIGHT_VOLUME)
        {
            section_p->flags.has_trans = 1;

            main_bone = section_p->bone1;

            SetPacketClearStencil(pgDblBuff, oddFrame, false);

            seg_p = &model_p->hier_p[main_bone];
            seg_p->world_translation[3] = 1.0f;
            seg_p->local2screen[3][2] += G_Flags.sort_adjust;

            ASSERT_M(background_object_f, 8483);

            pxMath_MulMatrix(local2clip, grCamera.World2Clip, seg_p->world_rotation);
            G_Flags.Clip.Polyclipped++;

            code_p = Vu1LightVolumeStage1_Begin;
            SetMatrixVifNonBlock(section_p, model_p, code_p, 0x1000001);

            code_p = Vu1LightVolumeStage2_Begin;
            SetMatrixVifNonBlock(section_p, model_p, code_p, 0x2000001);
        }
    }
}

/*
================
LoadMatrix24    // our name

Loads a matrix into the registers vf24 to vf27 of vector unit 0, where MulMatrix24 uses it
================
*/
inline void LoadMatrix24(float (*m0)[4])
{
    __asm__ __volatile__(
        "lqc2         vf24, 0x0(%0)\n"
        "lqc2         vf25, 0x10(%0)\n"
        "lqc2         vf26, 0x20(%0)\n"
        "lqc2         vf27, 0x30(%0)\n"
        : : "r"(m0));
}

/*
================
LoadMatrix16    // our name

The same for the registers vf16 to vf19
================
*/
inline void LoadMatrix16(float (*m0)[4])
{
    __asm__ __volatile__(
        "lqc2         vf16, 0x0(%0)\n"
        "lqc2         vf17, 0x10(%0)\n"
        "lqc2         vf18, 0x20(%0)\n"
        "lqc2         vf19, 0x30(%0)\n"
        : : "r"(m0));
}

/*
================
MulMatrix24    // our name

m0 = the matrix that LoadMatrix24 loaded * m2
================
*/
inline void MulMatrix24(float (*m0)[4], float (*m2)[4])
{
    __asm__ __volatile__(
        "lqc2         vf8, 0x0(%1)\n"
        "lqc2         vf9, 0x10(%1)\n"
        "lqc2         vf10, 0x20(%1)\n"
        "lqc2         vf11, 0x30(%1)\n"
        "vmulax.xyzw  ACC, vf24, vf8x\n"
        "vmadday.xyzw ACC, vf25, vf8y\n"
        "vmaddaz.xyzw ACC, vf26, vf8z\n"
        "vmaddw.xyzw  vf4, vf27, vf8w\n"
        "vmulax.xyzw  ACC, vf24, vf9x\n"
        "vmadday.xyzw ACC, vf25, vf9y\n"
        "vmaddaz.xyzw ACC, vf26, vf9z\n"
        "vmaddw.xyzw  vf5, vf27, vf9w\n"
        "vmulax.xyzw  ACC, vf24, vf10x\n"
        "vmadday.xyzw ACC, vf25, vf10y\n"
        "vmaddaz.xyzw ACC, vf26, vf10z\n"
        "vmaddw.xyzw  vf6, vf27, vf10w\n"
        "vmulax.xyzw  ACC, vf24, vf11x\n"
        "vmadday.xyzw ACC, vf25, vf11y\n"
        "vmaddaz.xyzw ACC, vf26, vf11z\n"
        "vmaddw.xyzw  vf7, vf27, vf11w\n"
        "sqc2         vf4, 0x0(%0)\n"
        "sqc2         vf5, 0x10(%0)\n"
        "sqc2         vf6, 0x20(%0)\n"
        "sqc2         vf7, 0x30(%0)\n"
        : : "r"(m0), "r"(m2));
}

/*
================
ps2DrawCharacterShadowReflections

Draws a character's shadow on the floor, or its reflection while gReflection_f is set
================
*/
void ps2DrawCharacterShadowReflections(tgt_Object_Type *object_p, MODEL_STRUCT *model_p)
{
    int sec;
    int n_sec;
    int bone;
    int num_bones;
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_SECTION_TYPE *section_p;
    int use_clipping;
    int render_flag;
    unsigned int *render_code_p;
    int render_type;

    if (!G_Flags.Shadows.on)
    {
        return;
    }

    // here n_sec holds the number of the object, and only further down the number of sections
    n_sec = object_p->object_number;
    if (n_sec >= 3)
    {
        return;
    }

    seg_p = model_p->hier_p;

    // not while the character is far below the floor, or while the picture changes to another place
    if (seg_p->world_translation[1] - object_p->floor_height < -2000.0f || G_Transition_f)
    {
        return;
    }

    if (G_Flags.Shadows.special)
    {
        for (bone = 0; bone < model_p->nhier; bone++, seg_p++)
        {
            seg_p->local2screen[3][2] += G_Flags.Shadows.special_sort_adjust;
        }
    }

    if (G_Flags.Shadows.self)
    {
        DrawStencilBacks(model_p);
    }

    num_bones = model_p->nhier;
    seg_p = model_p->hier_p;
    section_p = model_p->top_sections_p;

    shadow_update(n_sec - 1, seg_p->world_translation, object_p->floor_height);

    pxMath_MulMatrix(World2ShadowClipCh, grCamera.World2ShadowClip, World2ShadowWorld);
    LoadMatrix16(World2ShadowClipCh);
    LoadMatrix24(World2ShadowScreen);

    for (bone = 0; bone < num_bones; bone++, seg_p++, section_p++)
    {
        if (Hidden_Pieces[object_p->object_number][bone])
        {
            continue;
        }

        if (G_Flags.Clip.CharClip)
        {
            seg_p->clip_type = Vu0ClipBBoxFast(seg_p->world_rotation, section_p->bounds.vecs[0]);
        }
        if (G_Flags.UpdateHierarchy)
        {
            MulMatrix24(seg_p->local2shadowscreen, seg_p->world_rotation);
        }
    }

    pxMath_MulMatrix(World2ShadowClipCh, grCamera.World2Clip, World2ShadowWorld);
    LoadMatrix24(World2ShadowClipCh);

    n_sec = model_p->nsections;
    section_p = model_p->top_sections_p;
    for (sec = 0; sec < n_sec; sec++, section_p++)
    {
        if (!model_p->model2_f)
        {
            if (section_p->render_type == RENDER_NONE)
            {
                continue;
            }
        }
        else
        {
            if (section_p->render_type2 == RENDER_NONE)
            {
                continue;
            }
        }

        // a section is left out when one of the bones that it hangs on is hidden
        if (Hidden_Pieces[object_p->object_number][section_p->bone1]
                || (section_p->bone2 != -1 && Hidden_Pieces[object_p->object_number][section_p->bone2])
                || (section_p->bone3 != -1 && Hidden_Pieces[object_p->object_number][section_p->bone3])
                || (section_p->bone4 != -1 && Hidden_Pieces[object_p->object_number][section_p->bone4]))
        {
            continue;
        }

        seg_p = &model_p->hier_p[section_p->bone1];

        if (G_Flags.Clip.CharClip)
        {
            section_p->clip_type = seg_p->clip_type;
            switch (seg_p->clip_type)
            {
            case 0:
                continue;
            case 1:
                use_clipping = 0;
                break;
            case 2:
                use_clipping = 1;
                MulMatrix24(local2clip, seg_p->world_rotation);
                G_Flags.Clip.Polyclipped++;
                break;
            }
        }

        if (!model_p->model2_f)
        {
            render_type = section_p->render_type;
        }
        else
        {
            render_type = section_p->render_type2;
        }

        if (gReflection_f)
        {
            switch (render_type)
            {
            case RENDER_SKIN1:
                render_flag = 0x40002;
                render_code_p = vu1_fast_dynamic_begin;
                break;
            case RENDER_SKIN2:
                render_flag = 0x40006;
                render_code_p = vu1_skin2_begin;
                break;
            case RENDER_SKIN3:
                render_flag = 0x4000A;
                render_code_p = vu1_skin3_begin;
                break;
            case RENDER_SKIN4:
                render_flag = 0x40012;
                render_code_p = vu1_skin4_begin;
                break;
            default:
                ASSERT_M(1==0, 8815);
                break;
            }
        }
        else
        {
            switch (render_type)
            {
            case RENDER_SKIN1:
                // BUG: use_clipping has no value while G_Flags.Clip.CharClip is off
                if (!use_clipping)
                {
                    render_flag = 2;
                    render_code_p = vu1_skin1shad_begin;
                }
                else
                {
                    render_flag = 1;
                    render_code_p = vu1_skin1shadclip_begin;
                }
                break;
            case RENDER_SKIN2:
                render_flag = 6;
                render_code_p = vu1_skin2shad_begin;
                break;
            case RENDER_SKIN3:
                render_flag = 0xA;
                render_code_p = vu1_skin3_begin;
                break;
            case RENDER_SKIN4:
                render_flag = 0x12;
                render_code_p = vu1_skin4_begin;
                break;
            default:
                ASSERT_M(1==0, 8881);
                break;
            }
        }

        if (model_p->model2_f)
        {
            render_flag |= 0x20;
        }

        gShadow_Alpha_Plus_y = gShadow_Alpha;
        if (gShadow_Alpha_Plus_y < 0.0f)
        {
            gShadow_Alpha_Plus_y = 0.0f;
        }

        gTestRenderedPolyTypes[section_p->render_type].total += section_p->vertex_count2;
        gTestRenderedPolyTypes[section_p->render_type].shadow += section_p->vertex_count2;

        if (G_Flags.PrepareMatrixes)
        {
            if (G_Flags.NonBlockVif == 2)
            {
                SetShadowVIFPkt(section_p, model_p, render_code_p, render_flag);
            }
            else
            {
                WaitPipelineInactive();
                SetMatrixVifStart();
                SetShadowVIFPkt(section_p, model_p, render_code_p, render_flag);
                SetMatrixVifEnd();
                WaitPipelineInactive();
                sendvifpacket();
            }
        }
    }
}

/*
================
ClipFindBoundsMaybeFindTransparency

Goes through the sections of a model: leaves out the hidden ones and those outside the picture, works out the matrices and the size on the screen of
the others, and lists them in sorted_sections, or in trans_sections when they are transparent
area_visible_bit: the part of the arena in which the camera is
cclip_count_p: counts the sections that were left out
pass: 0: sort out the transparent sections as well
================
*/
int ClipFindBoundsMaybeFindTransparency(MODEL_STRUCT *model_p, int n_sec, MODEL_SECTION_TYPE **section_pp, int area_visible_bit, int *cclip_count_p, int pass)
{
    MODEL_SECTION_TYPE *section_p;
    int sec;
    MODEL_HIERARCHY_TYPE *seg_p;
    int s_sec;

    s_sec = 0;

    LoadMatrix24(grCamera.World2Screen);
    LoadMatrix16(grCamera.World2TotalClip);

    for (sec = 0; sec < n_sec; sec++, section_pp++)
    {
        char hidden_f;    // our name

        section_p = *section_pp;

        if (G_Flags.Visibility == 1 && !(area_visible_bit & section_p->flags.visibility_areas))
        {
            (*cclip_count_p)++;
            section_p->clip_type = 0;
            continue;
        }

        if ((!model_p->model2_f ? section_p->render_type : section_p->render_type2) == RENDER_NONE)
        {
            (*cclip_count_p)++;
            section_p->clip_type = 0;
            continue;
        }

        seg_p = &model_p->hier_p[section_p->bone1];

        if (!section_p->flags.skybox)
        {
            if (G_Flags.Clip.CompleteBoundsClip == 1)
            {
                section_p->clip_type = Vu0ClipBBoxFast(seg_p->world_rotation, section_p->bounds.vecs[0]);
                if (section_p->clip_type == 0)
                {
                    (*cclip_count_p)++;
                    continue;
                }
            }
            else if (G_Flags.Clip.CompleteBoundsClip == 2)
            {
                if (section_p->clip_type == 0)
                {
                    (*cclip_count_p)++;
                    continue;
                }
            }
            else
            {
                section_p->clip_type = 2;
            }
        }

        hidden_f = arena_subs_hidden_f[section_p->bone1];
        if (hidden_f)
        {
            continue;
        }

        if (section_p->flags.skybox)
        {
            float SkyboxTransform[4][4];
            float SkyboxClipTransform[4][4];
            float Pitch;

            // the sky stands where the camera is, so it never comes nearer
            seg_p->world_rotation[0][0] = 1.0f;
            seg_p->world_rotation[0][1] = 0.0f;
            seg_p->world_rotation[0][2] = 0.0f;
            seg_p->world_rotation[0][3] = 0.0f;
            seg_p->world_rotation[1][0] = 0.0f;
            seg_p->world_rotation[1][1] = 1.0f;
            seg_p->world_rotation[1][2] = 0.0f;
            seg_p->world_rotation[1][3] = 0.0f;
            seg_p->world_rotation[2][0] = 0.0f;
            seg_p->world_rotation[2][1] = 0.0f;
            seg_p->world_rotation[2][2] = 1.0f;
            seg_p->world_rotation[2][3] = 0.0f;
            seg_p->world_rotation[3][0] = G_Camera.x;
            seg_p->world_rotation[3][1] = G_Camera.y;
            seg_p->world_rotation[3][2] = G_Camera.z;
            seg_p->world_rotation[3][3] = 1.0f;

            // BUG: always 0: the member was set to 0 above
            Pitch = sinf(seg_p->world_rotation[0][1]) * 0.31415927f;
            pxMath_UnitMatrix(SkyboxTransform);
            pxMath_RotMatrixX(SkyboxTransform, SkyboxTransform, Pitch);
            pxMath_MulMatrix(SkyboxTransform, SkyboxTransform, grCamera.World2CameraView);
            pxMath_MulMatrix(SkyboxClipTransform, grCamera.CameraView2ClipSkybox, SkyboxTransform);
            pxMath_MulMatrix(SkyboxTransform, grCamera.CameraView2Screen, SkyboxTransform);
            pxMath_MulMatrix(seg_p->local2screen, SkyboxTransform, seg_p->world_rotation);
            pxMath_MulMatrix(local2clip, SkyboxClipTransform, seg_p->world_rotation);
        }
        else
        {
            pxMath_MulMatrix(seg_p->local2screen, grCamera.World2Screen, seg_p->world_rotation);
        }

        pxVec4f dist;
        pxVec4f test_vec;

        dist[0] = G_Camera.x - seg_p->world_translation[0];
        dist[1] = G_Camera.y - seg_p->world_translation[1];
        dist[2] = G_Camera.z - seg_p->world_translation[2];
        pxMath_CopyVector(test_vec, dist);
        pxMath_MulVector(dist, dist);
        section_p->scr_z = dist[0] + dist[1] + dist[2];
        Vu0GetScreenBounds(seg_p->local2screen, &section_p->bounds);

        if (section_p->flags.shadow_caster_out)
        {
            seg_p->local2screen[3][2] += G_Flags.Shadows.sort_adjust;
        }

        if (pass == 0)
        {
            if (arena_subs_transparency[section_p->section])
            {
                section_p->flags.has_trans = 1;
                trans_sections[gTransparent_sections_count++] = section_p;
            }
            else
            {
                section_p->flags.has_trans = 0;
                sorted_sections[s_sec] = section_p;
                s_sec++;
            }
        }
        else
        {
            sorted_sections[s_sec++] = section_p;
        }
    }

    return s_sec;
}

/*
================
Set_g_Reflection_f

Tells whether the part of the arena where the fight is has a floor that reflects. area_visible_bit: gets the bit of this part
================
*/
static void Set_g_Reflection_f(int &area_visible_bit)
{
    area_visible_bit = 1 << Visibility_Sub_Number;

    switch (Background_Number)
    {
    case 6:
        gReflection_f = 0;
        if (Background_Sub_Number == 0 || Background_Sub_Number == 4)
        {
            gReflection_f = 1;
        }
        break;
    case 5:
        gReflection_f = 0;
        if (Background_Sub_Number == 3)
        {
            gReflection_f = 1;
        }
        break;
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    default:
        gReflection_f = 0;
        break;
    }
}

/*
================
ps2DrawBasicModel

Draws an object. The background, object 0, is drawn in two passes: first what isn't transparent, then the transparent sections from the back to the
front. Of a character the second pass draws only the shadow. Each section comes through the scratchpad, while the next one is already on its way there
modelshared_p: not used
================
*/
void ps2DrawBasicModel(tgt_Object_Type *object_p, MODEL_STRUCT *modelshared_p, MODEL_STRUCT *model_p, int pass)
{
    int num_bones;
    int bone;
    int sec;
    int s_sec;
    int cnt0;
    int n_sec;
    int cclip_count;
    int background_object_f;
    int trans_section_start;
    MODEL_HIERARCHY_TYPE *seg_p;
    pxVec4f obj_translation;
    int main_bone;
    int use_clipping;
    int render_flag;
    unsigned int *render_code_p;
    float level1;
    float level2;
    int area_visible_bit;
    MODEL_SECTION_TYPE *section_p;
    MODEL_SECTION_TYPE **section_pp;

    if (object_p->hidden_f)
    {
        return;
    }
    if (gTest_Hide_Alpha_Objects && pass)
    {
        return;
    }

    // how far away the smaller textures begin. The result of powf isn't used
    powf(2.0f, G_Flags.mip_log_k / 16.0f);
    level1 = 16777216.0f / G_Flags.level1_depth;
    level2 = 16777216.0f / G_Flags.level2_depth;

    gPrevious_Render_flag = -1;
    gPrevious_Shad_Render_flag = -1;

    cnt0 = object_p->object_number;
    if (cnt0 == 0)
    {
        background_object_f = 1;
        if (pass == 0)
        {
            memset(gLast_Uploaded_Textures, 0, sizeof(gLast_Uploaded_Textures));
        }
    }
    else
    {
        background_object_f = 0;
    }

    if (pass == 1 && gNoShadows && !background_object_f)
    {
        return;
    }

    if (!G_Flags.visibility_freeze)
    {
        Set_g_Reflection_f(area_visible_bit);
    }

    if (pass && !background_object_f)
    {
        ps2DrawCharacterShadowReflections(object_p, model_p);
        return;
    }

    if (pass == 0)
    {
        if (G_Flags.NonBlockVif != 2 && G_Flags.NonBlockVif != 0)
        {
            VifPacketStatus.started_packet_f = 0;
        }

        if (G_Flags.Clip.BlockingClipUpdate && background_object_f)
        {
            n_blocking_sections = 0;
        }

        gTestActive = 0;
        gTestInActive = 0;
        gTestFull = 0;

        if (G_Flags.UpdateHierarchy)
        {
            if (!background_object_f)
            {
                Update_Position(model_p);
            }
        }

        obj_translation[0] = object_p->x;
        obj_translation[1] = object_p->y;
        obj_translation[2] = object_p->z;
        obj_translation[3] = 1.0f;

        if (object_p->object_number < 3)
        {
            if (!background_object_f)
            {
                set_local2light_and_lightcolour(cnt0 - 1, model_p->hier_p, Background_Sub_Number, SET_LIGHT_VECTORS);

                memcpy(local2light, model_p->hier_p->world_rotation, sizeof(local2light));
                local2light[3][0] = 0.0f;
                local2light[3][1] = 0.0f;
                local2light[3][2] = 0.0f;
                pxMath_MulMatrix(local2light, normal_light_mtx, local2light);

                if (G_Flags.Shadows.special)
                {
                    sceVu0LightColorMatrix(lightcolour_fast_int, zero_vector, zero_vector, zero_vector, ambient_fast_int);
                }
            }
        }

        if (!background_object_f)
        {
            LoadMatrix16(grCamera.World2TotalClipCh);

            cclip_count = 0;
            n_sec = model_p->nsections;
            section_p = model_p->top_sections_p;
            for (sec = 0; sec < n_sec; sec++, section_p++)
            {
                if ((!model_p->model2_f ? section_p->render_type : section_p->render_type2) == RENDER_NONE)
                {
                    section_p->clip_type = 0;
                }
                else
                {
                    if (G_Flags.Clip.CompleteBoundsClip == 1)
                    {
                        seg_p = &model_p->hier_p[section_p->bone1];
                        section_p->clip_type = Vu0ClipBBoxFast(seg_p->world_rotation, section_p->bounds.vecs[0]);
                        if (section_p->clip_type == 0)
                        {
                            cclip_count++;
                        }
                    }
                    else if (G_Flags.Clip.CompleteBoundsClip != 2)
                    {
                        section_p->clip_type = 2;
                    }
                }
            }
        }

        if (G_Flags.UpdateHierarchy && !background_object_f)
        {
            num_bones = model_p->nhier;
            LoadMatrix24(grCamera.World2Screen);
            seg_p = model_p->hier_p;
            for (bone = 0; bone < num_bones; bone++, seg_p++)
            {
                MulMatrix24(seg_p->local2screen, seg_p->world_rotation);
                if (object_p->object_number < 3)
                {
                    seg_p->local2screen[3][2] += G_Flags.sort_adjust;
                }
            }
        }

        s_sec = 0;
        if (background_object_f)
        {
            gTransparent_sections_count = 0;
            s_sec = ClipFindBoundsMaybeFindTransparency(model_p, gBackground_Sections.num_non_alpha,
                    gBackground_Sections.non_alpha_sorted_by_texture, area_visible_bit, &cclip_count, pass);
        }
        else
        {
            n_sec = model_p->nsections;
            section_p = model_p->top_sections_p;
            for (sec = 0; sec < n_sec; sec++, section_p++)
            {
                if (section_p->clip_type == 0)
                {
                    continue;
                }

                // a section of a character is left out when one of the bones that it hangs on is hidden
                if ((Hidden_Pieces[object_p->object_number][section_p->bone1]
                            || (section_p->bone2 != -1 && Hidden_Pieces[object_p->object_number][section_p->bone2])
                            || (section_p->bone3 != -1 && Hidden_Pieces[object_p->object_number][section_p->bone3])
                            || (section_p->bone4 != -1 && Hidden_Pieces[object_p->object_number][section_p->bone4]))
                        && object_p->object_number < 3)
                {
                    continue;
                }

                sorted_sections[s_sec] = section_p;
                s_sec++;
            }
        }
    }
    else
    {
        s_sec = ClipFindBoundsMaybeFindTransparency(model_p, gBackground_Sections.num_alpha, gBackground_Sections.alpha,
                area_visible_bit, &cclip_count, pass);
        qsort(sorted_sections, s_sec, sizeof(sorted_sections[0]), compare_section_z_alpha);

        // the sections that the first pass found to be transparent follow at the end
        if (!gTest_no_trans)
        {
            trans_section_start = s_sec;
            section_pp = trans_sections;
            for (sec = 0; sec < gTransparent_sections_count; sec++, section_pp++)
            {
                section_p = *section_pp;
                sorted_sections[s_sec] = section_p;
                s_sec++;
            }
        }
    }

    if (background_object_f)
    {
        G_Flags.Clip.Unclipped += s_sec;
    }

    if (G_Flags.alpha_off)
    {
        if (pass == 1)
        {
            return;
        }
    }

    dma_to_spr(sorted_sections[0], sizeof(MODEL_SECTION_TYPE));
    wait_dma_to_spr();
    dma_to_spr(sorted_sections[0], sizeof(MODEL_SECTION_TYPE));

    if (s_sec > test_sec_limit)
    {
        s_sec = test_sec_limit;
    }

    for (sec = 0; sec < s_sec; sec++)
    {
        wait_dma_to_spr();
        section_p = (MODEL_SECTION_TYPE *) dma_to_spr(sorted_sections[sec + 1], sizeof(MODEL_SECTION_TYPE));

        main_bone = section_p->bone1;

        // 0x20000000: the same memory without the cache
        seg_p = (MODEL_HIERARCHY_TYPE *) (((unsigned int) &model_p->hier_p[main_bone] & 0x0FFFFFFF) | 0x20000000);
        seg_p->world_translation[3] = 1.0f;

        if (G_Flags.Clip.PolyClip)
        {
            use_clipping = 0;
            if (background_object_f)
            {
                if (!section_p->flags.skybox && section_p->clip_type != 1)
                {
                    use_clipping = NeedToClipBounds(&section_p->bounds);
                    if (use_clipping)
                    {
                        pxMath_MulMatrix(local2clip, grCamera.World2Clip, seg_p->world_rotation);
                        G_Flags.Clip.Polyclipped++;
                    }
                }
            }
        }
        else
        {
            use_clipping = 0;
        }

        {
            int render_type;

            render_flag = 0;
            if (G_Flags.fog_on)
            {
                if (section_p->fog)
                {
                    if (Background_Number == 5)
                    {
                        gFog_p = &gFog_Savage[section_p->fog - 1];
                    }
                    else if (Background_Number == 9)
                    {
                        gFog_p = &gFog_Morlock[section_p->fog - 1];
                    }
                    else if (Background_Number == 7)
                    {
                        gFog_p = &gFog_Danger[section_p->fog - 1];
                    }
                    else
                    {
                        gFog_p = &gFog[section_p->fog - 1];
                    }
                    render_flag = 0x80;
                }
            }

            render_type = section_p->render_type;
            if (model_p->model2_f)
            {
                render_type = section_p->render_type2;
            }

            switch (render_type)
            {
            case RENDER_LIGHT_VOLUME:
                ASSERT_M(0, 9749);
                continue;
            case RENDER_PRELIT_STRIP:
                if (section_p->flags.skybox)
                {
                    render_flag |= 0x4000001;
                    render_flag &= ~0x80;
                    render_code_p = vu1_prelitclip_begin;
                }
                else if (!use_clipping)
                {
                    if (render_flag & 0x80)
                    {
                        render_code_p = vu1_prelitfog_begin;
                    }
                    else
                    {
                        render_code_p = vu1_prelit_begin;
                    }
                }
                else
                {
                    render_flag |= 1;
                    if (render_flag & 0x80)
                    {
                        render_code_p = vu1_prelitclipfog_begin;
                    }
                    else
                    {
                        render_code_p = vu1_prelitclip_begin;
                    }
                }
                break;
            case RENDER_SKIN1:
                render_flag = 2;
                render_code_p = vu1_fast_dynamic_begin;
                break;
            case RENDER_SKIN2:
                render_flag = 6;
                render_code_p = vu1_skin2_begin;
                break;
            case RENDER_SKIN3:
                render_flag = 0xA;
                render_code_p = vu1_skin3_begin;
                break;
            case RENDER_SKIN4:
                render_flag = 0x12;
                render_code_p = vu1_skin4_begin;
                break;
            case RENDER_CEL_MESH:
            case RENDER_CEL_PRELIT_MESH:
            case RENDER_CEL_PRELIT_STRIP:
                break;
            default:
                ASSERT_M(1==0, 9954);
                break;
            }
        }

        if (model_p->model2_f)
        {
            render_flag |= 0x20;
        }

        if (render_flag & 0x40)
        {
            continue;
        }

        if (background_object_f)
        {
            if (arena_subs_transparency[main_bone])
            {
                gSubAlpha = arena_subs_transparency[main_bone];
                render_flag |= 0x100;
            }
            render_flag |= 0x200;
        }

        ASSERT_M(section_p->flags.additive == 0 || section_p->flags.subtractive==0, 9997);
        if (section_p->flags.additive)
        {
            render_flag |= 0x4000;
        }
        if (section_p->flags.subtractive)
        {
            render_flag |= 0x8000;
        }
        if (section_p->flags.tiledS)
        {
            render_flag |= 0x1000;
        }
        if (section_p->flags.tiledT)
        {
            render_flag |= 0x2000;
        }
        if (section_p->flags.NoMip)
        {
            render_flag |= 0x10000;
        }
        if (section_p->flags.inclined_to_camera)
        {
            render_flag |= 0x20000;
        }

        gTestRenderedPolyTypes[section_p->render_type].poly_total += section_p->poly_count;
        gTestRenderedPolyTypes[section_p->render_type].total += section_p->vertex_count;
        if (use_clipping)
        {
            gTestRenderedPolyTypes[section_p->render_type].clipped += section_p->vertex_count;
        }
        else
        {
            gTestRenderedPolyTypes[section_p->render_type].nonclipped += section_p->vertex_count;
        }

        if (background_object_f)
        {
            int tex_i;
            int tex_flag;
            int palette_flag;
            int mip_flag;

            gTestAllTextures += section_p->textures_VRAMsize;

            // which textures of the section aren't in the GS's memory yet
            if (G_Flags.StreamSelective)
            {
                tex_flag = 0;
                mip_flag = 0;
                palette_flag = 0;

                if (pass == 0)
                {
                    for (tex_i = 0; tex_i < section_p->num_textures; tex_i++)
                    {
                        if (!gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_palette)
                        {
                            palette_flag = 1;
                        }
                        if (!gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_main)
                        {
                            tex_flag = 1;
                        }
                        if (!gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_mipmap)
                        {
                            mip_flag = 1;
                        }
                        if (palette_flag && tex_flag && mip_flag)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    for (tex_i = 0; tex_i < section_p->num_textures; tex_i++)
                    {
                        if (!gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_palette)
                        {
                            palette_flag = 1;
                        }
                        if (!gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_main)
                        {
                            tex_flag = 1;
                        }
                        if (!gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_mipmap)
                        {
                            mip_flag = 1;
                        }
                        if (palette_flag && tex_flag && mip_flag)
                        {
                            break;
                        }
                    }
                }

                if (section_p->tex_animate_total != 0.0f)
                {
                    palette_flag = 1;
                    tex_flag = 1;
                }

                if (palette_flag || tex_flag || mip_flag)
                {
                    gTest_tex_switch++;

                    if (pass == 0)
                    {
                        if (section_p->bounds.screen_maxs[2] > level1 || section_p->flags.NoMip)
                        {
                            for (tex_i = 0; tex_i < section_p->num_textures; tex_i++)
                            {
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_palette = 1;
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_main = 1;
                            }
                        }
                        if (section_p->bounds.screen_mins[2] < level2 && !section_p->flags.NoMip)
                        {
                            for (tex_i = 0; tex_i < section_p->num_textures; tex_i++)
                            {
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_palette = 1;
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass1_mipmap = 1;
                            }
                        }
                    }
                    else
                    {
                        if (section_p->bounds.screen_maxs[2] > level1 || section_p->flags.NoMip)
                        {
                            for (tex_i = 0; tex_i < section_p->num_textures; tex_i++)
                            {
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_palette = 1;
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_main = 1;
                            }
                        }
                        if (section_p->bounds.screen_mins[2] < level2 && !section_p->flags.NoMip)
                        {
                            for (tex_i = 0; tex_i < section_p->num_textures; tex_i++)
                            {
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_palette = 1;
                                gLast_Uploaded_Textures[section_p->texture_info_p[tex_i].texture].pass2_mipmap = 1;
                            }
                        }
                    }
                }
            }
            else
            {
                // BUG: mip_flag has no value here, so the mipmaps are sent or not by chance
                palette_flag = 1;
                tex_flag = 1;
            }

            if (G_Flags.TextureStream)
            {
                if (G_Flags.NonBlockVif == 2)
                {
                    int flag;

                    if (pass == 1 && sec == trans_section_start)
                    {
                        AddCallUpload(section_p->upload_code_flush_texture);
                    }

                    if (palette_flag || tex_flag || mip_flag)
                    {
                        sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
                    }

                    flag = 0;
                    if (palette_flag)
                    {
                        gTestUpTextures += section_p->palette_VRAMsize;
                        if (section_p->tex_animate_total != 0.0f)
                        {
                            AddCallUpload(section_p->upload_code_palette[(int) section_p->tex_animate_total]);
                        }
                        else
                        {
                            AddCallUpload(section_p->upload_code_palette[0]);
                        }
                        flag = 1;
                    }

                    if (section_p->bounds.screen_maxs[2] > level1 || section_p->flags.NoMip)
                    {
                        if (tex_flag)
                        {
                            gTestUpTextures += section_p->textures_VRAMsize;
                            if (section_p->tex_animate_total != 0.0f)
                            {
                                AddCallUpload(section_p->upload_code_main_texture[(int) section_p->tex_animate_total]);
                            }
                            else
                            {
                                AddCallUpload(section_p->upload_code_main_texture[0]);
                            }
                            flag = 1;
                        }
                    }

                    if (section_p->bounds.screen_mins[2] < level2 && !section_p->flags.NoMip)
                    {
                        if (mip_flag)
                        {
                            gTestUpTextures += section_p->mipmap_VRAMsize;
                            AddCallUpload(section_p->upload_code_mip_texture);
                            flag = 1;
                        }
                    }

                    if (flag)
                    {
                        AddCallUpload(section_p->upload_code_flush_texture);
                    }
                }
            }
        }

        if (G_Flags.NonBlockVif == 2)
        {
            SetMatrixVifNonBlock(section_p, model_p, render_code_p, render_flag);
        }
        else if (G_Flags.NonBlockVif)
        {
            SetMatrixVifStart();
            old_SetMatrixVifNonBlock(section_p, model_p, render_code_p, render_flag);
            SetMatrixVifEnd();
            WaitPipelineInactive();
            sendvifpacket();
        }
    }
}

/*
================
sceVu0ViewScreenMatrix2

The matrix from the camera's space to the GS's coordinates. scrz: distance of the picture from the eye; ax, ay: width and height of a point;
cx, cy: the middle of the picture; zmin, zmax: the depth values for farz and nearz
================
*/
void sceVu0ViewScreenMatrix2(float (*m)[4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    float az;
    float cz;
    float mt[4][4];

    cz = (-zmax * nearz + zmin * farz) / (farz - nearz);
    az = farz * nearz * (zmax - zmin) / (farz - nearz);

    pxMath_UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    pxMath_UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;
    pxMath_MulMatrix(m, mt, m);
}

/*
================
tgtGet_FOV
================
*/
float tgtGet_FOV()
{
    return gFov;
}

/*
================
ps2Init_View

Works out the matrices of the camera that depend only on the size of the picture
================
*/
void ps2Init_View()
{
    float screen_y;

    ASPECT_RATIO_X = SCREEN_WIDTH / 640.0f;
    ASPECT_RATIO_Y = SCREEN_HEIGHT * 4.0f / 1920.0f;
    gFov = atan2f(SCREEN_WIDTH / 2, SCREEN_Z) * 2.0f * 360.0f / 6.2831855f;

    // the two half pictures of a frame lie half a line apart
    if (oddFrame == 0 || gTest_no_half_pixel_source)
    {
        screen_y = 2048.0f;
    }
    else
    {
        screen_y = 2048.5f;
    }

    sceVu0ViewScreenMatrix2(grCamera.CameraView2Screen, SCREEN_Z, ASPECT_RATIO_X, ASPECT_RATIO_Y, 2048.0f, screen_y, 1.0f, 16777215.0f, 5.0f,
            100000000.0f);
    sceVu0ViewScreenMatrix2(grCamera.CameraView2ScreenSkybox, SCREEN_WIDTH / 2, ASPECT_RATIO_X, ASPECT_RATIO_Y, 2048.0f, screen_y, 1.0f,
            16777215.0f, 5.0f, 100000000.0f);

    sceVu0ViewClipMatrix(grCamera.CameraView2Clip, 4095.0f, 4095.0f, SCREEN_Z, 100.0f, 100000000.0f);
    sceVu0ViewClipMatrix(grCamera.CameraView2ClipSkybox, 4095.0f, 4095.0f, SCREEN_Z, 1.0f, 100000000.0f);
    sceVu0ViewClipMatrix(grCamera.CameraView2ObjectClip, 4095.0f, 4095.0f, SCREEN_Z, 100.0f, 1000000000.0f);
    sceVu0ViewClipMatrix(grCamera.CameraView2TotalClip, SCREEN_WIDTH / ASPECT_RATIO_X, SCREEN_HEIGHT / ASPECT_RATIO_Y, SCREEN_Z, 200.0f, 5000000.0f);
    sceVu0ViewClipMatrix(grCamera.CameraView2TotalClipCh, SCREEN_WIDTH / ASPECT_RATIO_X + 300.0f, SCREEN_HEIGHT / ASPECT_RATIO_Y + 200.0f, SCREEN_Z,
            200.0f, 5000000.0f);
    sceVu0ViewClipMatrix(grCamera.CameraView2ShadowClip, SCREEN_WIDTH / ASPECT_RATIO_X, SCREEN_HEIGHT / ASPECT_RATIO_Y, SCREEN_Z, 1000.0f,
            5000000.0f);
}

/*
================
Get_Sub_Object_Has_Alpha
================
*/
bool Get_Sub_Object_Has_Alpha(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_SECTION_TYPE *section_p;

    section_p = Get_Instance_Model(object_p)->top_sections_p;
    section_p += sub_num;
    return section_p->flags.has_texalpha != 0;
}

/*
================
Get_Sub_Object_Min_Vector

The lower corner of the box around a part of a model
================
*/
void Get_Sub_Object_Min_Vector(tgt_Object_Type *object_p, int sub_num, float *bounds_p)
{
    MODEL_SECTION_TYPE *section_p;

    section_p = Get_Instance_Model(object_p)->top_sections_p;
    section_p += sub_num;

    bounds_p[0] = section_p->bounds.min_x;
    bounds_p[1] = section_p->bounds.min_y;
    bounds_p[2] = section_p->bounds.min_z;
}

/*
================
Get_Sub_Object_Max_Vector

The upper corner of the box around a part of a model
================
*/
void Get_Sub_Object_Max_Vector(tgt_Object_Type *object_p, int sub_num, float *bounds_p)
{
    MODEL_SECTION_TYPE *section_p;

    section_p = Get_Instance_Model(object_p)->top_sections_p;
    section_p += sub_num;

    bounds_p[0] = section_p->bounds.max_x;
    bounds_p[1] = section_p->bounds.max_y;
    bounds_p[2] = section_p->bounds.max_z;
}

/*
================
tgtGet_Sub_Object_Rotation

The rotation of a part of a model as the animation has it now
================
*/
void tgtGet_Sub_Object_Rotation(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num)
{
    MODEL_TYPE *model_p = Get_Instance_Model(object_p);

    // the lower 16 bits are the fraction
    sub_object_p->xr = model_p->pmd_sub_top[sub_num].cur_xr >> 16;
    sub_object_p->yr = model_p->pmd_sub_top[sub_num].cur_yr >> 16;
    sub_object_p->zr = model_p->pmd_sub_top[sub_num].cur_zr >> 16;
}

/*
================
tgtSet_Sub_Object_Rotation

Sets the rotation of a part of a model against the part above it, by three angles in units of a 4096th of a full turn
================
*/
void tgtSet_Sub_Object_Rotation(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_TYPE *model_p;
    pxVec4f vec;

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 10569);
    }

    vec[0] = sub_object_p->xr;
    vec[1] = sub_object_p->yr;
    vec[2] = sub_object_p->zr;
    if (vec[0] > 2047.0f)
    {
        vec[0] -= 4096.0f;
    }
    if (vec[1] > 2047.0f)
    {
        vec[1] -= 4096.0f;
    }
    if (vec[2] > 2047.0f)
    {
        vec[2] -= 4096.0f;
    }
    if (vec[0] < -2047.0f)
    {
        vec[0] += 4096.0f;
    }
    if (vec[1] < -2047.0f)
    {
        vec[1] += 4096.0f;
    }
    if (vec[2] < -2047.0f)
    {
        vec[2] += 4096.0f;
    }

    model_p = Get_Instance_Model(object_p);
    seg_p = model_p->hier_p;

    // a character: its animation goes on from here
    if (gRenderObjects[object_p->object_number].type == 2)
    {
        MODEL_TWEEN_TYPE *pmd_p = &model_p->pmd_sub_top[sub_num];

        pmd_p->cur_xr = (int) vec[0] << 16;
        pmd_p->cur_yr = (int) vec[1] << 16;
        pmd_p->cur_zr = (int) vec[2] << 16;
    }

    vec[0] = vec[0] * 6.2831855f / 4096.0f;
    vec[1] = vec[1] * 6.2831855f / 4096.0f;
    vec[2] = vec[2] * 6.2831855f / 4096.0f;
    vec[3] = 1.0f;

    if (sub_object_p->face_camera_f)
    {
        float matTemp[4][4];

        pxMath_InverseMatrix(matTemp, grCamera.World2CameraView);
        pxMath_RotMatrix(seg_p[sub_num].local_rotation, matTemp, vec);
    }
    else
    {
        pxMath_RotMatrix(seg_p[sub_num].local_rotation, g_matUnit, vec);
    }

    // an arena: nothing stands above the part
    if (gRenderObjects[object_p->object_number].type == 1)
    {
        *(u_long128 *) seg_p[sub_num].world_rotation[0] = *(u_long128 *) seg_p[sub_num].local_rotation[0];
        *(u_long128 *) seg_p[sub_num].world_rotation[1] = *(u_long128 *) seg_p[sub_num].local_rotation[1];
        *(u_long128 *) seg_p[sub_num].world_rotation[2] = *(u_long128 *) seg_p[sub_num].local_rotation[2];
    }

    seg_p[sub_num].transformed_f = 0;
}

/*
================
tgtSet_Sub_Object_Scale

Makes a part of a model greater or smaller than it is now
================
*/
void tgtSet_Sub_Object_Scale(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    float matTemp[4][4];

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 10639);
    }

    seg_p = Get_Instance_Model(object_p)->hier_p;

    pxMath_CopyMatrix(matTemp, g_matUnit);
    matTemp[0][0] *= sub_object_p->xs;
    matTemp[1][1] *= sub_object_p->ys;
    matTemp[2][2] *= sub_object_p->zs;
    pxMath_MulMatrix(seg_p[sub_num].local_rotation, matTemp, seg_p[sub_num].local_rotation);

    if (gRenderObjects[object_p->object_number].type == 1)
    {
        pxMath_CopyVector(seg_p[sub_num].world_rotation[0], seg_p[sub_num].local_rotation[0]);
        pxMath_CopyVector(seg_p[sub_num].world_rotation[1], seg_p[sub_num].local_rotation[1]);
        pxMath_CopyVector(seg_p[sub_num].world_rotation[2], seg_p[sub_num].local_rotation[2]);
    }

    seg_p[sub_num].transformed_f = 0;
}

/*
================
tgtSet_Sub_Object_Rotation_World

Sets the rotation of a part of a model in the world. The angles of sub_object_p come back between -2048 and 2048
================
*/
void tgtSet_Sub_Object_Rotation_World(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_TYPE *model_p;
    pxVec4f vec;

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 10673);
    }

    vec[0] = sub_object_p->xr;
    vec[1] = sub_object_p->yr;
    vec[2] = sub_object_p->zr;

    while (vec[0] > 2048.0f)
    {
        vec[0] -= 4096.0f;
    }
    while (vec[1] > 2048.0f)
    {
        vec[1] -= 4096.0f;
    }
    while (vec[2] > 2048.0f)
    {
        vec[2] -= 4096.0f;
    }
    while (vec[0] < -2048.0f)
    {
        vec[0] += 4096.0f;
    }
    while (vec[1] < -2048.0f)
    {
        vec[1] += 4096.0f;
    }
    while (vec[2] < -2048.0f)
    {
        vec[2] += 4096.0f;
    }

    sub_object_p->xr = vec[0];
    sub_object_p->yr = vec[1];
    sub_object_p->zr = vec[2];

    model_p = Get_Instance_Model(object_p);
    seg_p = model_p->hier_p;

    // a character: its animation goes on from here
    if (gRenderObjects[object_p->object_number].type == 2)
    {
        MODEL_TWEEN_TYPE *pmd_p = &model_p->pmd_sub_top[sub_num];

        pmd_p->cur_xr = (int) vec[0] << 16;
        pmd_p->cur_yr = (int) vec[1] << 16;
        pmd_p->cur_zr = (int) vec[2] << 16;
    }

    vec[0] = vec[0] * 6.2831855f / 4096.0f;
    vec[1] = vec[1] * 6.2831855f / 4096.0f;
    vec[2] = vec[2] * 6.2831855f / 4096.0f;
    vec[3] = 1.0f;

    pxMath_RotMatrix(seg_p[sub_num].world_rotation, g_matUnit, vec);
    pxMath_CopyMatrix(seg_p[sub_num].local_rotation, seg_p[sub_num].world_rotation);

    seg_p[sub_num].transformed_f = 0;
}

/*
================
tgtGet_Sub_Object_Matrix

Copies the rotation of a part of a model against the part above it
================
*/
void tgtGet_Sub_Object_Matrix(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;

    Update_Sub_Position(object_p, sub_num);

    seg_p = Get_Instance_Model(object_p)->hier_p;
    seg_p += sub_num;

    pxMath_CopyMatrix(*matrix, seg_p->local_rotation);
}

/*
================
tgtGet_Sub_Object_Matrix_Pointer
================
*/
float (*tgtGet_Sub_Object_Matrix_Pointer(tgt_Object_Type *object_p, int sub_num))[4][4]
{
    MODEL_HIERARCHY_TYPE *seg_p;

    seg_p = Get_Instance_Model(object_p)->hier_p;
    seg_p += sub_num;
    return &seg_p->world_rotation;
}

/*
================
tgtGet_Sub_Object_Original_Rotation
================
*/
pxVec4f *tgtGet_Sub_Object_Original_Rotation(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;

    seg_p = Get_Instance_Model(object_p)->hier_p;
    seg_p += sub_num;
    return &seg_p->original_rotation;
}

/*
================
tgtGet_Sub_Object_Original_Pos
================
*/
pxVec4f *tgtGet_Sub_Object_Original_Pos(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;

    seg_p = Get_Instance_Model(object_p)->hier_p;
    seg_p += sub_num;
    return &seg_p->original_abs_bone;
}

/*
================
tgtGet_Sub_Object_World_Matrix

Copies the rotation of a part of a model in the world
================
*/
void tgtGet_Sub_Object_World_Matrix(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;

    Update_Sub_Position(object_p, sub_num);

    seg_p = Get_Instance_Model(object_p)->hier_p;
    seg_p += sub_num;

    pxMath_CopyMatrix(*matrix, seg_p->world_rotation);
}

/*
================
Get_Sub_Object_MatrixNative

Copies the rotation of a part of a model, -1 for the model as a whole. bTrans: with its place in the last row, otherwise zeros; bLocal: against
the part above it, otherwise in the world
================
*/
void Get_Sub_Object_MatrixNative(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num, bool bTrans, bool bLocal)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_TYPE *model_p;

    model_p = Get_Instance_Model(object_p);
    if (sub_num == -1)
    {
        seg_p = &model_p->base_hierarchy;
    }
    else
    {
        Update_Sub_Position(object_p, sub_num);
        seg_p = &model_p->hier_p[sub_num];
    }

    if (bLocal)
    {
        pxMath_CopyMatrix(*matrix, seg_p->local_rotation);
    }
    else
    {
        pxMath_CopyMatrix(*matrix, seg_p->world_rotation);
    }

    if (bTrans)
    {
        if (bLocal)
        {
            (*matrix)[3][0] = seg_p->local_translation[0];
            (*matrix)[3][1] = seg_p->local_translation[1];
            (*matrix)[3][2] = seg_p->local_translation[2];
        }
        else
        {
            (*matrix)[3][0] = seg_p->world_translation[0];
            (*matrix)[3][1] = seg_p->world_translation[1];
            (*matrix)[3][2] = seg_p->world_translation[2];
        }
    }
    else
    {
        (*matrix)[3][0] = (*matrix)[3][1] = (*matrix)[3][2] = 0.0f;
    }
}

/*
================
Get_Sub_Object_AnglesR

The rotation of a part of a model as three angles
================
*/
void Get_Sub_Object_AnglesR(tgt_Object_Type *object_p, int sub_num, float *vector)
{
    float matrix[4][4];

    Get_Sub_Object_MatrixNative(object_p, &matrix, sub_num, false, false);
    decompose_matrixZYX(matrix, vector);
}

/*
================
Get_Sub_Object_Vectors

The three directions of an object, from its angles. Any of them can be NULL. nObj isn't used: it is always the object as a whole
================
*/
void Get_Sub_Object_Vectors(tgt_Object_Type *object_p, int nObj, float *vup, float *vright, float *vfwd)
{
    float matrot[4][4];
    pxVec4f vecAngs;

    vecAngs[0] = object_p->xr * 6.2831855f / 4096.0f;
    vecAngs[1] = object_p->yr * 6.2831855f / 4096.0f;
    vecAngs[2] = object_p->zr * 6.2831855f / 4096.0f;

    pxMath_RotMatrix(matrot, g_matUnit, vecAngs);

    if (vright)
    {
        vright[0] = matrot[0][0];
        vright[1] = matrot[1][0];
        vright[2] = matrot[2][0];
        vright[3] = 1.0f;
        pxMath_Normalize(vright, vright);
    }

    if (vup)
    {
        vup[0] = matrot[0][1];
        vup[1] = matrot[1][1];
        vup[2] = matrot[2][1];
        vup[3] = 1.0f;
        pxMath_Normalize(vup, vup);
    }

    if (vfwd)
    {
        vfwd[0] = matrot[0][2];
        vfwd[1] = matrot[1][2];
        vfwd[2] = matrot[2][2];
        vfwd[3] = 1.0f;
        pxMath_Normalize(vfwd, vfwd);
    }
}

/*
================
tgtSet_Sub_Object_Matrix

Sets the rotation and the place of a part of a model against the part above it. Object 0 is the arena
================
*/
void tgtSet_Sub_Object_Matrix(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 10912);
    }

    seg_p = Get_Instance_Model(object_p)->hier_p;
    seg_p += sub_num;
    seg_p->transformed_f = 0;

    pxMath_CopyMatrix(seg_p->local_rotation, *matrix);

    seg_p->local_translation[0] = seg_p->local_rotation[3][0];
    seg_p->local_translation[1] = seg_p->local_rotation[3][1];
    seg_p->local_translation[2] = seg_p->local_rotation[3][2];
}

/*
================
tgtSet_Sub_Object_Position

Sets the place of a part of a model in the world. A part of the arena, object 0, gets it for its own place as well: nothing stands above it
================
*/
void tgtSet_Sub_Object_Position(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num)
{
    MODEL_HIERARCHY_TYPE *seg_p;

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 10983);
    }

    seg_p = &Get_Instance_Model(object_p)->hier_p[sub_num];

    seg_p->world_translation[0] = sub_object_p->x;
    seg_p->world_translation[1] = sub_object_p->y;
    seg_p->world_translation[2] = sub_object_p->z;
    SetTransMatrix(seg_p->world_rotation, seg_p->world_translation);

    if (object_p->object_number == 0)
    {
        SetTransMatrix(seg_p->local_rotation, seg_p->world_translation);
        pxMath_CopyVector(seg_p->local_translation, seg_p->world_translation);
    }
}

/*
================
tgtGet_Sub_Object_Position

Where a point is in the world that is given against a part of a model, -1 for the model as a whole
================
*/
void tgtGet_Sub_Object_Position(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num, int xoffset, int yoffset, int zoffset)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    pxVec4f temp;
    pxVec4f obj_translation;
    MODEL_TYPE *model_p;

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 11021);
    }

    model_p = Get_Instance_Model(object_p);

    ASSERT_M(sub_num<model_p->nhier, 11025);

    if (sub_num == -1)
    {
        seg_p = &model_p->base_hierarchy;
    }
    else
    {
        Update_Sub_Position(object_p, sub_num);
        seg_p = &model_p->hier_p[sub_num];
    }

    if (xoffset == 0 && yoffset == 0 && zoffset == 0)
    {
        sub_object_p->x = seg_p->world_translation[0];
        sub_object_p->y = seg_p->world_translation[1];
        sub_object_p->z = seg_p->world_translation[2];
    }
    else
    {
        obj_translation[0] = xoffset;
        obj_translation[1] = yoffset;
        obj_translation[2] = zoffset;
        obj_translation[3] = 1.0f;

        SetTransMatrix(seg_p->world_rotation, seg_p->world_translation);
        pxMath_ApplyMatrix(temp, seg_p->world_rotation, obj_translation);

        sub_object_p->x = temp[0];
        sub_object_p->y = temp[1];
        sub_object_p->z = temp[2];
    }
}

/*
================
tgtGet_Sub_Object_PositionFast

The same as tgtGet_Sub_Object_Position, but takes the part's place as it stands, without working it out again
================
*/
void tgtGet_Sub_Object_PositionFast(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num, int xoffset, int yoffset, int zoffset)
{
    MODEL_HIERARCHY_TYPE *seg_p;
    pxVec4f temp;
    pxVec4f obj_translation;

    if (object_p->object_number == 0)
    {
        ASSERT_M(sub_num < numOfArenaSubs, 11093);
    }

    seg_p = &Get_Instance_Model(object_p)->hier_p[sub_num];

    if (xoffset == 0 && yoffset == 0 && zoffset == 0)
    {
        sub_object_p->x = seg_p->world_translation[0];
        sub_object_p->y = seg_p->world_translation[1];
        sub_object_p->z = seg_p->world_translation[2];
    }
    else
    {
        obj_translation[0] = xoffset;
        obj_translation[1] = yoffset;
        obj_translation[2] = zoffset;
        obj_translation[3] = 1.0f;

        pxMath_ApplyMatrix(temp, seg_p->world_rotation, obj_translation);

        sub_object_p->x = temp[0];
        sub_object_p->y = temp[1];
        sub_object_p->z = temp[2];
    }
}

/*
================
tgtInitSystem

Resets the vector units with their interfaces, the way to the GS, and the DMA controller
================
*/
void tgtInitSystem()
{
    sceDevVif0Reset();
    sceDevVif1Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    sceDmaReset(1);
}

/*
================
ratan2

atan2 with the result in units of a 4096th of a full turn
================
*/
int ratan2(float y, float x)
{
    return TO_PSX_ANGLE(atan2f(y, x));
}

/*
================
SquareRoot0
================
*/
int SquareRoot0(int a)
{
    return (int) sqrtf(a);
}

/*
================
rcos

Cosine, 4096 for 1. y: in units of a 4096th of a full turn
================
*/
int rcos(float y)
{
    return (int) (cosf(y * 6.2831855f / 4096.0f) * 4096.0f);
}

/*
================
rsin

Sine, 4096 for 1. y: in units of a 4096th of a full turn
================
*/
int rsin(float y)
{
    return (int) (sinf(y * 6.2831855f / 4096.0f) * 4096.0f);
}

/*
================
sceVu0ClipPointWithClipRange

Whether v lies outside the view: one bit for each of its six sides, 0 when it lies inside. v has been moved to the space of the view before
================
*/
int sceVu0ClipPointWithClipRange(pxVec4f *v)
{
    int clip;    // our name

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "li           %0, 0x3f\n"
        "vclipw.xyz   vf4, vf4w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2         $3, $vi18\n"
        "and          %0, %0, $3\n"
        : "=r"(clip) : "r"(v) : "$3");

    return clip;
}

/*
================
sceVu0ClipPoint

Whether v, moved by lc, lies outside the view: one bit for each of its six sides, 0 when it lies inside
================
*/
int sceVu0ClipPoint(float (*lc)[4], pxVec4f *v)
{
    int clip;    // our name

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "li           %0, 0x3f\n"
        "lqc2         vf8, 0x0(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vclipw.xyz   vf9, vf9w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2         $3, $vi18\n"
        "and          %0, %0, $3\n"
    "end_clip_point:\n"
        : "=r"(clip) : "r"(lc), "r"(v) : "$3");

    return clip;
}

/*
================
sceVu0ClipBBox

Tells whether the box with the eight corners v can be seen: 0 when all lie outside the same side of the view, else 1
================
*/
int sceVu0ClipBBox(float (*lc)[4], pxVec4f *v)
{
    int clip;    // our name

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "li           %0, 0x3f\n"
        "li           $8, 8\n"
    "loop_clip_all:\n"
        "lqc2         vf8, 0x0(%2)\n"
        "addi         %2, %2, 0x10\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf0w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vclipw.xyz   vf9, vf9w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2         $3, $vi18\n"
        "and          %0, %0, $3\n"
        "beqz         %0, end_clip_all\n"
        "addi         $8, $8, -1\n"
        "bne          $0, $8, loop_clip_all\n"
        "addi         %0, $0, 1\n"
    "end_clip_all:\n"
        : "=r"(clip) : "r"(lc), "r"(v) : "$3", "$8");

    return clip;
}

/*
================
Vu0ClipBBoxFast

Tells whether the box with the corners v can be seen: 1 whole, 2 in part, 0 not at all. The matrix that leads to the screen's edges is in vf16 to vf19
lc: from the box's own space to the world
================
*/
int Vu0ClipBBoxFast(float (*lc)[4], float *v)
{
    // for four corners each, whether they lie outside each of the six planes
    union VU0_CLIP_FLAGS {
        struct {
            unsigned int v1 : 6;
            unsigned int v2 : 6;
            unsigned int v3 : 6;
            unsigned int v4 : 6;
        } flags;
        int i;
    };
    volatile VU0_CLIP_FLAGS clp1;    // volatile: loaded from the stack again at each use, where a plain union stays in a register
    volatile VU0_CLIP_FLAGS clp2;    // volatile: loaded again at each use, like clp1

    __asm__ __volatile__(
        "lqc2         vf8, 0x0(%0)\n"
        "lqc2         vf9, 0x10(%0)\n"
        "lqc2         vf10, 0x20(%0)\n"
        "lqc2         vf11, 0x30(%0)\n"
        "vmulax.xyzw  ACC, vf16, vf8x\n"
        "vmadday.xyzw ACC, vf17, vf8y\n"
        "vmaddaz.xyzw ACC, vf18, vf8z\n"
        "vmaddw.xyzw  vf28, vf19, vf8w\n"
        "vmulax.xyzw  ACC, vf16, vf9x\n"
        "vmadday.xyzw ACC, vf17, vf9y\n"
        "vmaddaz.xyzw ACC, vf18, vf9z\n"
        "vmaddw.xyzw  vf29, vf19, vf9w\n"
        "vmulax.xyzw  ACC, vf16, vf10x\n"
        "vmadday.xyzw ACC, vf17, vf10y\n"
        "vmaddaz.xyzw ACC, vf18, vf10z\n"
        "vmaddw.xyzw  vf30, vf19, vf10w\n"
        "vmulax.xyzw  ACC, vf16, vf11x\n"
        "vmadday.xyzw ACC, vf17, vf11y\n"
        "vmaddaz.xyzw ACC, vf18, vf11z\n"
        "vmaddw.xyzw  vf31, vf19, vf11w\n"
        : : "r"(lc));

    __asm__ __volatile__(
        "lqc2         vf1, 0x0(%2)\n"
        "lqc2         vf2, 0x10(%2)\n"
        "lqc2         vf3, 0x20(%2)\n"
        "lqc2         vf4, 0x30(%2)\n"
        "lqc2         vf5, 0x40(%2)\n"
        "lqc2         vf6, 0x50(%2)\n"
        "lqc2         vf7, 0x60(%2)\n"
        "lqc2         vf8, 0x70(%2)\n"
        "vmulax.xyzw  ACC, vf28, vf1x\n"
        "vmadday.xyzw ACC, vf29, vf1y\n"
        "vmaddaz.xyzw ACC, vf30, vf1z\n"
        "vmaddw.xyzw  vf11, vf31, vf1w\n"
        "vmulax.xyzw  ACC, vf28, vf2x\n"
        "vmadday.xyzw ACC, vf29, vf2y\n"
        "vmaddaz.xyzw ACC, vf30, vf2z\n"
        "vmaddw.xyzw  vf12, vf31, vf2w\n"
        "vclipw.xyz   vf11, vf11w\n"
        "vmulax.xyzw  ACC, vf28, vf3x\n"
        "vmadday.xyzw ACC, vf29, vf3y\n"
        "vmaddaz.xyzw ACC, vf30, vf3z\n"
        "vmaddw.xyzw  vf13, vf31, vf3w\n"
        "vclipw.xyz   vf12, vf12w\n"
        "vmulax.xyzw  ACC, vf28, vf4x\n"
        "vmadday.xyzw ACC, vf29, vf4y\n"
        "vmaddaz.xyzw ACC, vf30, vf4z\n"
        "vmaddw.xyzw  vf14, vf31, vf4w\n"
        "vclipw.xyz   vf13, vf13w\n"
        "vmulax.xyzw  ACC, vf28, vf5x\n"
        "vmadday.xyzw ACC, vf29, vf5y\n"
        "vmaddaz.xyzw ACC, vf30, vf5z\n"
        "vmaddw.xyzw  vf15, vf31, vf5w\n"
        "vclipw.xyz   vf14, vf14w\n"
        "vmulax.xyzw  ACC, vf28, vf6x\n"
        "vmadday.xyzw ACC, vf29, vf6y\n"
        "vmaddaz.xyzw ACC, vf30, vf6z\n"
        "vmaddw.xyzw  vf1, vf31, vf6w\n"
        "cfc2         %0, $vi18\n"
        "vclipw.xyz   vf15, vf15w\n"
        "vmulax.xyzw  ACC, vf28, vf7x\n"
        "vmadday.xyzw ACC, vf29, vf7y\n"
        "vmaddaz.xyzw ACC, vf30, vf7z\n"
        "vmaddw.xyzw  vf2, vf31, vf7w\n"
        "vclipw.xyz   vf1, vf1w\n"
        "vmulax.xyzw  ACC, vf28, vf8x\n"
        "vmadday.xyzw ACC, vf29, vf8y\n"
        "vmaddaz.xyzw ACC, vf30, vf8z\n"
        "vmaddw.xyzw  vf3, vf31, vf8w\n"
        "vclipw.xyz   vf2, vf2w\n"
        "vnop\n"
        "vnop\n"
        "vclipw.xyz   vf3, vf3w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2.i       %1, $vi18\n"
        : "=r"(clp1.i), "=r"(clp2.i) : "r"(v));

    if ((clp1.i | clp2.i) == 0)
    {
        return 1;
    }
    else
    {
        unsigned int outside;

        // all eight on the outer side of the same plane
        outside = clp1.i & clp2.i;
        return ((outside >> 18) & ((outside >> 12) & ((outside >> 6) & outside)) & 0x3F) ? 0 : 2;
    }
}

/*
================
NeedToClipBounds

Tells whether a box reaches over an edge of what the GS can draw, so that its triangles have to be cut
================
*/
int NeedToClipBounds(BOUNDS_TYPE *bounds_p)
{
    if (bounds_p->screen_mins[0] < 0.0f)
    {
        return 1;
    }
    if (bounds_p->screen_maxs[0] > 4095.0f)
    {
        return 1;
    }
    if (bounds_p->screen_mins[1] < 0.0f)
    {
        return 1;
    }
    if (bounds_p->screen_maxs[1] > 4095.0f)
    {
        return 1;
    }
    if (bounds_p->screen_maxs[2] > 100000.0f || bounds_p->screen_mins[2] < 0.0f)
    {
        return 1;
    }
    return 0;
}

/*
================
sceVu0ViewClipMatrix

The matrix from the camera's space to the one in which the vector units test against the edges of the picture
================
*/
void sceVu0ViewClipMatrix(float (*vc)[4], float scrw, float scrh, float scrz, float zmin, float zmax)
{
    pxMath_UnitMatrix(vc);
    vc[0][0] = 2.0f * scrz / scrw;
    vc[1][1] = 2.0f * scrz / scrh;
    vc[2][2] = (zmax + zmin) / (zmax - zmin);
    vc[3][2] = -2.0f * zmax * zmin / (zmax - zmin);
    vc[2][3] = 1.0f;
    vc[3][3] = 0.0f;
}

/*
================
DropShadowMatrix

The matrix that throws a shadow on the plane a * x + b * y + c * z = 1. lp: the place of the light when mode is set, otherwise its direction
================
*/
void DropShadowMatrix(float (*m)[4], float *lp, float a, float b, float c, int mode)
{
    if (mode)
    {
        float x = lp[0];
        float y = lp[1];
        float z = lp[2];
        float d = 1.0f - (a * x + b * y + c * z);

        m[0][0] = a * x + d;
        m[1][0] = b * x;
        m[2][0] = c * x;
        m[3][0] = -x;

        m[0][1] = a * y;
        m[1][1] = b * y + d;
        m[2][1] = c * y;
        m[3][1] = -y;

        m[0][2] = a * z;
        m[1][2] = b * z;
        m[2][2] = c * z + d;
        m[3][2] = -z;

        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - 1.0f;
    }
    else
    {
        float p = lp[0];
        float q = lp[1];
        float r = lp[2];
        float n = a * p + b * q + c * r;
        float nr = -1.0f / n;

        m[0][0] = nr * (a * p - n);
        m[1][0] = nr * (b * p);
        m[2][0] = nr * (c * p);
        m[3][0] = nr * -p;

        m[0][1] = nr * (a * q);
        m[1][1] = nr * (b * q - n);
        m[2][1] = nr * (c * q);
        m[3][1] = nr * -q;

        m[0][2] = nr * (a * r);
        m[1][2] = nr * (b * r);
        m[2][2] = nr * (c * r - n);
        m[3][2] = nr * -r;

        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = nr * -n;
    }
}

/*
================
UVScroll_Sub_Object

Moves the texture on a part of a model: adds to the places in the texture of all its corners, in the packets for vector unit 1
================
*/
void UVScroll_Sub_Object(MODEL_TYPE *model_p, int sub_num, short vx, short vy)
{
    MODEL_SECTION_TYPE *section_p;
    int i;
    int verts_left;
    int verts_in_strip;
    unsigned char *data_p;
    short *uv_p;    // our name

    section_p = &model_p->top_sections_p[sub_num];

    verts_left = section_p->vertex_count;
    data_p = (unsigned char *) section_p->data;
    data_p += 8;

    do
    {
        // the head of a strip, with the number of its corners
        data_p += 56;
        verts_in_strip = *data_p;
        data_p += 24;

        for (i = 0; i < verts_in_strip; i++, data_p += 16)
        {
            uv_p = (short *) (data_p + 8);
            uv_p[0] += vx;
            uv_p[1] += vy;
        }

        // the colours of the corners
        data_p += 20;
        data_p += verts_in_strip * 4;

        verts_left -= verts_in_strip;
    }
    while (verts_left);
}

/*
================
tgtRemove_Sprite
================
*/
void tgtRemove_Sprite(spriteinfo_t *pSpriteInfo)
{
    g_pSpriteMan->RemoveSprite(pSpriteInfo);
}

/*
================
tgtInit_Sprites
================
*/
void tgtInit_Sprites()
{
    g_pSpriteMan->Initialize();
}

/*
================
tgtInit_Particles

flag: see CParticleSystem::Initialize
================
*/
void tgtInit_Particles(int flag)
{
    g_pParticleSystem->Initialize(flag);
}

/*
================
tgtInit_Meshes
================
*/
void tgtInit_Meshes()
{
    g_pMeshManager->Initialize();
}

/*
================
tgtInit_Beams
================
*/
void tgtInit_Beams()
{
    g_pBeamDraw->Initialize();
}

/*
================
tgtUpdate_All_Particles
================
*/
void tgtUpdate_All_Particles()
{
    g_pParticleSystem->AddNewParticles();
    g_pParticleSystem->UpdateActiveParticles();
}

/*
================
tgtMake_Vector_Relative_Camera

Turns a place seen from the camera into a place in the world
================
*/
void tgtMake_Vector_Relative_Camera(float *output, float *input)
{
    float inv_matrix[4][4];

    ps2Init_Camera();
    pxMath_InverseMatrix(inv_matrix, grCamera.World2CameraView);
    pxMath_ApplyMatrix(output, inv_matrix, input);
}

/*
================
tgtDraw_All_Particles
================
*/
void tgtDraw_All_Particles()
{
    g_pParticleSystem->Render();
}

/*
================
tgtAdd_In_Particles

Makes particles without a generator
================
*/
void tgtAdd_In_Particles(PARTICLECOMMAND_t *pCommand, float *vecOrg, float *vecDir)
{
    g_pParticleSystem->AddOrphanParticles(pCommand, vecOrg, vecDir);
}

/*
================
tgtNew_Get_Particle_Textures

Loads the textures of the particles, all pictures of a file. file: its number, which with the picture's place in it is the texture's own number
================
*/
void tgtNew_Get_Particle_Textures(int file, char *pLoadAddr)
{
    int i;
    char *pData;
    int nDataLen;
    int nCount;
    int nHandle;
    int nStartHandle;
    int nEndHandle;

    nCount = GetWadFileCount(pLoadAddr);

    for (i = 0; i < nCount; i++)
    {
        GetWadFileInformation(pLoadAddr, i, &pData, &nDataLen);
        nHandle = g_pTextureManager->New_CreateTexture((file << 16) | i, pData, 5, 0, 0);

        if (i == 0)
        {
            nStartHandle = nHandle;
        }

        if (i == nCount - 1)
        {
            nEndHandle = nHandle;
        }

        g_pTextureManager->BindTexture(nHandle, 0, true);
    }

    g_pParticleSystem->m_nStartTex = nStartHandle;
    g_pParticleSystem->m_nEndTex = nEndHandle;
    g_pParticleSystem->m_nNumTex = nCount;
}

/*
================
tgtGetTextureHandle

The slot of a texture that has a number, or -1 when it isn't loaded
================
*/
int tgtGetTextureHandle(int nEnum)
{
    texturecontainer_t *pTex = g_pTextureManager->GetTextureInfoByEnum(nEnum);

    if (!pTex)
    {
        return -1;
    }
    return pTex->nSlot;
}

/*
================
tgtGet_Camera_Vectors

Takes the camera's directions out of its matrix
================
*/
void tgtGet_Camera_Vectors()
{
    grCamera.vright[0] = grCamera.World2CameraView[0][0];
    grCamera.vright[1] = grCamera.World2CameraView[1][0];
    grCamera.vright[2] = grCamera.World2CameraView[2][0];
    grCamera.vright[3] = 1.0f;

    grCamera.vup[0] = grCamera.World2CameraView[0][1];
    grCamera.vup[1] = grCamera.World2CameraView[1][1];
    grCamera.vup[2] = grCamera.World2CameraView[2][1];
    grCamera.vup[3] = 1.0f;

    grCamera.vfwd[0] = grCamera.World2CameraView[0][2];
    grCamera.vfwd[1] = grCamera.World2CameraView[1][2];
    grCamera.vfwd[2] = grCamera.World2CameraView[2][2];
    grCamera.vfwd[3] = 1.0f;
}

/*
================
tgtGet_Camera_VectorFwd
================
*/
void tgtGet_Camera_VectorFwd(float *fwdVec)
{
    pxMath_CopyVector(fwdVec, grCamera.vfwd);
}

/*
================
tgtGet_Camera_VectorRight
================
*/
void tgtGet_Camera_VectorRight(float *rightVec)
{
    pxMath_CopyVector(rightVec, grCamera.vright);
}

/*
================
tgtGet_Camera_VectorUp
================
*/
void tgtGet_Camera_VectorUp(float *upVec)
{
    pxMath_CopyVector(upVec, grCamera.vup);
}

/*
================
tgtReset_Texture
================
*/
void tgtReset_Texture()
{
    g_pTextureManager->Reset();
}

/*
================
tgtDraw_All_Beams
================
*/
void tgtDraw_All_Beams()
{
    g_pBeamDraw->DrawAllBeams();
}

/*
================
tgtDetect_Alpha

Tells how transparent an object is: 4 it is so itself, 2 its texture may be, 0 not at all
================
*/
int tgtDetect_Alpha(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, char *instance_p, int nType)
{
    texturecontainer_t *pTex;
    int alpha;                                  // our name

    if (object_p->alpha_type)
    {
        return 4;
    }
    if (object_p->alpha && object_p->alpha < 128)
    {
        return 4;
    }

    pTex = g_pTextureManager->GetTextureInfo(object_p->nTex);
    alpha = 0;
    if (pTex)
    {
        alpha = pTex->nFlags & 1;
        alpha *= 2;
    }
    return alpha;
}

/*
================
tgtScreen_Capture

Orders a picture of the screen, only in every second frame
================
*/
void tgtScreen_Capture(int type)
{
    if (oddFrame == 1 && !gPacketInvalidate)
    {
        gScreenCapture_f = type;
    }
}

/*
================
FastMulMatrix

m0 = m1 * m2. The same as pxMath_MulMatrix with the instructions in a faster order
================
*/
void FastMulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4])
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "lqc2         vf8, 0x0(%2)\n"
        "li           $7, 4\n"
    "_loopMulMatrix:\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "addi         %2, %2, 0x10\n"
        "lqc2         vf8, 0x0(%2)\n"
        "addi         %0, %0, 0x10\n"
        "addi         $7, $7, -1\n"
        "sqc2         vf9, -0x10(%0)\n"
        "bne          $0, $7, _loopMulMatrix\n"
        : : "r"(m0), "r"(m1), "r"(m2) : "$7");
}

tgt_Object_Type *gsLoadingScreen_p = NULL;

int red = 64;

int green = 32;

int blue = 16;

int vred = 1;

int vgreen = -1;

int vblue = 1;

/*
================
LoadingScreenUpdateCallback

Draws the loading screen at each vertical blank, with a sprite whose colour comes and goes. It breaks into whatever the game does at the moment, so it
keeps all registers of the vector unit and the floating point unit and puts them back
================
*/
int LoadingScreenUpdateCallback(int arg)
{
    int i;

    DIntr();

    __asm__ __volatile__(
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "cfc1         $2, $31\n"
        "sq           $2, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf1, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf2, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf3, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf4, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf6, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf7, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf8, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf9, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf10, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf11, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf12, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf13, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf14, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf15, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf16, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf17, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf18, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf19, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf20, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf21, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf22, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf23, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf24, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf25, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf26, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf27, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf28, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf29, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf30, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf31, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "swc1         $f0, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f1, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f2, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f3, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f4, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f5, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f6, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f7, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f8, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f9, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f10, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f11, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f12, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f13, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f14, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f15, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f16, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f17, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f18, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f19, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f20, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f21, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f22, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f23, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f24, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f25, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f26, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f27, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f28, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f29, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f30, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "swc1         $f31, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "pmflo        $2\n"
        "sq           $2, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "mfhi         $2\n"
        "sq           $2, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        : : "r"(reg_save) : "$2");

    RenderObjectTracker.number = 0;
    for (i = 0; i < 7; i++)
    {
        RenderObjectTracker.first_p_type[i] = NULL;
        RenderObjectTracker.last_p_type[i] = NULL;
        RenderObjectTracker.number_type[i] = 0;
    }

    gsLoadingScreen_p->red = red;
    gsLoadingScreen_p->green = green;
    gsLoadingScreen_p->blue = blue;
    red += vred;
    green += vgreen;
    blue += vblue;

    if (red > 64)
    {
        vred = -2;
        red = 64;
    }
    if (red < 10)
    {
        vred = 2;
        red = 10;
    }

    if (green > 64)
    {
        vgreen = -2;
        green = 64;
    }
    if (green < 10)
    {
        vgreen = 2;
        green = 10;
    }

    if (blue > 64)
    {
        vblue = -2;
        blue = 64;
    }
    if (blue < 10)
    {
        vblue = 2;
        blue = 10;
    }

    gsLoadingScreen_p->alpha = 128;
    tgtDraw_Object(gsLoadingScreen_p);
    g_pSpriteMan->RenderAllBackgrndSprites(RenderObjectTracker.first_p_type[4], RenderObjectTracker.number_type[4], 0, DONT_CHECK_ACTIVE);
    sceGsSyncPath(0, 0);

    oddFrame = 1 - oddFrame;
    PutDispBuffer(pgDblBuff, oddFrame);
    PutDrawBuffer(pgDblBuff, !oddFrame, 0, gTest_no_half_pixel_dest);
    SetDispBuffer(pgDblBuff);

    LoadScreenUpdates++;

    __asm__ __volatile__(
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "lq           $2, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf1, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf2, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf3, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf4, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf5, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf6, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf7, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf8, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf9, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf10, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf11, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf12, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf13, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf14, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf15, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf16, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf17, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf18, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf19, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf20, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf21, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf22, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf23, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf24, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf25, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf26, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf27, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf28, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf29, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf30, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lqc2         vf31, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "lwc1         $f0, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f1, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f2, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f3, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f4, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f5, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f6, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f7, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f8, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f9, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f10, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f11, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f12, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f13, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f14, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f15, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f16, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f17, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f18, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f19, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f20, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f21, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f22, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f23, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f24, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f25, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f26, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f27, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f28, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f29, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f30, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "lwc1         $f31, 0x0(%0)\n"
        "addi         %0, %0, 4\n"
        "ctc1         $2, $31\n"
        "lq           $2, 0x0(%0)\n"
        "pmtlo        $2\n"
        "addi         %0, %0, 0x10\n"
        "lq           $2, 0x0(%0)\n"
        "mthi         $2\n"
        "addi         %0, %0, 0x10\n"
        : : "r"(reg_save) : "$2");

    ExitHandler();
    return 0;
}

/*
================
AddLoadingScreenUpdate

Makes the sprite that moves on the loading screen, and lets the vertical blank draw it from now on
================
*/
void AddLoadingScreenUpdate(int tex_no)
{
    if (!gsLoadingScreen_p)
    {
        spriteinfo_t spriteInfo;

        gsLoadingScreen_p = (tgt_Object_Type *) GetAvailableObject();

        memset(&spriteInfo, 0, sizeof(spriteInfo));
        spriteInfo.texnum = tex_no;
        tgtLoadModel(&spriteInfo, TEST_SPRITE, NULL);
        tgtAssociateObjectModel(gsLoadingScreen_p, gsLoadingScreen_p->object_number, TEST_SPRITE);
        gsLoadingScreen_p->spr_info = (spriteinfo_t *) tgtGetAssociation(TEST_SPRITE, 0);

        gsLoadingScreen_p->x_scn = 16.0f;
        gsLoadingScreen_p->y_scn = 415.0f;
        gsLoadingScreen_p->z = 0.0f;

        gsLoadingScreen_p->xs = 3.0f;
        gsLoadingScreen_p->ys = 0.5f;
        gsLoadingScreen_p->zs = 1.0f;

        gsLoadingScreen_p->vx = 2.0f;
        gsLoadingScreen_p->vy = 1.0f;

        gsLoadingScreen_p->red = 128;
        gsLoadingScreen_p->green = 128;
        gsLoadingScreen_p->blue = 128;
        gsLoadingScreen_p->alpha = 32;

        gsLoadingScreen_p->flags = 0x200;
        gsLoadingScreen_p->nTex = tex_no;

        // both buffers of the picture once, so that nothing old shows
        sceGsSyncPath(0, 0);

        oddFrame = 1 - oddFrame;
        PutDispBuffer(pgDblBuff, oddFrame);
        PutDrawBuffer(pgDblBuff, !oddFrame, 1, 0);
        SetDispBuffer(pgDblBuff);

        sceGsSyncPath(0, 0);
        sceGsSyncV(0);

        oddFrame = 1 - oddFrame;
        PutDispBuffer(pgDblBuff, oddFrame);
        PutDrawBuffer(pgDblBuff, !oddFrame, 1, 0);
        SetDispBuffer(pgDblBuff);

        sceGsSyncPath(0, 0);
        oddFrame = 1 - sceGsSyncV(0);

        LoadingScreenCallbackHID = AddIntcHandler(INTC_VBLANK_S, LoadingScreenUpdateCallback, -1);
        if (LoadingScreenCallbackHID != -1)
        {
            EnableIntc(INTC_VBLANK_S);
        }
    }
}

/*
================
tgtSetLowerBonset

Chooses between the two versions of an object's model: with value set, the one with fewer bones, whose hands and head are stiff
================
*/
void tgtSetLowerBonset(tgt_Object_Type *object_p, int value)
{
    if (value)
    {
        model_info[object_p->object_number].model2_f = 1;
    }
    else
    {
        model_info[object_p->object_number].model2_f = 0;
    }
}

/*
================
RemoveLoadingScreenUpdate

Ends the loading screen, with its sprite and the function that the vertical blank calls for it
================
*/
void RemoveLoadingScreenUpdate()
{
    if (gsLoadingScreen_p)
    {
        DisableIntc(INTC_VBLANK_S);
        RemoveIntcHandler(INTC_VBLANK_S, LoadingScreenCallbackHID);

        if (gsLoadingScreen_p->spr_info)
        {
            tgtRemove_Sprite(gsLoadingScreen_p->spr_info);
        }

        gsLoadingScreen_p->header.free = 1;
        gsLoadingScreen_p->hidden_f = 1;
        gsLoadingScreen_p = NULL;
    }
}

/*
================
AddVIF1Callback

Lets func be called at every interrupt of the interface to vector unit 1
================
*/
void AddVIF1Callback(int (*func)(int))
{
    if (AddIntcHandler(INTC_VIF1, func, -1) < 0)
    {
        printf("ERROR: Adding Interrupt Handler! line:(%d), file:(%s)\n", 12964, __FILE__);
        exit(0);
    }
    EnableIntc(INTC_VIF1);
}

/*
================
AddGSCallback

Lets func be called at the interrupts of the GS, and allows its SIGNAL
================
*/
void AddGSCallback(int (*func)(int))
{
    if (AddIntcHandler(INTC_GS, func, 0) < 0)
    {
        printf("ERROR: Adding Interrupt Handler! line:(%d), file:(%s)\n", 12988, __FILE__);
        exit(0);
    }
    GsPutIMR(GsGetIMR() & ~0x100);
    EnableIntc(INTC_GS);
}

/*
================
GS_Callback

Called when the GS comes to a signal in the packet: keeps the time that each part of the picture took. The signal's number says which part
================
*/
int GS_Callback(int arg)
{
    struct {
        tGS_CSR val2;
        uint top;
    } val3;

    do
    {
        GS_signal = *GS_SIGLBLID;
        switch (GS_signal)
        {
        case 0:
            GS_Time.character = tgtReadTimer();
            break;

        case 1:
            GS_Time.character_shadow = tgtReadTimer();
            break;

        case 2:
            GS_Time.background = tgtReadTimer();
            break;

        case 3:
            GS_Time.background_transparency = tgtReadTimer();
            break;

        case 4:
            GS_Time.end = tgtReadTimer();
            break;
        }

        // setting the bit of the signal clears it, and the next one can be there at once
        *GS_CSR = (*GS_CSR & ~0x30F) | 1;
        *(u_long *) &val3.val2 = *GS_CSR;
    }
    while (val3.val2.SIGNAL);

    *GS_CSR = (*GS_CSR & ~0x30F) | 1;
    ExitHandler();
    return 0;
}

/*
================
CrossProductVector
================
*/
void CrossProductVector(float *v0, float *v1, float *v2)
{
    pxMath_OuterProduct(v0, v1, v2);
}

/*
================
tgtIntersectLineLineXZ

Tells whether two lines cross, seen from above
================
*/
int tgtIntersectLineLineXZ(float *start1, float *end1, float *start2, float *end2)
{
    if (tgtSideOfLine2D(start1, start2, end2) == tgtSideOfLine2D(end1, start2, end2)
            || tgtSideOfLine2D(start2, start1, end1) == tgtSideOfLine2D(end2, start1, end1))
    {
        return 0;
    }
    return 1;
}

/*
================
tgtPoint2LineSquared

The distance of a point from a line, squared. The line goes on behind both of its ends
intersection: gets the place on the line that is nearest
================
*/
float tgtPoint2LineSquared(float *point, float *line_start, float *line_end, float *intersection)
{
    pxVec4f diff;
    pxVec4f tvec;
    pxVec4f line_vec;
    float line_length_squared;
    float offset;
    pxVec4f nearest_point_on_line;

    pxMath_InlineSubVector(line_vec, line_end, line_start);
    pxMath_InlineSubVector(diff, point, line_start);

    line_length_squared = pxMath_LengthSquaredVector(line_vec);
    if (line_length_squared < 1.0f)
    {
        return pxMath_LengthSquaredVector(diff);
    }

    offset = pxMath_DotProductVector(line_vec, diff) / line_length_squared;
    pxMath_InlineScaleVector(nearest_point_on_line, line_vec, offset);
    pxMath_InlineAddVector(intersection, line_start, nearest_point_on_line);
    intersection[3] = 1.0f;

    pxMath_InlineSubVector(tvec, diff, nearest_point_on_line);
    return pxMath_LengthSquaredVector(tvec);
}

/*
================
tgtPoint2LineLimitedSquared

Like tgtPoint2LineSquared, for a line that can end
flags: 1: the line doesn't go on in front of its start, 2: nor behind its end
outside_f: gets -1 when the nearest place would lie in front of the start, 1 when it would lie behind the end, else 0
================
*/
float tgtPoint2LineLimitedSquared(float *point, float *line_start, float *line_end, float *intersection, int flags, int *outside_f)
{
    pxVec4f diff;
    pxVec4f tvec;
    pxVec4f line_vec;
    float line_length_squared;
    float offset;
    pxVec4f nearest_point_on_line;

    *outside_f = 0;

    pxMath_InlineSubVector(line_vec, line_end, line_start);
    pxMath_InlineSubVector(diff, point, line_start);

    line_length_squared = pxMath_LengthSquaredVector(line_vec);
    if (line_length_squared < 1.0f)
    {
        return pxMath_LengthSquaredVector(diff);
    }

    offset = pxMath_DotProductVector(line_vec, diff) / line_length_squared;

    if (offset < 0.0f)
    {
        if (flags & 1)
        {
            offset = 0.0f;
        }
        *outside_f = -1;
    }
    if (offset > 1.0f)
    {
        if (flags & 2)
        {
            offset = 1.0f;
        }
        *outside_f = 1;
    }

    pxMath_InlineScaleVector(nearest_point_on_line, line_vec, offset);
    pxMath_InlineAddVector(intersection, line_start, nearest_point_on_line);
    intersection[3] = 1.0f;

    pxMath_InlineSubVector(tvec, point, intersection);
    return pxMath_LengthSquaredVector(tvec);
}

/*
================
tgtSideOfLine2D

On which side of a line a point lies, seen from above: 1 or -1
================
*/
int tgtSideOfLine2D(float *point, float *line_start, float *line_end)
{
    pxVec4f diff;
    pxVec4f line_vec;
    float temp;

    pxMath_InlineSubVector(line_vec, line_end, line_start);
    pxMath_InlineSubVector(diff, point, line_start);

    temp = line_vec[0];
    line_vec[0] = line_vec[2];
    line_vec[2] = -temp;

    if (pxMath_DotProductVector(line_vec, diff) < 0.0f)
    {
        return -1;
    }
    return 1;
}

/*
================
DisableAlphaWritePkt

From here on the packet of the frame leaves the alpha of the picture as it is
================
*/
void DisableAlphaWritePkt()
{
    unsigned long giftag2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), 0xEEE };

    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
    sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag2);

    if (oddFrame)
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(pgDblBuff->disp.dispfb.FBP, pgDblBuff->dispW / 64, pgDblBuff->dispPSM,
                    0xFF000000));
    }
    else
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(pgDblBuff->disp1.dispfb.FBP, pgDblBuff->dispW / 64, pgDblBuff->dispPSM,
                    0xFF000000));
    }

    sceVif1PkCloseGifTag(&vif_matrix_pkt);
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);
}

/*
================
EnableAlphaWritePkt

Ends what DisableAlphaWritePkt has begun
================
*/
void EnableAlphaWritePkt()
{
    unsigned long giftag2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };

    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
    sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftag2);

    if (oddFrame)
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(pgDblBuff->disp.dispfb.FBP, pgDblBuff->dispW / 64, pgDblBuff->dispPSM, 0));
    }
    else
    {
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(pgDblBuff->disp1.dispfb.FBP, pgDblBuff->dispW / 64, pgDblBuff->dispPSM,
                    0));
    }

    sceVif1PkCloseGifTag(&vif_matrix_pkt);
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);
}

/*
================
tgtGetTextureLoadPosition
================
*/
int tgtGetTextureLoadPosition()
{
    return g_pTextureManager->GetTextureMemory();
}
