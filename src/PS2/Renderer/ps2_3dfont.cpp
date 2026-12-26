// ps2_3dfont.cpp -- the fonts: a picture of all letters, and the texts that wait in a buffer until the frame is drawn

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"
#include "../../PS2/Renderer/path3.h"
#include "character/Edge.h"

// The two vectors that pxMath_MulVector multiplies, and the product
pxVec4f vecOp0 = { 0.0f };
pxVec4f vecOp1 = { 0.0f };
pxVec4f vecResult = { 0.0f };

// The number of each character in the picture of a font. 127 is a space, 0 the letter A and all that the font doesn't have. Each font has three
// tables: the characters up to 127; those from 128 on, the letters with accents, which have the numbers of DOS and those of Windows (0x8E and 0xC4
// are both an A with two dots); and the signs that a 7 in front announces: the buttons and the arrows
unsigned char font_small[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0,
    0, 60, 57, 58, 0, 37, 52, 36, 53, 39, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 54, 55, 0, 38, 0, 56, 0, 0, 1, 2, 3,
    4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 57, 0, 58, 46, 40, 60, 0, 1, 2, 3,
    4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 57, 59, 58, 0, 0
};
unsigned char font_small_accents[128] = {    // our name
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 62, 0, 0, 0, 0, 67, 68, 0, 0,
    0, 69, 0, 0, 0, 0, 70, 0, 0, 63, 69, 0, 0, 0, 0, 64, 0, 0, 0, 66, 0, 0, 0, 62, 0, 0, 0, 0, 67, 68, 0, 0, 0, 69, 0,
    0, 0, 0, 0, 70, 0, 63, 0, 0, 0, 0, 0, 64, 0, 0, 0
};
unsigned char font_small_signs[40] = {    // our name
    0, 42, 43, 40, 41, 48, 49, 50, 51, 0, 0, 0, 0, 0, 0, 0, 46, 47, 44, 45, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    59, 61, 0, 0, 0
};
unsigned char font_large[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 72, 74, 0, 0,
    71, 73, 75, 94, 95, 0, 63, 67, 62, 66, 65, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 69, 68, 0, 64, 0, 70, 0, 0, 1, 2,
    3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 94, 0, 95, 0, 0, 75, 26, 27,
    28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 94, 96, 95, 0, 0
};
unsigned char font_large_signs[40] = {    // our name
    0, 78, 79, 76, 77, 87, 88, 89, 90, 0, 0, 0, 0, 0, 0, 0, 85, 86, 84, 83, 0, 0, 98, 99, 80, 97, 81, 82, 0, 0, 0, 0,
    91, 92, 93, 96, 0, 0, 0, 0
};
unsigned char font_large_accents[128] = {    // our name
    0, 0, 110, 0, 104, 108, 0, 0, 112, 0, 0, 0, 114, 0, 100, 107, 109, 118, 117, 116, 105, 115, 106, 0, 0, 101, 102, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 107, 0, 0, 0, 0, 0, 0, 0, 0, 107,
    0, 0, 0, 100, 0, 0, 0, 0, 109, 111, 0, 0, 0, 113, 0, 0, 0, 0, 115, 0, 0, 101, 113, 0, 0, 0, 0, 102, 0, 0, 0, 108,
    103, 0, 0, 104, 0, 0, 0, 0, 110, 112, 0, 0, 0, 114, 0, 0, 0, 0, 0, 116, 0, 105, 0, 0, 0, 0, 0, 106, 0, 0, 0
};

FONT2DVERTEX g_sFontVertices[300];              // the corners of the letters of one text

/*
================
InitFont2DVertex

One corner of a letter: position, colour, and place in the texture
================
*/
inline FONT2DVERTEX InitFont2DVertex(float *p, int *color, float tu, float tv)
{
    FONT2DVERTEX v;

    v.p[0] = p[0];
    v.p[1] = p[1];
    v.p[2] = p[2];
    v.p[3] = p[3];

    v.color[0] = color[0];
    v.color[1] = color[1];
    v.color[2] = color[2];
    v.color[3] = color[3];
    v.tu = tu;
    v.tv = tv;
    return v;
}

