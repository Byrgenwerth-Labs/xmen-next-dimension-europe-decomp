// meshdraw.cpp -- the meshes: loads them from the model files, and draws them with the main processor

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../path3.h"
#include "../character/Edge.h"
#include "../../Maths/ps2math.h"

#define MAX_MESHES 64    // our name

struct { pxVec4f center_object_2048; pxVec4f center_object_texture; pxVec4f scale; } warp_info;
pxVec4f g_VertexBuffer[96];
pxVec4f g_NormalBuffer[96];
pxVec4f g_ColorBuffer[96];
pxVec4f g_STBuffer[96];
static int lrpx;
static int numverts;
static int numreject;
static int oldsize;
static int endsize;
static float fQ;
static float fBacklerp;
static texturecontainer_t *pTex;
static texturecontainer_t *pTex2;
static sceGsPrim prim;
static char *pStrip;
static MELitVertex *pVertices;
static MELitVertex *pLitVertex;
static MELitVertex *pLitVertexNext;
static pxVec4f pfOrigin;
static pxVec4f pfVertex;
static pxVec4f pfST;
static pxVec4f vecBacklerp;
static pxVec4f vecLerp;
static pxVec4f vecAngs;
static int piVertex[4];
static int pnColor[4];
static pxVec4f fColor;
static pxVec4f fLoc;
static pxVec4f pfBoxs[8];
float MmatLocalWorld[4][4];
float MmatLocalScreen[4][4];
static float matLight[4][4];
static float matLightColor[4][4];
static float matScale[4][4];
float MmatRot[4][4];
static float matRotSub[4][4];
static float matRotScale[4][4];
static float (*pMatComposed)[4][4];
static unsigned long tex0reg;
static bool bMultiTexture;
static int nLastPacket;
int g_RAMeshNum;

/*
================
CMeshManager::Constructor
================
*/
void CMeshManager::Constructor()
{
    m_nNumMeshes = 0;
    m_Packet.buf = g_pPacketSpace;

    m_pMeshes = (meshheader_t **) MEMORY_ALLOC(1, MAX_MESHES * sizeof(meshheader_t *), 150);
    memset(m_pMeshes, 0, MAX_MESHES * sizeof(meshheader_t *));
}

/*
================
CMeshManager::RenderAllMeshes

Draws nothing: RenderMesh does nothing without an object. The other function of this name draws the meshes
================
*/
void CMeshManager::RenderAllMeshes()
{
    RenderMesh(NULL, NULL, NULL);
}

/*
================
CMeshManager::AddMesh

Gives a mesh a free place in the list. Returns its number, or -1 when the list is full
================
*/
int CMeshManager::AddMesh(meshheader_t *pInfo)
{
    for (int i = 0; i < MAX_MESHES; i++)
    {
        if (!m_pMeshes[i])
        {
            m_nNumMeshes++;
            m_pMeshes[i] = pInfo;
            return i;
        }
    }
    return -1;
}

static meshheader_t *pMesh = NULL;

/*
================
tgtGet_Number_Of_MeshFrames

Would tell how many frames the animation of a mesh has, but always returns 0
================
*/
int tgtGet_Number_Of_MeshFrames(tgt_Object_Type *object_p)
{
    ASSERT(object_p->pAnimTable != NULL, 576);
    return 0;
}

MEFile g_MeFile;

