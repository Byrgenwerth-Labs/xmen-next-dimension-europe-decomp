// particlesystem.cpp -- the particles: makes them, moves them, and draws them as flat pictures that face the camera

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../character/Edge.h"
#include "../path3.h"
#include "../../Maths/ps2math.h"
#include "../ps2Timer.h"

struct {
    int c0;                                         // 0x0
    int c1;                                         // 0x4
    int c2;                                         // 0x8
    int c3;                                         // 0xC
    int c4;                                         // 0x10
    int c5;                                         // 0x14
    int c6;                                         // 0x18
    int c7;                                         // 0x1C
    int ct;                                         // 0x20
    int dcache;                                     // 0x24
    int dcache2;                                    // 0x28
} cycles;
int g_bigminx = 24768;
int g_bigmaxx = 40768;
int g_bigminy = 29568;
int g_bigmaxy = 35968;
pxVec4f g_pfQuad[4] = {
    { 0.0f, 0.0f, 50.0f, 1.0f },
    { 0.0f, 50.0f, 50.0f, 1.0f },
    { 50.0f, 0.0f, 50.0f, 1.0f },
    { 50.0f, 50.0f, 50.0f, 1.0f }
};
pxVec4f g_pfScratchQuad[4] = {
    { 0.0f, 0.0f, 50.0f, 1.0f },
    { 0.0f, 50.0f, 50.0f, 1.0f },
    { 50.0f, 0.0f, 50.0f, 1.0f },
    { 50.0f, 50.0f, 50.0f, 1.0f }
};
pxVec4f g_pfSpark[4] = {
    { -50.0f, 0.0f, 0.0f, 1.0f },
    { -50.0f, 50.0f, 0.0f, 1.0f },
    { 50.0f, 0.0f, 0.0f, 1.0f },
    { 50.0f, 50.0f, 0.0f, 1.0f }
};
pxVec4f g_pfRain[4] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 150.0f, 0.0f, 1.0f },
    { 50.0f, 0.0f, 0.0f, 1.0f },
    { 50.0f, 150.0f, 0.0f, 1.0f }
};
pxVec4f g_pfQuadUV[16] = {
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f }
};
pxVec4f g_pfSpriteUV[8] = {
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f }
};
pxVec4f g_pfTempUV[4] = {
    { 0.0f, 0.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f }
};
pxVec4f g_pfGravity = { 0.0f, 0.3f, 0.0f, 1.0f };
pxVec4f g_pfWind = { 0.2f, 0.0f, 0.0f, 1.0f };
pxVec4f g_pfQuadUVRotated[64];
static const unsigned long sprite_gif[2] __attribute__((aligned(16))) = {
    SCE_GIF_SET_TAG(2, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 0, 0), 0, 3), SCE_GS_ST | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZF2 << 8)
};
static const unsigned long strip_gif[2] __attribute__((aligned(16))) = {
    SCE_GIF_SET_TAG(4, 0, 1, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 0, 0), 0, 3), SCE_GS_ST | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZF2 << 8)
};

/*
================
particle_cmp

For qsort: orders particles by their generator, so that those with the same texture stand together
================
*/
int particle_cmp(const void *arg1, const void *arg2)
{
    PARTICLE_DEF_t *pObject1 = *(PARTICLE_DEF_t **) arg1;
    PARTICLE_DEF_t *pObject2 = *(PARTICLE_DEF_t **) arg2;

    if (pObject1->particle.pGen < pObject2->particle.pGen)
    {
        return -1;
    }
    return pObject1->particle.pGen > pObject2->particle.pGen;
}

/*
================
RalphClip2D

On which sides of a rectangle a point lies outside: 1 left, 2 right, 4 above, 8 below, 0 when it lies inside
================
*/
int RalphClip2D(int minx, int miny, int maxx, int maxy, int *screenVert)
{
    int clipReturn = 0;

    if (screenVert[0] <= minx)
    {
        clipReturn |= 1;
    }
    if (screenVert[0] >= maxx)
    {
        clipReturn |= 2;
    }
    if (screenVert[1] <= miny)
    {
        clipReturn |= 4;
    }
    if (screenVert[1] >= maxy)
    {
        clipReturn |= 8;
    }
    return clipReturn;
}