/*
================
C3DFont::C3DFont

Does nothing: Initialize sets the members
================
*/
C3DFont::C3DFont()
{
}

/*
================
C3DFont::Initialize

Makes the font from its picture: iFontAcross letters of iFontWidth by iFontHeight pixels in each row, iMaxFonts in all. iFlags: 0x1000 for the
large font, 0x2000 for the small one, which decides how its texts are read
================
*/
void C3DFont::Initialize(int iFontTextureId, char *iFontPtr, int iFileType, int iFontWidth, int iFontHeight,
        int iFontAcross, int iMaxFonts, int iFlags)
{
    int i;

    m_iFontWidth = iFontWidth;
    m_iFontHeight = iFontHeight;
    m_iFontAcross = iFontAcross;
    m_iFontFlags = iFlags;
    m_iMaxFonts = iMaxFonts;
    m_iFontTextureId = iFontTextureId;
    m_iFileType = iFileType;

    m_fFontXScale = 1.0f;
    m_fFontYScale = 1.0f;

    if (m_iFontFlags & 0x1000)
    {
        m_iSpaceWidth = 12;
        m_iSpaceHeight = m_iFontHeight;
    }

    if (m_iFontFlags & 0x2000)
    {
        m_iSpaceWidth = 4;
        m_iSpaceHeight = m_iFontHeight;
    }

    m_iSavedStateBlock = 0;
    m_iDrawTextStateBlock = 0;

    for (i = 0; i < m_iMaxFonts; i++)
    {
        m_iFontWidths[i] = 0;
    }

    InitializeFontScale();

    SetFontWidths(iFontPtr);

    CreateFont(iFontPtr);
}

/*
================
C3DFont::~C3DFont

The texture isn't freed here
================
*/
C3DFont::~C3DFont()
{
}

/*
================
C3DFont::CreateFont

Loads the picture as a texture and works out where in it each letter lies. The widths must be known already
================
*/
void C3DFont::CreateFont(char *file_buffer)
{
    int texNum;
    texturecontainer_t *pTex;
    int x;
    int y;

    m_fTextScale = 1.0f;

    texNum = g_pTextureManager->New_CreateTexture(m_iFontTextureId, file_buffer, m_iFileType, 0, 1);

    m_iTexNum = texNum;

    g_pTextureManager->BindTexture(m_iTexNum, 0, true);

    pTex = g_pTextureManager->GetTextureInfo(texNum);

    if (!pTex)
    {
        return;
    }

    m_iTexWidth = pTex->nWidth;
    m_iTexHeight = pTex->nHeight;

    x = 0;
    y = 0;

    for (int i = 0; i < m_iMaxFonts; i++)
    {
        int w = m_iFontWidths[i];

        m_fTexCoords[i][0] = (float) x / m_iTexWidth;
        m_fTexCoords[i][1] = (float) y / m_iTexHeight;
        m_fTexCoords[i][2] = (float) (x + w) / m_iTexWidth;
        m_fTexCoords[i][3] = (float) (y + m_iFontHeight) / m_iTexHeight;

        x += m_iFontWidth;
        if (x >= m_iFontWidth * m_iFontAcross)
        {
            x = 0;
            y += m_iFontHeight;
        }
    }

    ResetTextBuf();
}

/*
================
C3DFont::GetFontScaleX
================
*/
float C3DFont::GetFontScaleX()
{
    return m_fFontXScale;
}

/*
================
C3DFont::GetFontScaleY
================
*/
float C3DFont::GetFontScaleY()
{
    return m_fFontYScale;
}

