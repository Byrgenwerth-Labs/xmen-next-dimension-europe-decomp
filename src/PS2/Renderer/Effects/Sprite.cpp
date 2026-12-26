// Sprite.cpp -- draws flat pictures: those of the panel and the menus at a place of the screen (2D), and those in the arena that always face the camera (2.5D)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../character/Edge.h"
#include "../path3.h"

int spriteFrame;

/*
================
sprite_cmp

For qsort: orders sprites by their sort_adjust, the smallest first
================
*/
int sprite_cmp(const void *arg1, const void *arg2)
{
    RENDER_OBJECT *pObject1 = *(RENDER_OBJECT **) arg1;
    RENDER_OBJECT *pObject2 = *(RENDER_OBJECT **) arg2;

    if (((tgt_Object_Type *) pObject1->game_data)->sort_adjust < ((tgt_Object_Type *) pObject2->game_data)->sort_adjust)
    {
        return -1;
    }
    return ((tgt_Object_Type *) pObject1->game_data)->sort_adjust > ((tgt_Object_Type *) pObject2->game_data)->sort_adjust;
}

/*
================
Flip_STs

Exchanges the places in the texture of a sprite's four corners. nFlipFlag: 1 left and right, 2 top and bottom, 3 both
================
*/
void Flip_STs(pxVec4f *UVs, int nFlipFlag)
{
    pxVec4f tempUV;

    if (nFlipFlag & 1)
    {
        tempUV = UVs[0];

        UVs[0] = UVs[2];
        UVs[2] = tempUV;

        tempUV = UVs[1];
        UVs[1] = UVs[3];
        UVs[3] = tempUV;
    }

    if (nFlipFlag & 2)
    {
        tempUV = UVs[0];

        UVs[0] = UVs[1];
        UVs[1] = tempUV;

        tempUV = UVs[2];
        UVs[2] = UVs[3];
        UVs[3] = tempUV;
    }
}

/*
================
CSprite::Constructor
================
*/
void CSprite::Constructor()
{
    Initialize();
}

/*
================
CSprite::Render2D

Does nothing: RenderAll2DSprites draws the sprites of the screen
================
*/
void CSprite::Render2D(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance)
{
}

