// beamdraw.cpp -- draws the beams: straight ones that get thin at their start, and lightning

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

pxVec4f g_pfBeam[12] = {
    { -50.0f, 0.0f, 0.0f, 1.0f },
    { -50.0f, 50.0f, 0.0f, 1.0f },
    { 50.0f, 0.0f, 0.0f, 1.0f },
    { 50.0f, 50.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};
pxVec4f g_pfBeamUV[6] = {
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 0.5f, 1.0f, 1.0f },
    { 1.0f, 0.5f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }
};
pxVec4f g_pfBeamWork[6];

/*
================
CBeamDraw::Constructor
================
*/
void CBeamDraw::Constructor()
{
    m_Packet.buf = g_pPacketSpace;
}

/*
================
CBeamDraw::DrawAllBeams

Draws every beam that is in use. Each one gets its own piece of the packet: the settings of the GS, the beam, and the settings for what follows
================
*/
void CBeamDraw::DrawAllBeams()
{
    BEAM_OBJECT_DEF_t *pBeam;

    if (!g_nNumBeams)
    {
        return;
    }

    for (pBeam = (BEAM_OBJECT_DEF_t *) g_BeamArray.header.used; pBeam; pBeam = (BEAM_OBJECT_DEF_t *) pBeam->header.next)
    {
        sceVif1PkCnt(&vif_matrix_pkt, 0);
        sceVif1PkAlign(&vif_matrix_pkt, 2, 3);
        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        m_Packet.buf = (QWdata_t *) vif_matrix_pkt.pCurrent;
        m_Packet.size = 0;

        // no writing to the depth buffer, and the beam's colour is added to what is there
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
        m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEE;    // three times SCE_GIF_PACKED_AD
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ZBUF_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1);
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEST_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ALPHA_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);

        if (!(pBeam->beam.nFlags & 0x200))
        {
            RenderBeam(&pBeam->beam);
        }
        else
        {
            RenderLightningBeam(&pBeam->beam);
        }

        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GIF_PACKED_AD;
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ZBUF_1;
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0);

        ASSERT_M(m_Packet.size<EE_PACKET_MEMORY_SIZE, 190);

        m_Packet.size++;
        vif_matrix_pkt.pCurrent = (unsigned int *) &m_Packet.buf[m_Packet.size];
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);
    }
}