/*
================
C3DFont::SetFontScaleX
================
*/
void C3DFont::SetFontScaleX(float newXScale)
{
    m_fFontXScale = newXScale;
}

/*
================
C3DFont::SetFontScaleY

Sets the height of a line, too, which is never less than 8 pixels
================
*/
void C3DFont::SetFontScaleY(float newYScale)
{
    m_fFontYScale = newYScale;

    vecOp0[0] = m_iFontHeight << 8;
    vecOp1[0] = m_fFontYScale;
    pxMath_MulVector(vecResult, vecOp0, vecOp1);

    m_iSpaceHeight = (int) (vecResult[0] / 256.0f);

    if (m_iSpaceHeight <= 8)
    {
        m_iSpaceHeight = 8;
    }
}

/*
================
C3DFont::DrawTextScaled

Left empty: Draw2DText does the work
================
*/
void C3DFont::DrawTextScaled(float x, float y, float z, float fXScale, float fYScale, int iColor, char *strText,
        int iFlags)
{
}

/*
================
C3DFont::Draw2DText

Puts a text into the buffer, to be drawn when the frame is finished (RenderTextInBuf). iColor is 0xAABBGGRR; sx and sy are pixels, the lower right
corner is about 640, 480
================
*/
void C3DFont::Draw2DText(float sx, float sy, int iColor, char *strText, float xscale, float yscale, int iFlags)
{
    STR_INFO strInfo;

    strInfo.r = iColor & 0xFF;
    strInfo.g = (iColor >> 8) & 0xFF;
    strInfo.b = (iColor >> 16) & 0xFF;
    strInfo.a = (iColor >> 24) & 0xFF;

    strInfo.pos[0] = sx;
    strInfo.pos[1] = sy;
    strInfo.pos[2] = 0.0f;
    strInfo.p = strText;
    strInfo.flags = iFlags | 1;

    strInfo.xscale = xscale;
    strInfo.yscale = yscale;

    AddStr2TextBuf(&strInfo);
}

/*
================
C3DFont::InitializeFontScale

Left empty
================
*/
void C3DFont::InitializeFontScale()
{
}

/*
================
C3DFont::SetFontWidths

Measures the letters in the font's picture, a BMP file with 16, 256 or more colours. A letter ends in front of the first column that is magenta
(255, 0, 255) from top to bottom. Returns -1 when the file isn't a BMP, otherwise 1; the caller doesn't look at it
================
*/
int C3DFont::SetFontWidths(char *file_buffer)
{
    BMPFile_t *bitmap;
    char *pPixel;
    unsigned int pnPal[256];
    unsigned int pixelColor;
    int i;
    int j;
    int x;
    int y;
    int flag;
    int pix;
    char *font_p;
    int bitmap_h;
    int bitmap_w;
    float fByteSize;
    int nColors;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    int iWidthsInByte;

    if (m_iFileType)
    {
        return -1;
    }

    bitmap = (BMPFile_t *) file_buffer;

    bitmap_w = bitmap->biWidth;
    bitmap_h = bitmap->biHeight;
    fByteSize = bitmap->biBitCount / 8.0f;

    iWidthsInByte = (int) (bitmap_w * fByteSize);

    // a BMP begins with its lowest line, so the first line of the letters is the last one of the file
    pPixel = &file_buffer[bitmap->nImageOFS + iWidthsInByte * (bitmap_h - 1)];

    nColors = 1 << bitmap->biBitCount;

    if (nColors == 0)
    {
        nColors = 256;
    }

    // the palette stands behind the two headers
    memcpy(pnPal, file_buffer + 54, nColors * 4);

    for (i = 0; i < m_iMaxFonts; i++)
    {
        if (i % m_iFontAcross == 0)
        {
            font_p = pPixel - i / m_iFontAcross * m_iFontHeight * iWidthsInByte;
        }
        else
        {
            font_p = &font_p[(int) (m_iFontWidth * fByteSize)];
        }

        m_iFontWidths[i] = m_iFontWidth;
        flag = 0;

        for (x = 0; x < m_iFontWidth; x++)
        {
            flag = 1;

            for (y = 0; y < m_iFontHeight; y++)
            {
                if (bitmap->biBitCount == 4)
                {
                    // BUG: the byte of an odd column is x / 2, as below, not x
                    if (x & 1)
                    {
                        pix = font_p[x - y * iWidthsInByte] & 0xF0;
                        pix >>= 4;
                    }
                    else
                    {
                        pix = font_p[(int) (x * fByteSize) - y * iWidthsInByte] & 0xF;
                    }

                    pixelColor = pnPal[pix];
                }
                else if (bitmap->biBitCount == 8)
                {
                    pix = font_p[x - y * iWidthsInByte] & 0xFF;
                    pixelColor = pnPal[pix];
                }
                else
                {
                    pixelColor = 0;

                    for (j = 3; j > 0; j--)
                    {
                        pix = font_p[(int) (x * fByteSize) + j - y * iWidthsInByte] & 0xFF;

                        pixelColor |= pix << ((3 - j) * 8);
                    }
                }

                r = pixelColor;
                g = pixelColor >> 8;
                b = pixelColor >> 16;

                if (r != 255 || g != 0 || b != 255)
                {
                    flag = 2;
                    break;
                }
            }

            // the whole column was magenta
            if (flag != 2)
            {
                m_iFontWidths[i] = x;
                break;
            }
        }
    }

    return 1;
}