/*
================
CMeshManager::RenderMesh

Draws an object that is a mesh: works out its matrix out of its angles, its size, the effect and the object that it hangs on, leaves it out when its
box is outside the picture, mixes the two frames of its animation, and has vector unit 0 turn and project the vertices into the packet of the frame. A
mesh with a second texture is drawn twice. Returns false when nothing was drawn
pInstance: isn't used
================
*/
bool CMeshManager::RenderMesh(tgt_Object_Type *object_p, meshheader_t *pMeshData, meshinstance_t *pInstance)
{
    int found_f = 0;     // guess: that it is this variable and next_key. At least two of them start with a value that nothing reads
    int frame;
    int key;
    int next_key = 0;    // guess: see found_f
    int prev_key;
    int next_key_frame;
    int prev_key_frame;
    float fLerp;
    int nStrips;
    int nAlphaCorrect;
    pxVec4f trans;
    bool bRotation;
    bool bScale;
    bool bMatrixAnim;
    bool bWarp;
    pxVec4f trans2;
    pxVec4f trans3;
    int i;

    if (!object_p)
    {
        return false;
    }

    vecAngs[3] = 1.0f;

    bScale = false;
    bMatrixAnim = false;
    bRotation = false;

    if (object_p->hidden_f)
    {
        return false;
    }

    if (object_p->pEffect && (((effectdesc_t *) object_p->pEffect)->nFlags & 0x4000))
    {
        bWarp = true;
    }
    else
    {
        bWarp = object_p->warp_bg_f != 0;
    }

    bMultiTexture = false;
    fColor[0] = 128.0f;
    fColor[1] = 128.0f;
    fColor[2] = 128.0f;
    fColor[3] = 128.0f;
    fLoc[0] = 0.0f;
    fLoc[1] = 0.0f;
    fLoc[2] = 0.0f;
    fLoc[3] = 1.0f;
    nAlphaCorrect = object_p->alpha;

    sceVu0NormalLightMatrix(matLight, fLoc, fLoc, fLoc);
    sceVu0LightColorMatrix(matLightColor, fColor, fColor, fColor, fColor);

    if (object_p->pAnimTable)
    {
        bMatrixAnim = object_p->pAnimTable->animinfo.pMatrixKeys != NULL;
    }

    pMesh = pMeshData;
    if (!pMesh)
    {
        return false;
    }

    pfOrigin[0] = object_p->x;
    pfOrigin[1] = object_p->y;
    pfOrigin[2] = object_p->z;
    pfOrigin[3] = 1.0f;

    MmatRot = g_matUnit;

    if (object_p->xr != 0.0f || object_p->yr != 0.0f || object_p->zr != 0.0f)
    {
        bRotation = true;

        if (object_p->xr >= 3.14159274f)
        {
            object_p->xr -= 6.28318548f;
            vecAngs[0] = object_p->xr;
        }
        else if (object_p->xr <= -3.14159274f)
        {
            object_p->xr += 6.28318548f;
            vecAngs[0] = object_p->xr;
        }
        else
        {
            vecAngs[0] = object_p->xr;
        }

        if (object_p->yr >= 3.14159274f)
        {
            object_p->yr -= 6.28318548f;
            vecAngs[1] = object_p->yr;
        }
        else if (object_p->yr <= -3.14159274f)
        {
            object_p->yr += 6.28318548f;
            vecAngs[1] = object_p->yr;
        }
        else
        {
            vecAngs[1] = object_p->yr;
        }

        if (object_p->zr >= 3.14159274f)
        {
            object_p->zr -= 6.28318548f;
            vecAngs[2] = object_p->zr;
        }
        else if (object_p->zr <= -3.14159274f)
        {
            object_p->zr += 6.28318548f;
            vecAngs[2] = object_p->zr;
        }
        else
        {
            vecAngs[2] = object_p->zr;
        }

        vecAngs[3] = 1.0f;

        pxMath_GetTranslation(trans, MmatRot);
        pxMath_RotMatrix(MmatRot, MmatRot, vecAngs);
        pxMath_SetTranslation(MmatRot, trans);
    }

    trans3[0] = object_p->trans_offset[0];
    trans3[1] = object_p->trans_offset[1];
    trans3[2] = object_p->trans_offset[2];
    trans3[3] = 0.0f;
    pxMath_ApplyMatrix(trans2, MmatRot, trans3);
    pxMath_AddVector(pfOrigin, pfOrigin, trans2);

    if (object_p->face_camera_f)
    {
        float matTemp[4][4];

        bRotation = true;

        pxMath_GetTranslation(trans, MmatRot);
        pxMath_InverseMatrix(matTemp, grCamera.World2CameraView);
        pxMath_MulMatrix(MmatRot, matTemp, MmatRot);
        pxMath_SetTranslation(MmatRot, trans);
    }

    if (object_p->xr2 != 0.0f || object_p->yr2 != 0.0f || object_p->zr2 != 0.0f)
    {
        bRotation = true;

        if (object_p->xr2 >= 3.14159274f)
        {
            object_p->xr2 -= 6.28318548f;
            vecAngs[0] = object_p->xr2;
        }
        else if (object_p->xr2 <= -3.14159274f)
        {
            object_p->xr2 += 6.28318548f;
            vecAngs[0] = object_p->xr2;
        }
        else
        {
            vecAngs[0] = object_p->xr2;
        }

        if (object_p->yr2 >= 3.14159274f)
        {
            object_p->yr2 -= 6.28318548f;
            vecAngs[1] = object_p->yr2;
        }
        else if (object_p->yr2 <= -3.14159274f)
        {
            object_p->yr2 += 6.28318548f;
            vecAngs[1] = object_p->yr2;
        }
        else
        {
            vecAngs[1] = object_p->yr2;
        }

        if (object_p->zr2 >= 3.14159274f)
        {
            object_p->zr2 -= 6.28318548f;
            vecAngs[2] = object_p->zr2;
        }
        else if (object_p->zr2 <= -3.14159274f)
        {
            object_p->zr2 += 6.28318548f;
            vecAngs[2] = object_p->zr2;
        }
        else
        {
            vecAngs[2] = object_p->zr2;
        }

        vecAngs[3] = 1.0f;

        pxMath_GetTranslation(trans, MmatRot);
        pxMath_RotMatrix(MmatRot, MmatRot, vecAngs);
        pxMath_SetTranslation(MmatRot, trans);
    }

    if (object_p->pEffect && (((effectdesc_t *) object_p->pEffect)->nFlags & 0x1000))
    {
        bRotation = true;
        pxMath_GetTranslation(trans, ((effectdesc_t *) object_p->pEffect)->pfRotMat);
        pxMath_MulMatrix(MmatRot, ((effectdesc_t *) object_p->pEffect)->pfRotMat, MmatRot);
        pxMath_SetTranslation(MmatRot, trans);
    }

    if (object_p->pLinkmain)
    {
        bRotation = true;
        Get_Sub_Object_MatrixNative((tgt_Object_Type *) object_p->pLinkmain, &matRotSub, object_p->linksub, true, false);
        pxMath_GetTranslation(trans, matRotSub);
        pxMath_MulMatrix(MmatRot, matRotSub, MmatRot);
        pxMath_SetTranslation(MmatRot, trans);
    }

    if ((object_p->xs != 1.0f || object_p->ys != 1.0f || object_p->zs != 1.0f)
            && (object_p->xs != 0.0f || object_p->ys != 0.0f || object_p->zs != 0.0f))
    {
        bScale = true;
        memset(matScale, 0, sizeof(matScale));
        matScale[0][0] = object_p->xs;
        matScale[1][1] = object_p->ys;
        matScale[2][2] = object_p->zs;
        matScale[3][3] = 1.0f;
    }

    if (bRotation)
    {
        if (object_p->pLinkmain)
        {
            pxMath_GetTranslation(trans, matRotSub);
            pxMath_SetTranslation(matRotSub, zero_vector);
            pxMath_ApplyMatrix(pfOrigin, matRotSub, pfOrigin);
            pxMath_SetTranslation(matRotSub, trans);
        }
        if (object_p->pEffect && (((effectdesc_t *) object_p->pEffect)->nFlags & 0x1000))
        {
            pxMath_GetTranslation(trans, ((effectdesc_t *) object_p->pEffect)->pfRotMat);
            pxMath_SetTranslation(((effectdesc_t *) object_p->pEffect)->pfRotMat, zero_vector);
            pxMath_ApplyMatrix(pfOrigin, ((effectdesc_t *) object_p->pEffect)->pfRotMat, pfOrigin);
            pxMath_SetTranslation(((effectdesc_t *) object_p->pEffect)->pfRotMat, trans);
        }
    }

    if (bRotation)
    {
        if (bScale)
        {
            pxMath_GetTranslation(trans, MmatRot);
            pxMath_MulMatrix(matRotScale, MmatRot, matScale);
            pxMath_SetTranslation(matRotScale, trans);
            pMatComposed = &matRotScale;
        }
        else
        {
            pMatComposed = &MmatRot;
        }
    }
    else
    {
        if (bScale)
        {
            pMatComposed = &matScale;
        }
        else
        {
            pMatComposed = &g_matUnit;
        }
    }

    pxMath_TransMatrix(MmatLocalWorld, *pMatComposed, pfOrigin);
    pxMath_MulMatrix(MmatLocalScreen, grCamera.World2Screen, MmatLocalWorld);

    // in front of everything else
    if (object_p->sort_adjust)
    {
        MmatLocalScreen[3][2] = 4294967296.0f;
    }

    // it isn't seen when no corner of its box is in the picture
    CreateCullBox(pMesh, pfBoxs);
    numreject = 0;
    for (int cull = 0; cull < 8; cull++)
    {
        fQ = RalphVu0RotTransPers(piVertex, MmatLocalScreen, pfBoxs[cull], 0);
        if (fQ <= 0.0f)
        {
            numreject++;
        }
        else if (RalphClip2D(g_bigminx, g_bigminy, g_bigmaxx, g_bigmaxy, piVertex))
        {
            numreject++;
        }
    }
    if (numreject >= 8)
    {
        return false;
    }

    memset(&prim, 0, sizeof(prim));
    if (pMesh->nNumStrips)
    {
        prim.PRIM = 4;
    }
    else
    {
        prim.PRIM = 3;
    }
    prim.IIP = 1;
    if (!bWarp)
    {
        prim.ABE = 1;
    }
    else
    {
        prim.FST = 1;
    }

    pVertices = (MELitVertex *) pMesh->Model_p;
    if (!bMatrixAnim)
    {
        // the two keys between which the animation is
        frame = object_p->animation_info.frame;
        found_f = 0;
        next_key = 0;
        for (key = 0; key < pMesh->nNumKeys; key++)
        {
            if (pMesh->pVertexKeys[key] >= frame)
            {
                found_f = 1;
                next_key = key;
                break;
            }
        }
        if (!found_f)
        {
            frame = 0;
            next_key = 0;
            object_p->animation_info.frame = 0;
        }

        if (next_key == 0)
        {
            fLerp = 0.0f;
            prev_key = 0;
        }
        else
        {
            prev_key = next_key - 1;
            prev_key_frame = pMesh->pVertexKeys[prev_key];
            next_key_frame = pMesh->pVertexKeys[next_key];
            fLerp = (float) (frame - prev_key_frame) / (float) (next_key_frame - prev_key_frame);
        }

        pLitVertex = pVertices + pMesh->nNumVerts * prev_key;
        pLitVertexNext = pVertices + pMesh->nNumVerts * next_key;
    }
    else
    {
        // BUG: fLerp has no value here
        pLitVertex = pVertices;
    }

    fBacklerp = 1.0f - fLerp;
    for (lrpx = 0; lrpx < 4; lrpx++)
    {
        vecBacklerp[lrpx] = fBacklerp;
        vecLerp[lrpx] = fLerp;
    }

    pfST[2] = 1.0f;
    pfST[3] = 1.0f;
    pnColor[3] = 128;
    pfVertex[3] = 1.0f;

    if (object_p->nTex < 0)
    {
        prim.TME = 0;
        pTex = g_pTextureManager->GetTextureInfo(g_nTex);
    }
    else
    {
        prim.TME = 1;
        pTex = g_pTextureManager->GetTextureInfo(object_p->nTex);
    }

    if (object_p->nTex2 == 0)
    {
        bMultiTexture = false;
        pTex2 = NULL;
    }
    else
    {
        pTex2 = g_pTextureManager->GetTextureInfo(object_p->nTex2);
        bMultiTexture = true;
    }

    // the packet is built right behind the one of the frame
    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkAddCode(&vif_matrix_pkt, 0x11000000);    // FLUSH
    sceVif1PkAlign(&vif_matrix_pkt, 2, 3);
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
    m_Packet.buf = (QWdata_t *) vif_matrix_pkt.pCurrent;
    m_Packet.size = 0;

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 4);
    m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEEEEE;
    m_Packet.buf[m_Packet.size].ul64[0] = 0;
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEXFLUSH;

    tex0reg = pTex->tex0;
    if (bWarp)
    {
        // what lies behind is the texture: the picture that is being shown
        if (!oddFrame)
        {
            tex0reg = SCE_GS_SET_TEX0(pgDblBuff->dispFBP << 5, (pgDblBuff->dispW >> 6) & 0x3F, pgDblBuff->dispPSM, 10, 10, 0, 1, 0, 0, 0, 0, 0);
        }
        else
        {
            tex0reg = SCE_GS_SET_TEX0(pgDblBuff->dispFBP1 << 5, (pgDblBuff->dispW >> 6) & 0x3F, pgDblBuff->dispPSM, 10, 10, 0, 1, 0, 0, 0, 0, 0);
        }
    }
    m_Packet.buf[m_Packet.size].ul64[0] = tex0reg;
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEX0_1;

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEST_1;

    if (object_p->alpha_type == 0)
    {
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
    }
    else if (object_p->alpha_type == 1)
    {
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
    }
    else
    {
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(2, 0, 0, 1, 128);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
    }

    oldsize = m_Packet.size;

    if (!pMesh->nNumStrips)
    {
        nStrips = 1;
    }
    else
    {
        nStrips = pMesh->nNumStrips;
        pStrip = pMesh->pStripData;
    }

    for (i = 0; i < nStrips; i++)
    {
        if (!pMesh->nNumStrips)
        {
            numverts = pMesh->nNumVerts;
        }
        else
        {
            numverts = pStrip[i];
        }

        nLastPacket = m_Packet.size;
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(numverts, 0, 1, *(u_long *) &prim, 0, 3);
        if (bWarp)
        {
            m_Packet.buf[m_Packet.size++].ul64[1] = 0x413;
        }
        else
        {
            m_Packet.buf[m_Packet.size++].ul64[1] = 0x412;
        }

        for (int j = 0; j < numverts; j++)
        {
            if (bMatrixAnim || prev_key_frame == next_key_frame || fLerp == 0.0f)
            {
                g_VertexBuffer[j][0] = pLitVertex->pos.x;
                g_VertexBuffer[j][1] = pLitVertex->pos.y;
                g_VertexBuffer[j][2] = pLitVertex->pos.z;
                g_VertexBuffer[j][3] = 1.0f;

                g_NormalBuffer[j][0] = pLitVertex->norm.x;
                g_NormalBuffer[j][1] = pLitVertex->norm.y;
                g_NormalBuffer[j][2] = pLitVertex->norm.z;
                g_NormalBuffer[j][3] = 1.0f;

                g_ColorBuffer[j][0] = (pLitVertex->col.r * object_p->red) >> 7;
                g_ColorBuffer[j][1] = (pLitVertex->col.g * object_p->green) >> 7;
                g_ColorBuffer[j][2] = (pLitVertex->col.b * object_p->blue) >> 7;
                g_ColorBuffer[j][3] = 128.0f;

                if (bWarp)
                {
                    g_STBuffer[j][0] = 1708.0f;
                    g_STBuffer[j][1] = 1936.0f;
                    g_STBuffer[j][2] = 1.0f;
                    g_STBuffer[j][3] = 1.0f;
                }
                else
                {
                    if (pLitVertex->S < 0.0f)
                    {
                        pLitVertex->S = -pLitVertex->S;
                    }
                    if (pLitVertex->T < 0.0f)
                    {
                        pLitVertex->T = -pLitVertex->T;
                    }
                    g_STBuffer[j][0] = pLitVertex->S;
                    g_STBuffer[j][1] = pLitVertex->T;
                    g_STBuffer[j][2] = 1.0f;
                    g_STBuffer[j][3] = 1.0f;
                }
            }
            else
            {
                float texS;
                float texT;

                g_VertexBuffer[j][0] = pLitVertex->pos.x * fBacklerp + pLitVertexNext->pos.x * fLerp;
                g_VertexBuffer[j][1] = pLitVertex->pos.y * fBacklerp + pLitVertexNext->pos.y * fLerp;
                g_VertexBuffer[j][2] = pLitVertex->pos.z * fBacklerp + pLitVertexNext->pos.z * fLerp;
                g_VertexBuffer[j][3] = 1.0f;

                g_NormalBuffer[j][0] = pLitVertex->norm.x * fBacklerp + pLitVertexNext->norm.x * fLerp;
                g_NormalBuffer[j][1] = pLitVertex->norm.y * fBacklerp + pLitVertexNext->norm.y * fLerp;
                g_NormalBuffer[j][2] = pLitVertex->norm.z * fBacklerp + pLitVertexNext->norm.z * fLerp;
                g_NormalBuffer[j][3] = 1.0f;

                g_ColorBuffer[j][0] = ((int) (pLitVertex->col.r * fBacklerp + pLitVertexNext->col.r * fLerp) * object_p->red) >> 7;
                g_ColorBuffer[j][1] = ((int) (pLitVertex->col.g * fBacklerp + pLitVertexNext->col.g * fLerp) * object_p->green) >> 7;
                g_ColorBuffer[j][2] = ((int) (pLitVertex->col.b * fBacklerp + pLitVertexNext->col.b * fLerp) * object_p->blue) >> 7;
                g_ColorBuffer[j][3] = 128.0f;

                texS = pLitVertex->S * fBacklerp + pLitVertexNext->S * fLerp;
                texT = pLitVertex->T * fBacklerp + pLitVertexNext->T * fLerp;
                if (bWarp)
                {
                    g_STBuffer[j][0] = 1708.0f;
                    g_STBuffer[j][1] = 1936.0f;
                    g_STBuffer[j][2] = 1.0f;
                    g_STBuffer[j][3] = 1.0f;
                }
                else
                {
                    g_STBuffer[j][0] = texS;
                    g_STBuffer[j][1] = texT;
                    g_STBuffer[j][2] = 1.0f;
                    g_STBuffer[j][3] = 1.0f;
                }
            }

            pLitVertex++;
            pLitVertexNext++;
        }

        if (bWarp)
        {
            // the texture is drawn a little smaller around the middle of the object
            RalphVu0RotTransPersFloat(warp_info.center_object_2048, MmatLocalScreen, zero_vector);
            warp_info.center_object_texture[0] = warp_info.center_object_2048[0] - (2048 - pgDblBuff->dispW / 2);
            warp_info.center_object_texture[1] = warp_info.center_object_2048[1] - (2048 - pgDblBuff->dispH / 2);
            warp_info.scale[0] = 0.9f;
            warp_info.scale[1] = 0.9f;
            Vu0RotTransPersNWarp(&m_Packet.buf[m_Packet.size].ul128, MmatLocalScreen, g_VertexBuffer, g_STBuffer, g_ColorBuffer, numverts,
                    &warp_info);
        }
        else
        {
            RalphVu0RotTransPersNClipCol(&m_Packet.buf[m_Packet.size].ul128, MmatLocalScreen, g_VertexBuffer, g_STBuffer, g_ColorBuffer, numverts);
        }

        // what the unit wrote has no opacity and no fog yet
        for (int zz = 0; zz < numverts; zz++)
        {
            m_Packet.buf[m_Packet.size + zz * 3 + 1].ui32[3] = nAlphaCorrect;
            m_Packet.buf[m_Packet.size + zz * 3 + 2].ui32[3] = 0;
            if (object_p->flags & 0x200)
            {
                m_Packet.buf[m_Packet.size + zz * 3 + 2].ui32[2] = 1000000;
            }
        }
        m_Packet.size += numverts * 3;
    }

    if (!bMultiTexture)
    {
        m_Packet.buf[nLastPacket].ul64[0] |= 0x8000;    // EOP: the end of the packet
    }
    else
    {
        // the same vertices once more with the second texture
        endsize = m_Packet.size;
        tex0reg = pTex2->tex0;

        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
        m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEE;
        m_Packet.buf[m_Packet.size].ul64[0] = tex0reg;
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEX0_1;
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEST_1;

        memcpy(&m_Packet.buf[m_Packet.size], &m_Packet.buf[oldsize], (endsize - oldsize) * sizeof(m_Packet.buf[0]));
        m_Packet.size += endsize - oldsize;

        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 0);
        m_Packet.buf[m_Packet.size++].ul64[1] = 0;
    }

    vif_matrix_pkt.pCurrent = (unsigned int *) &m_Packet.buf[m_Packet.size];
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);

    return true;
}