/*
================
CSprite::Make2DPacket

Adds the drawing of one sprite of the screen to m_Packet. The object's flags say what its x and y mean: 2 its right edge, 8 its bottom edge, 0x10 and
0x20 its middle
================
*/
void CSprite::Make2DPacket(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance)
{
    float x;
    float y;
    float nWidth;
    float nHeight;
    float fScaleX;
    float fScaleY;
    texturecontainer_t *pTex;
    int v01[4];
    int pnColor[4];
    pxVec4f *pUV;
    sceGsPrim prim;
    unsigned long tex0reg;
    float fSin;
    float fCos;
    static int STATIC_SORT_PANEL = 0;
    static int STATIC_SORT_FOREGROUND = 0xFFFFFFFF;

    pnColor[0] = object_p->red;
    pnColor[1] = object_p->green;
    pnColor[2] = object_p->blue;
    pnColor[3] = object_p->alpha;
    if (pnColor[3] == 0)
    {
        pnColor[3] = 128;
    }

    pTex = g_pTextureManager->GetTextureInfo(object_p->nTex);

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GIF_PACKED_AD;
    tex0reg = pTex->tex0;
    m_Packet.buf[m_Packet.size].ul64[0] = tex0reg;
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEX0_1;

    if (object_p->alpha_type == 0)
    {
        // mixed with the background
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
    }
    else if (object_p->alpha_type == 1)
    {
        // added to it
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
    }
    else
    {
        // taken from it
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_ALPHA(2, 0, 0, 1, 128);
        m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ALPHA_1;
    }

    memset(&prim, 0, sizeof(prim));
    prim.PRIM = 4;    // a strip of triangles
    prim.TME = 1;
    prim.ABE = 1;

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(4, 0, 1, *(u_long *) &prim, 0, 3);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ST | SCE_GS_RGBAQ << 4 | SCE_GS_XYZF2 << 8;

    // which part of the texture: the sprite's own, or all of it
    if (pSpriteData->flags & 1)
    {
        pUV = g_pfTempUV;

        for (int x = 0; x < 4; x++)
        {
            g_pfTempUV[x][0] = pSpriteData->pfSTs[x][0];
            g_pfTempUV[x][1] = pSpriteData->pfSTs[x][1];
            g_pfTempUV[x][2] = g_pfTempUV[x][3] = 1.0f;
        }

        if (object_p->flipped_f)
        {
            switch (object_p->flipped_f)
            {
            case 1:
                Flip_STs(g_pfTempUV, 1);
                break;
            case 2:
                Flip_STs(g_pfTempUV, 2);
                break;
            case 3:
                Flip_STs(g_pfTempUV, 3);
                break;
            }
        }
    }
    else
    {
        pUV = &g_pfQuadUV[object_p->flipped_f % 3 * 4];
    }

    if (object_p->xs == 0.0f)
    {
        fScaleX = 1.0f;
    }
    else
    {
        fScaleX = object_p->xs;
    }

    if (object_p->ys == 0.0f)
    {
        fScaleY = 1.0f;
    }
    else
    {
        fScaleY = object_p->ys;
    }

    if (pSpriteData->width == 0)
    {
        nWidth = pTex->nWidth;
    }
    else
    {
        nWidth = pSpriteData->width;
    }

    if (pSpriteData->height == 0)
    {
        nHeight = pTex->nHeight;
    }
    else
    {
        nHeight = pSpriteData->height;
    }

    nWidth *= fScaleX;
    nHeight *= fScaleY;

    g_pfQuad[0][0] = 0.0f;
    g_pfQuad[0][1] = 0.0f;

    g_pfQuad[1][0] = 0.0f;
    g_pfQuad[1][1] = nHeight;

    g_pfQuad[2][0] = nWidth;
    g_pfQuad[2][1] = 0.0f;

    g_pfQuad[3][0] = nWidth;
    g_pfQuad[3][1] = nHeight;

    // turned around its left upper corner; zr is in degrees
    if (object_p->zr != 0.0f)
    {
        fSin = sinf(object_p->zr * 0.0174532924f);
        fCos = cosf(object_p->zr * 0.0174532924f);

        for (int ii = 0; ii < 4; ii++)
        {
            float temp0 = g_pfQuad[ii][0];
            float temp1 = g_pfQuad[ii][1];
            g_pfQuad[ii][0] = temp0 * fCos - temp1 * fSin;
            g_pfQuad[ii][1] = temp0 * fSin + temp1 * fCos;
        }
    }

    x = object_p->x_scn;
    y = object_p->y_scn;

    if (object_p->flags & 2)
    {
        x -= nWidth;
    }
    if (object_p->flags & 8)
    {
        y -= nHeight;
    }
    if (object_p->flags & 0x10)
    {
        x -= nWidth * 0.5f;
    }
    if (object_p->flags & 0x20)
    {
        y -= nHeight * 0.5f;
    }

    for (int i = 0; i < 4; i++)
    {
        // the GS counts in sixteenths, and the middle of its plane is 2048, 2048. The picture has half the lines of the coordinates
        v01[0] = (int) ((g_pfQuad[i][0] + x + 1728.0f) * 16.0f);

        if (G_Pal_Flag)
        {
            v01[1] = (int) (((g_pfQuad[i][1] + y) * 0.5f + 1920.0f) * 16.0f);
        }
        else
        {
            v01[1] = (int) (((g_pfQuad[i][1] + y) * 0.5f + 1928.0f) * 16.0f);
        }

        if (spriteFrame == 1)
        {
            v01[1] += 8;    // half a line down in every other field
        }

        // the depth, a greater number is nearer: the panel and the background have 0, the foreground the most, and all others something between
        if (object_p->flags & 0x400)
        {
            v01[2] = STATIC_SORT_PANEL << 4;
        }
        else if (object_p->flags & 0x200)
        {
            v01[2] = 0;
        }
        else if (object_p->flags & 0x800)
        {
            v01[2] = STATIC_SORT_FOREGROUND;
        }
        else
        {
            v01[2] = 0xFFFF << 4;
        }
        v01[3] = 0;

        v01[0] += pSpriteData->sSkew_Corner[i];

        m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pUV[i];
        m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pnColor;
        m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) v01;
    }
}

