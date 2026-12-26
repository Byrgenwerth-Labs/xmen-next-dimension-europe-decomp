// TextureManager.cpp -- textures: reads picture files, gives them a place in video memory, and makes the packets that load and select them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

// the order of the colors in a palette of 256: of every 32, the GS has the second and the third eight the other way around
static unsigned char swizzle_lut[32] = {
    0,  1,  2,  3,  4,  5,  6,  7,
    16, 17, 18, 19, 20, 21, 22, 23,
    8,  9,  10, 11, 12, 13, 14, 15,
    24, 25, 26, 27, 28, 29, 30, 31
};
static const float LOG_2 = logf(2.0f);
int g_nTim2SizeHack;                // size of the TIM2 buffer for ReadTIM2File
int G_MIP_f;                        // the smaller versions in P2N files: 0 none, 1 if the file says that it has them, 2 always
unsigned long long GifBase[100];    // the packet of SetupLoadTextureGIF
sceVif1Packet vif1_pkt;             // the packet that the AddUploadCode functions write
int last_slot = -1;                 // our name: see FindFreeSlot; tgtNew_LoadTextureRange sets both
int slots_in_a_row = 0;             // our name

/*
================
CTextureManager::Reset

No texture is selected
================
*/
void CTextureManager::Reset()
{
    m_nCurrentTexture = -1;
    m_nCurrentTexture2 = -1;
}

/*
================
CTextureManager::SetupLoadTextureGIF

Makes the packet that loads a texture and its palette into video memory
================
*/
void CTextureManager::SetupLoadTextureGIF(texturecontainer_t *pContainer)
{
    int texture_qwc;
    sceGifPacket gif_pkt;
    unsigned short dest_buff = pContainer->VRAMaddr;    // our name

    CalcBufferWidth(pContainer);

    texture_qwc = pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 128;

    sceGifPkInit(&gif_pkt, (u_long128 *) GifBase);
    sceGifPkReset(&gif_pkt);

    sceGifPkCnt(&gif_pkt, 0, 0, 0);

    sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1));
    sceGifPkAddGsData(&gif_pkt, SCE_GIF_PACKED_AD);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_BITBLTBUF(pContainer->pBuff, pContainer->nBufferWidthPixels, pContainer->nFormat,
                dest_buff, pContainer->nBufferWidthPixels, pContainer->nFormat));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_BITBLTBUF);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TRXREG(pContainer->nWidth, pContainer->nHeight));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_TRXREG);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_TRXPOS);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TRXDIR(0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_TRXDIR);

    sceGifPkCnt(&gif_pkt, 0, 0, 0);

    if (pContainer->image.bitdepth < 16)
    {
        // the palette follows
        sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(texture_qwc, 0, 0, 0, 2, 0));
    }
    else
    {
        sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(texture_qwc, 1, 0, 0, 2, 0));
    }

    sceGifPkRef(&gif_pkt, pContainer->pBuff, texture_qwc, 0, 0, 0);

    if (pContainer->image.bitdepth < 16)
    {
        int clut_width;
        int clut_height;
        int clut_buffer_width = 1;    // our name

        if (pContainer->image.bitdepth == 8)
        {
            clut_width = 16;
            clut_height = 16;
        }
        else
        {
            clut_width = 16;
            clut_height = 2;
        }

        texture_qwc = (clut_width * clut_height) >> 2;

        sceGifPkCnt(&gif_pkt, 0, 0, 0);

        sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(5, 0, 0, 0, 0, 1));
        sceGifPkAddGsData(&gif_pkt, 0xEEEEE);

        sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_BITBLTBUF(pContainer->pnPalette, clut_buffer_width, pContainer->nPalFormat,
                    pContainer->nClutLocation, clut_buffer_width, pContainer->nPalFormat));
        sceGifPkAddGsData(&gif_pkt, SCE_GS_BITBLTBUF);

        sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TRXREG(clut_width, clut_height));
        sceGifPkAddGsData(&gif_pkt, SCE_GS_TRXREG);

        sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0));
        sceGifPkAddGsData(&gif_pkt, SCE_GS_TRXPOS);

        sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TRXDIR(0));
        sceGifPkAddGsData(&gif_pkt, SCE_GS_TRXDIR);

        sceGifPkAddGsData(&gif_pkt, 0);
        sceGifPkAddGsData(&gif_pkt, SCE_GS_TEXFLUSH);

        sceGifPkCnt(&gif_pkt, 0, 0, 0);

        sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(texture_qwc, 1, 0, 0, 2, 0));

        sceGifPkRef(&gif_pkt, (u_long128 *) pContainer->pnPalette, texture_qwc, 0, 0, 0);
    }

    sceGifPkEnd(&gif_pkt, 0, 0, 0);

    sceGifPkTerminate(&gif_pkt);

    FlushCache(WRITEBACK_DCACHE);
}

/*
================
CTextureManager::LoadTextureGIF

Sends that packet, and waits until the texture is there
================
*/
void CTextureManager::LoadTextureGIF(texturecontainer_t *pContainer)
{
    sceDmaSend(g_pDMAGIF, (void *) ((unsigned int) GifBase & 0x0FFFFFFF));
    sceGsSyncPath(0, 0);
}

/*
================
CTextureManager::OpenUploadCode

Begins a packet at code_p that loads textures by the way of the vector unit's interface. It gets its parts from the AddUploadCode functions
================
*/
void CTextureManager::OpenUploadCode(char *code_p)
{
    sceVif1PkInit(&vif1_pkt, (u_long128 *) code_p);
    sceVif1PkReset(&vif1_pkt);
}

/*
================
CTextureManager::AddUploadAreaCode

The part for one picture: texture_qwc times 16 bytes from source_buff go to the block dest_buff of video memory
================
*/
void CTextureManager::AddUploadAreaCode(u_long128 *source_buff, int dest_buff, int texture_qwc, int format, int width, int height, int buffer_width)
{
    unsigned long giftg2[2] = { SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1), 0xEEEEEEEEE };

    PX_ASSERT(((int)source_buff & 127) == 0, 362);
    PX_ASSERT(texture_qwc!=0, 363);

    sceVif1PkCnt(&vif1_pkt, 0);
    sceVif1PkOpenDirectCode(&vif1_pkt, 0);
    sceVif1PkOpenGifTag(&vif1_pkt, *(u_long128 *) giftg2);

    sceVif1PkAddGsAD(&vif1_pkt, SCE_GS_BITBLTBUF,
            SCE_GS_SET_BITBLTBUF(source_buff, buffer_width, format, dest_buff, buffer_width, format));

    sceVif1PkAddGsAD(&vif1_pkt, SCE_GS_TRXREG, SCE_GS_SET_TRXREG(width, height));
    sceVif1PkAddGsAD(&vif1_pkt, SCE_GS_TRXPOS, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0));

    sceVif1PkAddGsAD(&vif1_pkt, SCE_GS_TRXDIR, SCE_GS_SET_TRXDIR(0));

    sceVif1PkCloseGifTag(&vif1_pkt);
    sceVif1PkCloseDirectCode(&vif1_pkt);

    // a tag for the data, and the data themselves by their address
    sceVif1PkCnt(&vif1_pkt, 0);
    sceVif1PkAlign(&vif1_pkt, 2, 3);
    sceVif1PkAddCode(&vif1_pkt, SCE_VIF1_SET_DIRECT(1, 0));

    sceVif1PkAddGsData(&vif1_pkt, SCE_GIF_SET_TAG(texture_qwc, 0, 0, 0, 2, 0));
    sceVif1PkAddGsData(&vif1_pkt, 0);

    sceVif1PkRef(&vif1_pkt, source_buff, texture_qwc, 0, SCE_VIF1_SET_DIRECT(texture_qwc, 0), 0);
}

/*
================
CTextureManager::Calc_VRAM_Memory

Gives a texture its place in video memory. Returns the block
================
*/
unsigned int CTextureManager::Calc_VRAM_Memory(int nSlot)
{
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];
    pContainer->VRAMaddr = GetVRAMBlock(pContainer);

    return pContainer->VRAMaddr;
}

/*
================
CTextureManager::Get_VRAM_Memory

Which place it has
================
*/
unsigned short CTextureManager::Get_VRAM_Memory(int nSlot)
{
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];

    return pContainer->VRAMaddr;
}

/*
================
tgtGet_VRAM_Memory

The same for code that doesn't know the class
================
*/
unsigned short tgtGet_VRAM_Memory(int nSlot)
{
    return g_pTextureManager->Get_VRAM_Memory(nSlot);
}