/*
================
C3DFont::DrawPrimitive

Sends iTotal letters, four corners each, to the GS, and waits until they are drawn. Letters with clipped_f set are left out. iRender_f 1: the
corners are pixels of a 640 by 480 picture; 2: they are coordinates of the GS already. iStart isn't used
================
*/
void C3DFont::DrawPrimitive(FONT2DVERTEX *pPrim, int iStart, int iTotal, int iRender_f)
{
    unsigned long giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 10), 0x5353535310L };     // PRIM, RGBAQ, four times UV and XYZ2
    int idata[4];
    pxVec4f temp;
    int i;                                      // unused
    int j;
    sceGifPacket packetGS;
    int v01[4];

    g_pDMAGIF = sceDmaGetChan(2);                 // the GIF
    g_pDMAGIF->chcr.TTE = 1;

    sceGifPkInit(&packetGS, (u_long128 *) 0x70000000);           // in the scratchpad
    sceGifPkEnd(&packetGS, 0, 0, 0);
    sceGifPkOpenGifTag(&packetGS, *(u_long128 *) giftag);

    for (j = 0; j < iTotal; j++)
    {
        if (pPrim->clipped_f)
        {
            pPrim += 4;
            continue;
        }

        sceGifPkAddGsData(&packetGS, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 1, 0, 0));

        idata[0] = pPrim->color[0];
        idata[1] = pPrim->color[1];
        idata[2] = pPrim->color[2];
        idata[3] = pPrim->color[3];

        sceGifPkAddGsData(&packetGS, SCE_GS_SET_RGBAQ(idata[0], idata[1], idata[2], idata[3], 0));

        for (int i = 0; i < 4; i++)
        {
            temp[0] = pPrim->tu;
            temp[1] = pPrim->tv;
            temp[2] = 0.0f;
            temp[3] = 0.0f;

            sceVu0FTOI4Vector(idata, temp);

            sceGifPkAddGsData(&packetGS, SCE_GS_SET_UV(idata[0], idata[1]));

            if (iRender_f & 2)
            {
                v01[0] = (int) pPrim->p[0];
                v01[1] = (int) pPrim->p[1];

                v01[2] = 0xFFFFFF;
            }

            // the middle of the picture lies at 2048, 2048, and a field has half of the lines
            if (iRender_f & 1)
            {
                v01[0] = (int) (pPrim->p[0] + 1728.0f) * 16;

                if (G_Pal_Flag)
                {
                    v01[1] = (int) (pPrim->p[1] / 2.0f + 1920.0f) * 16;
                }
                else
                {
                    v01[1] = (int) (pPrim->p[1] / 2.0f + 1928.0f) * 16;
                }

                if (oddFrame == 0)
                {
                    v01[1] += 8;
                }

                v01[2] = 0xFFFFFF;
            }

            sceGifPkAddGsData(&packetGS, SCE_GS_SET_XYZ(v01[0], v01[1], v01[2]));
            pPrim++;
        }
    }

    sceGifPkCloseGifTag(&packetGS);
    sceGifPkTerminate(&packetGS);

    sceDmaSend(g_pDMAGIF, (void *) (((int) packetGS.pBase & 0x3FF0) | 0x80000000));       // bit 31: the scratchpad
    sceGsSyncPath(0, 0);
}