/*
================
CSprite::RenderAll2DSprites

Draws the sprites of the screen, but for those behind everything. ps2CreateModelPackets calls it between the arena and the characters for most of
them, and once more with POST_CHARACTER, when everything else is drawn, for the panel (flag 0x400) and the foreground (0x800)
================
*/
void CSprite::RenderAll2DSprites(RENDER_OBJECT *pObjectList, int nNum, int nPass, eSPRITE_FLAG iFlag)
{
    int i;
    RENDER_OBJECT *pObject;

    if (nNum == 0)
    {
        return;
    }

    spriteFrame = oddFrame;

    m_nNumVis = 0;
    pObject = pObjectList;
    for (i = 0; i < nNum; i++)
    {
        if (pObject->game_data)
        {
            // RenderAllBackgrndSprites draws those
            if (!(((tgt_Object_Type *) pObject->game_data)->flags & 0x200))
            {
                m_pSortedObjs[m_nNumVis] = pObject;
                m_nNumVis++;
            }
        }
        pObject = pObject->next;
    }
    qsort(m_pSortedObjs, m_nNumVis, sizeof(RENDER_OBJECT *), sprite_cmp);

    sceVif1PkCnt(&vif_matrix_pkt, 0);
    sceVif1PkAlign(&vif_matrix_pkt, 2, 3);
    sceVif1PkOpenDirectCode(&vif_matrix_pkt, 0);

    m_Packet.buf = (QWdata_t *) vif_matrix_pkt.pCurrent;
    m_Packet.size = 0;

    if (iFlag & POST_CHARACTER)
    {
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 4);
        m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEEE;    // four times SCE_GIF_PACKED_AD

        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEST_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 1, 0, 1, 1);

        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ALPHA_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);

        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_CLAMP_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);

        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_FBA_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = 0;

        for (i = 0; i < m_nNumVis; i++)
        {
            if (((tgt_Object_Type *) m_pSortedObjs[i]->game_data)->flags & 0x400)
            {
                Make2DPacket((tgt_Object_Type *) m_pSortedObjs[i]->game_data, (spriteinfo_t *) m_pSortedObjs[i]->model_data,
                        m_pSortedObjs[i]->instance_data);
            }
        }
    }

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEEE;

    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEST_1;
    m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);

    for (i = 0; i < m_nNumVis; i++)
    {
        if (((tgt_Object_Type *) m_pSortedObjs[i]->game_data)->flags & 0x400)
        {
            continue;
        }

        if ((iFlag & POST_CHARACTER) == 0 && !(((tgt_Object_Type *) m_pSortedObjs[i]->game_data)->flags & 0x800) && nPass == 0)
        {
            Make2DPacket((tgt_Object_Type *) m_pSortedObjs[i]->game_data, (spriteinfo_t *) m_pSortedObjs[i]->model_data,
                    m_pSortedObjs[i]->instance_data);
        }
        else if ((iFlag & POST_CHARACTER) && (((tgt_Object_Type *) m_pSortedObjs[i]->game_data)->flags & 0x800))
        {
            Make2DPacket((tgt_Object_Type *) m_pSortedObjs[i]->game_data, (spriteinfo_t *) m_pSortedObjs[i]->model_data,
                    m_pSortedObjs[i]->instance_data);
        }
    }

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GIF_PACKED_AD;
    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEST_1;
    m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);

    vif_matrix_pkt.pCurrent = (unsigned int *) &m_Packet.buf[m_Packet.size];
    sceVif1PkCloseDirectCode(&vif_matrix_pkt);
}