/*
================
CBeamDraw::RenderBeam

Draws a straight beam in pieces of 150 units. Each piece is a strip of four triangles: two rows of three points, the middle one on the beam
================
*/
void CBeamDraw::RenderBeam(beamdesc_t *pBeam)
{
    pxVec4f vecOrg;
    pxVec4f vecEnd;
    pxVec4f addIn;    // unused
    pxVec4f vecWork;
    pxVec4f beamDown;
    pxVec4f length;
    pxVec4f normalLength;
    pxVec4f normVel;    // unused
    pxVec4f camOrg;
    pxVec4f vecObserve;
    pxVec4f capLength;    // unused
    pxVec4f addSeg;
    pxVec4f vecChopOrg;
    pxVec4f vecChopEnd;
    pxVec4f vecTemp;
    sceGsPrim prim;
    texturecontainer_t *pTex;
    pxVec4f tex_info;
    pxVec4f vertex;    // unused
    int v01[4];    // unused
    int pnColor[4];    // unused
    int pnColor2[4];    // unused
    int transGeom[12][4];
    float transQ[12];
    int clipState;
    int nLastTag;
    bool bReject;
    float fLength;
    int nNumSegs;
    float matLocalScreen[4][4];
    pxVec4f *pUVs;
    int nCapSegs = 3;    // our name
    int nClipped = 0;    // our name
    int nVerts = 6;      // our name

    pUVs = g_pfBeamUV;

    pxMath_CopyVector(vecOrg, pBeam->pfStartLoc);
    pxMath_CopyVector(vecEnd, pBeam->pfEndLoc);

    pxMath_SubVector(length, vecEnd, vecOrg);
    fLength = pxMath_NormalizeLength(normalLength, length);
    if (fLength == 0.0f)
    {
        return;
    }

    camOrg[0] = G_Camera.x;
    camOrg[1] = G_Camera.y;
    camOrg[2] = G_Camera.z;
    camOrg[3] = 1.0f;

    // beamDown points across the beam and across the view, so that the camera always sees its whole width
    pxMath_SubVector(vecObserve, vecOrg, camOrg);
    pxMath_Normalize(vecObserve, vecObserve);
    pxMath_OuterProduct(beamDown, normalLength, vecObserve);
    pxMath_Normalize(beamDown, beamDown);
    pxMath_ScaleVector(beamDown, beamDown, -pBeam->fSize);

    vecOrg[3] = 1.0f;
    vecEnd[3] = 1.0f;

    pxMath_MulMatrix(matLocalScreen, grCamera.CameraView2Screen, grCamera.World2CameraView);
    if (pBeam->nFlags & 0x100)
    {
        // in front of everything else
        matLocalScreen[3][2] += 100000000.0f;
    }

    memset(&prim, 0, sizeof(prim));
    prim.PRIM = 4;    // a strip of triangles
    if (pBeam->nTexNum < 0)
    {
        prim.TME = 0;
    }
    else
    {
        prim.TME = 1;

        pTex = g_pTextureManager->GetTextureInfo(pBeam->nTexNum);

        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GIF_PACKED_AD;
        m_Packet.size++;
        m_Packet.buf[m_Packet.size].ul64[0] = pTex->tex0;
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEX0_1;
        m_Packet.size++;
    }
    prim.ABE = 1;
    prim.IIP = 1;

    if (fLength < 150.0f)
    {
        nNumSegs = 1;
    }
    else
    {
        nNumSegs = (int) ceilf(fLength / 150.0f);
    }
    sceVu0ScaleVectorXYZ(addSeg, normalLength, 150.0f);

    // a texture that moves along the beam
    if (pBeam->fScrollX || pBeam->fScrollY)
    {
        float fScrollX = pBeam->fScrollXAcc;
        float fScrollY = pBeam->fScrollYAcc;

        pUVs = g_pfBeamWork;
        for (int q = 0; q < 6; q++)
        {
            g_pfBeamWork[q][0] = fmodf(g_pfBeamUV[q][0] + fScrollX, pTex->nWidth);
            g_pfBeamWork[q][1] = fmodf(g_pfBeamUV[q][1] + fScrollY, pTex->nHeight);
            g_pfBeamWork[q][2] = g_pfBeamWork[q][3] = 1.0f;
        }
    }

    for (int h = 0; h < nNumSegs; h++)
    {
        if (h != nNumSegs - 1)
        {
            if (h)
            {
                pxMath_CopyVector(vecChopOrg, vecChopEnd);
            }
            else
            {
                pxMath_CopyVector(vecChopOrg, vecOrg);
            }
            pxMath_AddVector(vecChopEnd, vecChopOrg, addSeg);
        }
        else
        {
            // the last piece goes only as far as the beam
            pxMath_CopyVector(vecChopOrg, vecChopEnd);    // BUG: with only one piece vecChopEnd has no value yet
            pxMath_SubVector(vecTemp, vecEnd, vecChopEnd);
            pxMath_AddVector(vecChopEnd, vecChopOrg, vecTemp);
        }

        if (pBeam->nFlags & 0x20)
        {
            // the first pieces grow from nothing to the whole width
            if (h < nCapSegs)
            {
                float fDiv;
                float fDiv2;

                fDiv = (float) h / (float) nCapSegs;
                if (h == nCapSegs - 1)
                {
                    fDiv2 = 1.0f;
                }
                else
                {
                    fDiv2 = (float) (h + 1) / (float) nCapSegs;
                }
                fDiv2 *= fDiv2;
                fDiv2 *= fDiv2;

                fDiv *= fDiv;
                fDiv *= fDiv;

                pxMath_ScaleVector(vecWork, beamDown, -fDiv);
                pxMath_AddVector(g_pfBeam[0], vecChopOrg, vecWork);

                pxMath_ScaleVector(vecWork, beamDown, -fDiv2);
                pxMath_AddVector(g_pfBeam[1], vecChopEnd, vecWork);

                pxMath_CopyVector(g_pfBeam[2], vecChopOrg);
                pxMath_CopyVector(g_pfBeam[3], vecChopEnd);

                pxMath_ScaleVector(vecWork, beamDown, fDiv);
                pxMath_AddVector(g_pfBeam[4], vecChopOrg, vecWork);

                pxMath_ScaleVector(vecWork, beamDown, fDiv2);
                pxMath_AddVector(g_pfBeam[5], vecChopEnd, vecWork);
            }
            else
            {
                pxMath_ScaleVector(vecWork, beamDown, -1.0f);
                pxMath_AddVector(g_pfBeam[0], vecChopOrg, vecWork);

                pxMath_ScaleVector(vecWork, beamDown, -1.0f);
                pxMath_AddVector(g_pfBeam[1], vecChopEnd, vecWork);

                pxMath_CopyVector(g_pfBeam[2], vecChopOrg);
                pxMath_CopyVector(g_pfBeam[3], vecChopEnd);

                pxMath_ScaleVector(vecWork, beamDown, 1.0f);
                pxMath_AddVector(g_pfBeam[4], vecChopOrg, vecWork);

                pxMath_ScaleVector(vecWork, beamDown, 1.0f);
                pxMath_AddVector(g_pfBeam[5], vecChopEnd, vecWork);
            }
        }
        else
        {
            pxMath_ScaleVector(vecWork, beamDown, -1.0f);
            pxMath_AddVector(g_pfBeam[0], vecChopOrg, vecWork);

            pxMath_ScaleVector(vecWork, beamDown, -1.0f);
            pxMath_AddVector(g_pfBeam[1], vecChopEnd, vecWork);

            pxMath_CopyVector(g_pfBeam[2], vecChopOrg);
            pxMath_CopyVector(g_pfBeam[3], vecChopEnd);

            pxMath_ScaleVector(vecWork, beamDown, 1.0f);
            pxMath_AddVector(g_pfBeam[4], vecChopOrg, vecWork);

            pxMath_ScaleVector(vecWork, beamDown, 1.0f);
            pxMath_AddVector(g_pfBeam[5], vecChopEnd, vecWork);
        }

        // a piece with a point outside the screen isn't drawn at all
        bReject = false;
        for (int b = 0; b < nVerts; b++)
        {
            transQ[b] = RalphVu0RotTransPers(transGeom[b], matLocalScreen, g_pfBeam[b], 0);
            transGeom[b][3] = 0;

            clipState = RalphClip2D(g_bigminx, g_bigminy, g_bigmaxx, g_bigmaxy, transGeom[b]);
            if (transQ[b] <= 0.0f)
            {
                clipState |= 0x10;
            }

            if (clipState)
            {
                bReject = true;
                break;
            }
        }

        if (nClipped >= nVerts || bReject)
        {
            continue;
        }

        nLastTag = m_Packet.size;
        m_Packet.buf[nLastTag].ul64[0] = SCE_GIF_SET_TAG(6, 0, 1, *(u_long *) &prim, 0, 3);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ST | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZF2 << 8);

        for (int i = 0; i < 6; i++)
        {
            pxMath_ScaleVector(tex_info, pUVs[i], transQ[i]);
            m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) tex_info;

            // the middle of the beam has a colour of its own
            if (i == 2 || i == 3)
            {
                m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pBeam->pnColor;
            }
            else
            {
                m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pBeam->pnColor2;
            }

            m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) transGeom[i];
        }
    }
}