/*
================
CMeshManager::ProcessMesh
================
*/
bool CMeshManager::ProcessMesh(meshheader_t **pDest, char *pBuf)
{
    gCurrentAllocType = 0;
    return New_ProcessMesh(pDest, pBuf);
}

/*
================
CMeshManager::New_ProcessMesh

Makes a mesh out of the contents of a model file: the vertices of all its frames one behind the other, in front of them the lengths of the strips if
the file has strips, and the keys that move the mesh as a whole. Returns false when the file has no triangles
================
*/
bool CMeshManager::New_ProcessMesh(meshheader_t **pDest, char *pBuf)
{
    char *pDataPos;
    meshheader_t *pOutMesh;
    MEChunkTriMeshData *pTriMeshChunk;
    MEChunkTriMeshData *pBaseTriMesh;
    MEChunkStripData *pStripData;
    MEChunkDummyData *pDummy;
    MEChunkTranFrame *pKeyframe;
    MELitVertex *pNewVert;
    int nVertexKeys;
    int nNumStrips;
    int nNumVerts;
    int nFrames;
    int index;
    bool bFlag;
    ANIM_DEF_t *pAnim;

    if (!pBuf)
    {
        return false;
    }

    pAnim = (ANIM_DEF_t *) Array_GetNewMember(&g_AnimArray, 3, NULL, 0);
    ASSERT(pAnim, 1790);

    Memory_CurrentBlock(gCurrentAllocType);
    g_MeFile.Initialise(pBuf, true);

    pTriMeshChunk = (MEChunkTriMeshData *) g_MeFile.ChunkSearchFirst(ME_CHUNK_TRI_MESH, NULL);
    if (!pTriMeshChunk)
    {
        return false;
    }
    pBaseTriMesh = pTriMeshChunk;

    // whether the file has the triangles as strips
    pStripData = NULL;
    pDummy = (MEChunkDummyData *) pTriMeshChunk->pExtraData;
    while (pDummy)
    {
        if (pDummy->eChunkType == ME_CHUNK_STRIP)
        {
            pStripData = (MEChunkStripData *) pDummy;
            break;
        }
        pDummy = (MEChunkDummyData *) pDummy->pNext;
    }

    if (pStripData)
    {
        int nStripSize;
        int nAllocSize;
        int nLen;
        bool bFlag;

        nFrames = g_MeFile.m_pBH->iFrameCount;
        nNumStrips = pStripData->iStripCount;
        nNumVerts = pStripData->iVertexCount;
        nVertexKeys = (int) g_MeFile.m_pBH->iVertexKeys;
        if (nVertexKeys <= 0)
        {
            nVertexKeys = 1;
        }

        // the header, a byte for each strip up to a multiple of 64, the vertices
        nStripSize = (int) (ceilf(nNumStrips / 64.0f) * 64.0f);
        nAllocSize = nVertexKeys * (nNumVerts * sizeof(MELitVertex)) + nStripSize + sizeof(meshheader_t);
        pOutMesh = (meshheader_t *) MEMORY_ALLOC(gCurrentAllocType, nAllocSize, 1846);
        memset(pOutMesh, 0, nAllocSize);

        pOutMesh->nNumVerts = nNumVerts;
        pOutMesh->nNumFrames = nFrames;
        pOutMesh->nNumStrips = nNumStrips;
        pOutMesh->nUsed = 1;
        pOutMesh->nNumAnims = 1;
        pOutMesh->nNumKeys = nVertexKeys;
        pOutMesh->pVertexKeys = (int *) MEMORY_ALLOC(gCurrentAllocType, nVertexKeys * sizeof(int), 1857);

        for (int xfill = 0; xfill < 3; xfill++)
        {
            pOutMesh->m_pfMaxs[xfill] = -1.0e10f;
            pOutMesh->m_pfMins[xfill] = 1.0e10f;
        }

        // how long each strip is, and how far the mesh reaches
        // BUG: the first vertex counts for the strip, but not for the size
        pDataPos = (char *) (pOutMesh + 1);
        nLen = 1;
        pNewVert = (MELitVertex *) g_MeFile.GetVertex(pTriMeshChunk, &bFlag, false);
        pOutMesh->pStripData = pDataPos;

        if (pNewVert)
        {
            pNewVert = (MELitVertex *) g_MeFile.GetVertex(&bFlag, false);
            while (pNewVert)
            {
                if (pNewVert->pos.x > pOutMesh->m_pfMaxs[0])
                {
                    pOutMesh->m_pfMaxs[0] = pNewVert->pos.x;
                }
                if (pNewVert->pos.x < pOutMesh->m_pfMins[0])
                {
                    pOutMesh->m_pfMins[0] = pNewVert->pos.x;
                }

                if (pNewVert->pos.y > pOutMesh->m_pfMaxs[1])
                {
                    pOutMesh->m_pfMaxs[1] = pNewVert->pos.y;
                }
                if (pNewVert->pos.y < pOutMesh->m_pfMins[1])
                {
                    pOutMesh->m_pfMins[1] = pNewVert->pos.y;
                }

                if (pNewVert->pos.z > pOutMesh->m_pfMaxs[2])
                {
                    pOutMesh->m_pfMaxs[2] = pNewVert->pos.z;
                }
                if (pNewVert->pos.z < pOutMesh->m_pfMins[2])
                {
                    pOutMesh->m_pfMins[2] = pNewVert->pos.z;
                }

                if (bFlag)
                {
                    *pDataPos = nLen;
                    pDataPos++;
                    nLen = 1;
                }
                else
                {
                    nLen++;
                }

                pNewVert = (MELitVertex *) g_MeFile.GetVertex(&bFlag, false);
            }
        }
        *pDataPos = nLen;

        pDataPos = (char *) (pOutMesh + 1);
        pDataPos += nStripSize;
        pOutMesh->Model_p = pDataPos;
        pAnim->animinfo.nNumVertexFrames = nVertexKeys;
    }
    else
    {
        nFrames = g_MeFile.m_pBH->iFrameCount;
        nVertexKeys = (int) g_MeFile.m_pBH->iVertexKeys;
        if (nVertexKeys <= 0)
        {
            nVertexKeys = 1;
        }

        pOutMesh = (meshheader_t *) MEMORY_ALLOC(gCurrentAllocType, sizeof(meshheader_t), 1961);
        memset(pOutMesh, 0, sizeof(meshheader_t));

        pOutMesh->nNumFrames = nFrames;
        pOutMesh->nUsed = 1;
        pOutMesh->nNumAnims = 1;
        pOutMesh->nNumKeys = nVertexKeys;
        pOutMesh->pVertexKeys = (int *) MEMORY_ALLOC(gCurrentAllocType, nVertexKeys * sizeof(int), 1970);

        for (int xfill = 0; xfill < 3; xfill++)
        {
            pOutMesh->m_pfMaxs[xfill] = -1.0e10f;
            pOutMesh->m_pfMins[xfill] = 1.0e10f;
        }

        // how many vertices there are, and how far the mesh reaches
        pNewVert = (MELitVertex *) g_MeFile.GetVertex(pTriMeshChunk, &bFlag, false);
        nNumVerts = 0;
        while (pNewVert)
        {
            if (pNewVert->pos.x > pOutMesh->m_pfMaxs[0])
            {
                pOutMesh->m_pfMaxs[0] = pNewVert->pos.x;
            }
            if (pNewVert->pos.x < pOutMesh->m_pfMins[0])
            {
                pOutMesh->m_pfMins[0] = pNewVert->pos.x;
            }

            if (pNewVert->pos.y > pOutMesh->m_pfMaxs[1])
            {
                pOutMesh->m_pfMaxs[1] = pNewVert->pos.y;
            }
            if (pNewVert->pos.y < pOutMesh->m_pfMins[1])
            {
                pOutMesh->m_pfMins[1] = pNewVert->pos.y;
            }

            if (pNewVert->pos.z > pOutMesh->m_pfMaxs[2])
            {
                pOutMesh->m_pfMaxs[2] = pNewVert->pos.z;
            }
            if (pNewVert->pos.z < pOutMesh->m_pfMins[2])
            {
                pOutMesh->m_pfMins[2] = pNewVert->pos.z;
            }

            nNumVerts++;
            pNewVert = (MELitVertex *) g_MeFile.GetVertex(&bFlag, false);
        }
        pOutMesh->nNumVerts = nNumVerts;

        pDataPos = MEMORY_ALLOC(gCurrentAllocType, nVertexKeys * (nNumVerts * sizeof(MELitVertex)), 2027);
        pOutMesh->Model_p = pDataPos;
        pAnim->animinfo.nNumVertexFrames = nFrames;
    }

    // the vertices of all frames
    for (index = 0; pTriMeshChunk; index++)
    {
        pOutMesh->pVertexKeys[index] = pTriMeshChunk->iFrame;
        pNewVert = (MELitVertex *) g_MeFile.GetVertex(pTriMeshChunk, &bFlag, false);
        while (pNewVert)
        {
            memcpy(pDataPos, pNewVert, sizeof(MELitVertex));
            pDataPos += sizeof(MELitVertex);
            pNewVert = (MELitVertex *) g_MeFile.GetVertex(&bFlag, false);
        }
        pTriMeshChunk = (MEChunkTriMeshData *) pTriMeshChunk->pNextFrame;
    }

    // the keys that move the mesh as a whole
    pKeyframe = (MEChunkTranFrame *) g_MeFile.ChunkSearchFirst(ME_CHUNK_TRANFRAME, pBaseTriMesh->pExtraData);
    if (pKeyframe)
    {
        MEChunkTranFrame *pBaseFrame = pKeyframe;
        int nNumKeys = 0;
        int i = 0;

        while (pKeyframe)
        {
            pKeyframe = (MEChunkTranFrame *) pKeyframe->m_Header.pNext;
            nNumKeys++;
        }

        pOutMesh->nNumKeys = nNumKeys;
        pOutMesh->pKeys = (meshanimkey_t *) MEMORY_ALLOC(gCurrentAllocType, nNumKeys * sizeof(meshanimkey_t), 2079);

        pKeyframe = pBaseFrame;
        while (pKeyframe)
        {
            pOutMesh->pKeys[i].fTime = 0.0f;
            pOutMesh->pKeys[i].nFrameNum = pKeyframe->iFrameID;

            pOutMesh->pKeys[i].vecPos[0] = pKeyframe->pos.x;
            pOutMesh->pKeys[i].vecPos[1] = pKeyframe->pos.y;
            pOutMesh->pKeys[i].vecPos[2] = pKeyframe->pos.z;
            pOutMesh->pKeys[i].vecPos[3] = 1.0f;

            pOutMesh->pKeys[i].vecRot[0] = pKeyframe->rot.x;
            pOutMesh->pKeys[i].vecRot[1] = pKeyframe->rot.y;
            pOutMesh->pKeys[i].vecRot[2] = pKeyframe->rot.z;
            pOutMesh->pKeys[i].vecRot[3] = 1.0f;

            pOutMesh->pKeys[i].vecScale[0] = pKeyframe->scale.x;
            pOutMesh->pKeys[i].vecScale[1] = pKeyframe->scale.y;
            pOutMesh->pKeys[i].vecScale[2] = pKeyframe->scale.z;
            pOutMesh->pKeys[i].vecScale[3] = 1.0f;

            // which of the three the key has
            if (pKeyframe->flags.hasPositionKey)
            {
                pOutMesh->pKeys[i].nFlags |= 4;
            }
            if (pKeyframe->flags.hasRotationKey)
            {
                pOutMesh->pKeys[i].nFlags |= 1;
            }
            if (pKeyframe->flags.hasScaleKey)
            {
                pOutMesh->pKeys[i].nFlags |= 2;
            }

            pKeyframe = (MEChunkTranFrame *) pKeyframe->m_Header.pNext;
            i++;
        }

        pAnim->animinfo.pMatrixKeys = pOutMesh->pKeys;
        pAnim->animinfo.nNumKeys = pOutMesh->nNumKeys;
        pAnim->animinfo.nNumMatrixFrames = pOutMesh->pKeys[nNumKeys - 1].nFrameNum;
    }

    pAnim->animinfo.nNumAnims = 1;
    pOutMesh->pAnimInfo = pAnim;
    *pDest = pOutMesh;
    return true;
}