/*
================
CSprite::RenderAllBackgrndSprites

Draws the sprites that stand behind everything (flag 0x200), one by one, and waits for each. flags: with DONT_CHECK_ACTIVE it doesn't ask whether the
sprite's texture is one that is loaded while the game runs
================
*/
void CSprite::RenderAllBackgrndSprites(RENDER_OBJECT *pObjectList, int nNum, int nPass, eSPRITE_FLAG flags)
{
    int i;
    RENDER_OBJECT *pObject;

    if (nNum == 0)
    {
        return;
    }

    if (nPass != 0)
    {
        return;
    }

    sceGsSyncPath(0, 0);

    spriteFrame = 1 - oddFrame;

    m_nNumVis = 0;
    pObject = pObjectList;
    for (i = 0; i < nNum; i++)
    {
        if (pObject->game_data)
        {
            if (((tgt_Object_Type *) pObject->game_data)->flags & 0x200)
            {
                m_pSortedObjs[m_nNumVis] = pObject;
                m_nNumVis++;
            }
        }
        pObject = pObject->next;
    }
    qsort(m_pSortedObjs, m_nNumVis, sizeof(RENDER_OBJECT *), sprite_cmp);

    m_Packet.size = 1;
    m_Packet.buf = (QWdata_t *) (((unsigned int) g_pPacketSpace & 0xFFFFFFF) | 0x20000000);    // past the cache

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 4);
    m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEEE;    // four times SCE_GIF_PACKED_AD
    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ZBUF_1;
    m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0);
    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEST_1;
    m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ALPHA_1;
    m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);

    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_CLAMP_1;
    m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);

    m_Packet.buf->ul128 = 0;
    m_Packet.buf->ui32[0] = (m_Packet.size - 1) | 0x70000000;

    sceDmaSend(g_pDMAGIF, (void *) ((unsigned int) m_Packet.buf & 0xFFFFFFF));
    sceGsSyncPath(0, 0);

    for (i = 0; i < m_nNumVis; i++)
    {
        m_Packet.size = 1;

        CStateManager::SetState(SCE_GS_TEXFLUSH, 0);

        if (!(flags & DONT_CHECK_ACTIVE))
        {
            if (!isTexChannelActive(i))
            {
                continue;
            }
            UpdateTexChannel(i);
        }

        Make2DPacket((tgt_Object_Type *) m_pSortedObjs[i]->game_data, (spriteinfo_t *) m_pSortedObjs[i]->model_data, m_pSortedObjs[i]->instance_data);

        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);

        m_Packet.buf->ul128 = 0;
        m_Packet.buf->ui32[0] = m_Packet.size | 0x70000000;

        sceDmaSend(g_pDMAGIF, (void *) ((unsigned int) m_Packet.buf & 0xFFFFFFF));
        sceGsSyncPath(0, 0);
    }
}

/*
================
CSprite::RenderAll25DSprites

Draws the sprites of the arena, in the first pass (nPass 0) those that can't be seen through, in the second the others, which write no depths
================
*/
void CSprite::RenderAll25DSprites(RENDER_OBJECT *pObjectList, int nNum, int nPass)
{
    int i;
    RENDER_OBJECT *pObject;

    if (nNum == 0)
    {
        return;
    }

    spriteFrame = oddFrame;

    m_Packet.size = 1;
    if (nPass != 0)
    {
        m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
        m_Packet.buf[m_Packet.size++].ul64[1] = 0xEEE;    // three times SCE_GIF_PACKED_AD
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ZBUF_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 1);
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_TEST_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
        m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_ALPHA_1;
        m_Packet.buf[m_Packet.size++].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    }

    pObject = pObjectList;
    for (i = 0; i < nNum; i++, pObject = pObject->next)
    {
        if (nPass == 0 && !tgtDetect_Alpha((tgt_Object_Type *) pObject->game_data, (MODEL_STRUCT *) pObject->model_data,
                    (char *) pObject->instance_data, 0))
        {
            Make25DPacket((tgt_Object_Type *) pObject->game_data, (spriteinfo_t *) pObject->model_data, pObject->instance_data);
        }
        else if (nPass != 0 && tgtDetect_Alpha((tgt_Object_Type *) pObject->game_data, (MODEL_STRUCT *) pObject->model_data,
                    (char *) pObject->instance_data, 0))
        {
            Make25DPacket((tgt_Object_Type *) pObject->game_data, (spriteinfo_t *) pObject->model_data, pObject->instance_data);
        }
    }

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GIF_PACKED_AD;
    m_Packet.buf[m_Packet.size].ul64[1] = SCE_GS_CLAMP_1;
    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);

    m_Packet.buf->ul128 = 0;
    m_Packet.buf->ui32[0] = m_Packet.size | 0x70000000;

    FlushCache(0);
    sceDmaSend(g_pDMAGIF, m_Packet.buf);
    sceGsSyncPath(0, 0);
}