/*
================
CTextureManager::AddUploadCodePalette

The part for a texture's palette: 256 or 32 colors. With skip nothing is added; all callers have 0
================
*/
void CTextureManager::AddUploadCodePalette(int nSlot, int skip)
{
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];

    if (pContainer->image.bitdepth < 16)
    {
        int clut_width;
        int clut_height;
        int texture_qwc;    // our name

        if (pContainer->image.bitdepth == 8)
        {
            clut_width = 16;
            clut_height = 16;
        }
        else
        {
            clut_width = 16;
            clut_height = 2;
        }

        texture_qwc = clut_width * clut_height * 4;

        if (!skip)
        {
            AddUploadAreaCode((u_long128 *) pContainer->pnPalette, pContainer->nClutLocation, texture_qwc, pContainer->nPalFormat,
                    clut_width, clut_height, 1);
        }
    }
}

/*
================
CTextureManager::AddUploadCodeMainTexture

The part for the texture without its smaller versions. One that was converted is loaded as if it had 32 bits per pixel, with a width and
height that give the same number of bytes. guess: that is faster.
With skip nothing is added; all callers have 0 for both
================
*/
void CTextureManager::AddUploadCodeMainTexture(int nSlot, int skip, int unknown)
{
    int texture_qwc;
    u_long128 *source_buff;
    int dest_buff;
    int height;
    int width;
    int buffer_width;
    int format;
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];
    source_buff = pContainer->pBuff;
    dest_buff = pContainer->VRAMaddr;
    texture_qwc = pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 128;

    height = pContainer->nHeight;
    width = pContainer->nWidth;
    buffer_width = pContainer->nBufferWidthPixels;

    if (pContainer->nConverted32)
    {
        if (pContainer->image.bitdepth == 4)
        {
            height /= 4;
        }
        else
        {
            height /= 2;
        }
        width /= 2;
        buffer_width /= 2;

        format = SCE_GS_PSMCT32;
    }
    else
    {
        format = pContainer->nFormat;
    }

    if (!skip)
    {
        AddUploadAreaCode(source_buff, dest_buff, texture_qwc, format, width, height, buffer_width);
    }
}

/*
================
CTextureManager::AddUploadCodeMipMapTexture

The parts for the two smaller versions, which stand behind the texture. With skip nothing is added; all callers have 0
================
*/
void CTextureManager::AddUploadCodeMipMapTexture(int nSlot, int skip)
{
    texturecontainer_t *pContainer;
    int texture_qwc;

    pContainer = &m_pTextures[nSlot];

    if (pContainer->nFlags & 4)
    {
        u_long128 *source_buff;
        int dest_buff;
        int height;
        int width;
        int buffer_width;
        int format;

        source_buff = (u_long128 *) ((char *) pContainer->pBuff + pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 8);
        dest_buff = pContainer->Mip_Level1;
        texture_qwc = pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 128 / 4;

        height = pContainer->nHeight;
        width = pContainer->nWidth;
        buffer_width = pContainer->nBufferWidthPixels;

        width /= 2;
        height /= 2;

        buffer_width /= 2;
        if (buffer_width == 0)
        {
            buffer_width = 1;
        }

        if (pContainer->nConverted32)
        {
            if (pContainer->image.bitdepth == 4)
            {
                height /= 4;
            }
            else
            {
                height /= 2;
            }
            width /= 2;
            buffer_width /= 2;

            format = SCE_GS_PSMCT32;
        }
        else
        {
            format = pContainer->nFormat;
        }

        if (!skip)
        {
            AddUploadAreaCode(source_buff, dest_buff, texture_qwc, format, width, height, buffer_width);
        }
    }

    if (pContainer->nFlags & 4)
    {
        u_long128 *source_buff;
        int dest_buff;
        int height;
        int width;
        int buffer_width;
        int format;

        source_buff = (u_long128 *) ((char *) pContainer->pBuff + pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 8
                + pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 32);
        dest_buff = pContainer->Mip_Level2;
        texture_qwc = pContainer->nWidth * pContainer->nHeight * pContainer->image.bitdepth / 128 / 16;

        height = pContainer->nHeight;
        width = pContainer->nWidth;
        buffer_width = pContainer->nBufferWidthPixels;

        width /= 4;
        height /= 4;

        buffer_width /= 4;
        if (buffer_width == 0)
        {
            buffer_width = 1;
        }

        if (pContainer->nConverted32)
        {
            if (pContainer->image.bitdepth == 4)
            {
                height /= 4;
            }
            else
            {
                height /= 2;
            }
            width /= 2;
            buffer_width /= 2;

            format = SCE_GS_PSMCT32;
        }
        else
        {
            format = pContainer->nFormat;
        }

        if (!skip)
        {
            AddUploadAreaCode(source_buff, dest_buff, texture_qwc, format, width, height, buffer_width);
        }
    }
}

/*
================
CTextureManager::CloseUploadCode

Ends the packet with a return, so that others can call it. Returns where it ends
================
*/
char *CTextureManager::CloseUploadCode()
{
    sceVif1PkRet(&vif1_pkt, 0);

    return (char *) sceVif1PkTerminate(&vif1_pkt);
}

/*
================
CTextureManager::AddUploadCodeFlushTexture

The part that lets the GS forget the textures it has read before
================
*/
void CTextureManager::AddUploadCodeFlushTexture()
{
    unsigned long giftg2[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), 0xEEEEEEEEE };

    sceVif1PkCnt(&vif1_pkt, 0);
    sceVif1PkOpenDirectCode(&vif1_pkt, 0);
    sceVif1PkOpenGifTag(&vif1_pkt, *(u_long128 *) giftg2);
    sceVif1PkAddGsAD(&vif1_pkt, SCE_GS_TEXFLUSH, 0);
    sceVif1PkCloseGifTag(&vif1_pkt);
    sceVif1PkCloseDirectCode(&vif1_pkt);
}

/*
================
CTextureManager::LoadTextureVIF1

Sends the packet that a texture has of its own
================
*/
void CTextureManager::LoadTextureVIF1(texturecontainer_t *pContainer)
{
    sceDmaSend(g_pDMAVIF1, (void *) ((unsigned int) pContainer->m_VifCallBase & 0x0FFFFFFF));
    sceGsSyncPath(0, 0);
}

/*
================
CTextureManager::CallUploadTexture

Sends one that OpenUploadCode began
================
*/
void CTextureManager::CallUploadTexture(char *code_p)
{
    sceDmaSend(g_pDMAVIF1, (void *) ((unsigned int) code_p & 0x0FFFFFFF));
    sceGsSyncPath(0, 0);
}

/*
================
CTextureManager::CalcBufferWidth

The width in video memory, in units of 64 pixels. With 8 or 4 bits per pixel it has to be even, except for small square textures
================
*/
void CTextureManager::CalcBufferWidth(texturecontainer_t *pContainer)
{
    pContainer->nBufferWidthPixels = (pContainer->nWidth + 63) / 64;

    if (pContainer->nFormat == SCE_GS_PSMT8 || pContainer->nFormat == SCE_GS_PSMT4 || pContainer->nFormat == SCE_GS_PSMT8H
            || pContainer->nFormat == SCE_GS_PSMT4HL || pContainer->nFormat == SCE_GS_PSMT4HH)
    {
        if (pContainer->nBufferWidthPixels < 2)
        {
            if (pContainer->nWidth == pContainer->nHeight)
            {
                pContainer->nBufferWidthPixels = 1;
            }
            else
            {
                pContainer->nBufferWidthPixels = 2;
            }
        }
    }
    else
    {
        if (pContainer->nBufferWidthPixels == 0)
        {
            pContainer->nBufferWidthPixels = 1;
        }
    }
}

/*
================
CTextureManager::Constructor

Gets the memory for the list of textures, and prepares the two ways to the GS. They follow tags, so TTE is set
================
*/
void CTextureManager::Constructor()
{
    m_nCurrentTexture = -1;
    m_nCurrentTexture2 = -1;

    m_nBufferLocation = 8640;

    m_pTextures = (texturecontainer_t *) MEMORY_ALLOC(PROTECTED_LOW_MEM, MAX_TEXTURES * sizeof(texturecontainer_t), 905);
    memset(m_pTextures, 0, MAX_TEXTURES * sizeof(texturecontainer_t));

    g_pDMAGIF = sceDmaGetChan(SCE_DMA_GIF);
    g_pDMAGIF->chcr.TTE = 1;

    g_pDMAVIF1 = sceDmaGetChan(SCE_DMA_VIF1);
    g_pDMAVIF1->chcr.TTE = 1;
}

/*
================
CTextureManager::SetTextureMemoryType

The next textures go to this block of memory, one of those for video memory
================
*/
void CTextureManager::SetTextureMemoryType(unsigned int type)
{
    m_nBufferType = type;

    m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;
}