/*
================
CMeshManager::CreateCullBox

The eight corners of the box around a mesh
================
*/
void CMeshManager::CreateCullBox(meshheader_t *pMesh, pxVec4f *destBox)
{
    destBox[0][0] = pMesh->m_pfMaxs[0];
    destBox[0][1] = pMesh->m_pfMaxs[1];
    destBox[0][2] = pMesh->m_pfMaxs[2];
    destBox[0][3] = 1.0f;

    destBox[1][0] = pMesh->m_pfMaxs[0];
    destBox[1][1] = pMesh->m_pfMaxs[1];
    destBox[1][2] = pMesh->m_pfMins[2];
    destBox[1][3] = 1.0f;

    destBox[2][0] = pMesh->m_pfMaxs[0];
    destBox[2][1] = pMesh->m_pfMins[1];
    destBox[2][2] = pMesh->m_pfMins[2];
    destBox[2][3] = 1.0f;

    destBox[3][0] = pMesh->m_pfMaxs[0];
    destBox[3][1] = pMesh->m_pfMins[1];
    destBox[3][2] = pMesh->m_pfMaxs[2];
    destBox[3][3] = 1.0f;

    destBox[4][0] = pMesh->m_pfMins[0];
    destBox[4][1] = pMesh->m_pfMaxs[1];
    destBox[4][2] = pMesh->m_pfMaxs[2];
    destBox[4][3] = 1.0f;

    destBox[5][0] = pMesh->m_pfMins[0];
    destBox[5][1] = pMesh->m_pfMaxs[1];
    destBox[5][2] = pMesh->m_pfMins[2];
    destBox[5][3] = 1.0f;

    destBox[6][0] = pMesh->m_pfMins[0];
    destBox[6][1] = pMesh->m_pfMins[1];
    destBox[6][2] = pMesh->m_pfMaxs[2];
    destBox[6][3] = 1.0f;

    destBox[7][0] = pMesh->m_pfMins[0];
    destBox[7][1] = pMesh->m_pfMins[1];
    destBox[7][2] = pMesh->m_pfMins[2];
    destBox[7][3] = 1.0f;
}