/*
================
Particle_Destructor

The array of particles calls it for each one that ends: its generator has one less
================
*/
void Particle_Destructor(void *pData)
{
    PARTICLE_DEF_t *pPart = (PARTICLE_DEF_t *) pData;    // our name

    if (pPart->particle.pGen)
    {
        pPart->particle.pGen->m_nNumParticles--;
    }
}

/*
================
CParticleSystem::CParticleSystem
================
*/
CParticleSystem::CParticleSystem()
{
    Constructor();
}

/*
================
CParticleSystem::Constructor

Makes the arrays of particles and generators, and the table of texture places turned in 16 steps
================
*/
void CParticleSystem::Constructor()
{
    unsigned int LookupIndex;
    unsigned int CoordIndex;

    Array_Initialise(&m_ManagedParticles, 1024, sizeof(PARTICLE_DEF_t), 4, Particle_Destructor);
    Array_Initialise(&g_ManagedGens, 128, sizeof(GENERATOR_DEF_t), 4, NULL);

    m_nNumActive = 0;
    m_Packet.buf = g_pPacketSpace;

    for (LookupIndex = 0; LookupIndex < 16; LookupIndex++)
    {
        for (CoordIndex = 0; CoordIndex < 4; CoordIndex++)
        {
            g_pfQuadUVRotated[LookupIndex * 4 + CoordIndex][3] = g_pfQuadUVRotated[LookupIndex * 4 + CoordIndex][2] = 1.0f;
            PS2Math_RotateUV(LookupIndex * 360.0f / 16.0f, g_pfQuadUV[CoordIndex], g_pfQuadUVRotated[LookupIndex * 4 + CoordIndex]);
        }
    }
}

int gTest_partciles_on = 1;

/*
================
CParticleSystem::Initialize

Ends all particles. flag: with 1 all generators as well, otherwise only those that don't belong to the arena
================
*/
void CParticleSystem::Initialize(int flag)
{
    Array_ScanMembers(&m_ManagedParticles, 1);

    if (flag == 1)
    {
        Array_ScanMembers(&g_ManagedGens, 1);
    }
    else
    {
        GENERATOR_DEF_t *pGen;

        pGen = (GENERATOR_DEF_t *) Array_GetFirstUsedElement(&g_ManagedGens);
        while (pGen)
        {
            if (!pGen->generator.m_bArenaParticle)
            {
                pGen->header.free = 1;
            }
            pGen = (GENERATOR_DEF_t *) Array_GetNextUsedElement(&g_ManagedGens);
        }
    }

    m_nNumActive = 0;
    m_Packet.buf = g_pPacketSpace;
}

/*
================
CParticleSystem::AddNewParticles

Lets all generators make their new particles, but for the hidden ones. One that has stopped ends together with its last particle
================
*/
void CParticleSystem::AddNewParticles()
{
    PARTICLE_DEF_t *pPart;
    GENERATOR_DEF_t *pGens;

    if (!gTest_partciles_on)
    {
        return;
    }

    if (m_nNumActive >= 1024)
    {
        return;
    }

    pGens = (GENERATOR_DEF_t *) g_ManagedGens.header.used;
    while (pGens)
    {
        if (pGens->generator.m_bHidden == true)
        {
            pGens = (GENERATOR_DEF_t *) pGens->header.next;
            continue;
        }

        if (pGens->generator.m_bStopEmitting)
        {
            if (pGens->generator.m_nActiveParticles == 0)
            {
                pGens->header.free = 1;
            }
        }
        else
        {
            pGens->generator.Update();
            if (!(pGens->generator.m_nEffectsFlags & 0x200000))
            {
                if (pGens->generator.IsReadyToEmit())
                {
                    int i;

                    for (i = 0; i <= pGens->generator.m_nMultiple; i++)
                    {
                        pPart = (PARTICLE_DEF_t *) Array_GetNewMember(&m_ManagedParticles, 3, NULL, 1);
                        if (pPart)
                        {
                            pGens->generator.ParticleAdded();
                            pGens->generator.CreateParticle(&pPart->particle, i);
                        }
                    }
                }
            }
        }
        pGens = (GENERATOR_DEF_t *) pGens->header.next;
    }
}