/*
================
CTextureManager::SetTextureMemory

Sets where the next texture goes in video memory
================
*/
void CTextureManager::SetTextureMemory(unsigned int address)
{
    m_nBufferLocation = address;
}

/*
================
CTextureManager::FreeTextureMemory

Frees the video memory from address on
================
*/
void CTextureManager::FreeTextureMemory(unsigned int address)
{
    int size;

    size = m_nBufferLocation - address;

    MEMORY_FREE(m_nBufferType, size * 256, 947);

    m_nBufferLocation = address;
}

/*
================
CTextureManager::GetTextureMemory

Where the next texture goes
================
*/
unsigned int CTextureManager::GetTextureMemory()
{
    m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;

    return m_nBufferLocation;
}

/*
================
CTextureManager::CreateTexture

Makes a texture out of a picture file of the given type (eTexTypes_t). Returns its slot, -1 if it can't
================
*/
int CTextureManager::CreateTexture(int nFileID, char *file_buffer, int type)
{
    int nSlot;
    texturecontainer_t *pTex;

    nSlot = FindFreeSlot();

    if (nSlot < 0)
    {
        return -1;
    }

    pTex = &m_pTextures[nSlot];

    memset(pTex, 0, sizeof(texturecontainer_t));

    pTex->nSlot = nSlot;

    switch (type)
    {
    case BMP_FILE:
        if (!ReadBMPFile(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case TGA_FILE:
        if (!ReadTGAFile(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case TIM_FILE:
        if (!ReadTIMFile(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case TIM2_FILE:
        if (!ReadTIM2File(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case PNG_FILE:
        // BUG: without a break here, a PNG file is read as a P2N file too
        if (!ReadPNGFile(file_buffer, pTex))
        {
            return -1;
        }
    case P2N_FILE:
        if (!ReadP2NFile(file_buffer, pTex))
        {
            return -1;
        }
        break;
    }

    if (pTex)
    {
        switch (pTex->image.bitdepth)
        {
        case 32:
            pTex->nFormat = SCE_GS_PSMCT32;
            break;
        case 24:
            pTex->nFormat = SCE_GS_PSMCT24;
            break;
        case 16:
            pTex->nFormat = SCE_GS_PSMCT16;
            break;
        case 8:
            pTex->nFormat = SCE_GS_PSMT8;
            break;
        case 4:
            pTex->nFormat = SCE_GS_PSMT4;
            break;
        }

        pTex->nEnum = nFileID;

        pTex->nMemoryType = m_nBufferType;
        CalcBufferWidth(pTex);
        pTex->nResident = 0;
        return nSlot;
    }

    return -1;
}

/*
================
CTextureManager::New_CreateTexture

The same with the pixels in the memory block nMem. FreeAllTextures leaves a texture with nLock alone
================
*/
int CTextureManager::New_CreateTexture(int nFileID, char *file_buffer, int type, int nMem, int nLock)
{
    int nSlot;
    texturecontainer_t *pTex;

    nSlot = FindFreeSlot();

    if (nSlot < 0)
    {
        return -1;
    }

    pTex = &m_pTextures[nSlot];

    memset(pTex, 0, sizeof(texturecontainer_t));

    pTex->nLock = nLock;

    pTex->nSlot = nSlot;

    switch (type)
    {
    case BMP_FILE:
        if (!New_ReadBMPFile(file_buffer, pTex, nMem))
        {
            return -1;
        }
        break;
    case TGA_FILE:
        if (!ReadTGAFile(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case TIM_FILE:
        if (!ReadTIMFile(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case TIM2_FILE:
        if (!ReadTIM2File(file_buffer, pTex))
        {
            return -1;
        }
        break;
    case PNG_FILE:
        // BUG: without a break here, a PNG file is read as a P2N file too
        if (!ReadPNGFile(file_buffer, pTex))
        {
            return -1;
        }
    case P2N_FILE:
        if (!New_ReadP2NFile(file_buffer, pTex, nMem))
        {
            return -1;
        }
        break;
    }

    if (pTex)
    {
        switch (pTex->image.bitdepth)
        {
        case 32:
            pTex->nFormat = SCE_GS_PSMCT32;
            break;
        case 24:
            pTex->nFormat = SCE_GS_PSMCT24;
            break;
        case 16:
            pTex->nFormat = SCE_GS_PSMCT16;
            break;
        case 8:
            pTex->nFormat = SCE_GS_PSMT8;
            break;
        case 4:
            pTex->nFormat = SCE_GS_PSMT4;
            break;
        }

        pTex->nEnum = nFileID;

        pTex->nMemoryType = m_nBufferType;
        CalcBufferWidth(pTex);
        pTex->nResident = 0;
        return nSlot;
    }

    return -1;
}

/*
================
CTextureManager::UploadTextureGS

Loads a texture to the block tex_buff of video memory, and makes the packet that selects it
================
*/
void CTextureManager::UploadTextureGS(texturecontainer_t *pContainer, unsigned short tex_buff)
{
    if (pContainer->pTIM2Header)
    {
        Tim2LoadPicture((TIM2_PICTUREHEADER *) pContainer->pTIM2Header, tex_buff, pContainer->nClutLocation);
        CreateTexturePacket(pContainer, tex_buff, pContainer->nClutLocation, 0);
    }
    else
    {
        pContainer->VRAMaddr = tex_buff;
        SetupLoadTextureGIF(pContainer);
        LoadTextureGIF(pContainer);

        CreateTexturePacket(pContainer, tex_buff, pContainer->nClutLocation, 0);
    }

    pContainer->nResident = 1;
}

/*
================
CTextureManager::UploadTextureFast

Sends the last packet once more
================
*/
void CTextureManager::UploadTextureFast(texturecontainer_t *pContainer)
{
    LoadTextureGIF(pContainer);
}

/*
================
CTextureManager::ReadBMPFile

Reads a picture in the format of Windows
================
*/
bool CTextureManager::ReadBMPFile(char *buffer, texturecontainer_t *pContainer)
{
    int nWidth;
    int nHeight;
    int nColors;
    float fByteSize;
    char *bg;
    unsigned int pnPal[256];
    char *file_ptr;
    BMPFile_t *pHeader = (BMPFile_t *) buffer;    // our name

    nWidth = pHeader->biWidth;
    nHeight = pHeader->biHeight;
    fByteSize = pHeader->biBitCount / 8.0f;

    bg = MEMORY_ALLOC(LOW_MEM, (int) (nHeight * nWidth * fByteSize), 1463);

    file_ptr = buffer + pHeader->nImageOFS;

    // the file begins with the lowest line
    for (int y = nHeight - 1; y >= 0; y--)
    {
        memcpy(&bg[y * (int) (nWidth * fByteSize)], file_ptr, (int) (nWidth * fByteSize));
        file_ptr += (int) (nWidth * fByteSize);
    }

    nColors = pHeader->biClrUsed;
    if (nColors == 0)
    {
        nColors = 256;
    }

    memcpy(pnPal, buffer + sizeof(BMPFile_t), nColors * sizeof(unsigned int));

    // pink becomes transparent, and red and blue change places
    for (int x = 0; x < nColors; x++)
    {
        unsigned int nAlpha = 128;
        unsigned int c;
        unsigned char *pColor = (unsigned char *) &pnPal[x];    // our name

        if (pColor[0] >= 220 && pColor[1] < 7 && pColor[2] >= 220)
        {
            pColor[0] = 0;
            pColor[1] = 0;
            pColor[2] = 0;
            nAlpha = 0;
        }

        c = (nAlpha << 24) | (pColor[0] << 16) | (pColor[1] << 8) | pColor[2];
        pnPal[x] = c;
    }

    pContainer->pnPalette = MEMORY_ALLOC(LOW_MEM, nColors * sizeof(unsigned int), 1507);

    unsigned int *pPalette = (unsigned int *) pContainer->pnPalette;    // our name
    for (int x = 0; x < nColors; x++)
    {
        int ii = swizzle_lut[x & 31] + (x & ~31);
        pPalette[ii] = pnPal[x];
    }

    pContainer->nWidth = nWidth;
    pContainer->nHeight = nHeight;
    pContainer->image.pw = nWidth;
    pContainer->image.ph = nHeight;
    pContainer->image.bitdepth = pHeader->biBitCount;
    pContainer->pBuff = (u_long128 *) bg;
    pContainer->nUsed = 1;
    pContainer->nPalFormat = SCE_GS_PSMCT32;

    return true;
}

/*
================
CTextureManager::New_ReadBMPFile

The same with the pixels in the memory block mem
================
*/
bool CTextureManager::New_ReadBMPFile(char *buffer, texturecontainer_t *pContainer, int mem)
{
    int nWidth;
    int nHeight;
    int nColors;
    float fByteSize;
    char *bg;
    unsigned int pnPal[256];
    char *file_ptr;
    BMPFile_t *pHeader = (BMPFile_t *) buffer;    // our name

    nWidth = pHeader->biWidth;
    nHeight = pHeader->biHeight;
    fByteSize = pHeader->biBitCount / 8.0f;

    bg = MEMORY_ALLOC(mem, (int) (nHeight * nWidth * fByteSize), 1550);

    file_ptr = buffer + pHeader->nImageOFS;

    // the file begins with the lowest line
    for (int y = nHeight - 1; y >= 0; y--)
    {
        memcpy(&bg[y * (int) (nWidth * fByteSize)], file_ptr, (int) (nWidth * fByteSize));
        file_ptr += (int) (nWidth * fByteSize);
    }

    nColors = pHeader->biClrUsed;
    if (nColors == 0)
    {
        nColors = 256;
    }

    memcpy(pnPal, buffer + sizeof(BMPFile_t), nColors * sizeof(unsigned int));

    // pink becomes transparent, and red and blue change places
    for (int x = 0; x < nColors; x++)
    {
        unsigned int nAlpha = 128;
        unsigned int c;
        unsigned char *pColor = (unsigned char *) &pnPal[x];    // our name

        if (pColor[0] >= 220 && pColor[1] < 7 && pColor[2] >= 220)
        {
            pColor[0] = 0;
            pColor[1] = 0;
            pColor[2] = 0;
            nAlpha = 0;
        }

        c = (nAlpha << 24) | (pColor[0] << 16) | (pColor[1] << 8) | pColor[2];
        pnPal[x] = c;
    }

    pContainer->pnPalette = MEMORY_ALLOC(mem, nColors * sizeof(unsigned int), 1594);

    unsigned int *pPalette = (unsigned int *) pContainer->pnPalette;    // our name
    for (int x = 0; x < nColors; x++)
    {
        int ii = swizzle_lut[x & 31] + (x & ~31);
        pPalette[ii] = pnPal[x];
    }

    pContainer->nWidth = nWidth;
    pContainer->nHeight = nHeight;
    pContainer->nUsed = 1;

    pContainer->image.pw = nWidth;
    pContainer->image.ph = nHeight;
    pContainer->image.bitdepth = pHeader->biBitCount;
    pContainer->nImgLength = (unsigned int) (nHeight * nWidth * fByteSize);
    pContainer->nPalLength = nColors * sizeof(unsigned int);

    pContainer->pBuff = (u_long128 *) bg;

    pContainer->nPalFormat = SCE_GS_PSMCT32;
    pContainer->nFormat = SCE_GS_PSMCT32;

    return true;
}

/*
================
CTextureManager::ProcessTIMPalette

Makes all colors of a palette with 16 bits visible except pink
================
*/
void CTextureManager::ProcessTIMPalette(void *pBuf, int nLen)
{
    unsigned short *p_ptr = (unsigned short *) pBuf;

    for (int i = 0; i < nLen; i++)
    {
        if (*p_ptr != 0xFC1F)
        {
            *p_ptr |= 0x8000;
        }

        p_ptr++;
    }
}

/*
================
CTextureManager::ReadTIMFile

Reads a picture in the format of the first PlayStation
================
*/
bool CTextureManager::ReadTIMFile(char *buffer, texturecontainer_t *pContainer)
{
    unsigned int *bg;
    float fByteSize;
    char *file_ptr;
    short pnPal[256];
    unsigned char tim_header[1024];

    memset(pnPal, 0, sizeof(pnPal));

    memset(tim_header, 0, sizeof(tim_header));

    file_ptr = buffer;

    TIMfile_t *pHeader = (TIMfile_t *) tim_header;    // our name
    memcpy(pHeader, file_ptr, sizeof(TIMfile_t));
    file_ptr += sizeof(TIMfile_t);

    switch (pHeader->Flag.PMODE)
    {
    case 0:
        pContainer->image.bitdepth = 4;
        break;
    case 1:
        pContainer->image.bitdepth = 8;
        break;
    case 2:
        pContainer->image.bitdepth = 16;
        break;
    case 3:
        pContainer->image.bitdepth = 24;
        break;
    }

    fByteSize = pContainer->image.bitdepth / 8.0f;

    if (pHeader->Flag.CF)
    {
        int nNumCols;
        char clut_head[1024];

        if (pContainer->image.bitdepth == 8)
        {
            nNumCols = 256;
        }
        else
        {
            nNumCols = 16;
        }

        memcpy(clut_head, file_ptr, sizeof(TIMCLUT_t));
        file_ptr += sizeof(TIMCLUT_t);

        memcpy(pnPal, file_ptr, nNumCols * sizeof(short));
        file_ptr += nNumCols * sizeof(short);

        pContainer->pnPalette = MEMORY_ALLOC(HIGH_MEM, nNumCols * sizeof(short), 1724);

        short *pPalette = (short *) pContainer->pnPalette;    // our name
        for (int x = 0; x < nNumCols; x++)
        {
            int ii = swizzle_lut[x & 31] + (x & ~31);
            pPalette[ii] = pnPal[x];
        }

        ProcessTIMPalette(pPalette, nNumCols);
    }

    char img_header[1024];
    TIMimage_t *pImage = (TIMimage_t *) img_header;    // our name

    memcpy(pImage, file_ptr, sizeof(TIMimage_t));
    file_ptr += sizeof(TIMimage_t);

    // guess: the width in the file counts units of 16 bits, so it is the width that should be multiplied
    pContainer->nWidth = pImage->W;
    pContainer->nHeight = pImage->H * (16 / pContainer->image.bitdepth);

    int nDataSize = (int) (pContainer->nHeight * pContainer->nWidth * fByteSize);

    bg = (unsigned int *) MEMORY_ALLOC(LOW_MEM, nDataSize, 1754);
    memcpy(bg, file_ptr, nDataSize);

    pContainer->image.pw = pContainer->nWidth;
    pContainer->image.ph = pContainer->nHeight;
    pContainer->pBuff = (u_long128 *) bg;
    pContainer->nUsed = 1;
    pContainer->nPalFormat = SCE_GS_PSMCT16;

    return true;
}

/*
================
CTextureManager::ReadTGAFile

Reads a picture in the format of Targa with 32 or 16 bits per pixel, and frees its memory again
================
*/
bool CTextureManager::ReadTGAFile(char *buffer, texturecontainer_t *pContainer)
{
    unsigned int *bg;
    int nWidth;
    int nHeight;
    int nByteSize;
    TGAFile_t *pHeader;
    char *file_ptr;

    pHeader = (TGAFile_t *) buffer;
    nWidth = pHeader->imageWidth;
    nHeight = pHeader->imageHeight;
    nByteSize = pHeader->pixelDepth / 8;

    bg = (unsigned int *) MEMORY_ALLOC(LOW_MEM, nHeight * nWidth * nByteSize, 1794);

    if (bg == NULL)
    {
        printf(" Low Memory allocate return a NULL pointer!\n ");
        // BUG: it can't fail here, it should say bg != NULL
        PX_ASSERT(bg == NULL, 1663);
    }

    // the text that may stand in front of the pixels. BUG: the header itself isn't skipped
    file_ptr = (char *) pHeader;
    if (*file_ptr)
    {
        file_ptr += *file_ptr;
    }

    // the file begins with the lowest line
    switch (pHeader->pixelDepth)
    {
    case 32:
        for (int y = nHeight - 1; y >= 0; y--)
        {
            unsigned int *sl;

            sl = &bg[y * nWidth];

            memcpy(sl, file_ptr, nWidth * nByteSize);
            file_ptr += nWidth * nByteSize;

            for (int x = 0; x < nWidth; x++)
            {
                unsigned int c;
                unsigned char *pColor = (unsigned char *) &sl[x];    // our name

                pColor[1] = pColor[1] * 128 / 255;
                c = (pColor[1] << 24) | (pColor[0] << 16) | (pColor[3] << 8) | pColor[2];
                sl[x] = c;
            }
        }
        break;
    case 16:
        for (int y = nHeight - 1; y >= 0; y--)
        {
            unsigned short *ss;

            ss = &((unsigned short *) bg)[y * nWidth];

            memcpy(ss, file_ptr, nWidth * nByteSize);
            file_ptr += nWidth * nByteSize;

            for (int x = 0; x < nWidth; x++)
            {
                unsigned short c;
                unsigned char *pColor = (unsigned char *) &ss[x];    // our name

                c = 0x8000;
                c |= (pColor[1] & 0x1F) << 10;
                c |= (pColor[0] & 3) << 8;
                c |= pColor[1] & 0xE0;
                c |= (pColor[0] >> 2) & 0x1F;

                if (c != 0xFC1F)
                {
                    c |= 0x8000;
                }

                ss[x] = c;
            }
        }
        break;
    }

    pContainer->nWidth = nWidth;
    pContainer->nHeight = nHeight;
    pContainer->image.pw = nWidth;
    pContainer->image.ph = nHeight;
    pContainer->image.bitdepth = pHeader->pixelDepth;

    pContainer->pBuff = (u_long128 *) bg;
    pContainer->nUsed = 1;

    MEMORY_FREE(LOW_MEM, nHeight * nWidth * nByteSize, 1905);

    return true;
}

/*
================
CTextureManager::ReadTIM2File

Reads a picture in Sony's TIM2 format. This begins with an assert that always fails, so the game was to have no such
files any more
================
*/
bool CTextureManager::ReadTIM2File(char *buffer, texturecontainer_t *pContainer)
{
    char *allocdata;
    TIM2_PICTUREHEADER *pHeader;

    PX_ASSERT(1==0, 1920);

    if (Tim2CheckFileHeader(buffer) == 0)
    {
        return false;
    }

    pHeader = Tim2GetPictureHeader(buffer, 0);

    if (!pHeader)
    {
        return false;
    }

    allocdata = (char *) memalign(128, g_nTim2SizeHack);
    memcpy(allocdata, buffer, g_nTim2SizeHack);

    pHeader = Tim2GetPictureHeader(allocdata, 0);

    if (!pHeader)
    {
        return false;
    }

    switch (pHeader->ImageType)
    {
    case TIM2_IDTEX4:
        pContainer->image.bitdepth = 4;
        break;
    case TIM2_IDTEX8:
        pContainer->image.bitdepth = 8;
        break;
    case TIM2_RGB16:
        pContainer->image.bitdepth = 16;
        break;
    case TIM2_RGB24:
        pContainer->image.bitdepth = 24;
        break;
    case TIM2_RGB32:
        pContainer->image.bitdepth = 32;
        break;
    }

    pContainer->pnPalette = Tim2GetClut(pHeader);
    pContainer->pBuff = (u_long128 *) Tim2GetImage(pHeader, 0);
    pContainer->nWidth = pHeader->ImageWidth;
    pContainer->nHeight = pHeader->ImageHeight;
    pContainer->image.pw = pContainer->nWidth;
    pContainer->image.ph = pContainer->nHeight;
    pContainer->nUsed = 1;
    pContainer->pTIM2Header = pHeader;

    switch (pHeader->ClutType)
    {
    case TIM2_NONE:
        break;
    case TIM2_RGB16:
        pContainer->nPalFormat = SCE_GS_PSMCT16;
        break;
    case TIM2_RGB32:
        pContainer->nPalFormat = SCE_GS_PSMCT32;
        break;
    }

    return true;
}

/*
================
CTextureManager::ReadP2NFile

Reads a picture in the game's own format. Bit 0 of nFlags gets set when a color of the palette is partly transparent
================
*/
bool CTextureManager::ReadP2NFile(char *buffer, texturecontainer_t *pContainer)
{
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nBitDepth;
    char *pImgPtr;
    char *pPalPtr;
    PS2N_t *pHeader = (PS2N_t *) buffer;    // our name

    if (!buffer)
    {
        return false;
    }

    nWidth = pHeader->nWidth;
    nHeight = pHeader->nHeight;
    nBitDepth = pHeader->nDepth;

    pContainer->nFlags = 0;

    if ((pHeader->nFlags & 4 && G_MIP_f) || G_MIP_f == 2)
    {
        pContainer->nFlags |= 4;
    }

    if (pHeader->nFlags & 8)
    {
        pContainer->nConverted32 = 1;
    }

    pImgPtr = buffer + pHeader->nImgOFS;

    if (pContainer->nFlags & 4)
    {
        // with the smaller versions it is half as long again
        pContainer->pBuff = (u_long128 *) MEMORY_ALLOC(LOW_MEM, pHeader->nImageLength * 3 / 2, 2027);
        memcpy(pContainer->pBuff, pImgPtr, pHeader->nImageLength * 3 / 2);
    }
    else
    {
        pContainer->pBuff = (u_long128 *) MEMORY_ALLOC(LOW_MEM, pHeader->nImageLength, 2032);
        memcpy(pContainer->pBuff, pImgPtr, pHeader->nImageLength);
    }

    if (nBitDepth < 16)
    {
        pPalPtr = buffer + pHeader->nPalOFS;

        pContainer->pnPalette = MEMORY_ALLOC(LOW_MEM, pHeader->nPaletteLength, 2041);
        memcpy(pContainer->pnPalette, pPalPtr, pHeader->nPaletteLength);

        {
            // which colors are partly transparent
            ushort jj;
            int *pp;

            if (pHeader->nPaletteLength == 128)
            {
                // 16 colors, in two rows of 16 whose second halves are empty
                pp = (int *) pContainer->pnPalette;
                for (jj = 0; jj < 8; jj++)
                {
                    if ((*pp & 0xFF000000) != 0x80000000 && (*pp & 0xFF000000) != 0)
                    {
                        pContainer->nFlags |= 1;
                    }
                    pp++;
                }

                pp += 8;
                for (jj = 0; jj < 8; jj++)
                {
                    if ((*pp & 0xFF000000) != 0x80000000 && (*pp & 0xFF000000) != 0)
                    {
                        pContainer->nFlags |= 1;
                    }
                    pp++;
                }
            }
            else
            {
                pp = (int *) pContainer->pnPalette;
                for (jj = 0; jj < pHeader->nPaletteLength / 4; jj++)
                {
                    if ((*pp & 0xFF000000) != 0x80000000 && (*pp & 0xFF000000) != 0)
                    {
                        pContainer->nFlags |= 1;
                    }
                    pp++;
                }
            }
        }
    }

    pContainer->nWidth = nWidth;
    pContainer->nHeight = nHeight;
    pContainer->nUsed = 1;

    pContainer->image.pw = nWidth;
    pContainer->image.ph = nHeight;
    pContainer->image.bitdepth = nBitDepth;
    pContainer->nImgLength = pHeader->nImageLength;
    pContainer->nPalLength = pHeader->nPaletteLength;

    if (pHeader->nPalFormat)
    {
        pContainer->nPalFormat = SCE_GS_PSMCT16;
    }
    else
    {
        pContainer->nPalFormat = SCE_GS_PSMCT32;
    }

    if (pHeader->nDepth == 32)
    {
        pContainer->nFormat = SCE_GS_PSMCT32;
    }
    else if (pHeader->nDepth == 24)
    {
        pContainer->nFormat = SCE_GS_PSMCT24;
    }
    else if (pHeader->nDepth == 16)
    {
        pContainer->nFormat = SCE_GS_PSMCT16;
    }
    else if (pHeader->nDepth == 8)
    {
        pContainer->nFormat = SCE_GS_PSMT8;
    }
    else if (pHeader->nDepth == 4)
    {
        pContainer->nFormat = SCE_GS_PSMT4;
    }

    return true;
}

/*
================
CTextureManager::New_ReadP2NFile

The same with the pixels in the memory block mem. Pink becomes transparent
================
*/
bool CTextureManager::New_ReadP2NFile(char *buffer, texturecontainer_t *pContainer, int mem)
{
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nBitDepth;
    char *pImgPtr;
    char *pPalPtr;
    PS2N_t *pHeader = (PS2N_t *) buffer;    // our name

    if (!buffer)
    {
        return false;
    }

    nWidth = pHeader->nWidth;
    nHeight = pHeader->nHeight;
    nBitDepth = pHeader->nDepth;

    pContainer->nFlags = 0;

    if (pHeader->nFlags & 4 && G_MIP_f)
    {
        pContainer->nFlags = 4;
    }

    if (pHeader->nFlags & 8)
    {
        pContainer->nConverted32 = 1;
    }

    pImgPtr = buffer + pHeader->nImgOFS;

    if (pContainer->nFlags & 4)
    {
        // with the smaller versions it is half as long again
        pContainer->pBuff = (u_long128 *) MEMORY_ALLOC(mem, pHeader->nImageLength * 3 / 2, 2196);
        memcpy(pContainer->pBuff, pImgPtr, pHeader->nImageLength * 3 / 2);
    }
    else
    {
        pContainer->pBuff = (u_long128 *) MEMORY_ALLOC(mem, pHeader->nImageLength, 2201);
        memcpy(pContainer->pBuff, pImgPtr, pHeader->nImageLength);
    }

    if (nBitDepth < 16)
    {
        pPalPtr = buffer + pHeader->nPalOFS;

        pContainer->pnPalette = MEMORY_ALLOC(mem, pHeader->nPaletteLength, 2209);
        memcpy(pContainer->pnPalette, pPalPtr, pHeader->nPaletteLength);

        {
            // which colors are partly transparent
            int jj;
            int *pp;

            if (pHeader->nPaletteLength == 128)
            {
                // 16 colors, in two rows of 16 whose second halves are empty
                pp = (int *) pContainer->pnPalette;
                for (jj = 0; jj < 8; jj++)
                {
                    if ((*pp & 0x00FFFFFF) == 0x00FF00FF)
                    {
                        *pp = 0;
                    }

                    if ((*pp & 0xFF000000) != 0x80000000 && (*pp & 0xFF000000) != 0)
                    {
                        pContainer->nFlags |= 1;
                    }
                    pp++;
                }

                pp += 8;
                for (jj = 0; jj < 8; jj++)
                {
                    if ((*pp & 0x00FFFFFF) == 0x00FF00FF)
                    {
                        *pp = 0;
                    }

                    if ((*pp & 0xFF000000) != 0x80000000 && (*pp & 0xFF000000) != 0)
                    {
                        pContainer->nFlags |= 1;
                    }
                    pp++;
                }
            }
            else
            {
                unsigned int ujj;

                pp = (int *) pContainer->pnPalette;
                for (ujj = 0; ujj < pHeader->nPaletteLength / 4; ujj++)
                {
                    if ((*pp & 0x00FFFFFF) == 0x00FF00FF)
                    {
                        *pp = 0;
                    }

                    if ((*pp & 0xFF000000) != 0x80000000 && (*pp & 0xFF000000) != 0)
                    {
                        pContainer->nFlags |= 1;
                    }
                    pp++;
                }
            }
        }
    }

    pContainer->nWidth = nWidth;
    pContainer->nHeight = nHeight;
    pContainer->nUsed = 1;

    pContainer->image.pw = nWidth;
    pContainer->image.ph = nHeight;
    pContainer->image.bitdepth = nBitDepth;
    pContainer->nImgLength = pHeader->nImageLength;
    pContainer->nPalLength = pHeader->nPaletteLength;

    if (pHeader->nPalFormat)
    {
        pContainer->nPalFormat = SCE_GS_PSMCT16;
    }
    else
    {
        pContainer->nPalFormat = SCE_GS_PSMCT32;
    }

    if (pHeader->nDepth == 32)
    {
        pContainer->nFormat = SCE_GS_PSMCT32;
    }
    else if (pHeader->nDepth == 24)
    {
        pContainer->nFormat = SCE_GS_PSMCT24;
    }
    else if (pHeader->nDepth == 16)
    {
        pContainer->nFormat = SCE_GS_PSMCT16;
    }
    else if (pHeader->nDepth == 8)
    {
        pContainer->nFormat = SCE_GS_PSMT8;
    }
    else if (pHeader->nDepth == 4)
    {
        pContainer->nFormat = SCE_GS_PSMT4;
    }

    return true;
}

/*
================
CTextureManager::ReadPNGFile

Reads a picture in the PNG format. guess: it was never finished, as the pixels are taken as they are, without unpacking them
================
*/
bool CTextureManager::ReadPNGFile(char *buffer, texturecontainer_t *pContainer)
{
    char pszChunkType[16];
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nBitDepth;
    unsigned int nChunkLength;
    unsigned int nColors = 256;
    unsigned char *pDataPtr;
    PNG_CHUNK_TOP_t *pChunk;
    PNG_CHUNK_IHDR_t *pHeader;

    // behind the signature and the top of the first chunk
    pHeader = (PNG_CHUNK_IHDR_t *) (buffer + 16);

    nWidth = pHeader->nWidth;
    nHeight = pHeader->nHeight;
    nBitDepth = pHeader->nBitDepth;

    swap_u_int_4(&nWidth);
    swap_u_int_4(&nHeight);

    if (nBitDepth == 4)
    {
        nColors = 16;
    }

    if (nBitDepth < 16)
    {
        pContainer->pnPalette = MEMORY_ALLOC(HIGH_MEM, nColors * sizeof(unsigned int), 2351);
    }

    pChunk = (PNG_CHUNK_TOP_t *) (buffer + 33);

    pszChunkType[0] = pChunk->pszChunkType[0];
    pszChunkType[1] = pChunk->pszChunkType[1];
    pszChunkType[2] = pChunk->pszChunkType[2];
    pszChunkType[3] = pChunk->pszChunkType[3];
    pszChunkType[4] = 0;

    while (strcmp("IEND", pszChunkType) != 0)
    {
        unsigned char *pCharPtr;

        nChunkLength = pChunk->nChunkLength;
        swap_u_int_4(&nChunkLength);

        if (strcmp("PLTE", pszChunkType) == 0)
        {
            // BUG: it goes on with the same chunk, for ever
            if (nBitDepth >= 16)
            {
                continue;
            }

            pContainer->nPalFormat = SCE_GS_PSMCT32;

            nColors = nChunkLength / 3;

            pDataPtr = (unsigned char *) (pChunk + 1);

            for (int x = 0; x < (int) nColors; x++)
            {
                pCharPtr = (unsigned char *) pContainer->pnPalette + x * 4;

                pCharPtr[1] = pDataPtr[2];
                pCharPtr[2] = pDataPtr[1];
                pCharPtr[3] = pDataPtr[0];

                pDataPtr += 3;
            }
        }

        if (strcmp("IDAT", pszChunkType) == 0)
        {
            pContainer->pBuff = (u_long128 *) MEMORY_ALLOC(HIGH_MEM, nWidth * nHeight * nBitDepth, 2400);

            pDataPtr = (unsigned char *) (pChunk + 1);

            if (nBitDepth == 8)
            {
                memcpy(pContainer->pBuff, pDataPtr, nChunkLength);
            }
            else if (nBitDepth == 4)
            {
                float fRem = nBitDepth / nWidth;

                fRem = floor(fRem) - fRem;

                if (fRem == 0.0f)
                {
                    memcpy(pContainer->pBuff, pDataPtr, nChunkLength);
                }
            }
        }

        if (strcmp("tRNS", pszChunkType) == 0)
        {
            int nNumEntries = nChunkLength;
            unsigned char *pCharPtr;

            pDataPtr = (unsigned char *) (pChunk + 1);

            for (int q = 0; q < nNumEntries; q++)
            {
                pCharPtr = (unsigned char *) pContainer->pnPalette + q * 4;
                *pCharPtr = *pDataPtr;

                pDataPtr++;
            }
        }

        // the next one, behind this one's data and checksum
        pChunk = (PNG_CHUNK_TOP_t *) ((char *) (pChunk + 1) + nChunkLength + 4);

        pszChunkType[0] = pChunk->pszChunkType[0];
        pszChunkType[1] = pChunk->pszChunkType[1];
        pszChunkType[2] = pChunk->pszChunkType[2];
        pszChunkType[3] = pChunk->pszChunkType[3];
        pszChunkType[4] = 0;
    }

    pContainer->image.pw = nWidth;
    pContainer->image.ph = nHeight;
    pContainer->image.bitdepth = nBitDepth;

    pContainer->nUsed = 1;
    pContainer->nWidth = nWidth;
    pContainer->nHeight = nHeight;

    return true;
}

/*
================
CTextureManager::CreateTexturePacket

Makes the packet that selects a texture for one of the two drawing contexts. tex_buff and clut_buff are the blocks in video memory where the
picture and its palette are; a TIM2 picture has its palette's from the container
================
*/
void CTextureManager::CreateTexturePacket(texturecontainer_t *pContainer, unsigned short tex_buff, unsigned short clut_buff,
        int nContext)
{
    int nPowerW;
    int nPowerH;

    nPowerW = (int) (logf(pContainer->nWidth) / LOG_2);
    nPowerH = (int) (logf(pContainer->nHeight) / LOG_2);

    pContainer->giftag[0] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 3);
    pContainer->giftag[1] = 0xEEE;

    sceGifPkInit(&pContainer->packetGS, (u_long128 *) pContainer->pnWork);
    sceGifPkReset(&pContainer->packetGS);
    sceGifPkCnt(&pContainer->packetGS, 0, 0, 0);
    sceGifPkOpenGifTag(&pContainer->packetGS, *(u_long128 *) pContainer->giftag);

    if (pContainer->pTIM2Header)
    {
        TIM2_PICTUREHEADER *pHeader = (TIM2_PICTUREHEADER *) pContainer->pTIM2Header;    // our name

        ((sceGsTex0 *) &pHeader->GsTex0)->TBP0 = tex_buff;

        if (pContainer->image.bitdepth < 16)
        {
            ((sceGsTex0 *) &pHeader->GsTex0)->CBP = pContainer->nClutLocation;
            ((sceGsTex0 *) &pHeader->GsTex0)->CPSM = pContainer->nPalFormat;
            ((sceGsTex0 *) &pHeader->GsTex0)->CLD = 1;
        }

        if (pContainer->image.bitdepth != 16)
        {
            ((sceGsTex0 *) &pHeader->GsTex0)->TCC = 1;
        }

        pContainer->tex0 = pHeader->GsTex0;

        if (nContext == 0)
        {
            sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX0_1, pHeader->GsTex0);
            sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX1_1, pHeader->GsTex1);
            sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_CLAMP_1, 0);
        }
        else
        {
            sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX0_2, pHeader->GsTex0);
            sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX1_2, pHeader->GsTex1);
            sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_CLAMP_2, 0);
        }
    }
    else
    {
        int buff1_width;
        int buff2_width;
        int buff3_width;

        buff1_width = pContainer->nBufferWidthPixels;
        buff2_width = pContainer->nBufferWidthPixels;
        buff3_width = pContainer->nBufferWidthPixels;

        buff1_width /= 2;
        if (buff1_width <= 0)
        {
            buff1_width = 1;
        }

        buff2_width /= 4;
        if (buff2_width <= 0)
        {
            buff2_width = 1;
        }

        buff3_width /= 8;
        if (buff3_width <= 0)
        {
            buff3_width = 1;
        }

        pContainer->miptbl = SCE_GS_SET_MIPTBP1(pContainer->Mip_Level1, buff1_width, pContainer->Mip_Level2, buff2_width,
                pContainer->Mip_Level3, buff3_width);

        if (pContainer->image.bitdepth > 8)
        {
            if (pContainer->image.bitdepth == 32)
            {
                pContainer->tex0 = SCE_GS_SET_TEX0(tex_buff, pContainer->nBufferWidthPixels, pContainer->nFormat, nPowerW, nPowerH, 1, 0,
                        0, 0, 0, 0, 0);
            }
            else
            {
                pContainer->tex0 = SCE_GS_SET_TEX0(tex_buff, pContainer->nBufferWidthPixels, pContainer->nFormat, nPowerW, nPowerH, 0, 0,
                        0, 0, 0, 0, 0);
            }

            if (nContext == 0)
            {
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX0_1, pContainer->tex0);
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_CLAMP_1, 0);
            }
        }
        else
        {
            if (pContainer->nPalFormat == SCE_GS_PSMCT32)
            {
                pContainer->tex0 = SCE_GS_SET_TEX0(tex_buff, pContainer->nBufferWidthPixels, pContainer->nFormat, nPowerW, nPowerH, 1, 0,
                        clut_buff, pContainer->nPalFormat, 0, 0, 1);
            }
            else
            {
                pContainer->tex0 = SCE_GS_SET_TEX0(tex_buff, pContainer->nBufferWidthPixels, pContainer->nFormat, nPowerW, nPowerH, 0, 0,
                        clut_buff, pContainer->nPalFormat, 0, 0, 1);
            }

            // guess: the second context was to get its own registers here
            if (nContext == 0)
            {
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX0_1, pContainer->tex0);
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_CLAMP_1, 0);
            }
            else
            {
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX0_1, pContainer->tex0);
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
                sceGifPkAddGsAD(&pContainer->packetGS, SCE_GS_CLAMP_1, 0);
            }
        }
    }

    sceGifPkCloseGifTag(&pContainer->packetGS);
    sceGifPkEnd(&pContainer->packetGS, 0, 0, 0);
    sceGifPkTerminate(&pContainer->packetGS);
    PX_ASSERT(sceGifPkSize(&pContainer->packetGS)<TEX_PACKET_SIZE, 2655);
}

