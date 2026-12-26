// trails.cpp -- draws the trails that trails_game.cpp has made behind limbs and weapons

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

TR_TRAIL *g_pTR_Trail[2];
gifpacket_t g_TR_Packet;
pxVec4f g_Trail_VertexBuffer[400];
pxVec4f g_Trail_ColorBuffer[400];
pxVec4f g_Trail_STBuffer[400];
bool g_bTrails_Init_f[2];

/*
================
tgtTR_Draw_Trails

Draws all trails of both fighters that are active and have enough points
================
*/
void tgtTR_Draw_Trails()
{
    int ii;
    int jj;

    if (!g_bTrails_Init_f[0])
    {
        return;
    }

    for (jj = 0; jj < 2; jj++)
    {
        for (ii = 0; ii < 12; ii++)
        {
            if (!g_pTR_Trail[jj][ii].Trail_Data.iActive_f)
            {
                continue;
            }

            if (!g_pTR_Trail[jj][ii].Trail_Data.iBuilt_f)
            {
                continue;
            }

            TR_Set_Trail(&g_pTR_Trail[jj][ii]);
        }
    }
}

/*
================
TR_Set_Trail

Builds the packet that draws one trail and sends it to the graphics chip
================
*/
void TR_Set_Trail(TR_TRAIL *pTrail)
{
    QWdata_t *pPacket;
    QWdata_t *pBase;    // our name

    WaitPipelineInactive();

    pBase = g_TR_Packet.buf = g_pPacketSpace;
    pPacket = pBase;

    pPacket->ul128 = 0;
    pPacket->ui32[0] = 0x7000000B;    // the DMA tag: the last one, 11 quadwords; the size is put in again below
    pPacket++;

    pPacket->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 6);
    pPacket->ul64[1] = 0xEEEEEE;    // six times SCE_GIF_PACKED_AD
    pPacket++;
    pPacket->ul64[1] = SCE_GS_TEXA;
    pPacket->ul64[0] = SCE_GS_SET_TEXA(0, 0, 128);
    pPacket++;
    pPacket->ul64[1] = SCE_GS_ZBUF_1;
    pPacket->ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1);    // the trail doesn't write depths
    pPacket++;
    pPacket->ul64[1] = SCE_GS_TEST_1;
    pPacket->ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
    pPacket++;

    pPacket->ul64[1] = SCE_GS_ALPHA_1;
    pPacket->ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
    pPacket++;

    pPacket->ul64[0] = g_pTextureManager->GetTextureInfo(pTrail->Trail_Data.iTex_Number + 2)->tex0;
    pPacket->ul64[1] = SCE_GS_TEX0_1;
    pPacket++;
    pPacket->ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    pPacket->ul64[1] = SCE_GS_TEST_1;
    pPacket++;

    g_TR_Packet.size = pPacket - pBase;

    pPacket += TR_Make_Packet(pTrail, pPacket);

    // depths are written again
    pPacket->ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    pPacket->ul64[1] = SCE_GIF_PACKED_AD;
    pPacket++;
    pPacket->ul64[1] = SCE_GS_ZBUF_1;
    pPacket->ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0);
    pPacket++;

    g_TR_Packet.size = pPacket - pBase - 1;

    g_TR_Packet.buf->ul128 = 0;
    g_TR_Packet.buf->ui32[0] = g_TR_Packet.size | 0x70000000;

    FlushCache(0);
    sceDmaSend(g_pDMAGIF, g_TR_Packet.buf);
}