/*
================
C3DFont::GetFontWidth

c is the number of a letter in the font, not a character
================
*/
int C3DFont::GetFontWidth(char c)
{
    return m_iFontWidths[c];
}

/*
================
C3DFont::ResetTextBuf

Forgets all texts that wait to be drawn
================
*/
void C3DFont::ResetTextBuf()
{
    m_textBuf.currStrPos = 0;
    m_textBuf.strNum = 0;
}

/*
================
C3DFont::AddStr2TextBuf

Copies a text and all that belongs to it into the buffer. Returns 0 when there is no room, or when the text has more than 126 characters; it isn't
drawn then
================
*/
int C3DFont::AddStr2TextBuf(STR_INFO *strInfo_p)
{
    char *str_p;                                // unused
    int str_len = strlen(strInfo_p->p) + 1;
    int str_num = m_textBuf.strNum;
    int curr_pos = m_textBuf.currStrPos;
    STR_INFO *temp = &m_textBuf.strInfo[str_num];

    if (m_textBuf.strNum >= 127)
    {
        return 0;
    }

    if (curr_pos >= 16129)
    {
        return 0;
    }

    if (str_len >= 128)
    {
        return 0;
    }

    temp->p = m_textBuf.strBuf + curr_pos;
    strcpy(temp->p, strInfo_p->p);
    temp->a = strInfo_p->a;
    temp->r = strInfo_p->r;
    temp->g = strInfo_p->g;
    temp->b = strInfo_p->b;
    temp->pos[0] = strInfo_p->pos[0];
    temp->pos[1] = strInfo_p->pos[1];
    temp->pos[2] = strInfo_p->pos[2];

    temp->trans[0] = strInfo_p->trans[0];
    temp->trans[1] = strInfo_p->trans[1];
    temp->trans[2] = strInfo_p->trans[2];
    temp->trans[3] = strInfo_p->trans[3];
    temp->rot[0] = strInfo_p->rot[0];
    temp->rot[1] = strInfo_p->rot[1];
    temp->rot[2] = strInfo_p->rot[2];
    temp->rot[3] = strInfo_p->rot[3];

    temp->xscale = strInfo_p->xscale;
    temp->yscale = strInfo_p->yscale;

    temp->flags = strInfo_p->flags;

    m_textBuf.currStrPos += str_len;

    m_textBuf.strNum++;

    return 1;
}

/*
================
C3DFont::RenderTextInBuf

Draws all texts of the buffer. ResetTextBuf empties it
================
*/
void C3DFont::RenderTextInBuf()
{
    int str_num = m_textBuf.strNum;
    STR_INFO *strInfo_p;
    texturecontainer_t *pTex;

    pTex = g_pTextureManager->BindTexture(m_iTexNum, 0, false);

    if (!pTex)
    {
        return;
    }

    // only what has an alpha of 0x80 or more, whatever its depth
    CStateManager::SetState(SCE_GS_TEST_1, SCE_GS_SET_TEST(1, 5, 0x80, 0, 0, 0, 1, 1));

    for (int i = 0; i < str_num; i++)
    {
        strInfo_p = &m_textBuf.strInfo[i];
        RenderStr(strInfo_p);
    }
}