/*
================
CTextureManager::Has_Alpha

Whether some of its colors are partly transparent
================
*/
bool CTextureManager::Has_Alpha(int nSlot)
{
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];

    return pContainer->nFlags & 1;
}

/*
================
CTextureManager::func_00197910

The value for TEX0 when the texture is in the memory block VRAM6_MEM, and not in its own place: first the palette, 1024 bytes, and then the picture
================
*/
unsigned long CTextureManager::func_00197910(int nSlot)
{
    int length;
    unsigned int start = (unsigned int) func_0018C840(VRAM6_MEM, &length);    // our names
    texturecontainer_t *pContainer = &m_pTextures[nSlot];

    CreateTexturePacket(pContainer, (start + 1024) / 256, start / 256, 0);

    return pContainer->tex0;
}

/*
================
CTextureManager::func_00197988

The same for the second half of VRAM6_MEM
================
*/
unsigned long CTextureManager::func_00197988(int nSlot)
{
    int length;
    unsigned int start = (unsigned int) func_0018C840(VRAM6_MEM, &length);    // our names
    texturecontainer_t *pContainer = &m_pTextures[nSlot];

    start += length / 2;
    CreateTexturePacket(pContainer, (start + 1024) / 256, start / 256, 0);

    return pContainer->tex0;
}