/*
================
CSprite::Render25D

Does nothing: RenderAll25DSprites draws the sprites of the arena
================
*/
void CSprite::Render25D(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance)
{
}

/*
================
CSprite::Make25DPacket

Adds the drawing of one sprite of the arena to m_Packet, unless one of its corners lies behind the camera or outside of the picture
================
*/
void CSprite::Make25DPacket(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance)
{
    bool bReject;
    pxVec4f tex;
    float matWork[4][4];
    float matLocalWorld[4][4];
    float matLocalScreen[4][4];
    int pnColor[4];
    pxVec4f *pUV;
    pxVec4f vecOrg;
    int transGeom[4][4];
    float fQs[4];
    unsigned long tex0reg;
    sceGsPrim prim;
    pxVec4f addIn;
    pxVec4f vecWork;
    pxVec4f camDown;
    pxVec4f camRight;
    int *pGeom;                  // our name
    texturecontainer_t *pTex;    // our name

    vecOrg[0] = object_p->x;
    vecOrg[1] = object_p->y;
    vecOrg[2] = object_p->z;
    vecOrg[3] = 1.0f;

    pnColor[0] = object_p->red;
    pnColor[1] = object_p->green;
    pnColor[2] = object_p->blue;
    pnColor[3] = object_p->alpha;
    if (pnColor[3] == 0)
    {
        pnColor[3] = 128;
    }

    // the four corners, half a height and half a width from the middle in the directions of the camera
    pxMath_ScaleVector(camDown, grCamera.vup, object_p->ys * 0.5f);
    pxMath_ScaleVector(camRight, grCamera.vright, object_p->xs * 0.5f);

    pxMath_ScaleVector(addIn, camDown, -1.0f);
    pxMath_ScaleVector(vecWork, camRight, -1.0f);
    pxMath_AddVector(addIn, addIn, vecWork);
    pxMath_ScaleVector(g_pfQuad[0], addIn, 1.0f);
    g_pfQuad[0][3] = 1.0f;

    pxMath_ScaleVector(vecWork, camRight, -1.0f);
    pxMath_AddVector(addIn, camDown, vecWork);
    pxMath_ScaleVector(g_pfQuad[1], addIn, 1.0f);
    g_pfQuad[1][3] = 1.0f;

    pxMath_ScaleVector(addIn, camDown, -1.0f);
    pxMath_AddVector(addIn, addIn, camRight);
    pxMath_ScaleVector(g_pfQuad[2], addIn, 1.0f);
    g_pfQuad[2][3] = 1.0f;

    pxMath_AddVector(addIn, camDown, camRight);
    pxMath_ScaleVector(g_pfQuad[3], addIn, 1.0f);
    g_pfQuad[3][3] = 1.0f;

    pxMath_TransMatrix(matLocalWorld, g_matUnit, vecOrg);
    pxMath_MulMatrix(matWork, grCamera.World2CameraView, matLocalWorld);
    pxMath_MulMatrix(matLocalScreen, grCamera.CameraView2Screen, matWork);

    for (int b = 0; b < 4; b++)
    {
        pGeom = transGeom[b];
        fQs[b] = RalphVu0RotTransPers(pGeom, matLocalScreen, g_pfQuad[b], 0);
        pGeom[3] = 0;

        if (fQs[b] <= 0.0f)
        {
            bReject = true;
            break;
        }

        bReject = RalphClip2D(g_bigminx, g_bigminy, g_bigmaxx, g_bigmaxy, pGeom);
        if (bReject)
        {
            break;
        }
    }

    if (bReject)
    {
        return;
    }

    pTex = g_pTextureManager->GetTextureInfo(object_p->nTex);

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GIF_PACKED_AD;
    tex0reg = pTex->tex0;
    m_Packet.buf[m_Packet.size].ul64[0] = tex0reg;
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_TEX0_1;

    // which part of the texture: the sprite's own, or all of it
    if (pSpriteData->flags & 1)
    {
        for (int x = 0; x < 4; x++)
        {
            g_pfTempUV[x][0] = pSpriteData->pfSTs[x][0];
            g_pfTempUV[x][1] = pSpriteData->pfSTs[x][1];
            g_pfTempUV[x][2] = g_pfTempUV[x][3] = 1.0f;
        }

        if (object_p->flipped_f)
        {
            switch (object_p->flipped_f)
            {
            case 1:
                Flip_STs(g_pfTempUV, 1);
                break;
            case 2:
                Flip_STs(g_pfTempUV, 2);
                break;
            case 3:
                Flip_STs(g_pfTempUV, 3);
                break;
            }
        }

        pUV = g_pfTempUV;
    }
    else
    {
        pUV = &g_pfQuadUV[object_p->flipped_f % 3 * 4];
    }

    // BUG: the corners are on the screen already, so this turns nothing
    if (object_p->zr != 0.0f)
    {
        for (int l = 0; l < 4; l++)
        {
            PS2Math_RotateUV(object_p->zr, g_pfQuad[l], g_pfQuad[l]);
        }
    }

    memset(&prim, 0, sizeof(prim));
    prim.PRIM = 4;    // a strip of triangles
    prim.TME = 1;
    prim.ABE = 1;

    m_Packet.buf[m_Packet.size].ul64[0] = SCE_GIF_SET_TAG(4, 0, 1, *(u_long *) &prim, 0, 3);
    m_Packet.buf[m_Packet.size++].ul64[1] = SCE_GS_ST | SCE_GS_RGBAQ << 4 | SCE_GS_XYZF2 << 8;

    for (int i = 0; i < 4; i++)
    {
        pxMath_ScaleVector(tex, pUV[i], fQs[i]);
        m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) tex;
        m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) pnColor;
        m_Packet.buf[m_Packet.size++].ul128 = *(u_long128 *) transGeom[i];
    }
}