/*
================
CParticleSystem::AddOrphanParticles

Makes particles without a generator of their own, by a description, a place and a direction
================
*/
void CParticleSystem::AddOrphanParticles(PARTICLECOMMAND_t *pCommand, float *vecOrg, float *vecDir)
{
    int nNum;
    PARTICLE_DEF_t *pPart;

    if (!pCommand)
    {
        return;
    }

    m_SpotGen.Initialize(pCommand);
    m_SpotGen.SetOrigin(vecOrg);
    m_SpotGen.SetDir(vecDir);

    if (m_SpotGen.m_nMultiple)
    {
        nNum = m_SpotGen.m_nMultiple;
    }
    else
    {
        nNum = 1;
    }

    for (int i = 0; i <= nNum; i++)
    {
        pPart = (PARTICLE_DEF_t *) Array_GetNewMember(&m_ManagedParticles, 3, NULL, 1);
        if (pPart)
        {
            m_SpotGen.ParticleAdded();
            m_SpotGen.CreateParticle(&pPart->particle, i);
        }
    }
}

/*
================
CParticleSystem::UpdateActiveParticles

Moves all particles, ends those whose time is over, and puts the others in order for drawing
================
*/
void CParticleSystem::UpdateActiveParticles()
{
    float fLerp;
    PARTICLE_DEF_t *pPart;

    m_nNumActive = 0;

    for (pPart = (PARTICLE_DEF_t *) m_ManagedParticles.header.used; pPart; pPart = (PARTICLE_DEF_t *) pPart->header.next)
    {
        // how much of its life is over, from 0 to 1
        fLerp = ((int) loop - pPart->particle.fTimestamp) / pPart->particle.fLifetime;
        if (fLerp >= 1.0f)
        {
            pPart->particle.pGen->ParticleReleased();
            pPart->header.free = 1;
        }
        else
        {
            UpdateParticle(&pPart->particle, fLerp);

            m_pPartRefs[m_nNumActive] = pPart;
            m_nNumActive++;
        }
    }

    qsort(m_pPartRefs, m_nNumActive, sizeof(PARTICLE_DEF_t *), particle_cmp);
}

/*
================
CParticleSystem::ModifySparkGeometry

Sets the corners of a spark, a long particle that lies along its way: g_pfSpark, from the particle's middle
================
*/
void CParticleSystem::ModifySparkGeometry(particledesc_t *pParticle)
{
    pxVec4f addIn;
    pxVec4f vecWork;
    pxVec4f sparkDown;
    pxVec4f length;
    pxVec4f startPoint;
    pxVec4f normVel;
    pxVec4f vecOrg;

    // vecOrg isn't used any further
    pxMath_CopyVector(vecOrg, pParticle->pfOrigin);
    if (pParticle->pGen)
    {
        pxMath_AddVector(vecOrg, vecOrg, pParticle->pGen->m_pfLocation);
    }

    pxMath_SubVector(startPoint, pParticle->pfOrigin, pParticle->pfVel);
    pxMath_SubVector(length, startPoint, pParticle->pfOrigin);

    // length points along the way, sparkDown across it and across the direction of the camera
    pxMath_Normalize(length, length);
    pxMath_Normalize(normVel, pParticle->pfVel);
    pxMath_OuterProduct(sparkDown, normVel, grCamera.vfwd);

    pxMath_ScaleVector(sparkDown, sparkDown, pParticle->fEndSize);
    pxMath_ScaleVector(length, length, pParticle->fSize);

    pxMath_ScaleVector(addIn, sparkDown, -1.0f);
    pxMath_ScaleVector(vecWork, length, -1.0f);
    pxMath_AddVector(addIn, addIn, vecWork);
    pxMath_ScaleVector(g_pfSpark[0], addIn, 1.0f);
    g_pfSpark[0][3] = 1.0f;

    pxMath_ScaleVector(vecWork, length, -1.0f);
    pxMath_AddVector(addIn, sparkDown, vecWork);
    pxMath_ScaleVector(g_pfSpark[1], addIn, 1.0f);
    g_pfSpark[1][3] = 1.0f;

    pxMath_ScaleVector(vecWork, length, pParticle->fSize);
    pxMath_ScaleVector(addIn, sparkDown, -1.0f);
    pxMath_AddVector(addIn, vecWork, length);    // BUG: this drops -sparkDown, so the corner lies on the middle line
    pxMath_ScaleVector(g_pfSpark[2], addIn, 1.0f);
    g_pfSpark[2][3] = 1.0f;

    pxMath_ScaleVector(vecWork, length, pParticle->fSize);
    pxMath_AddVector(addIn, sparkDown, vecWork);
    pxMath_ScaleVector(g_pfSpark[3], addIn, 1.0f);
    g_pfSpark[3][3] = 1.0f;
}