/*
================
CTextureManager::Get_Tex0

The value for the GS's register TEX0 that selects a texture
================
*/
unsigned long CTextureManager::Get_Tex0(int nSlot)
{
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];
    CreateTexturePacket(pContainer, pContainer->VRAMaddr, pContainer->nClutLocation, 0);

    return pContainer->tex0;
}

/*
================
CTextureManager::Get_MipTbl

And that for MIPTBP1, which has the places of the smaller versions
================
*/
unsigned long CTextureManager::Get_MipTbl(int nSlot)
{
    texturecontainer_t *pContainer;

    pContainer = &m_pTextures[nSlot];

    return pContainer->miptbl;
}

/*
================
CTextureManager::GetTextureVRAMSize

How many bytes of video memory a texture takes, in whole blocks
================
*/
int CTextureManager::GetTextureVRAMSize(int nSlot)
{
    int size;
    texturecontainer_t *pContainer;

    PX_ASSERT(0<=nSlot && nSlot<=MAX_TEXTURES, 2715);

    pContainer = &m_pTextures[nSlot];

    size = (int) ceilf(pContainer->nBufferWidthPixels * 64.0f * pContainer->image.bitdepth * pContainer->nHeight / (8.0f * 256.0f));

    return size * 256;
}

/*
================
CTextureManager::GetPaletteVRAMSize

And its palette
================
*/
int CTextureManager::GetPaletteVRAMSize(int nSlot)
{
    int size;
    texturecontainer_t *pContainer;

    PX_ASSERT(0<=nSlot && nSlot<=MAX_TEXTURES, 2731);

    pContainer = &m_pTextures[nSlot];

    if (pContainer->image.bitdepth < 16)
    {
        int nPalBits;

        if (pContainer->nPalFormat == SCE_GS_PSMCT32)
        {
            nPalBits = 32;
        }
        else
        {
            nPalBits = 16;
        }

        if (pContainer->image.bitdepth == 8)
        {
            size = (int) ceilf(nPalBits * 256.0f / 8.0f / 256.0f);
        }
        else
        {
            size = (int) ceilf(nPalBits * 16.0f / 8.0f * 2.0f / 256.0f);
        }

        return size * 256;
    }

    return 0;
}