/*
================
C3DFont::RenderStr

Flag 1: a text on the screen, flag 2: one that stands in the arena
================
*/
void C3DFont::RenderStr(STR_INFO *strInfo_p)
{
    if (strInfo_p->flags & 1)
    {
        Render2DFont(strInfo_p);
    }

    if (strInfo_p->flags & 2)
    {
        Render3DFont(strInfo_p);
    }
}

/*
================
C3DFont::Render2DFont

Draws a text on the screen. The font's scale is the text's only as long as that takes
================
*/
void C3DFont::Render2DFont(STR_INFO *strInfo_p)
{
    float fStartX = strInfo_p->pos[0];         // never read
    char *strText = strInfo_p->p;             // never read
    float fOldXScale;
    float fOldYScale;
    FONT2DVERTEX *pVertices;
    int iNumTriangles;

    if (strInfo_p->xscale != 1.0f)
    {
        fOldXScale = GetFontScaleX();

        SetFontScaleX(strInfo_p->xscale);
    }

    if (strInfo_p->yscale != 1.0f)
    {
        fOldYScale = GetFontScaleY();

        SetFontScaleY(strInfo_p->yscale);
    }

    pVertices = g_sFontVertices;

    iNumTriangles = BuildFontPrim(strInfo_p);

    for (int i = 0; i < iNumTriangles * 4; i++, pVertices++)
    {
        pVertices->clipped_f = 0;
    }

    if (iNumTriangles > 0)
    {
        pVertices = g_sFontVertices;
        DrawPrimitive(pVertices, 0, iNumTriangles, strInfo_p->flags);
    }

    if (strInfo_p->xscale != 1.0f)
    {
        SetFontScaleX(fOldXScale);
    }

    if (strInfo_p->yscale != 1.0f)
    {
        SetFontScaleY(fOldYScale);
    }
}

/*
================
C3DFont::Render3DFont

Draws a text that stands in the arena, turned and moved by the text's rot and trans. Its lines begin as on the screen, with the middle of the
picture as the point that it turns around. A letter that isn't wholly in the picture isn't drawn
================
*/
void C3DFont::Render3DFont(STR_INFO *strInfo_p)
{
    static float matWork[4][4];
    static float matRot[4][4];
    static float matLocalWorld[4][4];
    static float matLocalScreen[4][4];
    FONT2DVERTEX *pTemp;
    FONT2DVERTEX *pVertices = g_sFontVertices;
    int iNumTriangles;

    iNumTriangles = BuildFontPrim(strInfo_p);

    for (int i = 0; i < iNumTriangles * 4; i++, pVertices++)
    {
        pVertices->clipped_f = 0;
    }

    pxVec4f pfOrigin;

    pfOrigin[0] = -320.0f;

    if (G_Pal_Flag)
    {
        pfOrigin[1] = -256.0f;
    }
    else
    {
        pfOrigin[1] = -240.0f;
    }

    pfOrigin[2] = 0.0f;
    pfOrigin[3] = 1.0f;

    sceVu0TransMatrix(matWork, g_matUnit, pfOrigin);

    sceVu0RotMatrix(matRot, matWork, strInfo_p->rot);

    pfOrigin[0] = strInfo_p->trans[0];
    pfOrigin[1] = strInfo_p->trans[1];
    pfOrigin[2] = strInfo_p->trans[2];
    pfOrigin[3] = 1.0f;

    sceVu0TransMatrix(matLocalWorld, matRot, pfOrigin);

    pxMath_MulMatrix(matLocalScreen, grCamera.World2Screen, matLocalWorld);

    pTemp = g_sFontVertices;

    for (int i = 0; i < iNumTriangles; i++)
    {
        bool bReject = false;
        FONT2DVERTEX *pCurrTri;

        pCurrTri = pTemp;

        for (int j = 0; j < 4; j++)
        {
            int temp[4];
            pxVec4f v0;

            v0 = pTemp->p;

            sceVu0RotTransPers(temp, matLocalScreen, v0, 1);

            bReject = RalphClip2D(g_bigminx, g_bigminy, g_bigmaxx, g_bigmaxy, temp) != 0;

            // go on with the next letter
            if (bReject)
            {
                pTemp = pCurrTri;

                for (int b = 0; b < 4; b++)
                {
                    pCurrTri->clipped_f = 1;
                    pCurrTri++;
                }

                pTemp += 4;
                break;
            }

            pTemp->p[0] = temp[0];
            pTemp->p[1] = temp[1];
            pTemp->p[2] = temp[2];
            pTemp->p[3] = temp[3];
            pTemp++;
        }
    }

    if (iNumTriangles > 0)
    {
        pVertices = g_sFontVertices;
        DrawPrimitive(pVertices, 0, iNumTriangles, strInfo_p->flags);
    }
}