/*
================
CMeshManager::AssociateInstance

Gives an object the animation of its mesh and the first of its textures
================
*/
void *CMeshManager::AssociateInstance(tgt_Object_Type *pObject, int nObjectNum, void *model_data_p)
{
    pObject->pAnimTable = ((meshheader_t *) model_data_p)->pAnimInfo;
    pObject->nTex = gModelLoad.start_texture_range;
    return model_data_p;
}

/*
================
CMeshManager::RenderAllMeshes

Draws the meshes of a list: in pass 0 the solid ones, in the others the transparent ones, which don't write into the depth buffer
================
*/
void CMeshManager::RenderAllMeshes(RENDER_OBJECT *pObjectList, int nNum, int nPass)
{
    int i;
    RENDER_OBJECT *pObject;
    unsigned long giftg2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), 0xEEEEEE };

    if (nNum)
    {
        g_RAMeshNum = nNum;

        sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
        sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);
        sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
        if (nPass)
        {
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1));
        }
        sceVif1PkCloseGifTag(&vif_matrix_pkt);
        sceVif1PkCloseDirectCode(&vif_matrix_pkt);

        pObject = pObjectList;
        for (i = 0; i < nNum; i++)
        {
            if (pObject)
            {
                if (nPass == 0)
                {
                    if (!tgtDetect_Alpha((tgt_Object_Type *) pObject->game_data, (MODEL_STRUCT *) pObject->model_data,
                                (char *) pObject->instance_data, 0))
                    {
                        RenderMesh((tgt_Object_Type *) pObject->game_data, (meshheader_t *) pObject->model_data,
                                (meshinstance_t *) pObject->instance_data);
                    }
                }
                else
                {
                    if (tgtDetect_Alpha((tgt_Object_Type *) pObject->game_data, (MODEL_STRUCT *) pObject->model_data,
                                (char *) pObject->instance_data, 0))
                    {
                        RenderMesh((tgt_Object_Type *) pObject->game_data, (meshheader_t *) pObject->model_data,
                                (meshinstance_t *) pObject->instance_data);
                    }
                }
                pObject = pObject->next;
            }
        }

        if (nPass)
        {
            sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);
            sceVif1PkOpenGifTag(&vif_matrix_pkt, *(u_long128 *) giftg2);
            sceVif1PkAddGsAD(&vif_matrix_pkt, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
            sceVif1PkCloseGifTag(&vif_matrix_pkt);
            sceVif1PkCloseDirectCode(&vif_matrix_pkt);
        }
    }
}

/*
================
CMeshManager::Initialize
================
*/
void CMeshManager::Initialize()
{
    m_nNumMeshes = 0;
    m_Packet.buf = g_pPacketSpace;
}