/*
================
tgtCopy_U_long128
================
*/
void tgtCopy_U_long128(u_long128 *long1, u_long128 *long2)
{
    *long1 = *long2;
}

/*
================
OutsideGuardBand    // our name

Tells whether a place on the screen, in sixteenths of a pixel, is so far outside the picture that the GS can't draw to it
================
*/
inline bool OutsideGuardBand(int *pPoint)
{
    if (pPoint[0] <= 16000)
    {
        return true;
    }
    if (pPoint[0] >= 49520)
    {
        return true;
    }
    if (pPoint[1] <= 16000)
    {
        return true;
    }
    if (pPoint[1] >= 49520)
    {
        return true;
    }
    return false;
}

/*
================
LoadScreenMatrix    // our name

Loads a matrix into the registers vf24 to vf27 of vector unit 0, where ProjectQuad uses it
================
*/
inline void LoadScreenMatrix(float (*m0)[4])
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
LoadQuad    // our name

Loads the four corners of a picture into the registers vf16 to vf19 of vector unit 0
================
*/
inline void LoadQuad(pxVec4f *pQuad)
{
    __asm__ __volatile__(
        "lqc2         vf16, 0x0(%0)\n"
        "lqc2         vf17, 0x10(%0)\n"
        "lqc2         vf18, 0x20(%0)\n"
        "lqc2         vf19, 0x30(%0)\n"
        : : "r"(pQuad));
}

/*
================
ScaleQuad    // our name

vf20 to vf23 = the corners that LoadQuad loaded * t
================
*/
inline void ScaleQuad(float t)
{
    __asm__ __volatile__(
        "mfc1         $8, %0\n"
        "qmtc2        $8, vf5\n"
        "vmulx.xyz    vf20, vf16, vf5x\n"
        "vmulx.xyz    vf21, vf17, vf5x\n"
        "vmulx.xyz    vf22, vf18, vf5x\n"
        "vmulx.xyz    vf23, vf19, vf5x\n"
        : : "f"(t) : "$8");
}

/*
================
MoveQuad    // our name

Adds a vector to the corners in vf20 to vf23
================
*/
inline void MoveQuad(float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf5, 0x0(%0)\n"
        "vadd.xyz     vf20, vf20, vf5\n"
        "vadd.xyz     vf21, vf21, vf5\n"
        "vadd.xyz     vf22, vf22, vf5\n"
        "vadd.xyz     vf23, vf23, vf5\n"
        : : "r"(v2));
}

/*
================
ProjectQuad    // our name

Brings the first and the last corner to the screen with the matrix that LoadScreenMatrix loaded. Returns 1 / w of the first, not above 0 behind the
camera
================
*/
inline float ProjectQuad(int (*pDest)[4])
{
    float retarray[4];

    __asm__ __volatile__(
        "vmulax.xyzw  ACC, vf24, vf20x\n"
        "vmadday.xyzw ACC, vf25, vf20y\n"
        "vmaddaz.xyzw ACC, vf26, vf20z\n"
        "vmaddw.xyzw  vf9, vf27, vf0w\n"
        "vdiv         Q, vf0w, vf9w\n"
        "vmulax.xyzw  ACC, vf24, vf23x\n"
        "vmadday.xyzw ACC, vf25, vf23y\n"
        "vmaddaz.xyzw ACC, vf26, vf23z\n"
        "vmaddw.xyzw  vf12, vf27, vf0w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vftoi4.xyzw  vf10, vf9\n"
        "vmulq.w      vf11, vf0, Q\n"
        "vdiv         Q, vf0w, vf12w\n"
        "sqc2         vf11, 0x0(%1)\n"
        "sqc2         vf10, 0x0(%0)\n"
        "vwaitq\n"
        "vmulq.xyz    vf12, vf12, Q\n"
        "vftoi4.xyzw  vf13, vf12\n"
        "sqc2         vf13, 0x10(%0)\n"
        : : "r"(pDest), "r"(retarray));

    return retarray[3];
}