/*
================
C3DFont::BuildFontPrim

Places the letters of a text and puts their corners into g_sFontVertices. Returns the number of letters
================
*/
int C3DFont::BuildFontPrim(STR_INFO *strInfo_p)
{
    float fStartX = strInfo_p->pos[0];
    unsigned char *strText = (unsigned char *) strInfo_p->p;
    FONT2DVERTEX *pVertices;
    int iNumTriangles;
    unsigned int r;
    unsigned int g;
    unsigned int b;
    unsigned int a;
    float sx;
    float sy;

    pVertices = g_sFontVertices;
    iNumTriangles = 0;

    sx = strInfo_p->pos[0];
    sy = strInfo_p->pos[1];

    r = strInfo_p->r;
    g = strInfo_p->g;
    b = strInfo_p->b;
    a = strInfo_p->a;

    while (*strText)
    {
        unsigned char c = *strText;
        unsigned char nc = 255;
        int iSpaceWidth;                        // unused
        float tx1;
        float ty1;
        float tx2;
        float ty2;
        float w;
        float h;
        float sl;
        float u1;
        float v1;
        float u2;
        float v2;
        pxVec4f v0;
        int clr[4];

        if (c == '\n')
        {
            sx = fStartX;

            sy += m_iSpaceHeight;

            strText++;
        }

        if (c == ' ')
        {
            sx += m_iSpaceWidth * m_fFontXScale;

            strText++;
            continue;
        }

        if (m_iFontFlags & 0x1000)
        {
            nc = TransLargeInc(&strText);
        }

        if (m_iFontFlags & 0x2000)
        {
            nc = TransSmall(&strText);
        }

        if (nc == 255)
        {
            continue;
        }

        // place and size of the letter in the texture
        tx1 = m_fTexCoords[nc][0];
        ty1 = m_fTexCoords[nc][1];
        tx2 = m_fTexCoords[nc][2];
        ty2 = m_fTexCoords[nc][3];

        w = 0.0f;
        h = 0.0f;
        sl = 0.0f;

        vecOp0[0] = tx1;
        vecOp0[1] = ty1;
        vecOp0[2] = tx2;
        vecOp0[3] = ty2;
        vecOp1[0] = m_iTexWidth;
        vecOp1[1] = m_iTexHeight;
        vecOp1[2] = m_iTexWidth;
        vecOp1[3] = m_iTexHeight;

        pxMath_MulVector(vecResult, vecOp0, vecOp1);

        u1 = vecResult[0];
        v1 = vecResult[1];
        u2 = vecResult[2];
        v2 = vecResult[3];

        vecOp0[0] = u2 - u1;
        vecOp0[1] = v2 - v1;
        vecOp1[0] = m_fFontXScale;
        vecOp1[1] = m_fFontYScale;
        pxMath_MulVector(vecResult, vecOp0, vecOp1);

        w = vecResult[0];
        h = vecResult[1];

        clr[0] = r;
        clr[1] = g;
        clr[2] = b;
        clr[3] = a;

        v0[0] = sx + 0.0f - 0.5f;
        v0[1] = sy + h - 0.5f;
        v0[2] = 0.9f;
        v0[3] = 1.0f;

        v0[2] = 0.0f;
        *pVertices++ = InitFont2DVertex(v0, clr, u1, v2);

        v0[0] = sx + w - 0.5f;
        v0[1] = sy + h - 0.5f;
        v0[2] = 0.9f;
        v0[3] = 1.0f;
        v0[2] = 0.0f;

        *pVertices++ = InitFont2DVertex(v0, clr, u2, v2);

        v0[0] = sx + 0.0f + sl - 0.5f;
        v0[1] = sy + 0.0f - 0.5f;
        v0[2] = 0.9f;
        v0[3] = 1.0f;
        v0[2] = 0.0f;

        *pVertices++ = InitFont2DVertex(v0, clr, u1, v1);

        v0[0] = sx + w + sl - 0.5f;
        v0[1] = sy + 0.0f - 0.5f;
        v0[2] = 0.9f;
        v0[3] = 1.0f;
        v0[2] = 0.0f;

        *pVertices++ = InitFont2DVertex(v0, clr, u2, v1);
        iNumTriangles++;

        sx += w + m_fFontXScale * 2.0f;
    }

    return iNumTriangles;
}

