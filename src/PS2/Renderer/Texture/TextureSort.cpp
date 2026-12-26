// TextureSort.cpp -- lists for each texture of the background which sections of the model use it, so that they could be drawn together.
// Nothing in the game uses it

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "character/Edge.h"
#include "../TextureSort.h"

TextureSortInfo *TextureSortInfo::m_Singleton = NULL;

/*
================
TextureSortInfo::TextureSortInfo

There can be only one
================
*/
TextureSortInfo::TextureSortInfo()
{
    PX_ASSERT(m_Singleton == NULL, 57);
    m_Singleton = this;

    m_State = STATE_EMPTY;

    for (int i = 0; i < MAX_BACKGROUND_TEXTURES; i++)
    {
        m_FirstCombo[i] = 0;
    }
}

/*
================
TextureSortInfo::ReferenceModelTexturePair

The first pass: counts a section that uses the texture
================
*/
void TextureSortInfo::ReferenceModelTexturePair(unsigned int TextureID)
{
    if (m_State == STATE_EMPTY)
    {
        m_State = STATE_COUNTING_REFS;
    }

    PX_ASSERT(m_State == STATE_COUNTING_REFS, 76);
    PX_ASSERT(TextureID < MAX_BACKGROUND_TEXTURES, 77);

    m_FirstCombo[TextureID]++;
}

/*
================
TextureSortInfo::AddModelTexturePair

The second pass: puts the section behind the others in the texture's list. The first call shares out the space for the lists
================
*/
void TextureSortInfo::AddModelTexturePair(unsigned int ModelID, unsigned int TextureID)
{
    if (m_State == STATE_COUNTING_REFS)
    {
        int ComboArraySize = 0;

        m_State = STATE_ADDING_REFS;

        for (int i = 0; i < MAX_BACKGROUND_TEXTURES; i++)
        {
            int first = ComboArraySize;    // our name

            // one more for the end of the list
            ComboArraySize += m_FirstCombo[i] + 1;
            PX_ASSERT(ComboArraySize <= MAX_MODEL_TEX_COMBO, 100);

            m_FirstCombo[i] = first;
            m_ModelTexCombo[first].Set(0xFFFF, 0xFFFF);
        }
    }

    PX_ASSERT(m_State == STATE_ADDING_REFS, 106);
    PX_ASSERT(TextureID < MAX_BACKGROUND_TEXTURES, 107);
    PX_ASSERT(ModelID < MAX_MODEL_SECTIONS, 108);

    ModelTexInfo *pInfo = &m_ModelTexCombo[m_FirstCombo[TextureID]];

    while (pInfo->HasData())
    {
        pInfo++;
    }

    pInfo->Set(ModelID, 0xFFFF);
    PX_ASSERT(pInfo->HasData( ), 120);
}

/*
================
TextureSortInfo::func_00198AB0

Prints which textures and which sections this frame shows
================
*/
void TextureSortInfo::func_00198AB0()
{
    printf("#############################################################################\n");
    printf("###                     Texture Sort Info Frame Dump                      ###\n");
    printf("#############################################################################\n");

    printf("\n  -- Textures --\n");
    for (int i = 0; i < MAX_BACKGROUND_TEXTURES; i++)
    {
        if (i % 32 == 0)
        {
            printf("\n    ");
        }
        printf("%d ", IsTextureUsedThisFrame(i));
    }

    printf("\n\n  -- Models --\n");
    for (int i = 0; i < MAX_MODEL_SECTIONS; i++)
    {
        if (i % 32 == 0)
        {
            printf("\n    ");
        }
        printf("%d ", IsModelUsedThisFrame(i));
    }

    printf("\n\n");
}

/*
================
TextureSortInfo::func_00198C88

Prints the lists
================
*/
void TextureSortInfo::func_00198C88()
{
    printf("#############################################################################\n");
    printf("###                    Texture Sort Info Summary Dump                     ###\n");
    printf("#############################################################################\n");

    for (int i = 0; i < MAX_BACKGROUND_TEXTURES; i++)
    {
        ModelTexInfo *pInfo = &m_ModelTexCombo[m_FirstCombo[i]];

        if (pInfo->HasData())
        {
            printf("  Texture %d:\n", i);

            while (pInfo->HasData())
            {
                printf("    Model ID %d, packet offset %d bytes\n", pInfo->GetModelID(), pInfo->GetPacketOffset());
                pInfo++;
            }
        }
    }
}

/*
================
TextureSortInfo::func_00198E80

Begins a frame: nothing is shown yet
================
*/
void TextureSortInfo::func_00198E80()
{
    for (unsigned int i = 0; i < sizeof(m_ModelUsedFlags) / sizeof(m_ModelUsedFlags[0]); i++)
    {
        m_ModelUsedFlags[i] = 0;
    }

    for (unsigned int i = 0; i < sizeof(m_TextureUsedFlags) / sizeof(m_TextureUsedFlags[0]); i++)
    {
        m_TextureUsedFlags[i] = 0;
    }

    m_Unknown_1ED68 = 0;
}

/*
================
TextureSortInfo::AddModelToFrame

This frame shows the section
================
*/
void TextureSortInfo::AddModelToFrame(unsigned int ModelIndex)
{
    PX_ASSERT(ModelIndex < MAX_MODEL_SECTIONS, 279);
    PX_ASSERT(sizeof( m_ModelUsedFlags[ 0 ] ) * 8 == 32, 280);      // the number of this line is a guess

    m_ModelUsedFlags[ModelIndex / 32] |= 1 << (ModelIndex % 32);
}