/*
================
CTextureManager::GetMipMapVRAMSize

And its smaller versions
================
*/
int CTextureManager::GetMipMapVRAMSize(int nSlot)
{
    int size;
    texturecontainer_t *pContainer;

    PX_ASSERT(0<=nSlot && nSlot<=MAX_TEXTURES, 2765);

    pContainer = &m_pTextures[nSlot];

    size = (int) ceilf(pContainer->nBufferWidthPixels * 64.0f * pContainer->image.bitdepth * pContainer->nHeight / (8.0f * 256.0f));

    if (pContainer->nFlags & 4)
    {
        size >>= 1;
    }
    else
    {
        size = 0;
    }

    return size * 256;
}

/*
================
CTextureManager::GetTextureInfo

The texture in the given slot, or NULL when nSlot is out of range
================
*/
texturecontainer_t *CTextureManager::GetTextureInfo(int nSlot)
{
    if (nSlot < 0 || nSlot > MAX_TEXTURES)
    {
        return NULL;
    }
    return &m_pTextures[nSlot];
}

/*
================
CTextureManager::GetTextureInfoByEnum

The texture that was made from a file, by the file's number. NULL if there is none
================
*/
texturecontainer_t *CTextureManager::GetTextureInfoByEnum(uint nEnum)
{
    for (int i = 0; i < MAX_TEXTURES; i++)
    {
        if (m_pTextures[i].nUsed)
        {
            if (m_pTextures[i].nEnum == nEnum)
            {
                return &m_pTextures[i];
            }
        }
    }

    return NULL;
}