/*
================
C3DFont::GetStrNum

The number of texts in the buffer
================
*/
int C3DFont::GetStrNum()
{
    return m_textBuf.strNum;
}

/*
================
TransSmall

Takes the next sign off *p and returns its number in the small font, or 255 for one that it doesn't know and at the end of the text. A 7 announces
one of the font's own signs
================
*/
int TransSmall(unsigned char **p)
{
    unsigned char *s;      // our name
    unsigned int c;        // our name
    int nc = 255;          // our name

    if (!p)
    {
        return 255;
    }

    s = *p;
    if (!s)
    {
        return 255;
    }

    c = *s;

    if (c != 0)
    {
        if (c == 7)
        {
            s++;
            c = *s;
            nc = font_small_signs[c];
        }
        else if (c < 128)
        {
            nc = font_small[c];
        }
        else
        {
            c -= 128;
            if (c < 128)
            {
                nc = font_small_accents[c];
            }
        }
    }

    s++;
    *p = s;

    return nc;
}

/*
================
TransLargeInc

Takes the next sign off *p and returns its number in the large font, or 255 for one that it doesn't know and at the end of the text. A 7 announces
one of the font's own signs. The buttons L1, L2, R1 and R2 can also be written with their two letters
================
*/
int TransLargeInc(unsigned char **p)
{
    unsigned char *s;      // our name
    unsigned int c;        // our name
    int nc = 255;

    if (!p)
    {
        return 255;
    }

    s = *p;
    if (!s)
    {
        return 255;
    }

    c = *s;

    if (c != 0)
    {
        if (c == 7)
        {
            s++;
            c = *s;
            nc = font_large_signs[c];
        }
        else if (c < 128)
        {
            if (c == 'L' && s[1] == '1')
            {
                s++;
                nc = 87;
            }
            else if (c == 'L' && s[1] == '2')
            {
                s++;
                nc = 88;
            }
            else if (c == 'R' && s[1] == '1')
            {
                s++;
                nc = 89;
            }
            else if (c == 'R' && s[1] == '2')
            {
                s++;
                nc = 90;
            }
            else
            {
                nc = font_large[c];
            }
        }
        else
        {
            c -= 128;
            if (c < 128)
            {
                nc = font_large_accents[c];
            }
        }
    }

    s++;
    *p = s;

    return nc;
}