/*
================
CBeamDraw::RenderLightningBeam

Draws a beam like RenderBeam, but every piece ends beside the straight line and has another width, by chance and new in each frame
================
*/
void CBeamDraw::RenderLightningBeam(beamdesc_t *pBeam)
{
    float fVar;
    pxVec4f vecOrg;
    pxVec4f vecEnd;
    pxVec4f addIn;    // unused
    pxVec4f vecWork;
    pxVec4f beamDown;
    pxVec4f beamDownPrev;
    pxVec4f beamDownNext;
    pxVec4f length;
    pxVec4f normalLength;
    pxVec4f normVel;    // unused
    pxVec4f camOrg;
    pxVec4f vecObserve;
    pxVec4f capLength;    // unused
    pxVec4f addSeg;
    pxVec4f vecChopOrg;
    pxVec4f vecChopEnd;
    pxVec4f vecLineOrg;
    pxVec4f vecTemp;
    sceGsPrim prim;
    texturecontainer_t *pTex;
    pxVec4f vecJitterSeg;
    pxVec4f tex_info;
    pxVec4f vertex;    // unused
    int v01[4];    // unused
    int pnColor[4];    // unused
    int pnColor2[4];    // unused
    int transGeom[12][4];
    float transQ[12];
    int clipState;
    int nLastTag;
    bool bReject;
    float fLength;
    int nNumSegs;
    float matLocalScreen[4][4];
    pxVec4f *pUVs;
    short nAmplitude;    // our name
    int nClipped = 0;    // our name
    int nVerts = 6;    // our name

    pUVs = g_pfBeamUV;

    pxMath_CopyVector(vecOrg, pBeam->pfStartLoc);
    pxMath_CopyVector(vecEnd, pBeam->pfEndLoc);

    pxMath_SubVector(length, vecEnd, vecOrg);
    fLength = pxMath_NormalizeLength(normalLength, length);
    if (fLength == 0.0f)
    {
        return;
    }

    camOrg[0] = G_Camera.x;
    camOrg[1] = G_Camera.y;
    camOrg[2] = G_Camera.z;
    camOrg[3] = 1.0f;

    // beamDown points across the beam and across the view, so that the camera always sees its whole width
    pxMath_SubVector(vecObserve, vecOrg, camOrg);
    pxMath_Normalize(vecObserve, vecObserve);
    pxMath_OuterProduct(beamDown, normalLength, vecObserve);
    pxMath_Normalize(beamDown, beamDown);

    vecOrg[3] = 1.0f;
    vecEnd[3] = 1.0f;
    vecJitterSeg[3] = 0.0f;

    pxMath_MulMatrix(matLocalScreen, grCamera.CameraView2Screen, grCamera.World2CameraView);
    if (pBeam->nFlags & 0x100)
    {
        // in front of everything else
        matLocalScreen[3][2] += 10000000.0f;
    }

    memset(&prim, 0, sizeof(prim));
    prim.PRIM = 4;    // a strip of triangles
    if (pBeam->nTexNum < 0)
    {
        prim.TME = 0;
    }
    else
    {
        prim.TME = 1;

        pTex = g_pTextureManager->GetTextureInfo(pBeam->nTexNum);

        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GIF_PACKED_AD;
        m_Packet.size++;
        m_Packet.buf[m_Packet.size].ul64[0] = pTex->tex0;
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEX0_1;
        m_Packet.size++;
    }
    prim.ABE = 1;
    prim.IIP = 1;

    if (fLength < 150.0f)
    {
        nNumSegs = 1;
    }
    else
    {
        nNumSegs = (int) ceilf(fLength / 150.0f);
    }
    sceVu0ScaleVectorXYZ(addSeg, normalLength, 150.0f);

    // a texture that moves along the beam
    if (pBeam->fScrollX || pBeam->fScrollY)
    {
        float fScrollX = pBeam->fScrollXAcc;
        float fScrollY = pBeam->fScrollYAcc;

        pUVs = g_pfBeamWork;
        for (int q = 0; q < 6; q++)
        {
            g_pfBeamWork[q][0] = fmodf(g_pfBeamUV[q][0] + fScrollX, pTex->nWidth);
            g_pfBeamWork[q][1] = fmodf(g_pfBeamUV[q][1] + fScrollY, pTex->nHeight);
            g_pfBeamWork[q][2] = g_pfBeamWork[q][3] = 1.0f;
        }
    }

    pxMath_CopyVector(vecLineOrg, vecOrg);

    for (int h = 0; h < nNumSegs; h++)
    {
        if (h != nNumSegs - 1)
        {
            if (pBeam->nFlags & 0x400)
            {
                // each piece starts from the end of the last one, wherever that is
                if (h)
                {
                    pxMath_CopyVector(vecChopOrg, vecChopEnd);
                }
                else
                {
                    pxMath_CopyVector(vecChopOrg, vecOrg);
                }

                for (int h = 0; h < 3; h++)
                {
                    vecJitterSeg[h] = addSeg[h] + (pBeam->pnAmplitude[h] + 1 - rand_pete() % (pBeam->pnAmplitude[h] * 2 + 1));
                }
                pxMath_AddVector(vecChopEnd, vecChopOrg, vecJitterSeg);
            }
            else
            {
                // the ends of the pieces lie around the straight line, vecLineOrg goes along it
                if (h)
                {
                    pxMath_CopyVector(vecChopOrg, vecChopEnd);
                }
                else
                {
                    pxMath_CopyVector(vecChopOrg, vecOrg);
                }

                if (h == 0 || h == nNumSegs - 1)
                {
                    for (int h = 0; h < 3; h++)
                    {
                        nAmplitude = (short) (pBeam->pnAmplitude[h] * 0.1f + 1.0f);
                        vecChopEnd[h] = vecLineOrg[h] + (nAmplitude - rand_pete() % (nAmplitude * 2));
                    }
                }
                else
                {
                    for (int h = 0; h < 3; h++)
                    {
                        vecChopEnd[h] = vecLineOrg[h] + (pBeam->pnAmplitude[h] + 1 - rand_pete() % ((pBeam->pnAmplitude[h] + 1) * 2));
                    }
                }
                pxMath_AddVector(vecLineOrg, vecLineOrg, addSeg);
            }
        }
        else
        {
            pxMath_CopyVector(vecChopOrg, vecChopEnd);    // BUG: with only one piece vecChopEnd has no value yet
            pxMath_SubVector(vecTemp, vecChopEnd, vecEnd);    // BUG: the wrong way round, so the last piece leads away from the end
            pxMath_AddVector(vecChopEnd, vecChopOrg, vecTemp);
        }

        // the width at the start of a piece is the one at the end of the piece before
        if (h)
        {
            pxMath_CopyVector(beamDownPrev, beamDownNext);
        }
        else
        {
            pxMath_ScaleVector(beamDownPrev, beamDown, -(pBeam->fSize * 0.1f));
        }

        fVar = (rand() % 9) * 0.1f + 0.1f;
        pxMath_ScaleVector(beamDownNext, beamDown, -(pBeam->fSize * fVar));

        pxMath_ScaleVector(vecWork, beamDownPrev, -1.0f);
        pxMath_AddVector(g_pfBeam[0], vecChopOrg, vecWork);
        g_pfBeam[0][3] = 1.0f;

        pxMath_ScaleVector(vecWork, beamDownNext, -1.0f);
        pxMath_AddVector(g_pfBeam[1], vecChopEnd, vecWork);
        g_pfBeam[1][3] = 1.0f;

        pxMath_CopyVector(g_pfBeam[2], vecChopOrg);
        g_pfBeam[2][3] = 1.0f;

        pxMath_CopyVector(g_pfBeam[3], vecChopEnd);
        g_pfBeam[3][3] = 1.0f;

        pxMath_ScaleVector(vecWork, beamDownPrev, 1.0f);
        pxMath_AddVector(g_pfBeam[4], vecChopOrg, vecWork);
        g_pfBeam[4][3] = 1.0f;

        pxMath_ScaleVector(vecWork, beamDownNext, 1.0f);
        pxMath_AddVector(g_pfBeam[5], vecChopEnd, vecWork);
        g_pfBeam[5][3] = 1.0f;

        // a piece with a point outside the screen isn't drawn at all
        bReject = false;
        for (int b = 0; b < nVerts; b++)
        {
            transQ[b] = RalphVu0RotTransPers(transGeom[b], matLocalScreen, g_pfBeam[b], 0);
            transGeom[b][3] = 0;

            clipState = RalphClip2D(g_bigminx, g_bigminy, g_bigmaxx, g_bigmaxy, transGeom[b]);
            if (transQ[b] <= 0.0f)
            {
                clipState |= 0x10;
            }

            if (clipState)
            {
                bReject = true;
                break;
            }
        }

        if (nClipped >= nVerts || bReject)
        {
            continue;
        }

        nLastTag = m_Packet.size;
        m_Packet.buf[nLastTag].ul64[0] = SCE_GIF_SET_TAG(6, 0, 1, *(u_long *) &prim, 0, 3);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ST | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZF2 << 8);

        for (int i = 0; i < 6; i++)
        {
            pxMath_ScaleVector(tex_info, pUVs[i], transQ[i]);
            m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) tex_info;

            // the middle of the beam has a colour of its own
            if (i == 2 || i == 3)
            {
                m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pBeam->pnColor;
            }
            else
            {
                m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pBeam->pnColor2;
            }

            m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) transGeom[i];
        }
    }
}

/*
================
CBeamDraw::Initialize

Ends all beams
================
*/
void CBeamDraw::Initialize()
{
    Array_ScanMembers(&g_BeamArray, 1);
    m_Packet.buf = g_pPacketSpace;
}