/*
================
CTextureManager::BindTexture

Selects a texture, and loads it first if it isn't in video memory. With bErase its pixels are freed after that. Returns
NULL for a slot without a texture
================
*/
texturecontainer_t *CTextureManager::BindTexture(int nSlot, int nContext, bool bErase)
{
    texturecontainer_t *pContainer;

    if (nSlot < 0)
    {
        return NULL;
    }

    pContainer = &m_pTextures[nSlot];

    if (nSlot == m_nCurrentTexture && nContext == 0)
    {
        return pContainer;
    }

    if (nSlot == m_nCurrentTexture2 && nContext != 0)
    {
        pContainer = &m_pTextures[nSlot];
        return pContainer;
    }

    if (!m_pTextures[nSlot].nUsed)
    {
        return NULL;
    }

    if (!pContainer->nResident)
    {
        CStateManager::SetState(SCE_GS_TEXFLUSH, 0);

        CalcBufferWidth(pContainer);
        pContainer->VRAMaddr = GetVRAMBlock(pContainer);
        UploadTextureGS(pContainer, pContainer->VRAMaddr);
    }

    sceGsSyncPath(0, 0);
    FlushCache(WRITEBACK_DCACHE);
    sceDmaSend(g_pDMAGIF, pContainer->packetGS.pBase);
    sceGsSyncPath(0, 0);

    if (bErase)
    {
        MEMORY_FREE(gCurrentAllocType, pContainer->nImgLength, 2919);

        if (pContainer->pnPalette)
        {
            MEMORY_FREE(gCurrentAllocType, pContainer->nPalLength, 2923);
        }
    }

    return pContainer;
}

