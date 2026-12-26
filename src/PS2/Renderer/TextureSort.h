// TextureSort.h -- which sections of the background use which textures. The game never makes a TextureSortInfo.
#ifndef TEXTURESORT_H
#define TEXTURESORT_H

const int MAX_MODEL_TEX_COMBO = 28250;

// our name: a section that uses a texture. The list of a texture ends with one without data
class ModelTexInfo {
    unsigned short m_ModelID;                       // 0x0, our name, as the next one
    unsigned short m_PacketOffset;                  // 0x2, in units of 8 bytes
public:
    ModelTexInfo() { m_ModelID = 0xFFFF; m_PacketOffset = 0xFFFF; }

    bool HasData() { return m_ModelID != 0xFFFF || m_PacketOffset != 0xFFFF; }

    unsigned int GetModelID()
    {
        PX_ASSERT(HasData( ), 47);
        return m_ModelID;
    }

    unsigned int GetPacketOffset()
    {
        PX_ASSERT(HasData( ), 48);
        return m_PacketOffset * 8;
    }

    void Set(unsigned short ModelID, unsigned short PacketOffset)         // our name
    {
        m_ModelID = ModelID;
        m_PacketOffset = PacketOffset;
    }
};    // 0x4 bytes

// Works in two passes over all pairs of section and texture: the first counts them (ReferenceModelTexturePair), the second fills the lists
// (AddModelTexturePair). The member names are ours, except m_State and m_ModelUsedFlags
class TextureSortInfo {
    enum {
        STATE_EMPTY = 0,                            // our name
        STATE_COUNTING_REFS = 1,
        STATE_ADDING_REFS = 2
    };

    int m_Unknown[MAX_MODEL_SECTIONS];              // 0x0
    int m_FirstCombo[MAX_BACKGROUND_TEXTURES];      // 0x2C24, for each texture the number of its sections, and later where its list begins
    ModelTexInfo m_ModelTexCombo[MAX_MODEL_TEX_COMBO];  // 0x3264
    int m_State;                                    // 0x1EBCC
    unsigned int m_ModelUsedFlags[MAX_MODEL_SECTIONS / 32 + 1];             // 0x1EBD0, a bit for each section that this frame shows
    unsigned int m_TextureUsedFlags[MAX_BACKGROUND_TEXTURES / 32 + 1];      // 0x1ED34
    int m_Unknown_1ED68;                            // 0x1ED68

    static TextureSortInfo *m_Singleton;
public:
    TextureSortInfo();
    void ReferenceModelTexturePair(unsigned int TextureID);
    void AddModelTexturePair(unsigned int ModelID, unsigned int TextureID);
    void func_00198AB0();
    void func_00198C88();
    void func_00198E80();
    void AddModelToFrame(unsigned int ModelIndex);

    bool IsTextureUsedThisFrame(unsigned int TexIndex)
    {
        PX_ASSERT(TexIndex < MAX_BACKGROUND_TEXTURES, 94);
        return (m_TextureUsedFlags[TexIndex / 32] & (1 << (TexIndex % 32))) != 0;
    }

    bool IsModelUsedThisFrame(unsigned int ModelIndex)
    {
        PX_ASSERT(ModelIndex < MAX_MODEL_SECTIONS, 99);
        return (m_ModelUsedFlags[ModelIndex / 32] & (1 << (ModelIndex % 32))) != 0;
    }

    // guess: all but the name, which stands behind the two texts of the function above. Nothing calls it
    ModelTexInfo *GetModelListByTexture(unsigned int TexIndex)
    {
        PX_ASSERT(TexIndex < MAX_BACKGROUND_TEXTURES, 104);
        return &m_ModelTexCombo[m_FirstCombo[TexIndex]];
    }
};    // 0x1ED6C bytes

#endif