/*
================
TR_Make_Packet

Writes the strip of triangles between the outer and the inner points of a trail, the newest points last. The trail gets shorter with each call once
iDecay_Delay is over. Returns the number of quadwords, 0 when nothing is left of it
================
*/
int TR_Make_Packet(TR_TRAIL *pTrail, QWdata_t *pPackets)
{
    int ii;
    int iCount;
    int iStart;
    int iIndex;
    int iLoop_Index;
    int iLoopped_f;
    float fCount_Frac;
    float fTail_Frac;
    float fTail_Frac_Back;
    float pfInner[3];
    float fStretch;
    float fStretch_Frac;
    float fFull_Stretch;
    float fStretch_Over;
    float fStretch_Final;
    float fStretch_Mod;
    sceGsPrim prim;
    QWdata_t *pBase;
    float matLocalScreen[4][4];
    pxVec4f vecScales = { -1.0f, 1.0f, 1.0f, 1.0f };    // unused

    iIndex = 0;
    iLoop_Index = 0;
    iLoopped_f = 0;

    pBase = pPackets;

    pxMath_CopyMatrix(matLocalScreen, grCamera.World2Screen);

    memset(&prim, 0, sizeof(prim));
    prim.PRIM = 4;    // a strip of triangles
    prim.ABE = 1;
    prim.IIP = 1;
    prim.TME = 1;

    iCount = pTrail->Trail_Data.iCount;
    iStart = pTrail->Trail_Data.iStart;

    if (pTrail->Trail_Data.iDecay_Delay == 0)
    {
        pTrail->Trail_Data.iDecay_Count += pTrail->Trail_Data.iDecay_Amount;
    }
    else
    {
        pTrail->Trail_Data.iDecay_Delay--;
    }

    iCount -= pTrail->Trail_Data.iDecay_Count;
    if (iCount <= 0)
    {
        pTrail->Trail_Data.iActive_f = 0;
        pTrail->Trail_Data.iDecay_Count = 0;
        return 0;
    }

    iStart += pTrail->Trail_Data.iDecay_Count;
    iStart %= 200;

    pPackets->ul64[0] = SCE_GIF_SET_TAG(iCount * 2, 0, 1, *(u_long *) &prim, 0, 3);
    pPackets->ul64[1] = SCE_GS_ST | SCE_GS_RGBAQ << 4 | SCE_GS_XYZF2 << 8;
    pPackets++;

    // how many points one length of the texture covers
    fStretch = pTrail->Trail_Data.iTex_Stretch;
    fStretch_Frac = iCount / 100.0f;
    fFull_Stretch = fStretch_Frac * 180.0f;
    fStretch = fFull_Stretch * (fStretch / 100.0f) + fStretch_Frac * 20.0f;
    if (fStretch < 1.0f)
    {
        fStretch = 1.0f;
    }

    fStretch_Over = 1.0f / fStretch;
    fCount_Frac = 1.0f / iCount;

    for (ii = 0; ii < iCount; ii++)
    {
        // the points stand in a ring: from its start again after the last one
        if (iLoop_Index < pTrail->Trail_Data.iCount - 1 && !iLoopped_f)
        {
            iLoop_Index = ii + iStart;
        }
        else
        {
            iLoop_Index = iIndex++;
            iLoopped_f = 1;
        }

        // the inner point moves towards the outer one at the tail
        fTail_Frac = ii * fCount_Frac;
        fTail_Frac_Back = 1.0f - fTail_Frac;
        pfInner[0] = pTrail->pInn[iLoop_Index].pfVerts[0] * fTail_Frac + pTrail->pOut[iLoop_Index].pfVerts[0] * fTail_Frac_Back;
        pfInner[1] = pTrail->pInn[iLoop_Index].pfVerts[1] * fTail_Frac + pTrail->pOut[iLoop_Index].pfVerts[1] * fTail_Frac_Back;
        pfInner[2] = pTrail->pInn[iLoop_Index].pfVerts[2] * fTail_Frac + pTrail->pOut[iLoop_Index].pfVerts[2] * fTail_Frac_Back;

        fStretch_Mod = ii % (int) fStretch;
        fStretch_Final = (fStretch_Mod + 1.0f) * fStretch_Over;
        if (fStretch_Final >= 1.0f)
        {
            fStretch_Final = fStretch_Mod * fStretch_Over;
        }

        g_Trail_VertexBuffer[ii * 2][0] = pfInner[0];
        g_Trail_VertexBuffer[ii * 2][1] = pfInner[1];
        g_Trail_VertexBuffer[ii * 2][2] = pfInner[2];
        g_Trail_VertexBuffer[ii * 2][3] = 1.0f;

        g_Trail_ColorBuffer[ii * 2][0] = pTrail->Trail_Data.iColor_Inn[0];
        g_Trail_ColorBuffer[ii * 2][1] = pTrail->Trail_Data.iColor_Inn[1];
        g_Trail_ColorBuffer[ii * 2][2] = pTrail->Trail_Data.iColor_Inn[2];
        g_Trail_ColorBuffer[ii * 2][3] = 128.0f;

        g_Trail_STBuffer[ii * 2][0] = 0.0f;
        g_Trail_STBuffer[ii * 2][1] = fStretch_Final;
        g_Trail_STBuffer[ii * 2][2] = 1.0f;
        g_Trail_STBuffer[ii * 2][3] = 1.0f;

        g_Trail_VertexBuffer[ii * 2 + 1][0] = pTrail->pOut[iLoop_Index].pfVerts[0];
        g_Trail_VertexBuffer[ii * 2 + 1][1] = pTrail->pOut[iLoop_Index].pfVerts[1];
        g_Trail_VertexBuffer[ii * 2 + 1][2] = pTrail->pOut[iLoop_Index].pfVerts[2];
        g_Trail_VertexBuffer[ii * 2 + 1][3] = 1.0f;

        g_Trail_ColorBuffer[ii * 2 + 1][0] = pTrail->Trail_Data.iColor_Out[0];
        g_Trail_ColorBuffer[ii * 2 + 1][1] = pTrail->Trail_Data.iColor_Out[1];
        g_Trail_ColorBuffer[ii * 2 + 1][2] = pTrail->Trail_Data.iColor_Out[2];
        g_Trail_ColorBuffer[ii * 2 + 1][3] = 128.0f;

        g_Trail_STBuffer[ii * 2 + 1][0] = 1.0f;
        g_Trail_STBuffer[ii * 2 + 1][1] = fStretch_Final;
        g_Trail_STBuffer[ii * 2 + 1][2] = 1.0f;
        g_Trail_STBuffer[ii * 2 + 1][3] = 1.0f;
    }

    RalphVu0RotTransPersNClipCol(&pPackets->ul128, matLocalScreen, g_Trail_VertexBuffer, g_Trail_STBuffer, g_Trail_ColorBuffer, iCount * 2);
    pPackets += iCount * 6;

    return ((int) pPackets - (int) pBase) / 16;
}

/*
================
TR_Init_Trails

Tells the renderer where a player's trails are. Only the first call for each player counts
================
*/
void TR_Init_Trails(TR_TRAIL *TR_Trail, int iPlayer)
{
    if (!g_bTrails_Init_f[iPlayer])
    {
        g_pTR_Trail[iPlayer] = TR_Trail;
        g_bTrails_Init_f[iPlayer] = true;
    }
}