/*
================
CTextureManager::Make_Texture_Data

Returns a texture for the code that makes its own packets, and marks it as loaded
================
*/
texturecontainer_t *CTextureManager::Make_Texture_Data(int nSlot, int nContext)
{
    texturecontainer_t *pTexContainer;

    PX_ASSERT(nSlot >= 0, 2936);

    pTexContainer = &m_pTextures[nSlot];
    if (nSlot == m_nCurrentTexture && nContext == 0)
    {
        return pTexContainer;
    }

    if (nSlot == m_nCurrentTexture2 && nContext != 0)
    {
        pTexContainer = &m_pTextures[nSlot];
        return pTexContainer;
    }

    pTexContainer->nResident = 1;
    return pTexContainer;
}

/*
================
CTextureManager::FindFreeSlot

-1 without any. With slots_in_a_row the first call looks for so many free slots that follow each other, and each call after it gives the next of
them, until last_slot is -1 again.
BUG: the search for them looks at slots behind the end of the list
================
*/
int CTextureManager::FindFreeSlot()
{
    int i;
    int j;    // our name

    if (slots_in_a_row)
    {
        if (last_slot == -1)
        {
            for (i = 0; i < MAX_TEXTURES; i++)
            {
                if (!m_pTextures[i].nUsed)
                {
                    for (j = 0; j < slots_in_a_row; j++)
                    {
                        if (m_pTextures[i + j].nUsed)
                        {
                            break;
                        }
                    }

                    if (j == slots_in_a_row)
                    {
                        last_slot = i;
                        return i;
                    }
                }
            }
        }
        else
        {
            return ++last_slot;
        }
    }
    else
    {
        for (i = 0; i < MAX_TEXTURES; i++)
        {
            if (!m_pTextures[i].nUsed)
            {
                return i;
            }
        }
    }

    return -1;
}

/*
================
CTextureManager::EvictTexture

Gives a slot free
================
*/
bool CTextureManager::EvictTexture(int nIndex)
{
    if (nIndex < 0 || nIndex >= MAX_TEXTURES)
    {
        return false;
    }
    m_pTextures[nIndex].nUsed = 0;

    if (nIndex == m_nCurrentTexture)
    {
        m_nCurrentTexture = -1;
    }
    if (nIndex == m_nCurrentTexture2)
    {
        m_nCurrentTexture2 = -1;
    }
    return true;
}

/*
================
CTextureManager::EvictTextureFromVRAM

The texture has to be loaded again before it is used. Returns whether it was in video memory
================
*/
bool CTextureManager::EvictTextureFromVRAM(int nIndex)
{
    if (nIndex < 0 || nIndex >= MAX_TEXTURES)
    {
        return false;
    }
    if (!m_pTextures[nIndex].nResident)
    {
        return false;
    }
    m_pTextures[nIndex].nResident = 0;
    return true;
}

/*
================
CTextureManager::func_00198190

Gives free all textures that were made for the memory type nType (SetTextureMemoryType), except the locked ones
================
*/
void CTextureManager::func_00198190(int nType)
{
    int i;

    for (i = 0; i < MAX_TEXTURES; i++)
    {
        if (m_pTextures[i].nUsed && !m_pTextures[i].nLock && m_pTextures[i].nMemoryType == nType)
        {
            EvictTexture(i);
            EvictTextureFromVRAM(i);
        }
    }
}

/*
================
CTextureManager::func_00198230

Gives one texture free, unless it is locked
================
*/
void CTextureManager::func_00198230(int nIndex)
{
    if (m_pTextures[nIndex].nUsed && !m_pTextures[nIndex].nLock)
    {
        EvictTexture(nIndex);
        EvictTextureFromVRAM(nIndex);
    }
}

/*
================
CTextureManager::FreeAllTextures

Except those that are locked
================
*/
void CTextureManager::FreeAllTextures()
{
    int i;

    for (i = 0; i < MAX_TEXTURES; i++)
    {
        if (m_pTextures[i].nUsed && !m_pTextures[i].nLock)
        {
            EvictTexture(i);
            EvictTextureFromVRAM(i);
        }
    }
}

/*
================
CTextureManager::GetVRAMBlock

Takes the video memory for a texture, its smaller versions and its palette. Returns the texture's block, or -1 when there isn't enough
================
*/
unsigned int CTextureManager::GetVRAMBlock(texturecontainer_t *pContainer)
{
    int size;
    int size2;
    int buffer_width;
    unsigned int nLocation;
    unsigned int value;

    CalcBufferWidth(pContainer);

    size = (int) ceilf(pContainer->nBufferWidthPixels * 64.0f * pContainer->image.bitdepth * pContainer->nHeight / (8.0f * 256.0f));

    buffer_width = pContainer->nBufferWidthPixels;

    nLocation = (unsigned int) MEMORY_ALLOC(m_nBufferType, size * 256, 3176);
    if (nLocation == -1)
    {
        m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;
        return -1;
    }

    nLocation = nLocation / 256;

    PX_ASSERT(nLocation==m_nBufferLocation, 3199);

    buffer_width /= 2;
    if (buffer_width <= 0)
    {
        buffer_width = 1;
    }

    size2 = (int) ceilf((buffer_width << 6) * pContainer->image.bitdepth * (pContainer->nHeight / 2) / (8.0f * 256.0f));

    if (pContainer->nFlags & 4)
    {
        value = (unsigned int) MEMORY_ALLOC(m_nBufferType, size2 * 256, 3217);
        if (value == -1)
        {
            m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;
            return -1;
        }

        pContainer->Mip_Level1 = value / 256;

        value = (unsigned int) MEMORY_ALLOC(m_nBufferType, size2 * 128, 3241);
        if (value == -1)
        {
            m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;
            return -1;
        }

        pContainer->Mip_Level2 = value / 256;

        m_nBufferLocation += size + size2 + (size2 >> 1);
    }
    else
    {
        m_nBufferLocation += size;
    }

    if (pContainer->image.bitdepth < 16)
    {
        int nPalBits;

        if (pContainer->nPalFormat == SCE_GS_PSMCT32)
        {
            nPalBits = 32;
        }
        else
        {
            nPalBits = 16;
        }

        if (pContainer->image.bitdepth == 8)
        {
            size = (int) ceilf(nPalBits * 256.0f / 8.0f / 256.0f);

            value = (unsigned int) MEMORY_ALLOC(m_nBufferType, size * 256, 3287);
            if (value == -1)
            {
                m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;
                return -1;
            }

            pContainer->nClutLocation = value / 256;
            m_nBufferLocation += size;
        }
        else
        {
            size = 4;    // 256 colors, though the picture has only 16

            value = (unsigned int) MEMORY_ALLOC(m_nBufferType, size * 256, 3319);
            if (value == -1)
            {
                m_nBufferLocation = (unsigned int) Memory_CurrentBlock(m_nBufferType) / 256;
                return -1;
            }

            pContainer->nClutLocation = value / 256;
            m_nBufferLocation += size;
        }
    }

    return nLocation;
}