/*
================
CParticleSystem::MakePacketBlock

Builds the packet that draws all active particles: as sprites when only the size and the place matter, for which vector unit 0 works out two corners
at once, or as strips of two triangles when they are turned or are sparks. Returns false when there are none
================
*/
bool CParticleSystem::MakePacketBlock(gifpacket_t *pPackets)
{
    int nFxFlags;
    particledesc_t *pParticle;
    QWdata_t *packet_p;
    int nNumPoints;
    bool bReject;
    CParticleGenerator *pCurGen;
    texturecontainer_t *pTex;
    int kk;
    pxVec4f *pGeometry;
    pxVec4f *pUV;
    int nCurBlend;
    int nLastTex;
    int nLastBlend;
    CParticleGenerator *pLastGen;
    int xx;
    int nLastFxFlags;
    pxVec4f addIn;
    pxVec4f vecWork;
    int transGeom[4][4];
    float matLocalWorld[4][4];
    float matLocalScreen[4][4];
    QWdata_t *start_p;    // our name

    if (!m_nNumActive)
    {
        return false;
    }

    pGeometry = NULL;
    nLastTex = -1;
    nLastBlend = -1;
    pLastGen = (CParticleGenerator *) 0xFFFFFFFF;
    nLastFxFlags = -1;

    // the four corners of a picture that faces the camera
    pxMath_ScaleVector(addIn, grCamera.vup, -1.0f);
    pxMath_ScaleVector(vecWork, grCamera.vright, -1.0f);
    pxMath_AddVector(addIn, addIn, vecWork);
    pxMath_ScaleVector(g_pfQuad[0], addIn, 1.0f);
    g_pfQuad[0][3] = 1.0f;

    pxMath_ScaleVector(vecWork, grCamera.vright, -1.0f);
    pxMath_AddVector(addIn, grCamera.vup, vecWork);
    pxMath_ScaleVector(g_pfQuad[1], addIn, 1.0f);
    g_pfQuad[1][3] = 1.0f;

    pxMath_ScaleVector(addIn, grCamera.vup, -1.0f);
    pxMath_AddVector(addIn, addIn, grCamera.vright);
    pxMath_ScaleVector(g_pfQuad[2], addIn, 1.0f);
    g_pfQuad[2][3] = 1.0f;

    g_pfScratchQuad[0][3] = 1.0f;
    g_pfScratchQuad[1][3] = 1.0f;
    g_pfScratchQuad[2][3] = 1.0f;
    g_pfScratchQuad[3][3] = 1.0f;

    pxMath_AddVector(addIn, grCamera.vup, grCamera.vright);
    pxMath_ScaleVector(g_pfQuad[3], addIn, 1.0f);
    g_pfQuad[3][3] = 1.0f;

    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
    sceVif1PkAlign(&vif_matrix_pkt, 2, 3);
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
    start_p = packet_p = (QWdata_t *) vif_matrix_pkt.pCurrent;

    packet_p->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 4);
    packet_p->ul64[1] = 0xEEEE;    // four times SCE_GIF_PACKED_AD
    packet_p++;
    packet_p->ul64[1] = SCE_GS_TEXA;
    packet_p->ul64[0] = SCE_GS_SET_TEXA(0, 0, 128);
    packet_p++;
    packet_p->ul64[1] = SCE_GS_ZBUF_1;
    packet_p->ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1);
    packet_p++;
    packet_p->ul64[1] = SCE_GS_TEST_1;
    packet_p->ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
    packet_p++;
    packet_p->ul64[1] = SCE_GS_CLAMP_1;
    packet_p->ul64[0] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    packet_p++;

    pPackets->size = packet_p - start_p;
    m_nNumDrawn = 0;

    LoadQuad(g_pfQuad);

    for (kk = 0; kk < m_nNumActive; kk++)
    {
        cycles.c0 = ReadPC0();

        pParticle = &m_pPartRefs[kk]->particle;
        pCurGen = pParticle->pGen;
        nFxFlags = pParticle->nEffectFlags;

        cycles.c1 = ReadPC0();

        // particles of the same generator lie in the same place, so the matrix stays
        if (!pCurGen || pCurGen != pLastGen || nFxFlags != nLastFxFlags)
        {
            if (nFxFlags & 0x40000000)
            {
                if (pCurGen)
                {
                    pxMath_TransMatrix(matLocalWorld, g_matUnit, pCurGen->m_pfLocation);
                    pLastGen = pCurGen;
                }
                else
                {
                    pxMath_TransMatrix(matLocalWorld, g_matUnit, pParticle->pfOrigin);
                    pLastGen = (CParticleGenerator *) 0xFFFFFFFF;
                }
            }
            else
            {
                pxMath_CopyMatrix(matLocalWorld, g_matUnit);
            }

            pxMath_MulMatrix(matLocalScreen, grCamera.World2Screen, matLocalWorld);

            // brings them to the front or to the back, whatever their distance is
            if (nFxFlags & 0x10)
            {
                matLocalScreen[3][2] += 40000000.0f;
            }
            else if (nFxFlags & 0x2000)
            {
                matLocalScreen[3][2] -= 10000000.0f;
            }

            LoadScreenMatrix(matLocalScreen);
        }

        cycles.c2 = ReadPC0();

        if (nFxFlags & 0x80)
        {
            ModifySparkGeometry(pParticle);
            g_pfSpark[0][3] = 1.0f;
            g_pfSpark[1][3] = 1.0f;
            g_pfSpark[2][3] = 1.0f;
            g_pfSpark[3][3] = 1.0f;
            pGeometry = g_pfSpark;
            nNumPoints = 4;
        }
        else if (nFxFlags & 0x200)
        {
            nNumPoints = 4;
            pGeometry = g_pfScratchQuad;
        }
        else
        {
            nNumPoints = 2;
        }

        if (nNumPoints == 2)
        {
            cycles.c3 = ReadPC0();

            ScaleQuad(pParticle->fSize);
            if (pCurGen)
            {
                MoveQuad(pParticle->pfOrigin);
            }

            cycles.c3 = ReadPC0();

            if (ProjectQuad(transGeom) <= 0.0f || OutsideGuardBand(transGeom[0]) || OutsideGuardBand(transGeom[1]))
            {
                continue;
            }

            cycles.c4 = ReadPC0();

            pUV = g_pfSpriteUV;
        }
        else
        {
            if (!(nFxFlags & 0x80))
            {
                for (xx = 0; xx < 4; xx++)
                {
                    pxMath_InlineScaleVectorXYZ(pGeometry[xx], g_pfQuad[xx], pParticle->fSize);
                }
            }
            if (pCurGen)
            {
                for (xx = 0; xx < 4; xx++)
                {
                    pxMath_AddVector(pGeometry[xx], pGeometry[xx], pParticle->pfOrigin);
                    pGeometry[xx][3] = 1.0f;
                }
            }

            bReject = false;
            for (xx = 0; xx < nNumPoints; xx++)
            {
                if (RalphVu0RotTransPers(transGeom[xx], matLocalScreen, pGeometry[xx], 0) <= 0.0f)
                {
                    bReject = true;
                    break;
                }
                bReject = RalphClip2D(g_bigminx, g_bigminy, g_bigmaxx, g_bigmaxy, transGeom[xx]) != 0;
                if (bReject)
                {
                    break;
                }
            }
            if (bReject)
            {
                continue;
            }

            if (nFxFlags & 0x200)
            {
                pUV = g_pfTempUV;
                memcpy(g_pfTempUV, g_pfQuadUVRotated[((int) pParticle->fAngle & 0xF) * 4], nNumPoints * sizeof(pxVec4f));
            }
            else if (nFxFlags & 0x100)
            {
                pUV = &g_pfSpriteUV[(int) pParticle->fAngle];
            }
            else if (!(nFxFlags & 0x80))
            {
                pUV = g_pfSpriteUV;
            }
            else
            {
                pUV = g_pfQuadUV;
            }
        }

        if (pParticle->nTextureID != nLastTex || nFxFlags != nLastFxFlags)
        {
            if (nFxFlags & 0x400)
            {
                nCurBlend = 0;
            }
            else if (nFxFlags & 0x400000)
            {
                nCurBlend = 1;
            }
            else
            {
                nCurBlend = 2;
            }

            if (pParticle->nTextureID != nLastTex)
            {
                nLastTex = pParticle->nTextureID;

                pTex = g_pTextureManager->GetTextureInfo(pParticle->nTextureID + m_nStartTex);
                if (!pTex)
                {
                    pTex = g_pTextureManager->GetTextureInfo(0);
                }

                if (nCurBlend != nLastBlend)
                {
                    packet_p->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 2);
                    packet_p->ul64[1] = 0xEE;
                    packet_p++;

                    if (!(nFxFlags & 0x400400))
                    {
                        packet_p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
                    }
                    else if (nFxFlags & 0x400)
                    {
                        packet_p->ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
                    }
                    else if (nFxFlags & 0x400000)
                    {
                        packet_p->ul64[0] = SCE_GS_SET_ALPHA(2, 0, 0, 1, 128);
                    }
                    packet_p->ul64[1] = SCE_GS_ALPHA_1;
                    packet_p++;

                    packet_p->ul64[1] = SCE_GS_TEX0_1;
                    packet_p->ul64[0] = pTex->tex0;
                    packet_p++;
                    nLastBlend = nCurBlend;
                }
                else
                {
                    packet_p->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
                    packet_p->ul64[1] = SCE_GIF_PACKED_AD;
                    packet_p++;
                    packet_p->ul64[1] = SCE_GS_TEX0_1;
                    packet_p->ul64[0] = pTex->tex0;
                    packet_p++;
                }
            }
            else if (nCurBlend != nLastBlend)
            {
                packet_p->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
                packet_p->ul64[1] = SCE_GIF_PACKED_AD;
                packet_p++;

                if (!(nFxFlags & 0x400400))
                {
                    packet_p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
                }
                else if (nFxFlags & 0x400)
                {
                    packet_p->ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
                }
                else if (nFxFlags & 0x400000)
                {
                    packet_p->ul64[0] = SCE_GS_SET_ALPHA(2, 0, 0, 1, 128);
                }
                packet_p->ul64[1] = SCE_GS_ALPHA_1;
                packet_p++;
                nLastBlend = nCurBlend;
            }
        }

        nLastFxFlags = nFxFlags;

        if (nNumPoints == 2)
        {
            tgtCopy_U_long128(&packet_p->ul128, (u_long128 *) sprite_gif);
            packet_p++;
        }
        else
        {
            tgtCopy_U_long128(&packet_p->ul128, (u_long128 *) strip_gif);
            packet_p++;
        }

        cycles.c5 = ReadPC0();

        for (xx = 0; xx < nNumPoints; xx++)
        {
            transGeom[xx][3] = 0;
            pxMath_InlineCopyVector(packet_p->fvect, pUV[xx]);
            packet_p++;
            pxMath_InlineCopyVector(packet_p->fvect, (float *) pParticle->pnColor);
            packet_p++;
            pxMath_InlineCopyVector(packet_p->fvect, (float *) transGeom[xx]);
            packet_p++;
        }

        cycles.c6 = ReadPC0();
        cycles.ct = ReadPC0();

        // how long each part took. BUG: nothing writes c7, dcache and dcache2 before
        cycles.ct -= cycles.c0;
        cycles.c7 -= cycles.c6;
        cycles.c6 -= cycles.c5;
        cycles.c5 -= cycles.c4;
        cycles.c4 -= cycles.c3;
        cycles.c3 -= cycles.c2;
        cycles.c2 -= cycles.c1;
        cycles.c1 -= cycles.c0;
        cycles.dcache2 -= cycles.dcache;

        m_nNumDrawn++;
    }

    packet_p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    packet_p->ul64[1] = 0xEE;
    packet_p++;
    packet_p->ul64[1] = SCE_GS_ZBUF_1;
    packet_p->ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0);
    packet_p++;
    packet_p->ul64[1] = SCE_GS_CLAMP_1;
    packet_p->ul64[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
    packet_p++;

    vif_matrix_pkt.pCurrent = (unsigned int *) packet_p;
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);

    return true;
}