/*
================
CSprite::AddSprite

Copies a sprite's description to a free place of m_pSprites. Returns its number, 64 (one too many) when there is none: only the asserts notice that
================
*/
int CSprite::AddSprite(spriteinfo_t *pSprite)
{
    int i;

    ASSERT(m_nNumSprites < MAX_SPRITES, 912);

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (!m_pSprites[i].used)
        {
            break;
        }
    }

    px_assert((i<MAX_SPRITES), "(i<MAX_SPRITES)", "Error - Run out of sprite array entries!!\n", __FILE__, 923, __FUNCTION__);

    m_pSprites[i] = *pSprite;
    m_pSprites[i].used = 1;

    m_nNumSprites++;
    return i;
}

/*
================
CSprite::RemoveSprite
================
*/
void CSprite::RemoveSprite(spriteinfo_t *pSprite)
{
    px_assert((pSprite->used != 0), "(pSprite->used != 0)", "Error - Removing unused sprite!!\n", __FILE__, 953, __FUNCTION__);

    pSprite->used = 0;
    m_nNumSprites--;
}

/*
================
CSprite::StartDraw

Depths are written, and what a sprite lets through is mixed with the background
================
*/
void CSprite::StartDraw()
{
    CStateManager::SetState(SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(gDblBuff.zFBP, gDblBuff.zPSM, 0));
    CStateManager::SetState(SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
}

/*
================
CSprite::ProcessSprite

Takes over a sprite's description that has just been loaded. Returns its place in m_pSprites
================
*/
void *CSprite::ProcessSprite(char *pBuf)
{
    int nIdx;

    nIdx = AddSprite((spriteinfo_t *) pBuf);
    if (nIdx >= 0)
    {
        return &m_pSprites[nIdx];
    }
    return NULL;
}

/*
================
CSprite::AssociateInstance

A sprite has no data of its own for each object that uses it, so this returns NULL
================
*/
void *CSprite::AssociateInstance(int nObjectNum, void *model_data_p)
{
    return NULL;
}

/*
================
CSprite::Initialize
================
*/
void CSprite::Initialize()
{
    m_nNumSprites = 0;
    memset(m_pSprites, 0, sizeof(m_pSprites));
    m_Packet.buf = g_pPacketSpace;
}