/*
================
CParticleSystem::UpdateParticle

Moves one particle on by a frame, and works out its colour, size, angle and picture
fRealLerp: how much of its life is over, 0 to 1
================
*/
void CParticleSystem::UpdateParticle(particledesc_t *pParticle, float fRealLerp)
{
    unsigned int nFxFlags;
    float fBacklerp;
    float fLerp;

    nFxFlags = pParticle->nEffectFlags;

    if (nFxFlags & 0x8000)
    {
        // it stays as it was at first for a while, and only then begins to change
        if (!(fRealLerp >= pParticle->nLerpHold * 0.01f))
        {
            fLerp = 0.0f;
            fBacklerp = 1.0f;
            nFxFlags &= ~0x100045;
        }
        else
        {
            if (pParticle->fTimestamp2 == 0.0f)
            {
                pParticle->fTimestamp2 = (int) loop;
            }
            fLerp = ((int) loop - pParticle->fTimestamp2) / (pParticle->fLifetime - (pParticle->fTimestamp2 - pParticle->fTimestamp));
            fBacklerp = 1.0f - fLerp;
        }
    }
    else
    {
        fLerp = fRealLerp;
        fBacklerp = 1.0f - fLerp;
    }

    // from the first colour to the second
    if (nFxFlags & 1)
    {
        pParticle->pnColor[0] = (int) (pParticle->pnColor1[0] * fBacklerp + pParticle->pnColor2[0] * fLerp);
        pParticle->pnColor[1] = (int) (pParticle->pnColor1[1] * fBacklerp + pParticle->pnColor2[1] * fLerp);
        pParticle->pnColor[2] = (int) (pParticle->pnColor1[2] * fBacklerp + pParticle->pnColor2[2] * fLerp);

        if (!(nFxFlags & 0x10000))
        {
            pParticle->pnColor[3] = (int) (pParticle->pnColor1[3] * fBacklerp + pParticle->pnColor2[3] * fLerp);
        }
        else
        {
            // it appears bit by bit; when that is over, its life begins anew without this
            float fEaseLerp = fLerp * pParticle->nEaseIn;

            if (fEaseLerp >= 1.0f)
            {
                pParticle->fTimestamp = (int) loop;
                pParticle->fStartSize = pParticle->fStartSize * fBacklerp + pParticle->fEndSize * fLerp;
                pParticle->nEffectFlags &= ~0x10000;
                nFxFlags &= ~0x10000;
                pParticle->pnColor[3] = pParticle->pnColor1[3];
            }
            else
            {
                pParticle->pnColor[3] = (int) (pParticle->pnColor1[3] * fEaseLerp);
            }
        }
    }

    if (nFxFlags & 4)
    {
        pParticle->fSize = pParticle->fStartSize * fBacklerp + pParticle->fEndSize * fLerp;
    }

    // it falls, or rises
    if (nFxFlags & 0x20)
    {
        float fModify = pParticle->nWeight * 0.01f;

        for (int i = 0; i < 3; i++)
        {
            pParticle->pfVel[i] += g_pfGravity[i] * fModify;
        }
    }
    else if (nFxFlags & 0x4000)
    {
        float fModify = pParticle->nWeight * 0.01f;

        for (int i = 0; i < 3; i++)
        {
            pParticle->pfVel[i] -= g_pfGravity[i] * fModify;
        }
    }

    // it gets faster, or slower
    if (nFxFlags & 0x40)
    {
        pxMath_ScaleVector(pParticle->pfVel, pParticle->pfVel, pParticle->nWeight * 0.01f * fLerp + 1.0f);
    }
    else if (nFxFlags & 0x100000)
    {
        pxMath_ScaleVector(pParticle->pfVel, pParticle->pfVel, -fLerp * (pParticle->nWeight * 0.01f) + 1.0f);
    }

    if (nFxFlags & 0x800)
    {
        pxMath_InlineAddVectorXYZ(pParticle->pfVel, pParticle->pfVel, g_pfWind);
    }

    if (nFxFlags & 0x200)
    {
        pParticle->fAngle += pParticle->fRotationSpeed * 0.1f;
    }

    if (nFxFlags & 0x8000000)
    {
        float fAnimSpeed = pParticle->nAnimSpeed * 0.1f;
        int nCurFrame = (int) (pParticle->nStartFrame * (fBacklerp * fAnimSpeed) + pParticle->nEndFrame * (fLerp * fAnimSpeed));

        nCurFrame = nCurFrame % (pParticle->nEndFrame - pParticle->nStartFrame);
        pParticle->nTextureID = pParticle->nStartFrame + nCurFrame;
    }

    pxMath_InlineAddVectorXYZ(pParticle->pfOrigin, pParticle->pfOrigin, pParticle->pfVel);
}

/*
================
CParticleSystem::Render
================
*/
void CParticleSystem::Render()
{
    MakePacketBlock(&m_Packet);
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
