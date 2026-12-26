// ps2Setup.cpp -- makes models drawable: turns the meshes of a loaded model file (MEFile) into packets for vector unit 1, puts the textures of
// the arena into the GS's memory in turns, and keeps the lists of models, their parts and their bones.
//
// A model has sections (MODEL_SECTION_TYPE), the pieces that are drawn at once, and a hierarchy of bones (MODEL_HIERARCHY_TYPE); a section of an
// arena is a part of its own, with a bone of its own. All models share the arrays sections, hierarchies and ModelTextureInfo, and model_load_info
// says which part of them belongs to which group: 0 is the arena, 1 and 2 are the two fighters.
//
// The sizes in the packets: 0x6C is the VIF's code for unpacking 4 numbers of 32 bits, 0x6D 4 of 16 bits, 0x7E 4 of 8 bits with a mask. 0x8000 in
// the address means "in the buffer that isn't being drawn". The vertices of a strip follow each other, and the first two of it must not
// draw a triangle, which one bit of their S coordinate, or the highest bits of Z, tells the vector unit

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "Edge.h"
#include "../path3.h"
#include "wad.h"
#include "ps2model.h"
#include "../ps2Timer.h"

// What Set_Texture_Info and Set_Texture_Upload_Info put together: registers of the GS for a texture. Tex_02 is for the second context
union { sceGifTag strct; u_long128 l128; } TexGifTag;
union {
    sceGsTex0 strct;
    u_long128 l128;
    int i32[4];
    long i64[2];
} Tex_02;
union {
    sceGsTex0 strct;
    u_long128 l128;
    int i32[4];
    long i64[2];
} Tex_01;
union {
    sceGsMiptbp1 strct;
    u_long128 l128;
    int i32[4];
    long i64[2];
} Mip_01;
union { sceGifTag strct; u_long128 l128; } MainGifTag;                      // the tag in front of the vertices

union { u_long128 my128; unsigned int my32[4]; unsigned long my64[2]; } conv;
struct { void *data; int group; } gRenderModels[MAX_RENDER_MODELS];   // by MODEL_HANDLE.number: all that is loaded
ARENA_LIGHT_DEFS gArena_Light_Defs;
MEFile dummy;                                   // the model file that is being worked on
int gHighlights = 1;                            // characters: the shine of a vertex is added to the texture
int gStrip_Display = 0;                         // test: draw the arena without textures
int gPoly_Display = 0;                          // test: draw its lines only. With both, lines over areas
int gNotPrelit = 1;                             // nothing reads it
int gCont_Display = 0;                          // 1, 2: first and second half of such a packet
int gNumSections = 0;
int gNumHierarchies = 0;
int gNumberStandardModels = 0;
int gNumPmds = 0;                               // nothing reads it
int gNumModelTextureInfo = 0;
float model_scale = 1.0f;                       // of the arena
int gShowStripcol = 1;                          // counts the strips
// For each group its part of hierarchies, sections, pmds and ModelTextureInfo: the first element, the next free one, and the end
MODEL_LOAD_DEF model_load_info[40] = {
    { 0, 0, 0, 2025, 0, 0, 2125, 0, 0, 2025, 0, 0, 3080 },
    { 1, 2025, 2025, 2175, 2125, 2125, 2475, 2025, 2025, 2175, 3080, 3080, 3280 },
    { 2, 2175, 2175, 2325, 2475, 2475, 2825, 2175, 2175, 2325, 3280, 3280, 3480 }
};
int No_Names_Flag;                              // the animations of the file have no names
MODEL_SECTION_TYPE *moving_sections[400];       // our name: the sections of the arena whose textures move or change
int num_moving_sections;                        // our name
_gBackground_Sections gBackground_Sections;

// Where a texture of the arena lies in the GS's memory, and the first and last section that needs it. [0] for the solid sections, [1] for those
// with alpha
_gStream gStream[2][MAX_BACKGROUND_TEXTURES];
int links_to_from0[1825];                       // the parent of each bone of the model that is being loaded, or -1
ModelLoad_t gModelLoad;
int gLoadGroup;                                 // 0 the arena, 1 and 2 the fighters
STRUCT_RENDER_OBJECT gRenderObjects[MAX_RENDER_OBJECTS];
MODEL_SECTION_STRUCT sections[MAX_MODEL_SECTIONS];
char *gModelDataStart;                          // nothing uses it but to see whether it is set
int use_animation_part[3][1825];                // for both kinds of animations: which channel moves each bone, or -1
int gNumberBackgroundTextures;                  // nothing reads it
int gStartBackgroundTextures;                   // nothing reads it
int gTest_Alpha_Textures_size;                  // nothing reads these two
int gTest_Alpha_Textures_num;
int gBackgroundVRAM_start;                      // the GS's memory from here on is for the textures of the arena
unsigned short gBackgroundVRAM_max;             // and they used it up to here

// The packets that send the arena's textures to the GS
char gStreamCode[MAX_STREAM_CODE_SIZE];
char *gStreamCode_p;                            // the free rest of it
int gTest_biggest_stream_code;
int gVRAM_memory_fifo_p;                        // where the next texture goes
sceVif1Packet vif_pkt;                          // the packet that is being made
sceGifPacket packetGS;                          // nothing uses it
char *gLoadModelAndTexturesStartHighMemory;     // nothing sets it
int gNoMip_Count;                               // nothing else reads it

/*
================
CreateCelShadeTexture

Left empty in the release
================
*/
void CreateCelShadeTexture()
{
}

/*
================
tgtSetTextureType

Which part of the GS's memory (VRAM1_MEM and so on) the next textures go to
================
*/
void tgtSetTextureType(unsigned int nType)
{
    g_pTextureManager->SetTextureMemoryType(nType);
}

/*
================
tgtInitTextureLoad

The same, and empties that part first
================
*/
void tgtInitTextureLoad(unsigned int nType)
{
    unsigned int nAddr = (unsigned int) Memory_ResetBlock(nType);     // never read

    g_pTextureManager->SetTextureMemoryType(nType);
}

/*
================
tgtNew_CreateAndBindTexture

Makes a texture from a loaded file and sends it to the GS. nfree: the copy in the main memory isn't needed any more. Returns its number
================
*/
int tgtNew_CreateAndBindTexture(int FileID, char *nTex_p, int nType, int nfree, int nLock)
{
    int nIdx = g_pTextureManager->New_CreateTexture(FileID, nTex_p, nType, gCurrentAllocType, nLock);

    g_pTextureManager->BindTexture(nIdx, 0, nfree != 0);

    return nIdx;
}

/*
================
tgtNew_CreateTexture

Makes a texture from a loaded file, without sending it. Returns its number
================
*/
int tgtNew_CreateTexture(int nTex, char *nTex_p, int nType, int nLock)
{
    int nIdx = g_pTextureManager->New_CreateTexture(nTex, nTex_p, nType, gCurrentAllocType, nLock);

    return nIdx;
}

/*
================
tgtNew_LoadTextureRange

Makes all textures of a WAD and sends them to the GS. Their numbers must follow each other: the model counts from the first one
================
*/
void tgtNew_LoadTextureRange(int first, char *wad_ptr, int type, int free, int nLock)
{
    int i;
    int handle;
    char *data_ptr;
    int data_len;
    int count = GetWadFileCount(wad_ptr);

    // FindFreeSlot looks for so many free places in a row
    last_slot = -1;
    slots_in_a_row = count;

    for (i = 0; i < count; i++)
    {
        GetWadFileInformation(wad_ptr, i, &data_ptr, &data_len);

        handle = g_pTextureManager->New_CreateTexture((first << 16) | i, data_ptr, type, gCurrentAllocType, nLock);

        if (i == 0)
        {
            gModelLoad.start_texture_range = handle;
        }

        g_pTextureManager->BindTexture(handle, 0, free != 0);
    }

    slots_in_a_row = 0;
    last_slot = -1;
}

/*
================
tgtFreeAllTexture
================
*/
void tgtFreeAllTexture()
{
    g_pTextureManager->FreeAllTextures();
}

/*
================
func_001A8EC0

Forgets all textures of a part of the GS's memory (VRAM1_MEM and so on)
================
*/
void func_001A8EC0(int vram)
{
    g_pTextureManager->func_00198190(vram);
}

/*
================
func_001A8EE8

Forgets a texture
================
*/
void func_001A8EE8(int nTex)
{
    g_pTextureManager->func_00198230(nTex);
}

/*
================
new_load_texture_sections

Makes the textures of the arena. They aren't sent to the GS yet, since they don't have room there all at once: calc_texture_upload prepares that
for each section
================
*/
void new_load_texture_sections(int first, char *wad_ptr, int type, int nLock)
{
    int i;
    int handle;
    char *data_ptr;
    int data_len;
    int count;

    CreateCelShadeTexture();

    gBackgroundVRAM_start = g_pTextureManager->GetTextureMemory();

    count = GetWadFileCount(wad_ptr);

    gNumberBackgroundTextures = count;

    for (i = 0; i < count; i++)
    {
        GetWadFileInformation(wad_ptr, i, &data_ptr, &data_len);

        handle = g_pTextureManager->New_CreateTexture((first << 16) | i, data_ptr, type, gCurrentAllocType, nLock);

        if (i == 0)
        {
            gModelLoad.start_texture_range = handle;

            gStartBackgroundTextures = handle;
        }

        gTimings.load_textures += ReadPC0() * 1000.0f / 300000000.0f;       // milliseconds, at 300 MHz
    }

    g_pTextureManager->SetTextureMemory(gBackgroundVRAM_start);
}

/*
================
calc_texture_upload

Makes the packets that send the textures of a section to the GS just before it is drawn. sec is its place in the order of drawing, pass 0 for
solid sections and 1 for those with alpha. Textures that an earlier section has put there are used again; new ones go behind the last, and from
the beginning when the end is reached. Returns uploadxx_p as it came
================
*/
char *calc_texture_upload(MODEL_SECTION_TYPE *section_p, char *uploadxx_p, int sec, int pass)
{
    unsigned short vaddr;
    int ii;
    int jj;                                     // unused
    int tex;
    int ntex;
    unsigned int alloc;
    char *upload_p = gStreamCode_p;

    ntex = section_p->num_textures;

    for (ii = 0; ii < ntex; ii++)
    {
        tex = section_p->texture_info_p[ii].texture;

        if (gStream[pass][tex].VRAMaddr_start)
        {
            // an earlier section has put it there

            section_p->texture_info_p[ii].tex0 = g_pTextureManager->Get_Tex0(tex);
            section_p->texture_info_p[ii].miptbl = g_pTextureManager->Get_MipTbl(tex);
        }
        else
        {
            // it may not fit any more, which is no mistake here
            gMemoryErrorIgnore_f = 1;

            gStream[pass][tex].VRAMaddr_start = gVRAM_memory_fifo_p;
            g_pTextureManager->SetTextureMemory(gStream[pass][tex].VRAMaddr_start);
            alloc = g_pTextureManager->Calc_VRAM_Memory(tex);
            gVRAM_memory_fifo_p = g_pTextureManager->GetTextureMemory();
            gStream[pass][tex].VRAMaddr_end = gVRAM_memory_fifo_p;

            gMemoryErrorIgnore_f = 0;

            if (alloc == 0xFFFFFFFF)
            {
                // from the beginning again
                gVRAM_memory_fifo_p = gBackgroundVRAM_start;

                gStream[pass][tex].VRAMaddr_start = gVRAM_memory_fifo_p;
                g_pTextureManager->FreeTextureMemory(gStream[pass][tex].VRAMaddr_start);
                g_pTextureManager->Calc_VRAM_Memory(tex);
                gVRAM_memory_fifo_p = g_pTextureManager->GetTextureMemory();
                gStream[pass][tex].VRAMaddr_end = gVRAM_memory_fifo_p;
            }

            if (pass == 1)
            {
                gTest_Alpha_Textures_size += (gStream[pass][tex].VRAMaddr_end - gStream[pass][tex].VRAMaddr_start) * 256;
                gTest_Alpha_Textures_num++;
            }

            section_p->texture_info_p[ii].tex0 = g_pTextureManager->Get_Tex0(tex);
            section_p->texture_info_p[ii].miptbl = g_pTextureManager->Get_MipTbl(tex);
        }
    }

    section_p->upload_code_palette[0] = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    for (ii = 0; ii < ntex; ii++)
    {
        tex = section_p->texture_info_p[ii].texture;

        g_pTextureManager->AddUploadCodePalette(tex, 0);
    }

    upload_p = g_pTextureManager->CloseUploadCode();

    section_p->upload_code_main_texture[0] = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    for (ii = 0; ii < ntex; ii++)
    {
        tex = section_p->texture_info_p[ii].texture;

        g_pTextureManager->AddUploadCodeMainTexture(tex, 0, 0);
    }

    upload_p = g_pTextureManager->CloseUploadCode();

    section_p->upload_code_mip_texture = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    for (ii = 0; ii < ntex; ii++)
    {
        tex = section_p->texture_info_p[ii].texture;

        g_pTextureManager->AddUploadCodeMipMapTexture(tex, 0);
    }

    upload_p = g_pTextureManager->CloseUploadCode();

    section_p->upload_code_flush_texture = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    g_pTextureManager->AddUploadCodeFlushTexture();
    upload_p = g_pTextureManager->CloseUploadCode();

    gStreamCode_p = upload_p;
    if (gStreamCode_p - gStreamCode > gTest_biggest_stream_code)
    {
        gTest_biggest_stream_code = gStreamCode_p - gStreamCode;
    }

    vaddr = g_pTextureManager->GetTextureMemory();

    if ((unsigned int) vaddr > gBackgroundVRAM_max)
    {
        gBackgroundVRAM_max = vaddr;
    }

    return uploadxx_p;
}

/*
================
calc_anim_texture_upload

The same for a section whose texture is animated: tex_ind is one of its pictures. All pictures share the place of the first one
================
*/
char *calc_anim_texture_upload(MODEL_SECTION_TYPE *section_p, char *uploadxx_p, int sec, int pass, int tex_ind)
{
    unsigned short vaddr;
    int jj;                                     // unused
    int tex;
    unsigned int alloc;
    char *upload_p = gStreamCode_p;

    tex = section_p->texture_info_p[tex_ind].texture;
    if (tex_ind == 0)
    {
        // it may not fit any more, which is no mistake here
        gMemoryErrorIgnore_f = 1;

        gStream[pass][tex].VRAMaddr_start = gVRAM_memory_fifo_p;
        g_pTextureManager->SetTextureMemory(gStream[pass][tex].VRAMaddr_start);
        alloc = g_pTextureManager->Calc_VRAM_Memory(tex);
        gVRAM_memory_fifo_p = g_pTextureManager->GetTextureMemory();
        gStream[pass][tex].VRAMaddr_end = gVRAM_memory_fifo_p;

        gMemoryErrorIgnore_f = 0;

        if (alloc == 0xFFFFFFFF)
        {
            // from the beginning again
            gVRAM_memory_fifo_p = gBackgroundVRAM_start;

            gStream[pass][tex].VRAMaddr_start = gVRAM_memory_fifo_p;

            g_pTextureManager->FreeTextureMemory(gStream[pass][tex].VRAMaddr_start);
            g_pTextureManager->Calc_VRAM_Memory(tex);
            gVRAM_memory_fifo_p = g_pTextureManager->GetTextureMemory();
            gStream[pass][tex].VRAMaddr_end = gVRAM_memory_fifo_p;
        }
    }
    else
    {
        // the place of the first picture
        g_pTextureManager->GetTextureMemory();

        gStream[pass][tex].VRAMaddr_start = gStream[pass][section_p->texture_info_p[0].texture].VRAMaddr_start;

        gStream[pass][tex].VRAMaddr_end = gStream[pass][section_p->texture_info_p[0].texture].VRAMaddr_end;

        g_pTextureManager->FreeTextureMemory(gStream[pass][tex].VRAMaddr_start);

        g_pTextureManager->SetTextureMemory(gStream[pass][tex].VRAMaddr_start);
        g_pTextureManager->Calc_VRAM_Memory(tex);
    }

    section_p->texture_info_p[tex_ind].tex0 = g_pTextureManager->Get_Tex0(tex);
    section_p->texture_info_p[tex_ind].miptbl = g_pTextureManager->Get_MipTbl(tex);

    section_p->upload_code_palette[tex_ind] = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    g_pTextureManager->SetTextureMemory(gStream[pass][tex].VRAMaddr_start);
    g_pTextureManager->AddUploadCodePalette(tex, 0);
    upload_p = g_pTextureManager->CloseUploadCode();

    section_p->upload_code_main_texture[tex_ind] = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    g_pTextureManager->SetTextureMemory(gStream[pass][tex].VRAMaddr_start);
    g_pTextureManager->AddUploadCodeMainTexture(tex, 0, 0);
    upload_p = g_pTextureManager->CloseUploadCode();

    section_p->upload_code_flush_texture = upload_p;
    g_pTextureManager->OpenUploadCode(upload_p);
    g_pTextureManager->AddUploadCodeFlushTexture();
    upload_p = g_pTextureManager->CloseUploadCode();

    gStreamCode_p = upload_p;
    if (gStreamCode_p - gStreamCode > gTest_biggest_stream_code)
    {
        gTest_biggest_stream_code = gStreamCode_p - gStreamCode;
    }

    vaddr = g_pTextureManager->GetTextureMemory();

    if ((unsigned int) vaddr > gBackgroundVRAM_max)
    {
        gBackgroundVRAM_max = vaddr;
    }

    return uploadxx_p;
}

/*
================
find_textures_used_vert_alpha_set

Lists the textures of a mesh, highest number first, and what they need in the GS's memory. Finds out whether the section has alpha, from its
vertices or its textures
================
*/
void find_textures_used_vert_alpha_set(MODEL_SECTION_TYPE *section_p, MEChunkTriMeshData *Model_Data_p)
{
    MELitVertex *in_p;
    bool bStripStart;
    int ii;
    int tt;
    int flag;
    int found_f;

    section_p->textures_VRAMsize = 0;
    section_p->palette_VRAMsize = 0;
    section_p->mipmap_VRAMsize = 0;
    section_p->num_textures = 0;
    section_p->flags.has_vertexalpha = 0;

    section_p->texture_info_p = &ModelTextureInfo[gNumModelTextureInfo];

    in_p = (MELitVertex *) dummy.GetVertex(Model_Data_p, &bStripStart, false);

    do
    {
        found_f = 0;
        for (ii = 0; ii < section_p->num_textures; ii++)
        {
            if (section_p->texture_info_p[ii].texture == gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID))
            {
                found_f = 1;
                break;
            }
        }

        if (found_f == 0)
        {
            section_p->texture_info_p[section_p->num_textures].texture = gModelLoad.start_texture_range
                    + dummy.GetTextureIDFromMaterialID(in_p->matID);
            section_p->num_textures++;
            gNumModelTextureInfo++;

            section_p->textures_VRAMsize += g_pTextureManager->GetTextureVRAMSize(gModelLoad.start_texture_range
                    + dummy.GetTextureIDFromMaterialID(in_p->matID));
            section_p->palette_VRAMsize += g_pTextureManager->GetPaletteVRAMSize(gModelLoad.start_texture_range
                    + dummy.GetTextureIDFromMaterialID(in_p->matID));
            section_p->mipmap_VRAMsize += g_pTextureManager->GetMipMapVRAMSize(gModelLoad.start_texture_range
                    + dummy.GetTextureIDFromMaterialID(in_p->matID));
        }

        // 128 is solid
        if (in_p->col.pad != 128)
        {
            section_p->flags.has_vertexalpha = 1;
        }

        in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
    }
    while (in_p);

    if (section_p->num_textures > gTestMaxTexturesPerObject)
    {
        gTestMaxTexturesPerObject = section_p->num_textures;
    }

    do
    {
        flag = 0;
        for (ii = 0; ii < section_p->num_textures - 1; ii++)
        {
            if (section_p->texture_info_p[ii].texture < section_p->texture_info_p[ii + 1].texture)
            {
                tt = section_p->texture_info_p[ii].texture;
                section_p->texture_info_p[ii].texture = section_p->texture_info_p[ii + 1].texture;
                section_p->texture_info_p[ii + 1].texture = tt;
                flag = 1;
            }
        }
    }
    while (flag);

    section_p->flags.has_texalpha = 0;

    for (ii = 0; ii < section_p->num_textures; ii++)
    {
        if (g_pTextureManager->Has_Alpha(section_p->texture_info_p[ii].texture))
        {
            section_p->flags.has_texalpha = 1;
        }
    }

    if (section_p->flags.additive || section_p->flags.subtractive)
    {
        section_p->flags.has_texalpha = 1;
    }
}

/*
================
New_Load_3D_Data0

Takes over the animations of a character's file in the older format; Load_3d_get_header has taken its header apart. animation_p is -1 when it has
none
================
*/
void New_Load_3D_Data0(char *header_char_p, int model_number, char *load_address, int no_names_f)
{
    unsigned int *p2;
    char *names_p;
    PSX3d_file_header *header_p = (PSX3d_file_header *) header_char_p;

    No_Names_Flag = no_names_f;

    if (header_p->free_space_p != (char *) -1)
    {
        load_address = header_p->free_space_p;
    }

    p2 = (unsigned int *) header_p->tmd_p;

    if (header_p->animation_p != (u_long *) -1)
    {
        model_info[model_number].first_animation_index = Initialized_Info.number_of_animations;
        Use_Animations((char *) header_p->animation_p, &names_p);
        Initialized_Info.last_animations_size = (int) p2 - (int) load_address;
        load_address = (char *) p2;

        if (no_names_f)
        {
            load_address = names_p;
        }
    }
    else
    {
        model_info[model_number].first_animation_index = -1;
    }
}

/*
================
tgtLoad_Animations

Takes over a character's animations, and moves load_address behind them. Nothing calls it
================
*/
void tgtLoad_Animations(char *animation_p, int model_number, tag_load_info *load_info, int no_names_f)
{
    char *p2;
    char *names_p;

    No_Names_Flag = no_names_f;

    model_info[model_number].first_animation_index = Initialized_Info.number_of_animations;
    p2 = animation_p + Use_Animations(animation_p, &names_p);
    Initialized_Info.last_animations_size = p2 - load_info->load_address;
    load_info->load_address = p2;
    if (no_names_f)
    {
        load_info->load_address = names_p;
    }
}

/*
================
tgtNew_Load_Animations

Takes over a character's animations from a file that has nothing else
================
*/
void tgtNew_Load_Animations(char *animation_p, int model_number, int no_names_f)
{
    char *p2;
    char *names_p;

    No_Names_Flag = no_names_f;

    model_info[model_number].first_animation_index = Initialized_Info.number_of_animations;

    p2 = animation_p + Use_Animations(animation_p, &names_p);

    Initialized_Info.last_animations_size = p2 - animation_p;
}

/*
================
Load_3d_get_header

Takes the header of a file in the older format apart: a word of flags, and behind it the places of what the flags say is there. What isn't there
becomes -1 (sprite_p: NULL)
================
*/
void Load_3d_get_header(unsigned int *file_p, char *header_char_p)
{
    int flag;
    int index;
    PSX3d_file_header *header_p;

    header_p = (PSX3d_file_header *) header_char_p;
    index = 0;
    header_p->base_p = (char *) file_p;

    flag = file_p[index++];

    if (flag & 0x800)
    {
        header_p->tod_p = (u_long *) ((int) file_p + file_p[index++]);
        header_p->reference_p = (short *) -1;
    }
    else
    {
        header_p->reference_p = (short *) ((int) file_p + file_p[index++]);
        header_p->tod_p = (u_long *) -1;
    }

    if (flag & 0x200)
    {
        header_p->animation_p = (u_long *) ((int) file_p + file_p[index++]);
    }
    else
    {
        header_p->animation_p = (u_long *) -1;
    }

    header_p->tmd_p = (u_long *) ((int) file_p + file_p[index++]);

    if (flag & 0x100)
    {
        header_p->sprite_p = (u_long *) ((int) file_p + file_p[index++]);
    }
    else
    {
        header_p->sprite_p = NULL;
    }

    if (flag & 0x400)
    {
        header_p->free_space_p = (char *) ((int) file_p + file_p[index++]);
    }
    else
    {
        header_p->free_space_p = (char *) -1;
    }

    header_p->tim_p = (u_long *) &file_p[index];
}

/*
================
WaitPipelineInactive

Waits until everything that was sent has been drawn: the DMA channel to the vector unit, its FIFO, the vector unit itself, and what it sends on to
the GS
================
*/
void WaitPipelineInactive()
{
    if (VifPacketStatus.DmaActive_f)
    {
        // until the DMA controller has raised its flag for the end of the transfer
        __asm__ __volatile__(
            "DMAACTIVEW:\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "bc0f DMAACTIVEW\n"
            "nop\n");

        VifPacketStatus.DmaActive_f = 0;
        *D_STAT = 2;                            // takes the flag of channel 1 back
    }

    while (*D1_CHCR & 0x100)
    {
        __asm__ __volatile__("nop\n nop\n nop\n nop\n");
    }

    while (*D2_CHCR & 0x100)
    {
        __asm__ __volatile__("nop\n nop\n nop\n nop\n");
    }

    while (*VIF1_STAT & 0x1F000003)
    {
        __asm__ __volatile__("nop\n nop\n nop\n nop\n");
    }

    // as long as vector unit 1 runs
    __asm__ __volatile__(
        "VU1ACTIVEW:\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "bc2t VU1ACTIVEW\n"
        "nop\n");

    while (*GIF_STAT & 0xC00)
    {
        __asm__ __volatile__("nop\n nop\n nop\n nop\n");
    }
}

/*
================
WaitDMA

Waits until the last packet has gone to vector unit 1. What the unit does with it may still be going on: see WaitPipelineInactive
================
*/
void WaitDMA()
{
    if (VifPacketStatus.DmaActive_f == 0)
    {
        return;
    }

    // until the DMA controller has raised its flag for the end of the transfer
    __asm__ __volatile__(
        "WDMA:\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "bc0f WDMA\n"
        "nop\n");

    *D_STAT = 2;                                // takes the flag of channel 1 back
    VifPacketStatus.DmaActive_f = 0;
}

/*
================
init_screen_bounds

An empty box in screen coordinates: the first point makes it its own size
================
*/
void init_screen_bounds(BOUNDS_TYPE *bounds_p)
{
    bounds_p->screen_mins[0] = 2000000.0f;
    bounds_p->screen_mins[1] = 2000000.0f;
    bounds_p->screen_mins[2] = 2000000.0f;
    bounds_p->screen_maxs[0] = -2000000.0f;
    bounds_p->screen_maxs[1] = -2000000.0f;
    bounds_p->screen_maxs[2] = -2000000.0f;
}

/*
================
init_bounds

An empty box: the first set_bounds makes it a point
================
*/
void init_bounds(BOUNDS_TYPE *bounds_p)
{
    bounds_p->min_x = 1000000.0f;
    bounds_p->min_y = 1000000.0f;
    bounds_p->min_z = 1000000.0f;
    bounds_p->max_x = -1000000.0f;
    bounds_p->max_y = -1000000.0f;
    bounds_p->max_z = -1000000.0f;
    bounds_p->largest = 0.0f;
}

/*
================
set_bounds

Makes the box large enough for a point. largest is the radius of a sphere around 0 that holds the whole box, and a tenth more
================
*/
void set_bounds(BOUNDS_TYPE *bounds_p, float x, float y, float z)
{
    pxVec4f mins;    // our name
    pxVec4f maxs;    // our name

    if (x < bounds_p->min_x)
    {
        bounds_p->min_x = x;
    }
    if (x > bounds_p->max_x)
    {
        bounds_p->max_x = x;
    }

    if (y < bounds_p->min_y)
    {
        bounds_p->min_y = y;
    }
    if (y > bounds_p->max_y)
    {
        bounds_p->max_y = y;
    }

    if (z < bounds_p->min_z)
    {
        bounds_p->min_z = z;
    }
    if (z > bounds_p->max_z)
    {
        bounds_p->max_z = z;
    }

    pxMath_SetFVector(mins, bounds_p->min_x, bounds_p->min_y, bounds_p->min_z, 1.0f);
    pxMath_ScaleVector(mins, mins, -1.0f);
    pxMath_SetFVector(maxs, bounds_p->max_x, bounds_p->max_y, bounds_p->max_z, 1.0f);
    func_001B4698(mins, mins, maxs);

    bounds_p->largest = func_001B4D28(mins) * 1.1f;
}

/*
================
MyOpenGifTag

Begins a GIF tag, without its number of loops, which MyCloseGifTag puts in
================
*/
void MyOpenGifTag(sceVif1Packet *vif_p, u_long128 GifTag)
{
    vif_p->pGifTag = (u_long *) vif_p->pCurrent;

    conv.my128 = GifTag;
    conv.my32[0] &= 0x8000;

    memcpy(vif_p->pCurrent, &conv, 16);

    vif_p->pCurrent += 4;
}

/*
================
MyCloseGifTag

packet_size: bytes for each loop, that is, for each vertex
================
*/
void MyCloseGifTag(sceVif1Packet *vif_p, int packet_size)
{
    int size = (unsigned int) ((vif_p->pCurrent - (u_int *) vif_p->pGifTag - 4) * 4) / packet_size;
    int *p;

    p = (int *) vif_p->pGifTag;
    *p |= size;
}

/*
================
MyCloseGifTagTest

The same, and complains when the vertices are fewer than three, not length, or no whole triangles
================
*/
void MyCloseGifTagTest(sceVif1Packet *vif_p, int length, int packet_size, int stripped_f)
{
    int size = (unsigned int) ((vif_p->pCurrent - (u_int *) vif_p->pGifTag - 4) * 4) / packet_size;
    int *p;

    p = (int *) vif_p->pGifTag;
    *p |= size;
}

/*
================
MyCloseGifTagStrip

As MyCloseGifTag, but counts the tag itself as well. Nothing calls it
================
*/
void MyCloseGifTagStrip(sceVif1Packet *vif_p, int packet_size)
{
    int size = (unsigned int) (vif_p->pCurrent - (u_int *) vif_p->pGifTag) * 4 / packet_size;
    int *p;

    p = (int *) vif_p->pGifTag;
    *p |= size;
}

/*
================
MyCloseGifTagStripEasy

The number of loops is given. packet_size isn't needed
================
*/
void MyCloseGifTagStripEasy(sceVif1Packet *vif_p, int packet_size, int num_packets)
{
    int size = (unsigned int) (vif_p->pCurrent - (u_int *) vif_p->pGifTag) * 4 / packet_size;     // never read
    int *p;

    p = (int *) vif_p->pGifTag;

    *p |= num_packets;
}

/*
================
Set_Texture_Upload_Info

Prepares TexGifTag and the registers for a texture, its smaller copies (mip0) and a second texture (tex1), which twoContext switches on.
highlight: how the texture and the colour of the vertices are put together
================
*/
void Set_Texture_Upload_Info(unsigned long tex0, unsigned long mip0, int highlight, int twoContext, unsigned long tex1, int highlight2)
{
    if (twoContext)
    {
        TexGifTag.strct.NLOOP = 3;
    }
    else
    {
        TexGifTag.strct.NLOOP = 2;
    }

    TexGifTag.strct.NREG = 1;
    TexGifTag.strct.REGS0 = SCE_GIF_PACKED_AD;

    Tex_01.i64[0] = tex0;
    Tex_01.i32[2] = SCE_GS_TEX0_1;
    Tex_01.strct.CLD = 1;                       // load the palette
    Tex_01.strct.TFX = highlight;
    Tex_01.strct.TCC = 1;                       // the texture has alpha

    Tex_02.i64[0] = tex1;
    Tex_02.i32[2] = SCE_GS_TEX0_2;

    Tex_02.strct.TFX = highlight2;

    Mip_01.i64[0] = mip0;
    Mip_01.i32[2] = SCE_GS_MIPTBP1_1;
}

/*
================
Set_Texture_Info

The same with one texture by its number, and without smaller copies
================
*/
void Set_Texture_Info(int tex_no, int highlight)
{
    texturecontainer_t *cont;

    TexGifTag.strct.NLOOP = 1;
    TexGifTag.strct.NREG = 1;
    TexGifTag.strct.REGS0 = SCE_GIF_PACKED_AD;

    cont = g_pTextureManager->GetTextureInfo(tex_no);

    Tex_01.i64[0] = cont->tex0;
    Tex_01.i32[2] = SCE_GS_TEX0_1;

    Tex_01.strct.TFX = highlight;

    Tex_01.strct.TCC = 1;                       // the texture has alpha
}

/*
================
MakeSkinnedVifFromIntermediate2

Makes the packets for a mesh that hangs on up to four bones: three quadwords for each vertex, with its place as seen from the first bone, the four
weights, S and T, and the normal. Not more than 48 vertices go into one packet; a strip that wouldn't fit any more begins the next one. A vertex
that doesn't hang on the first bone gets its place from the first of the others that it has. Returns the size in bytes
================
*/
int MakeSkinnedVifFromIntermediate2(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p,
        int stripped_f, MODEL_HIERARCHY_TYPE *hier_p)
{
    int sub_count;
    int i;                                      // never read, and without a start value
    int found_first_f;
    float x;
    float y;
    float z;
    float w;
    float x2;
    float y2;
    float z2;
    float w2;
    float x3;
    float y3;
    float z3;
    float w3;
    float x4;
    float y4;
    float z4;
    float w4;
    float nx;
    float ny;
    float nz;
    MESkinnedVertex *in_p;
    float tex_S;
    float tex_T;
    int packet_len;
    int best_normal;                            // never read
    int count;
    int start_strip_index;
    bool bStripStart;
    int next_strip_len;
    int strip_length;

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);

    sceVif1PkRet(&vif_pkt, 0);

    count = skin_data_p->iVertexCount;
    in_p = (MESkinnedVertex *) dummy.GetVertex(skin_data_p, &bStripStart, false);

    do
    {
        found_first_f = 0;
        sub_count = 0;
        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                x = x2 = x3 = x4 = y = y2 = y3 = y4 = z = z2 = z3 = z4 = w = w2 = w3 = w4 = 0.0f;

                x = in_p->offset[0].x;
                y = in_p->offset[0].y;
                z = in_p->offset[0].z;
                w = in_p->weight[0];
                x2 = in_p->offset[1].x;
                y2 = in_p->offset[1].y;
                z2 = in_p->offset[1].z;
                w2 = in_p->weight[1];
                x3 = in_p->offset[2].x;
                y3 = in_p->offset[2].y;
                z3 = in_p->offset[2].z;
                w3 = in_p->weight[2];
                x4 = in_p->offset[3].x;
                y4 = in_p->offset[3].y;
                z4 = in_p->offset[3].z;
                w4 = in_p->weight[3];

                if (in_p->boneID[0] == -1)
                {
                    int part1;
                    int part2;
                    int part3;
                    int part4;

                    part1 = skin_data_p->iBoneID[0];
                    part2 = skin_data_p->iBoneID[1];
                    part3 = skin_data_p->iBoneID[2];
                    part4 = skin_data_p->iBoneID[3];
                    if (in_p->boneID[1] != -1)
                    {
                        x = x2 + (hier_p[part2].abs_bone[0] - hier_p[part1].abs_bone[0]);
                        y = y2 + (hier_p[part2].abs_bone[1] - hier_p[part1].abs_bone[1]);
                        z = z2 + (hier_p[part2].abs_bone[2] - hier_p[part1].abs_bone[2]);
                    }
                    else if (in_p->boneID[2] != -1)
                    {
                        x = x3 + (hier_p[part3].abs_bone[0] - hier_p[part1].abs_bone[0]);
                        y = y3 + (hier_p[part3].abs_bone[1] - hier_p[part1].abs_bone[1]);
                        z = z3 + (hier_p[part3].abs_bone[2] - hier_p[part1].abs_bone[2]);
                    }
                    else if (in_p->boneID[3] != -1)
                    {
                        x = x4 + (hier_p[part4].abs_bone[0] - hier_p[part1].abs_bone[0]);
                        y = y4 + (hier_p[part4].abs_bone[1] - hier_p[part1].abs_bone[1]);
                        z = z4 + (hier_p[part4].abs_bone[2] - hier_p[part1].abs_bone[2]);
                    }
                }

                set_bounds(bounds_p, x, y, z);

                best_normal = 0;
                if (w >= w2 && w >= w3)
                {
                    best_normal = 0;
                }
                else if (w2 >= w && w2 >= w3)
                {
                    best_normal = 1;
                }
                else if (w3 >= w && w3 >= w2)
                {
                    best_normal = 2;
                }
                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);

                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                tex_S = in_p->S;
                tex_T = in_p->T;

                nx = in_p->norm.x;
                ny = in_p->norm.y;
                nz = in_p->norm.z;

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w);

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w2);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w3);

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w4);

                i++;
                in_p++;
                sub_count++;
                packet_len++;
                strip_length++;
                count--;
                in_p = (MESkinnedVertex *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && sub_count < 48 && !bStripStart);

            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MESkinnedVertex *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            in_p = (MESkinnedVertex *) dummy.GetVertex(&bStripStart, false);

            if (next_strip_len + packet_len >= 48)
            {
                break;
            }
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 48, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAlign(&vif_pkt, 1, 1);
            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);
    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
MakeSkinnedVifFromIntermediate_short

The same for the vertices with small numbers. Weights, S, T and normals are multiplied by 4096 there
================
*/
int MakeSkinnedVifFromIntermediate_short(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p,
        int stripped_f, MODEL_HIERARCHY_TYPE *hier_p)
{
    int sub_count;
    int i;                                      // never read, and without a start value
    int found_first_f;
    float x;
    float y;
    float z;
    float w;
    float x2;
    float y2;
    float z2;
    float w2;
    float x3;
    float y3;
    float z3;
    float w3;
    float x4;
    float y4;
    float z4;
    float w4;
    float xt;                                   // never read
    float yt;                                   // never read
    float zt;                                   // never read
    float nx;
    float ny;
    float nz;
    MESkinnedVertex_Short *in_p;
    float tex_S;
    float tex_T;
    int strip_length;
    int start_strip_index;
    int next_strip_len;
    int packet_len;
    int best_normal;                            // never read
    bool bStripStart;
    int count;                          // never read

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);

    sceVif1PkRet(&vif_pkt, 0);

    count = skin_data_p->iVertexCount;
    in_p = (MESkinnedVertex_Short *) dummy.GetVertex(skin_data_p, &bStripStart, false);

    do
    {
        found_first_f = 0;
        sub_count = 0;
        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                x = x2 = x3 = x4 = y = y2 = y3 = y4 = z = z2 = z3 = z4 = w = w2 = w3 = w4 = 0.0f;

                x = in_p->offset[0].x;
                y = in_p->offset[0].y;
                z = in_p->offset[0].z;
                w = in_p->weight[0] / 4096.0f;
                x2 = in_p->offset[1].x;
                y2 = in_p->offset[1].y;
                z2 = in_p->offset[1].z;
                w2 = in_p->weight[1] / 4096.0f;
                x3 = in_p->offset[2].x;
                y3 = in_p->offset[2].y;
                z3 = in_p->offset[2].z;
                w3 = in_p->weight[2] / 4096.0f;
                x4 = in_p->offset[3].x;
                y4 = in_p->offset[3].y;
                z4 = in_p->offset[3].z;
                w4 = in_p->weight[3] / 4096.0f;

                if (in_p->boneID[0] == 0xFF)
                {
                    int part1;
                    int part2;
                    int part3;
                    int part4;

                    part1 = skin_data_p->iBoneID[0];
                    part2 = skin_data_p->iBoneID[1];
                    part3 = skin_data_p->iBoneID[2];
                    part4 = skin_data_p->iBoneID[3];

                    if (in_p->boneID[1] != 0xFF)
                    {
                        x = x2 + (hier_p[part2].abs_bone[0] - hier_p[part1].abs_bone[0]);
                        y = y2 + (hier_p[part2].abs_bone[1] - hier_p[part1].abs_bone[1]);
                        z = z2 + (hier_p[part2].abs_bone[2] - hier_p[part1].abs_bone[2]);
                    }
                    else if (in_p->boneID[2] != 0xFF)
                    {
                        x = x3 + (hier_p[part3].abs_bone[0] - hier_p[part1].abs_bone[0]);
                        y = y3 + (hier_p[part3].abs_bone[1] - hier_p[part1].abs_bone[1]);
                        z = z3 + (hier_p[part3].abs_bone[2] - hier_p[part1].abs_bone[2]);
                    }
                    else if (in_p->boneID[3] != 0xFF)
                    {
                        x = x4 + (hier_p[part4].abs_bone[0] - hier_p[part1].abs_bone[0]);
                        y = y4 + (hier_p[part4].abs_bone[1] - hier_p[part1].abs_bone[1]);
                        z = z4 + (hier_p[part4].abs_bone[2] - hier_p[part1].abs_bone[2]);
                    }

                    xt = (short) (in_p->pos.x / 16) + hier_p->abs_bone[0];
                    yt = (short) (in_p->pos.y / 16) + hier_p->abs_bone[1];
                    zt = (short) (in_p->pos.z / 16) + hier_p->abs_bone[2];

                    xt -= hier_p[part1].abs_bone[0];
                    yt -= hier_p[part1].abs_bone[1];
                    zt -= hier_p[part1].abs_bone[2];
                }

                set_bounds(bounds_p, x, y, z);

                best_normal = 0;
                if (w >= w2 && w >= w3)
                {
                    best_normal = 0;
                }
                else if (w2 >= w && w2 >= w3)
                {
                    best_normal = 1;
                }
                else if (w3 >= w && w3 >= w2)
                {
                    best_normal = 2;
                }
                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);

                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                tex_S = in_p->S / 4096.0f;
                tex_T = in_p->T / 4096.0f;

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                nx = in_p->norm.x / 4096.0f;
                ny = in_p->norm.y / 4096.0f;
                nz = in_p->norm.z / 4096.0f;

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w);

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w2);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w3);

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w4);

                i++;
                in_p++;
                sub_count++;
                packet_len++;
                strip_length++;
                count--;
                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && sub_count < 48 && !bStripStart);

            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            // the same once more, as a test
            int next_strip_len2 = 0;    // never read
            in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);

            do
            {
                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
                next_strip_len2++;
            }
            while (in_p && !bStripStart);
            dummy.SetVertexStripIndex(start_strip_index);

            in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);

            if (next_strip_len + packet_len >= 48)
            {
                break;
            }
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 48, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAlign(&vif_pkt, 1, 1);
            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);
    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
Make1BoneVifFromIntermediate2

Makes the packets for a mesh that hangs on one bone: two quadwords for each vertex, up to 96 vertices in a packet. Red and pink vertices belong to
a cloak: gCloakLoad notes them with their place in the packet, so that Update_Cloak can move them. Returns the size in bytes
================
*/
int Make1BoneVifFromIntermediate2(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p,
        int stripped_f, MODEL_HIERARCHY_TYPE *hier_p)
{
    int sub_count;
    int found_first_f;
    float x;
    float y;
    float z;
    float w;    // never read
    float nx;
    float ny;
    float nz;
    int packet_len;
    int count;                          // never read
    float tex_S;
    float tex_T;
    MESkinnedVertex *in_p;
    int start_strip_index;
    bool bStripStart;
    int next_strip_len;
    int strip_length;

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);
    sceVif1PkRet(&vif_pkt, 0);

    count = skin_data_p->iVertexCount;
    in_p = (MESkinnedVertex *) dummy.GetVertex(skin_data_p, &bStripStart, false);

    do
    {
        found_first_f = 0;
        sub_count = 0;

        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                x = in_p->offset[0].x;
                y = in_p->offset[0].y;
                z = in_p->offset[0].z;
                w = in_p->weight[0];

                set_bounds(bounds_p, x, y, z);

                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);
                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                tex_S = in_p->S;
                tex_T = in_p->T;

                nx = in_p->norm.x;
                ny = in_p->norm.y;
                nz = in_p->norm.z;

                if (gBodge_Magneto_f == 0 && ((in_p->col.r == 255 && in_p->col.g == 0 && in_p->col.b == 255)
                            || (in_p->col.r == 255 && in_p->col.g == 0 && in_p->col.b == 0)))
                {
                    // a vertex of the cloak
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].dest_p = (ps2Skin_type *) vif_pkt.pCurrent;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[0] = x;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[1] = y;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[2] = z;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[3] = 1.0f;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].bone = skin_data_p->iBoneID[0];

                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].nz = nz;

                    gCloakLoad.cloak_vert_num++;

                    if (y > cloak_vert_highest_y)
                    {
                        cloak_vert_highest_y = y;
                    }
                    if (y < cloak_vert_lowest_y)
                    {
                        cloak_vert_lowest_y = y;
                    }
                    if (fabsf(x) > cloak_vert_widest)
                    {
                        cloak_vert_widest = fabsf(x);
                    }
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);

                packet_len++;
                count--;
                sub_count++;
                strip_length++;

                in_p = (MESkinnedVertex *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && sub_count < 96 && !bStripStart);

            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MESkinnedVertex *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            // BUG: in_p is behind the next strip already, not at its beginning as in MakeSkinnedVifFromIntermediate2. When that was the last strip,
            // in_p is NULL, and the strip gets lost
            if (next_strip_len + packet_len >= 96)
            {
                break;
            }

            in_p = (MESkinnedVertex *) dummy.GetVertex(&bStripStart, false);
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 32, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);
    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
Make1BoneVifFromIntermediate_short

The same for the vertices with small numbers. Red with less than full green marks the cloak
================
*/
int Make1BoneVifFromIntermediate_short(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p,
        int stripped_f, MODEL_HIERARCHY_TYPE *hier_p)
{
    int sub_count;
    int found_first_f;
    float x;
    float y;
    float z;
    float w;    // never read
    float nx;
    float ny;
    float nz;
    int strip_length;
    int count;                          // never read
    float tex_S;
    float tex_T;
    MESkinnedVertex_Short *in_p;
    bool bStripStart;
    int packet_len;
    int start_strip_index;
    int next_strip_len;

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);
    sceVif1PkRet(&vif_pkt, 0);

    count = skin_data_p->iVertexCount;
    in_p = (MESkinnedVertex_Short *) dummy.GetVertex(skin_data_p, &bStripStart, false);

    do
    {
        found_first_f = 0;
        sub_count = 0;

        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                x = in_p->offset[0].x;
                y = in_p->offset[0].y;
                z = in_p->offset[0].z;
                w = in_p->weight[0];

                set_bounds(bounds_p, x, y, z);

                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);
                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                tex_S = in_p->S / 4096.0f;
                tex_T = in_p->T / 4096.0f;

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                nx = in_p->norm.x / 4096.0f;
                ny = in_p->norm.y / 4096.0f;
                nz = in_p->norm.z / 4096.0f;

                if (in_p->col.r == 255 && in_p->col.g < 255)
                {
                    // a vertex of the cloak
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].dest_p = (ps2Skin_type *) vif_pkt.pCurrent;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[0] = x;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[1] = y;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[2] = z;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[3] = 1.0f;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].bone = skin_data_p->iBoneID[0];
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].nz = nz;

                    gCloakLoad.cloak_vert_num++;

                    if (y > cloak_vert_highest_y)
                    {
                        cloak_vert_highest_y = y;
                    }
                    if (y < cloak_vert_lowest_y)
                    {
                        cloak_vert_lowest_y = y;
                    }
                    if (fabsf(x) > cloak_vert_widest)
                    {
                        cloak_vert_widest = fabsf(x);
                    }
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);

                packet_len++;
                count--;
                sub_count++;
                strip_length++;

                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && sub_count < 96 && !bStripStart);

            break;

            // never reached: every strip gets a packet of its own now. It has the mistake of Make1BoneVifFromIntermediate2, that a strip can get lost
            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            if (next_strip_len + packet_len >= 96)
            {
                break;
            }

            in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 32, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);
    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
Make1BoneFromMany_short

Adds a mesh that hangs on several bones to vif_pkt as if it hung on from_bone and second_bone alone, in the pose that the model has now. So hands
and head become one stiff part
================
*/
void Make1BoneFromMany_short(MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, MODEL_HIERARCHY_TYPE *hier_p, int from_bone,
        int second_bone)
{
    int found_first_f;
    float weight;    // our name: how far the bones pull that aren't the second one
    float second_weight;    // our name
    float x;
    float y;
    float z;
    float w;
    float x2;
    float y2;
    float z2;
    float w2;
    float x3;
    float y3;
    float z3;
    float w3;
    float x4;
    float y4;
    float z4;
    float w4;
    float nx;
    float ny;
    float nz;
    int strip_length;
    int count;                          // never read
    float tex_S;
    float tex_T;
    MESkinnedVertex_Short *in_p;
    bool bStripStart;
    int packet_len;
    int start_strip_index;
    int next_strip_len;
    float inv_matrix[4][4];
    pxVec4f vec;
    pxVec4f total_vec;

    pxMath_InverseMatrix(inv_matrix, hier_p[from_bone].world_rotation);

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkCnt(&vif_pkt, 0);

    count = skin_data_p->iVertexCount;
    in_p = (MESkinnedVertex_Short *) dummy.GetVertex(skin_data_p, &bStripStart, false);

    do
    {
        found_first_f = 0;
        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);
                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                x = in_p->offset[0].x;
                y = in_p->offset[0].y;
                z = in_p->offset[0].z;
                w = in_p->weight[0] / 4096.0f;
                x2 = in_p->offset[1].x;
                y2 = in_p->offset[1].y;
                z2 = in_p->offset[1].z;
                w2 = in_p->weight[1] / 4096.0f;
                x3 = in_p->offset[2].x;
                y3 = in_p->offset[2].y;
                z3 = in_p->offset[2].z;
                w3 = in_p->weight[2] / 4096.0f;
                x4 = in_p->offset[3].x;
                y4 = in_p->offset[3].y;
                z4 = in_p->offset[3].z;
                w4 = in_p->weight[3] / 4096.0f;

                // where the bones move it to, each as far as it pulls. The second bone's part isn't put in: the vector unit adds it when it draws
                second_weight = 0.0f;
                pxMath_SetFVector(total_vec, 0.0f, 0.0f, 0.0f, 0.0f);
                weight = 0.0f;

                if (in_p->boneID[0] != 0xFF)
                {
                    if (in_p->boneID[0] == second_bone)
                    {
                        second_weight += w;
                    }
                    else
                    {
                        pxMath_SetFVector(vec, x, y, z, 1.0f);

                        pxMath_ApplyMatrix(vec, hier_p[in_p->boneID[0]].world_rotation, vec);

                        pxMath_ScaleVector(vec, vec, w);

                        pxMath_AddVector(total_vec, total_vec, vec);

                        weight += w;
                    }
                }

                if (in_p->boneID[1] != 0xFF)
                {
                    if (in_p->boneID[1] == second_bone)
                    {
                        second_weight = w2;
                    }
                    else
                    {
                        pxMath_SetFVector(vec, x2, y2, z2, 1.0f);

                        pxMath_ApplyMatrix(vec, hier_p[in_p->boneID[1]].world_rotation, vec);

                        pxMath_ScaleVector(vec, vec, w2);

                        pxMath_AddVector(total_vec, total_vec, vec);

                        weight += w2;
                    }
                }

                if (in_p->boneID[2] != 0xFF)
                {
                    if (in_p->boneID[2] == second_bone)
                    {
                        second_weight = w3;
                    }
                    else
                    {
                        pxMath_SetFVector(vec, x3, y3, z3, 1.0f);

                        pxMath_ApplyMatrix(vec, hier_p[in_p->boneID[2]].world_rotation, vec);

                        pxMath_ScaleVector(vec, vec, w3);

                        pxMath_AddVector(total_vec, total_vec, vec);

                        weight += w3;
                    }
                }

                if (in_p->boneID[3] != 0xFF)
                {
                    if (in_p->boneID[3] == second_bone)
                    {
                        second_weight = w4;
                    }
                    else
                    {
                        pxMath_SetFVector(vec, x4, y4, z4, 1.0f);

                        pxMath_ApplyMatrix(vec, hier_p[in_p->boneID[3]].world_rotation, vec);

                        pxMath_ScaleVector(vec, vec, w4);

                        pxMath_AddVector(total_vec, total_vec, vec);

                        weight += w4;
                    }
                }

                // as seen from the one bone
                total_vec[3] = 1.0f;
                pxMath_ApplyMatrix(vec, inv_matrix, total_vec);

                x = vec[0];
                y = vec[1];
                z = vec[2];
                w = weight;
                w2 = second_weight;
                w3 = 0.0f;
                w4 = 0.0f;

                set_bounds(bounds_p, x, y, z);

                tex_S = in_p->S / 4096.0f;
                tex_T = in_p->T / 4096.0f;

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                nx = in_p->norm.x / 4096.0f;
                ny = in_p->norm.y / 4096.0f;
                nz = in_p->norm.z / 4096.0f;

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w);

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w2);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w3);

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w4);

                packet_len++;
                count--;
                strip_length++;

                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && !bStripStart);

            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            // BUG: the same as in Make1BoneVifFromIntermediate2
            if (next_strip_len + packet_len >= 48)
            {
                break;
            }

            in_p = (MESkinnedVertex_Short *) dummy.GetVertex(&bStripStart, false);
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 48, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);
}

/*
================
Make1TriVifFromIntermediate2

The same as Make1BoneVifFromIntermediate2 for a mesh without a skeleton, a weapon for example. bone is the number that it has in the hierarchy.
stripped_f is what the file says for the whole model; the first vertex knows better
================
*/
int Make1TriVifFromIntermediate2(unsigned int *out_p, MEChunkTriMeshData *tri_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, int bone)
{
    int sub_count;
    int found_first_f;
    float x;
    float y;
    float z;
    float nx;
    float ny;
    float nz;
    int packet_len;
    int count;                          // never read
    float tex_S;
    float tex_T;
    MELitVertex *in_p;
    int start_strip_index;
    bool bStripStart;
    int next_strip_len;
    int strip_length;

    in_p = (MELitVertex *) dummy.GetVertex(tri_data_p, &bStripStart, false);
    stripped_f = bStripStart;

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;

    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);
    sceVif1PkRet(&vif_pkt, 0);

    count = tri_data_p->iVertexCount;

    do
    {
        found_first_f = 0;
        sub_count = 0;

        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                x = in_p->pos.x;
                y = in_p->pos.y;
                z = in_p->pos.z;

                set_bounds(bounds_p, x, y, z);

                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);
                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                tex_S = in_p->S;
                tex_T = in_p->T;

                nx = in_p->norm.x;
                ny = in_p->norm.y;
                nz = in_p->norm.z;

                if (in_p->col.r == 255 && in_p->col.g < 255)
                {
                    // a vertex of the cloak
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].dest_p = (ps2Skin_type *) vif_pkt.pCurrent;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[0] = x;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[1] = y;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[2] = z;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[3] = 1.0f;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].bone = bone;

                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].nz = nz;

                    gCloakLoad.cloak_vert_num++;

                    if (y > cloak_vert_highest_y)
                    {
                        cloak_vert_highest_y = y;
                    }
                    if (y < cloak_vert_lowest_y)
                    {
                        cloak_vert_lowest_y = y;
                    }
                    if (fabsf(x) > cloak_vert_widest)
                    {
                        cloak_vert_widest = fabsf(x);
                    }
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);

                packet_len++;
                count--;
                sub_count++;
                strip_length++;

                in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && sub_count < 96 && !bStripStart);

            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            // BUG: the same as in Make1BoneVifFromIntermediate2
            if (next_strip_len + packet_len >= 96)
            {
                break;
            }

            in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 32, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);
    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
Make1TriVifFromIntermediate2_Short

The same for the vertices with small numbers
================
*/
int Make1TriVifFromIntermediate2_Short(unsigned int *out_p, MEChunkTriMeshData *tri_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, int bone)
{
    int sub_count;
    int found_first_f;
    float x;
    float y;
    float z;
    float nx;
    float ny;
    float nz;
    int strip_length;
    int count;                          // never read
    float tex_S;
    float tex_T;
    MELitVertex_Short *in_p;
    bool bStripStart;
    int packet_len;
    int start_strip_index;
    int next_strip_len;

    in_p = (MELitVertex_Short *) dummy.GetVertex(tri_data_p, &bStripStart, false);

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    if (stripped_f)
    {
        MainGifTag.strct.PRIM = 0x1C;           // strips, smooth, with a texture
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1B;           // the same as single triangles
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);
    sceVif1PkRet(&vif_pkt, 0);

    count = tri_data_p->iVertexCount;

    do
    {
        found_first_f = 0;
        sub_count = 0;

        packet_len = 0;

        do
        {
            strip_length = 0;

            do
            {
                x = in_p->pos.x;
                y = in_p->pos.y;
                z = in_p->pos.z;

                set_bounds(bounds_p, x, y, z);

                if (found_first_f == 0)
                {
                    found_first_f = 1;

                    if (gHighlights)
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 3);
                    }
                    else
                    {
                        Set_Texture_Info(gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID), 0);
                    }

                    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);

                    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
                    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);
                    conv.my128 = MainGifTag.l128;
                    conv.my32[0] &= 0x8000;

                    MyOpenGifTag(&vif_pkt, conv.my128);
                }

                if (in_p->col.r == 255 && in_p->col.g < 255)
                {
                    // a vertex of the cloak
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].dest_p = (ps2Skin_type *) vif_pkt.pCurrent;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[0] = x;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[1] = y;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[2] = z;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].pos[3] = 1.0f;
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].bone = bone;
                    // BUG: nz still has the value of the vertex before, or none
                    gCloakLoad.cloak_verts[gCloakLoad.cloak_vert_num].nz = nz;

                    gCloakLoad.cloak_vert_num++;

                    if (y > cloak_vert_highest_y)
                    {
                        cloak_vert_highest_y = y;
                    }
                    if (y < cloak_vert_lowest_y)
                    {
                        cloak_vert_lowest_y = y;
                    }
                    if (fabsf(x) > cloak_vert_widest)
                    {
                        cloak_vert_widest = fabsf(x);
                    }
                }

                tex_S = in_p->S / 4096.0f;
                tex_T = in_p->T / 4096.0f;

                nx = in_p->norm.x / 4096.0f;
                ny = in_p->norm.y / 4096.0f;
                nz = in_p->norm.z / 4096.0f;

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nz);

                // the lowest bit says: no triangle for this vertex
                *(int *) &tex_S &= ~1u;
                if (strip_length < 2)
                {
                    *(int *) &tex_S |= 1;
                }

                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_S);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &tex_T);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &nx);
                sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &ny);

                packet_len++;
                count--;
                sub_count++;
                strip_length++;

                in_p = (MELitVertex_Short *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && sub_count < 96 && !bStripStart);

            if (!in_p || stripped_f == 0)
            {
                break;
            }

            // does the next strip fit in, too? Count its vertices and go back to its beginning
            start_strip_index = dummy.GetVertexStripIndex() - 1;

            next_strip_len = 0;

            do
            {
                in_p = (MELitVertex_Short *) dummy.GetVertex(&bStripStart, false);
                next_strip_len++;
            }
            while (in_p && !bStripStart);

            dummy.SetVertexStripIndex(start_strip_index);

            // BUG: the same as in Make1BoneVifFromIntermediate2
            if (next_strip_len + packet_len >= 96)
            {
                break;
            }

            in_p = (MELitVertex_Short *) dummy.GetVertex(&bStripStart, false);
        }
        while (1);

        if (found_first_f)
        {
            MyCloseGifTagTest(&vif_pkt, packet_len, 32, stripped_f);

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));
        }
    }
    while (in_p);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);
    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
MakeStripHeader

Puts the registers for the texture of a vertex in front of a strip
================
*/
void MakeStripHeader(MODEL_SECTION_TYPE *section_p, MELitVertex *in_p)
{
    long miptbl;                        // never read
    int kk;

    for (kk = 0; kk < section_p->num_textures; kk++)
    {
        if (section_p->texture_info_p[kk].texture == gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID))
        {
            Set_Texture_Upload_Info(section_p->texture_info_p[kk].tex0, section_p->texture_info_p[kk].miptbl, 0, 0, 0, 0);
            miptbl = section_p->texture_info_p[kk].miptbl;
            break;
        }
    }

    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);

    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
    sceVif1PkAddUpkData128(&vif_pkt, Tex_01.l128);

    sceVif1PkAddUpkData128(&vif_pkt, Mip_01.l128);

    conv.my128 = MainGifTag.l128;
    conv.my32[0] &= 0x8000;
    MyOpenGifTag(&vif_pkt, conv.my128);

    sceVif1PkCloseUpkCode(&vif_pkt);
}

/*
================
MakeLightVolumeVifFromIntermediate

Makes the packets for a volume of light: triangles without a texture, each packet with two GIF tags, one for the first drawing context and one for
the second. Returns the size in bytes
================
*/
int MakeLightVolumeVifFromIntermediate(MODEL_SECTION_TYPE *section_p, unsigned int *out_p,
        MEChunkLightVolumeData *Model_Data_p, int *vertex_count, int *poly_count, BOUNDS_TYPE *bounds_p)
{
    int sub_count;
    int i;
    int j;                                      // unused
    int k;                                      // unused
    int found_first_f;
    int col_count;    // never read
    unsigned int *pass1GifTag;                  // unused
    float x;
    float y;
    float z;
    float w;
    MEPosVertex *in_p;
    bool bStripStart;
    int VifSlot;                                // never read
    int count = *vertex_count;
    unsigned int *context1giftag;

    init_bounds(bounds_p);

    MainGifTag.strct.NREG = 1;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    MainGifTag.strct.PRIM = 0x243;              // triangles, blended, second context

    MainGifTag.strct.REGS0 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
    sceVif1PkReset(&vif_pkt);

    sceVif1PkRet(&vif_pkt, 0);

    in_p = (MEPosVertex *) dummy.GetVertex(Model_Data_p, &bStripStart, false);
    VifSlot = 0;

    do
    {
        if (count >= 127)
        {
            sub_count = 126;
        }
        else
        {
            sub_count = count;
        }

        found_first_f = 0;
        i = 0;

        col_count = count;

        while (i < sub_count && in_p)
        {
            if (found_first_f == 0)
            {
                found_first_f = 1;

                sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);

                conv.my128 = MainGifTag.l128;

                context1giftag = vif_pkt.pCurrent;
                sceVif1PkAddUpkData128(&vif_pkt, 0);    // room for the first tag

                MyOpenGifTag(&vif_pkt, conv.my128);
            }

            x = in_p->pos.x;
            y = in_p->pos.y;
            z = in_p->pos.z;
            w = 1.0f;

            set_bounds(bounds_p, x, y, z);

            sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &x);
            sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &y);
            sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &z);
            sceVif1PkAddUpkData32(&vif_pkt, *(unsigned int *) &w);

            i++;

            count--;
            if (count > 0)
            {
                in_p = (MEPosVertex *) dummy.GetVertex(&bStripStart, false);
            }
        }

        if (found_first_f)
        {
            MyCloseGifTag(&vif_pkt, 16);

            memcpy(context1giftag, vif_pkt.pGifTag, 16);

            context1giftag[1] &= ~0x1000000;    // the first context

            sceVif1PkCloseUpkCode(&vif_pkt);

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));

            VifSlot = VifSlot == 0;
        }
    }
    while (count);

    *poly_count = *vertex_count / 3;

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);

    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
MakeStripVifFromIntermediate

Makes the packets for a section of the arena. Places are whole numbers, with the colour of each vertex in a block of its own behind them; the
brightness is halved and raised a little. For each texture of the section the vertices are read again from the beginning. Returns the size in
bytes
================
*/
int MakeStripVifFromIntermediate(MODEL_SECTION_TYPE *section_p, unsigned int *out_p, MEChunkTriMeshData *Model_Data_p,
        int *vertex_count, int *poly_count, BOUNDS_TYPE *bounds_p)
{
    MELitVertex *in_p;
    MELitVertex *start_strip_input_p;    // never read
    int sub_count;                              // unused
    int tex;
    int old_matID;
    float x;
    float y;
    float z;
    int strip;                          // never read
    float tex_S;
    float tex_T;
    int Cr;
    int Cg;
    int Cb;
    int Ca;
    int iCrCgCbCa;
    int packet_len;
    bool bStripStart;
    int num_col_out;
    int strip_len;
    int start_packet_index;
    int start_strip_index;
    int next_strip_len;
    int tex_changes;                    // never read
    int odd_even_strip_f;
    unsigned int *start_strip_output_p;    // never read
    int ix;
    int iy;
    int iz;
    int iS;
    int iT;
    int iCrCg;                                  // unused
    int iCbx;                                   // unused
    int iST;
    int iyz;    // never read
    int ixy;
    int iQ;

    init_bounds(bounds_p);

    *vertex_count = 0;
    *poly_count = 0;
    odd_even_strip_f = 0;
    tex_changes = 1;

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;

    if (section_p->fog)
    {
        MainGifTag.strct.PRIM = 0x3C;           // strips, smooth, with a texture and fog
    }
    else
    {
        MainGifTag.strct.PRIM = 0x1C;
    }

    if (gStrip_Display && gCont_Display != 2)
    {
        MainGifTag.strct.PRIM = 0x0C;           // without a texture
    }
    else if (gPoly_Display)
    {
        MainGifTag.strct.PRIM = 0x0A;           // lines
    }

    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    if (gCont_Display != 2)
    {
        sceVif1PkInit(&vif_pkt, (u_long128 *) out_p);
        sceVif1PkReset(&vif_pkt);

        sceVif1PkRet(&vif_pkt, 0);
    }

    strip = 0;

    for (tex = 0; tex < section_p->num_textures; tex++)
    {
        in_p = (MELitVertex *) dummy.GetVertex(Model_Data_p, &bStripStart, false);
        while (in_p && gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID) != section_p->texture_info_p[tex].texture)
        {
            in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
        }

        do
        {
            MakeStripHeader(section_p, in_p);

            start_strip_input_p = in_p;
            start_strip_output_p = vif_pkt.pCurrent;
            packet_len = 0;

            sceVif1PkOpenUpkCode(&vif_pkt, 0x8004, 0x6D, 4, 4);

            start_packet_index = dummy.GetVertexStripIndex() - 1;

            do
            {
                strip_len = 0;

                do
                {
                    x = in_p->pos.x;
                    y = in_p->pos.y;
                    z = in_p->pos.z;

                    x *= model_scale;
                    y *= model_scale;
                    z *= model_scale;

                    set_bounds(bounds_p, x, y, z);

                    tex_S = in_p->S;
                    tex_T = in_p->T;

                    if (tex_S > 1.01f || tex_S < 0.0f)
                    {
                        section_p->flags.tiledS = 1;
                    }
                    if (tex_T > 1.01f || tex_T < 0.0f)
                    {
                        section_p->flags.tiledT = 1;
                    }

                    // away from 0 by one, against gaps between the sections, guess
                    if (x < 0.0f)
                    {
                        x -= 1.0f;
                    }
                    else
                    {
                        x += 1.0f;
                    }
                    if (y < 0.0f)
                    {
                        y -= 1.0f;
                    }
                    else
                    {
                        y += 1.0f;
                    }
                    if (z < 0.0f)
                    {
                        z -= 1.0f;
                    }
                    else
                    {
                        z += 1.0f;
                    }

                    ix = (short) x;
                    iy = (short) y;
                    iz = (short) z;
                    iS = (int) (tex_S * 4096.0f);
                    iT = (int) (tex_T * 4096.0f);

                    iST = (iT << 16) + (iS & 0xFFFF);
                    iyz = (iz << 16) + (iy & 0xFFFF);

                    ixy = (iy << 16) + (ix & 0xFFFF);
                    iQ = 0x1000;

                    // the highest bit says: no triangle for this vertex
                    if (strip_len < 2)
                    {
                        iz = (iz & 0xFFFF) + (0xFFFF << 16);
                    }
                    else
                    {
                        iz = (iz & 0xFFFF) + (0x7FFF << 16);
                    }

                    sceVif1PkAddUpkData32(&vif_pkt, ixy);
                    sceVif1PkAddUpkData32(&vif_pkt, iz);

                    sceVif1PkAddUpkData32(&vif_pkt, iST);
                    sceVif1PkAddUpkData32(&vif_pkt, iQ);

                    strip_len++;
                    packet_len++;

                    if (strip_len >= 3)
                    {
                        (*poly_count)++;
                    }

                    (*vertex_count)++;

                    in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
                }
                while (in_p && !bStripStart);

                if (!in_p)
                {
                    break;
                }

                if (gModelLoad.start_texture_range + dummy.GetTextureIDFromMaterialID(in_p->matID) != section_p->texture_info_p[tex].texture)
                {
                    break;
                }

                // does the next strip fit in, too? Count its vertices and go back to its beginning
                start_strip_index = dummy.GetVertexStripIndex() - 1;

                next_strip_len = 0;

                do
                {
                    in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
                    next_strip_len++;
                }
                while (in_p && !bStripStart);

                if (next_strip_len + packet_len >= 80)
                {
                    break;
                }

                dummy.SetVertexStripIndex(start_strip_index);
                in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
            }
            while (1);

            sceVif1PkCloseUpkCode(&vif_pkt);
            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));

            sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_STMASK(0));
            sceVif1PkAddData(&vif_pkt, 0xFFFFFF00);

            sceVif1PkOpenUpkCode(&vif_pkt, odd_even_strip_f ? 225 : 725, 0x7E, 3, 1);

            // the same vertices once more, for their colours. There are two places for them, used in turns
            dummy.SetVertexStripIndex(start_packet_index);

            for (num_col_out = 0; num_col_out < packet_len; num_col_out++)
            {
                in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
                Cr = in_p->col.r;
                Cg = in_p->col.g;
                Cb = in_p->col.b;
                Ca = in_p->col.pad;

                // half as bright, and a little brighter than that where it isn't nearly black
                if (Cr > 8 || Cg > 8 || Cb > 8)
                {
                    Cr = (Cr >> 1) + 12;
                    Cg = (Cg >> 1) + 12;
                    Cb = (Cb >> 1) + 12;
                }
                else
                {
                    Cr = Cr >> 1;
                    Cg = Cg >> 1;
                    Cb = Cb >> 1;
                }

                iCrCgCbCa = (Ca << 24) + (Cb << 16) + (Cg << 8) + Cr;

                sceVif1PkAddUpkData32(&vif_pkt, iCrCgCbCa);

                if (num_col_out == 80)
                {
                    sceVif1PkCloseUpkCode(&vif_pkt);
                    sceVif1PkOpenUpkCode(&vif_pkt, 0x81B9, 0x7E, 1, 3);
                }
            }

            do
            {
                in_p = (MELitVertex *) dummy.GetVertex(&bStripStart, false);
            }
            while (in_p && gModelLoad.start_texture_range
                    + dummy.GetTextureIDFromMaterialID(in_p->matID) != section_p->texture_info_p[tex].texture);

            if (in_p)
            {
                if (dummy.GetTextureIDFromMaterialID(in_p->matID) != old_matID)
                {
                    tex_changes++;
                    old_matID = dummy.GetTextureIDFromMaterialID(in_p->matID);
                }
            }

            MyCloseGifTagStripEasy(&vif_pkt, 32, packet_len);

            sceVif1PkCloseUpkCode(&vif_pkt);

            strip++;
            gShowStripcol++;
            odd_even_strip_f = 1 - odd_even_strip_f;
        }
        while (in_p);
    }

    if (gCont_Display != 1)
    {
        sceVif1PkTerminate(&vif_pkt);
    }

    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
func_001AE308

Adds a corner of a square of the grid to vif_pkt. x and z are the square's place, 500 to a side; no_triangle_f for the first two of a strip
================
*/
void func_001AE308(int x, int z, int corner, int no_triangle_f)
{
    float fx;
    float fz;
    int iz;
    int ixy;

    fx = x + corner / 2 * 500;
    fz = z + corner % 2 * 500;
    fx -= 250.0f;
    fz -= 250.0f;

    iz = (short) fz;

    ixy = (int) fx & 0xFFFF;                    // y is 0

    if (no_triangle_f)
    {
        iz = (iz & 0xFFFF) + (0xFFFF << 16);
    }
    else
    {
        iz = (iz & 0xFFFF) + (0x7FFF << 16);
    }

    sceVif1PkAddUpkData32(&vif_pkt, ixy);
    sceVif1PkAddUpkData32(&vif_pkt, iz);

    sceVif1PkAddUpkData32(&vif_pkt, 0);
    sceVif1PkAddUpkData32(&vif_pkt, 0x1000);
}

/*
================
func_001AE3E8

Makes the packet of a flat grid of squares, 3000 by 2500, that a character carries along. Returns its size
================
*/
int func_001AE3E8(char *output_p)
{
    int x;
    int z;
    int i;
    int num_vertices;
    int odd_even_strip_f;

    MainGifTag.strct.NREG = 3;
    MainGifTag.strct.EOP = 1;
    MainGifTag.strct.PRE = 1;
    MainGifTag.strct.PRIM = 0x0C;               // strips, smooth, without a texture
    MainGifTag.strct.PRIM |= 0x40;              // blended

    MainGifTag.strct.REGS0 = SCE_GS_ST;
    MainGifTag.strct.REGS1 = SCE_GS_RGBAQ;
    MainGifTag.strct.REGS2 = SCE_GS_XYZF2;

    sceVif1PkInit(&vif_pkt, (u_long128 *) output_p);
    sceVif1PkReset(&vif_pkt);
    sceVif1PkRet(&vif_pkt, 0);

    odd_even_strip_f = 0;
    num_vertices = 0;

    sceVif1PkInit(&vif_pkt, (u_long128 *) output_p);
    sceVif1PkReset(&vif_pkt);
    sceVif1PkRet(&vif_pkt, 0);

    Set_Texture_Upload_Info(0, 0, 0, 0, 0, 0);

    sceVif1PkOpenUpkCode(&vif_pkt, 0x8000, 0x6C, 4, 4);

    sceVif1PkAddUpkData128(&vif_pkt, TexGifTag.l128);
    sceVif1PkAddUpkData128(&vif_pkt, Mip_01.l128);
    sceVif1PkAddUpkData128(&vif_pkt, Mip_01.l128);

    conv.my128 = MainGifTag.l128;
    conv.my32[0] &= 0x8000;

    MyOpenGifTag(&vif_pkt, conv.my128);

    sceVif1PkCloseUpkCode(&vif_pkt);

    sceVif1PkOpenUpkCode(&vif_pkt, 0x8004, 0x6D, 4, 4);

    for (z = -1000; z <= 1000; z += 500)
    {
        for (x = -1500; x <= 1000; x += 500)
        {
            if (x == -1500)
            {
                func_001AE308(x, z, 0, 1);
                num_vertices++;
                func_001AE308(x, z, 1, 1);
                num_vertices++;
                func_001AE308(x, z, 2, 0);
                num_vertices++;
                func_001AE308(x, z, 3, 0);
                num_vertices++;
            }
            else
            {
                func_001AE308(x, z, 2, 0);
                num_vertices++;
                func_001AE308(x, z, 3, 0);
                num_vertices++;
            }
        }
    }

    sceVif1PkCloseUpkCode(&vif_pkt);
    sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_MSCNT(0));

    sceVif1PkAddCode(&vif_pkt, SCE_VIF1_SET_STMASK(0));
    sceVif1PkAddData(&vif_pkt, 0xFFFFFF00);

    sceVif1PkOpenUpkCode(&vif_pkt, odd_even_strip_f ? 225 : 725, 0x7E, 3, 1);

    for (i = 0; i < num_vertices; i++)
    {
        sceVif1PkAddUpkData32(&vif_pkt, 0x3C000000);

        if (i == 80)
        {
            sceVif1PkCloseUpkCode(&vif_pkt);
            sceVif1PkOpenUpkCode(&vif_pkt, odd_even_strip_f ? 225 : 725, 0x7E, 3, 1);
        }
    }

    MyCloseGifTagStripEasy(&vif_pkt, 32, num_vertices);

    sceVif1PkCloseUpkCode(&vif_pkt);

    gShowStripcol++;

    sceVif1PkTerminate(&vif_pkt);

    return sceVif1PkSize(&vif_pkt) * 16;
}

/*
================
tgtSetup_Hierarchy

Links the bones of a model with their parents, which links_to_frm_p has (-1: the model itself), and works out where each bone lies as seen from
its parent
================
*/
void tgtSetup_Hierarchy(MODEL_TYPE *model_p, int *links_to_frm_p)
{
    int part;
    int num_parts;
    MODEL_HIERARCHY_TYPE *parent_p;
    MODEL_HIERARCHY_TYPE *hier_p;

    pxMath_UnitMatrix(model_p->base_hierarchy.world_rotation);

    num_parts = model_p->nhier;

    hier_p = model_p->hier_p;
    for (part = 0; part < num_parts; part++, links_to_frm_p++, hier_p++)
    {
        if (*links_to_frm_p == -1)
        {
            pxMath_CopyVector(hier_p->original_bone, hier_p->original_abs_bone);
            hier_p->parent_p = &model_p->base_hierarchy;
        }
        else
        {
            parent_p = &model_p->hier_p[*links_to_frm_p];
            hier_p->parent_p = parent_p;

            pxMath_SubVector(hier_p->original_bone, hier_p->original_abs_bone, parent_p->original_abs_bone);
        }

        pxMath_CopyVector(hier_p->abs_bone, hier_p->original_abs_bone);
        pxMath_CopyVector(hier_p->bone, hier_p->original_bone);

        pxMath_CopyVector(hier_p->local_translation, hier_p->bone);
    }
}

/*
================
Process_Character_Data

Makes a character from the file in dummy. Bones come first, then one more for each mesh without a skeleton (weapons), and each gets its channel of
the animations by its name. Then the sections: one for each mesh, and three empty ones for Process_Character_FaceAndHands. Returns the end of the
packets, which begin at output_p. (input_p isn't used)
================
*/
char *Process_Character_Data(void *input_p, char *output_p)
{
    char **temp_p;                              // unused
    int i;
    int j;
    int output_size;
    int first_tri;
    int ind;
    int num_weap_parts;
    int num_anim_parts;
    int num_anim_parts2;                        // unused
    int num_skins;
    int num_bones;
    int num_tris;
    int num_physiques;
    int highest_part_found[3];
    int animation_order_variations;
    char **ascii_parts_list;
    MODEL_TYPE *model_p;
    MEChunkBoneData *bone_data_p;
    MEChunkSkinData *skin_data_p;
    MEChunkTriMeshData *tri_data_p;
    MODEL_HIERARCHY_TYPE *hier_p;
    MODEL_SECTION_TYPE *section_p;
    pxVec4f pos;
    pxVec4f rot;
    int ii;    // our name

    num_bones = dummy.m_iChunkTypeCount[ME_CHUNK_BONE];
    num_skins = dummy.m_iChunkTypeCount[ME_CHUNK_SKIN];
    num_tris = dummy.m_iChunkTypeCount[ME_CHUNK_TRI_MESH];

    num_physiques = dummy.m_iChunkTypeCount[ME_CHUNK_PHYSIQUE];
    num_bones /= num_physiques;                 // the file has all bones once for each of them

    model_p = &model_info[gNumberStandardModels];
    model_p->top_sections_p = &sections[model_load_info[gLoadGroup].section_ind];
    model_p->hier_p = &hierarchies[model_load_info[gLoadGroup].hier_ind];
    model_p->pmd_sub_top = &pmds[model_load_info[gLoadGroup].pmd_ind];
    model_p->ninstances = 0;

    model_p->nsections = num_skins + num_tris;
    model_p->nhier = num_bones + num_tris;

    model_p->top_sections_p[model_p->nsections++].render_type = RENDER_NONE;
    model_p->top_sections_p[model_p->nsections++].render_type = RENDER_NONE;
    model_p->top_sections_p[model_p->nsections++].render_type = RENDER_NONE;
    model_p->top_sections_p[model_p->nsections++].render_type = RENDER_NONE;
    model_p->top_sections_p[model_p->nsections++].render_type = RENDER_NONE;

    model_load_info[gLoadGroup].section_ind += model_p->nsections;
    model_load_info[gLoadGroup].hier_ind += model_p->nhier;
    model_load_info[gLoadGroup].pmd_ind += model_p->nhier;

    gCloakLoad.cloak_vert_num = 0;
    gCloakLoad.cloak_verts = model_p->cloak_verts = (cloak_vert_type *) MEMORY_ALLOC(gCurrentAllocType, MAX_CLOAK_VERTS * sizeof(cloak_vert_type),
            11240);
    memset(gCloakLoad.cloak_verts, 0, MAX_CLOAK_VERTS * sizeof(cloak_vert_type));

    model_p->model2_f = 1;

    output_p = Memory_CurrentBlock(gCurrentAllocType);

    hier_p = model_p->hier_p;
    bone_data_p = (MEChunkBoneData *) dummy.ChunkSearchFirst(ME_CHUNK_BONE, NULL);

    ind = 0;
    highest_part_found[0] = 0;
    highest_part_found[1] = 0;
    for (i = 0; i < num_bones; i++, hier_p++, ind++)
    {
        rot[0] = bone_data_p->rot.x;
        rot[1] = bone_data_p->rot.y;
        rot[2] = bone_data_p->rot.z;

        pxMath_RotMatrix(hier_p->local_rotation, g_matUnit, rot);

        pos[0] = bone_data_p->pos.x;
        pos[1] = bone_data_p->pos.y;
        pos[2] = bone_data_p->pos.z;

        pxMath_CopyVector(hier_p->original_abs_bone, pos);

        for (animation_order_variations = 0; animation_order_variations < 3; animation_order_variations++)
        {
            num_anim_parts = gModelLoad.current.animation_num_channels[animation_order_variations];
            ascii_parts_list = gModelLoad.current.animation_order_ascii_p[animation_order_variations];

            if (!ascii_parts_list)
            {
                use_animation_part[animation_order_variations][ind] = ind;
            }
            else
            {
                use_animation_part[animation_order_variations][ind] = -1;

                for (j = 0; j < num_anim_parts; j++)
                {
                    if (!strcasecmp(bone_data_p->name, ascii_parts_list[j]))
                    {
                        use_animation_part[animation_order_variations][ind] = j;
                        if (j > highest_part_found[animation_order_variations])
                        {
                            highest_part_found[animation_order_variations] = j;
                        }
                    }
                }
            }
        }

        links_to_from0[ind] = bone_data_p->iParentBoneID;

        bone_data_p = (MEChunkBoneData *) dummy.ChunkSearchNext();
    }

    tri_data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_TRI_MESH, NULL);
    first_tri = ind;

    for (i = 0; i < num_tris; i++, hier_p++, ind++)
    {
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;

        pxMath_RotMatrix(hier_p->local_rotation, g_matUnit, rot);

        pos[0] = tri_data_p->pos.x;
        pos[1] = tri_data_p->pos.y;
        pos[2] = tri_data_p->pos.z;

        pxMath_CopyVector(hier_p->original_abs_bone, pos);

        for (animation_order_variations = 0; animation_order_variations < 3; animation_order_variations++)
        {
            num_anim_parts = gModelLoad.current.animation_num_channels[animation_order_variations];
            ascii_parts_list = gModelLoad.current.animation_order_ascii_p[animation_order_variations];

            if (!ascii_parts_list)
            {
                use_animation_part[animation_order_variations][ind] = ind;
            }
            else
            {
                use_animation_part[animation_order_variations][ind] = -1;

                for (j = 0; j < num_anim_parts; j++)
                {
                    if (!strcasecmp(tri_data_p->name, ascii_parts_list[j]))
                    {
                        use_animation_part[animation_order_variations][ind] = j;
                        if (j > highest_part_found[animation_order_variations])
                        {
                            highest_part_found[animation_order_variations] = j;
                        }

                        break;
                    }
                }
            }
        }

        links_to_from0[ind] = tri_data_p->iParentBoneID;

        tri_data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
    }

    ind -= num_tris;

    highest_part_found[0]++;
    highest_part_found[1]++;

    tri_data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_TRI_MESH, NULL);

    num_weap_parts = gModelLoad.current.animation_num_weapons;
    ascii_parts_list = gModelLoad.current.animation_weapon_ascii_p;

    if (ascii_parts_list)
    {
        for (i = 0; i < num_tris; i++, hier_p++, ind++)
        {
            for (j = 0; j < num_weap_parts; j++)
            {
                if (!strcasecmp(tri_data_p->name, ascii_parts_list[j]))
                {
                    use_animation_part[0][ind] = highest_part_found[0]++;
                    use_animation_part[1][ind] = highest_part_found[1]++;
                    break;
                }
            }

            tri_data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
        }
    }

    for (animation_order_variations = 0; animation_order_variations < 3; animation_order_variations++)
    {
        Set_Animation_Usage(animation_order_variations, model_p, use_animation_part[animation_order_variations], model_p->nhier);
    }

    model_p->links_p = (int *) output_p;
    output_p += model_p->nhier * sizeof(int);
    memcpy(model_p->links_p, links_to_from0, model_p->nhier * sizeof(int));

    output_p += 16;
    output_p = (char *) ((int) output_p & ~15);

    tgtSetup_Hierarchy(model_p, links_to_from0);

    skin_data_p = (MEChunkSkinData *) dummy.ChunkSearchFirst(ME_CHUNK_SKIN, NULL);
    section_p = model_p->top_sections_p;
    for (i = 0; i < num_skins; i++, section_p++)
    {
        model_p->top_sections_p[i].data = (unsigned int *) output_p;
        model_p->top_sections_p[i].bone1 = skin_data_p->iBoneID[0];
        model_p->top_sections_p[i].bone2 = skin_data_p->iBoneID[1];
        model_p->top_sections_p[i].bone3 = skin_data_p->iBoneID[2];
        model_p->top_sections_p[i].bone4 = skin_data_p->iBoneID[3];
        model_p->top_sections_p[i].versions = 1;
        section_p->model_p = model_p;
        model_p->num_skins = num_skins;

        if (skin_data_p->iBoneID[1] == 0xFFFFFFFF && skin_data_p->iBoneID[2] == 0xFFFFFFFF && skin_data_p->iBoneID[3] == 0xFFFFFFFF)
        {
            if (skin_data_p->eVertexType == SKINNED_VERTEX_SHORT)
            {
                output_size = Make1BoneVifFromIntermediate_short((unsigned int *) output_p, skin_data_p,
                        &model_p->top_sections_p[i].bounds, dummy.m_pBH->bitFlgs.strippedBit, model_p->hier_p);
            }
            else
            {
                output_size = Make1BoneVifFromIntermediate2((unsigned int *) output_p, skin_data_p,
                        &model_p->top_sections_p[i].bounds, dummy.m_pBH->bitFlgs.strippedBit, model_p->hier_p);
            }

            model_p->top_sections_p[i].vertex_count = (unsigned int) output_size / 32;
        }
        else
        {
            if (skin_data_p->eVertexType == SKINNED_VERTEX_SHORT)
            {
                output_size = MakeSkinnedVifFromIntermediate_short((unsigned int *) output_p, skin_data_p,
                        &model_p->top_sections_p[i].bounds, dummy.m_pBH->bitFlgs.strippedBit, model_p->hier_p);
            }
            else
            {
                output_size = MakeSkinnedVifFromIntermediate2((unsigned int *) output_p, skin_data_p,
                        &model_p->top_sections_p[i].bounds, dummy.m_pBH->bitFlgs.strippedBit, model_p->hier_p);
            }

            model_p->top_sections_p[i].vertex_count = (unsigned int) output_size / 48;
        }

        if (section_p->bone2 == -1 && section_p->bone3 == -1)
        {
            section_p->render_type = RENDER_SKIN1;
        }
        else if (section_p->bone3 == -1)
        {
            section_p->render_type = RENDER_SKIN2;
        }
        else if (section_p->bone4 == -1)
        {
            section_p->render_type = RENDER_SKIN3;
        }
        else
        {
            section_p->render_type = RENDER_SKIN4;
        }

        output_p += output_size;

        skin_data_p = (MEChunkSkinData *) dummy.ChunkSearchNext();
    }

    tri_data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_TRI_MESH, NULL);
    while (tri_data_p)
    {
        section_p->data = (unsigned int *) output_p;
        section_p->versions = 1;

        if (tri_data_p->eVertexType == LIT_VERTEX_SHORT)
        {
            output_size = Make1TriVifFromIntermediate2_Short((unsigned int *) output_p, tri_data_p, &section_p->bounds,
                    dummy.m_pBH->bitFlgs.strippedBit, first_tri);
        }
        else
        {
            output_size = Make1TriVifFromIntermediate2((unsigned int *) output_p, tri_data_p, &section_p->bounds,
                    dummy.m_pBH->bitFlgs.strippedBit, first_tri);
        }

        section_p->render_type = RENDER_SKIN1;

        section_p->vertex_count = (unsigned int) output_size / 32;

        section_p->bone1 = first_tri;

        output_p += output_size;

        tri_data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
        section_p++;
        first_tri++;
    }

    choose_cloak_vert_parent(model_p);

    model_p->cloak_vert_num = gCloakLoad.cloak_vert_num;

    // the bones of the hair
    model_p->hair_bones_p = (int *) output_p;
    model_p->num_hair_bones = gModelLoad.current.elements[5].num_parts;
    output_p += model_p->num_hair_bones * sizeof(int);

    for (ii = 0; ii < gModelLoad.current.elements[5].num_parts; ii++)
    {
        model_p->hair_bones_p[ii] = reverse_lookup(model_p->animation_usage_p[0], gModelLoad.current.elements[5].parts[ii]);
    }

    output_p += 16;
    output_p = (char *) ((int) output_p & ~15);

    model_p->grid_p = output_p;
    output_p += func_001AE3E8(output_p);

    return output_p;
}

/*
================
tgtSet_Position_Parts

Puts one group of a character's parts into the pose that a frame of a special animation has, and leaves all the others as they are. part_group:
see tgtSet_Elements
================
*/
void tgtSet_Position_Parts(tgt_Object_Type *object_p, int part_group, int frame)
{
    int ii;
    int jj;
    int flip_f;
    int found_f;
    OBJECT_ANIMATION_INFO_STRUCT animation_info;
    int *parts;                                 // unused
    MODEL_TYPE *model_p = &model_info[object_p->object_number];
    int *parts_to_animate;
    int check_part;
    int animation_usage_temp[150];

    memcpy(animation_usage_temp, model_p->animation_usage_p[0], sizeof(animation_usage_temp));
    memcpy(&animation_info, &object_p->animation_info, sizeof(animation_info));
    flip_f = object_p->flipped_f;

    parts_to_animate = gModelLoad.current.elements[part_group].parts;

    for (ii = 0; ii < model_p->nhier; ii++)
    {
        found_f = 0;
        check_part = model_p->animation_usage_p[0][ii];
        for (jj = 0; jj < gModelLoad.current.elements[part_group].num_parts; jj++)
        {
            if (check_part == parts_to_animate[jj])
            {
                found_f = 1;
                break;
            }
        }

        if (found_f == 0)
        {
            tgtLock_Sub_Object(object_p, ii);
        }
    }

    object_p->animation_info.tween_f = 0;
    // animation 1 has the poses of the hands, 2 those of the head
    if (part_group < 2)
    {
        object_p->animation_info.current_animation = 1;
    }
    else
    {
        object_p->animation_info.current_animation = 2;
    }

    object_p->animation_info.frame = frame;

    object_p->animation_info.animate_f = 2;
    tgtAnimate_Object(object_p);

    memcpy(model_p->animation_usage_p[0], animation_usage_temp, sizeof(model_p->animation_usage_p[0]));
    memcpy(&object_p->animation_info, &animation_info, sizeof(object_p->animation_info));
    object_p->flipped_f = flip_f;
}

/*
================
tgtSet_Default_Postion_Animation

The pose in which Process_Character_FaceAndHands makes hands and head stiff
================
*/
void tgtSet_Default_Postion_Animation(int anim)
{
    gModelLoad.current.default_postion_anim = anim;
}

/*
================
tgtSet_Elements

Names a group of parts of the body for the model that is loaded next: 0 left hand, 1 right hand, 2 head, 3 mouth, 4 eyes, 5 hair
(set_Animation_Info). final_part is the bone that stands for the whole group
================
*/
void tgtSet_Elements(int index, int part, int *part_list, int num_elements)
{
    gModelLoad.current.elements[index].final_part = part;
    gModelLoad.current.elements[index].parts = part_list;
    gModelLoad.current.elements[index].num_parts = num_elements;
}

/*
================
reverse_lookup

Which bone the channel part of the animations moves. list has minus 2 minus the channel for a bone that is locked
================
*/
int reverse_lookup(int *list, int part)
{
    int kk;
    int ind;

    for (kk = 0; kk < 150; kk++)
    {
        ind = list[kk];
        if (ind < -1)
        {
            ind = -2 - ind;
        }
        if (ind == part)
        {
            return kk;
        }
    }

    return 1000000;     // not found
}

/*
================
Freeze_Parts_To_Single_Parts

Puts all sections that hang on the given parts, and on no others, together into the section jointo_section. That one hangs on two bones only: the
part relative_to_bone_in and the first of the given parts. It is drawn when model2_f has the bit version. The sections that it stands for are
drawn when model2_f has the same bit 16 places higher. Returns the end of the packets
================
*/
char *Freeze_Parts_To_Single_Parts(char *output_p, MODEL_TYPE *model_p, int *replace_parts_p, int num_replaced_parts,
        int relative_to_bone_in, int jointo_section, int version)
{
    int i;
    int jj;
    int kk;    // our name
    int output_size;                            // never read
    BOUNDS_TYPE tBounds;
    int num_skins;
    MEChunkSkinData *skin_data_p;
    int match_section;
    MODEL_SECTION_TYPE *section_p;
    int relative_to_bone;
    int *use_channel_p = model_p->animation_usage_p[0];
    int second_bone;    // our name
    int num_bones;    // our name
    int num_found;    // our name
    int num_replaced;    // our name

    num_skins = dummy.m_iChunkTypeCount[ME_CHUNK_SKIN];

    relative_to_bone = reverse_lookup(use_channel_p, relative_to_bone_in);
    second_bone = reverse_lookup(use_channel_p, replace_parts_p[0]);

    replace_parts_p++;
    num_replaced_parts--;

    model_p->top_sections_p[jointo_section].data = (unsigned int *) output_p;
    model_p->top_sections_p[jointo_section].render_type = RENDER_SKIN2;
    model_p->top_sections_p[jointo_section].versions = version;
    model_p->top_sections_p[jointo_section].bone1 = relative_to_bone;
    model_p->top_sections_p[jointo_section].bone2 = second_bone;
    model_p->top_sections_p[jointo_section].bone3 = 0xFFFFFFFF;
    model_p->top_sections_p[jointo_section].bone4 = 0xFFFFFFFF;

    sceVif1PkInit(&vif_pkt, (u_long128 *) output_p);
    sceVif1PkReset(&vif_pkt);

    skin_data_p = (MEChunkSkinData *) dummy.ChunkSearchFirst(ME_CHUNK_SKIN, NULL);
    for (i = 0; i < num_skins; i++, skin_data_p = (MEChunkSkinData *) dummy.ChunkSearchNext())
    {
        match_section = -1;
        section_p = model_p->top_sections_p;
        for (jj = 0; jj < model_p->nsections; jj++, section_p++)
        {
            if (section_p->bone1 == skin_data_p->iBoneID[0] && section_p->bone2 == skin_data_p->iBoneID[1]
                    && section_p->bone3 == skin_data_p->iBoneID[2] && section_p->bone4 == skin_data_p->iBoneID[3])
            {
                match_section = jj;
                break;
            }
        }

        if (match_section == -1)
        {
            continue;
        }

        num_bones = 0;
        num_found = 0;
        num_replaced = 0;

        for (jj = 0; jj < 4; jj++)
        {
            if (skin_data_p->iBoneID[jj] != 0xFFFFFFFF)
            {
                // BUG: the second one is the number of a section, where the first of the given parts is meant
                int bone_a = reverse_lookup(use_channel_p, relative_to_bone_in);    // our name
                int bone_b = reverse_lookup(use_channel_p, jointo_section);    // our name

                num_bones++;

                if (skin_data_p->iBoneID[jj] == bone_a || skin_data_p->iBoneID[jj] == bone_b)
                {
                    num_found++;
                }
                else
                {
                    for (kk = 0; kk < num_replaced_parts; kk++)
                    {
                        if (reverse_lookup(use_channel_p, replace_parts_p[kk]) == skin_data_p->iBoneID[jj])
                        {
                            num_found++;
                            num_replaced++;
                            break;
                        }
                    }
                }
            }
        }

        if (num_bones == num_found && num_replaced)
        {
            section_p->versions = (section_p->versions & ~1) | (version << 16);

            Make1BoneFromMany_short(skin_data_p, &tBounds, dummy.m_pBH->bitFlgs.strippedBit, model_p->hier_p, relative_to_bone, second_bone);
        }
    }

    sceVif1PkRet(&vif_pkt, 0);
    sceVif1PkAddCode(&vif_pkt, 0);
    sceVif1PkAlign(&vif_pkt, 2, 0);

    sceVif1PkEnd(&vif_pkt, 0);
    sceVif1PkTerminate(&vif_pkt);

    return (char *) vif_pkt.pCurrent;
}

/*
================
Process_Character_FaceAndHands

Makes the stiff versions of a character's hands and head, in the pose of the default animation. They are the last five sections of the model: the
two hands as they are, the same for a character that is flipped, and the head. The bits of model2_f say which of them are drawn: 0x02 and 0x04 for
the hands, 0x08 and 0x10 for the flipped ones, 0x80 for the head. The model must have been made already, and dummy still have its file
================
*/
char *Process_Character_FaceAndHands(void *input_p, char *output_p)
{
    MODEL_TYPE *model_p = &model_info[gNumberStandardModels - 1];
    int index;
    int section;    // our name

    index = 0;
    section = 0;

    model_p->flipped_f = 0;

    SetAnimationMatrix(0, abs_to_rel_anim[gModelLoad.current.default_postion_anim], model_p);

    Update_Position(model_p);

    output_p = Freeze_Parts_To_Single_Parts(output_p, model_p, gModelLoad.current.elements[index].parts,
            gModelLoad.current.elements[index].num_parts, gModelLoad.current.elements[index].final_part,
            model_p->nsections - 5 + section, 0x02);

    section++;

    model_p->flipped_f = 1;

    SetAnimationMatrix(0, abs_to_rel_anim[gModelLoad.current.default_postion_anim], model_p);

    Update_Position(model_p);

    output_p = Freeze_Parts_To_Single_Parts(output_p, model_p, gModelLoad.current.elements[index].parts,
            gModelLoad.current.elements[index].num_parts, gModelLoad.current.elements[index].final_part,
            model_p->nsections - 5 + section, 0x08);

    index++;
    section++;

    model_p->flipped_f = 0;

    SetAnimationMatrix(0, abs_to_rel_anim[gModelLoad.current.default_postion_anim], model_p);

    Update_Position(model_p);

    output_p = Freeze_Parts_To_Single_Parts(output_p, model_p, gModelLoad.current.elements[index].parts,
            gModelLoad.current.elements[index].num_parts, gModelLoad.current.elements[index].final_part,
            model_p->nsections - 5 + section, 0x04);

    section++;

    model_p->flipped_f = 1;

    SetAnimationMatrix(0, abs_to_rel_anim[gModelLoad.current.default_postion_anim], model_p);

    Update_Position(model_p);

    output_p = Freeze_Parts_To_Single_Parts(output_p, model_p, gModelLoad.current.elements[index].parts,
            gModelLoad.current.elements[index].num_parts, gModelLoad.current.elements[index].final_part,
            model_p->nsections - 5 + section, 0x10);

    index++;
    section++;

    model_p->flipped_f = 0;

    SetAnimationMatrix(0, abs_to_rel_anim[gModelLoad.current.default_postion_anim], model_p);

    Update_Position(model_p);

    output_p = Freeze_Parts_To_Single_Parts(output_p, model_p, gModelLoad.current.elements[index].parts,
            gModelLoad.current.elements[index].num_parts, gModelLoad.current.elements[index].final_part,
            model_p->nsections - 5 + section, 0x80);

    return output_p;
}

/*
================
compare_section_texture

For qsort: the sky first, then by textures, so that sections with the same textures are drawn one after the other
================
*/
int compare_section_texture(const void *p1, const void *p2)
{
    MODEL_SECTION_TYPE *pa = *(MODEL_SECTION_TYPE **) p1;
    MODEL_SECTION_TYPE *pb = *(MODEL_SECTION_TYPE **) p2;
    int ii;
    int num;
    MODEL_TEXTURES_TYPE *paa;
    MODEL_TEXTURES_TYPE *pbb;
    int flagsa;                                 // unused

    paa = pa->texture_info_p;
    pbb = pb->texture_info_p;

    if (pa->num_textures < pb->num_textures)
    {
        num = pa->num_textures;
    }
    else
    {
        num = pb->num_textures;
    }

    if (pa->flags.skybox && !pb->flags.skybox)
    {
        return -1;
    }
    else if (!pa->flags.skybox && pb->flags.skybox)
    {
        return 1;
    }

    // BUG: pbb++ is meant. So only the first texture of b counts, and the test at the end reads the number of textures of another section
    for (ii = 0; ii < num; ii++, paa++, pb++)
    {
        if (paa->texture < pbb->texture)
        {
            return 1;
        }
        else if (paa->texture > pbb->texture)
        {
            return -1;
        }
    }

    if (pa->num_textures <= pb->num_textures)
    {
        return 1;
    }
    else
    {
        return -1;
    }
}

/*
================
separate_and_sort_sections

Divides the sections of the arena into solid ones and those with alpha, sorts both, and notes for each texture the first and last section that
needs it
================
*/
void separate_and_sort_sections(MODEL_TYPE *model_p)
{
    int ii;
    int jj;
    int nsec = model_p->nsections;
    int tex;
    MODEL_SECTION_TYPE *section_p;

    gBackground_Sections.num_non_alpha = 0;
    gBackground_Sections.num_alpha = 0;

    section_p = model_p->top_sections_p;

    for (ii = 0; ii < nsec; ii++, section_p++)
    {
        model_p->top_sections_p[ii].section = ii;

        if (section_p->flags.has_texalpha || section_p->flags.has_vertexalpha)
        {
            gBackground_Sections.alpha[gBackground_Sections.num_alpha++] = section_p;
        }
        else
        {
            gBackground_Sections.non_alpha_sorted_by_texture[gBackground_Sections.num_non_alpha++] = section_p;
        }
    }

    qsort(gBackground_Sections.non_alpha_sorted_by_texture, gBackground_Sections.num_non_alpha, sizeof(MODEL_SECTION_TYPE *),
            compare_section_texture);

    qsort(gBackground_Sections.alpha, gBackground_Sections.num_alpha, sizeof(MODEL_SECTION_TYPE *), compare_section_texture);

    for (ii = 0; ii < MAX_BACKGROUND_TEXTURES; ii++)
    {
        gStream[0][ii].section_use_first = -1;
        gStream[1][ii].section_use_first = -1;
        gStream[0][ii].visibility_areas = 0;
        gStream[1][ii].visibility_areas = 0;
    }

    for (ii = 0; ii < gBackground_Sections.num_non_alpha; ii++)
    {
        section_p = gBackground_Sections.non_alpha_sorted_by_texture[ii];
        section_p->sorted_section = ii;
        if (ii == 2000)
        {
            ii = 2000;                          // changes nothing: a place to stop with a debugger, guess
        }
        for (jj = 0; jj < section_p->num_textures; jj++)
        {
            tex = section_p->texture_info_p[jj].texture;
            if (gStream[0][tex].section_use_first == -1)
            {
                gStream[0][tex].section_use_first = ii;
            }

            gStream[0][tex].section_use_last = ii;
            gStream[0][tex].visibility_areas |= section_p->flags.visibility_areas;
        }
    }

    for (ii = 0; ii < gBackground_Sections.num_alpha; ii++)
    {
        section_p = gBackground_Sections.alpha[ii];
        section_p->sorted_section = ii;
        for (jj = 0; jj < section_p->num_textures; jj++)
        {
            tex = section_p->texture_info_p[jj].texture;
            if (gStream[1][tex].section_use_first == -1)
            {
                gStream[1][tex].section_use_first = ii;
            }

            gStream[1][tex].section_use_last = ii;
        }
    }
}

/*
================
check_sections_share_same_textures
================
*/
int check_sections_share_same_textures(MODEL_SECTION_TYPE *section1_p, MODEL_SECTION_TYPE *section2_p)
{
    int ii;

    if (section1_p->num_textures != section2_p->num_textures)
    {
        return 0;
    }
    for (ii = 0; ii < section1_p->num_textures; ii++)
    {
        if (section1_p->texture_info_p[ii].texture != section2_p->texture_info_p[ii].texture)
        {
            return 0;
        }
    }

    return 1;
}

/*
================
Extract_RenderFlags

Takes over the designers' settings for the drawing of single sections. false when there are none
================
*/
bool Extract_RenderFlags(MEFile *pFile, VarList_RenderFlags *pRenderFlagsVarList, int iElements, MODEL_TYPE *model_p)
{
    int iSubObject;

    if (iElements == 0)
    {
        return false;
    }

    while (iElements--)
    {
        iSubObject = pRenderFlagsVarList->iRenderedObjectIndex;

        if (pRenderFlagsVarList->iRenderFlags.bitCelShade)
        {
            model_p->top_sections_p[iSubObject].flags.celshade = 1;
        }
        if (pRenderFlagsVarList->iRenderFlags.bitOutline)
        {
            model_p->top_sections_p[iSubObject].flags.outline = 1;
        }
        if (pRenderFlagsVarList->iRenderFlags.bitSkyBox)
        {
            model_p->top_sections_p[iSubObject].flags.skybox = 1;
        }

        if (pRenderFlagsVarList->iRenderFlags.bitFastDynamicLight || pRenderFlagsVarList->iRenderFlags.bitBestDynamicLight)
        {
            model_p->top_sections_p[iSubObject].flags.fastDynamicLighting = 1;
        }

        pRenderFlagsVarList++;
    }

    return true;
}

/*
================
BuildLightDefs

Collects the lights of the arena's file. Brightness is halved, because 128 is full brightness for the GS. A light without an end reaches 1000000
far
================
*/
void BuildLightDefs()
{
    MEChunkLightDataExpanded *Light_Data_p;
    pxVec4f TargetPos;
    pxVec4f LightPos;

    gArena_Light_Defs.numOmnis = 0;
    gArena_Light_Defs.numSpots = 0;
    gArena_Light_Defs.numDirectionals = 0;
    gArena_Light_Defs.globalLightType = 0;

    Light_Data_p = (MEChunkLightDataExpanded *) dummy.ChunkSearchFirst(ME_CHUNK_LIGHT_EXPANDED, NULL);

    while (Light_Data_p)
    {
        int globalLightFound = 0;               // nothing sets it, so there is never a global light

        switch (Light_Data_p->eLightType)
        {
        case LIGHT_DIR:
            if (globalLightFound)
            {
                gArena_Light_Defs.globalLightType = 3;
                gArena_Light_Defs.globalLightIndex = gArena_Light_Defs.numDirectionals;
            }

            LightPos[0] = Light_Data_p->pos.x;
            LightPos[1] = Light_Data_p->pos.y;
            LightPos[2] = Light_Data_p->pos.z;
            TargetPos[0] = Light_Data_p->target.x;
            TargetPos[1] = Light_Data_p->target.y;
            TargetPos[2] = Light_Data_p->target.z;
            pxMath_SubVector(LightPos, TargetPos, LightPos);
            pxMath_Normalize(gArena_Light_Defs.directionalLights[gArena_Light_Defs.numDirectionals].direction, LightPos);
            gArena_Light_Defs.directionalLights[gArena_Light_Defs.numDirectionals].rgb[0] = (Light_Data_p->color.r >> 1) & 0xFF;
            gArena_Light_Defs.directionalLights[gArena_Light_Defs.numDirectionals].rgb[1] = (Light_Data_p->color.g >> 1) & 0xFF;
            gArena_Light_Defs.directionalLights[gArena_Light_Defs.numDirectionals].rgb[2] = (Light_Data_p->color.b >> 1) & 0xFF;

            gArena_Light_Defs.numDirectionals++;
            break;
        case LIGHT_OMNI:
            if (globalLightFound)
            {
                gArena_Light_Defs.globalLightType = 1;
                gArena_Light_Defs.globalLightIndex = gArena_Light_Defs.numOmnis;
            }

            gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].pos[0] = Light_Data_p->pos.x;
            gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].pos[1] = Light_Data_p->pos.y;
            gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].pos[2] = Light_Data_p->pos.z;
            gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].rgb[0] = (Light_Data_p->color.r >> 1) & 0xFF;
            gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].rgb[1] = (Light_Data_p->color.g >> 1) & 0xFF;
            gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].rgb[2] = (Light_Data_p->color.b >> 1) & 0xFF;
            if (Light_Data_p->iLightFlags.farAttenuation)
            {
                gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].falloff_start = Light_Data_p->fFarAttenuationStart;
                gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].falloff_end = Light_Data_p->fFarAttenuationEnd;
            }
            else
            {
                gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].falloff_start = 1000000.0f;
                gArena_Light_Defs.omniLights[gArena_Light_Defs.numOmnis].falloff_end = 1000001.0f;
            }

            gArena_Light_Defs.numOmnis++;
            break;
        case LIGHT_TSPOT:
        case LIGHT_FSPOT:
            if (globalLightFound)
            {
                gArena_Light_Defs.globalLightType = 2;
                gArena_Light_Defs.globalLightIndex = gArena_Light_Defs.numSpots;
            }

            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].pos[0] = Light_Data_p->pos.x;
            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].pos[1] = Light_Data_p->pos.y;
            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].pos[2] = Light_Data_p->pos.z;

            LightPos[0] = Light_Data_p->pos.x;
            LightPos[1] = Light_Data_p->pos.y;
            LightPos[2] = Light_Data_p->pos.z;
            TargetPos[0] = Light_Data_p->target.x;
            TargetPos[1] = Light_Data_p->target.y;
            TargetPos[2] = Light_Data_p->target.z;
            pxMath_SubVector(LightPos, TargetPos, LightPos);
            pxMath_Normalize(gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].direction, LightPos);

            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].hotSpotAngle = Light_Data_p->fHotspotSize * 3.1415927f / 180.0f;
            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].hotSpotFalloffAngle = Light_Data_p->fHotspotFalloffSize * 3.1415927f / 180.0f;
            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].cosHalfHotSpotAngle =
                    cosf(gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].hotSpotAngle / 2.0f);
            gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].cosHalfHotSpotFalloffAngle =
                    cosf(gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].hotSpotFalloffAngle / 2.0f);
            if (Light_Data_p->iLightFlags.farAttenuation)
            {
                gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].falloff_start = Light_Data_p->fFarAttenuationStart;
                gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].falloff_end = Light_Data_p->fFarAttenuationEnd;
            }
            else
            {
                gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].falloff_start = 1000000.0f;
                gArena_Light_Defs.spotLights[gArena_Light_Defs.numSpots].falloff_end = 1000001.0f;
            }

            gArena_Light_Defs.numSpots++;
            break;
        default:
            break;
        }

        Light_Data_p = (MEChunkLightDataExpanded *) dummy.ChunkSearchNext();
    }

}

/*
================
New_Process_Background

Makes the arena from the file in dummy: lights, textures, sections and their packets, which go to where gCurrentAllocType points. The file is read
four times, and each time the sections come in the order of its chunks: meshes, copies of a mesh (instances), and volumes of light. Returns the
model. (Both parameters aren't used)
================
*/
void *New_Process_Background(void *input_data, void *extra_info_p)
{
    char *background_base_p;
    char *output_p;
    int i;
    int j;
    int vertex_count;
    int poly_count;
    int output_size;
    int first_time_f;                           // BUG: has no value the first time
    MODEL_TYPE *model_p;
    MODEL_SECTION_TYPE *section_p;
    pxVec4f rot;
    pxVec4f pos;
    MEChunkInstanceData *IModel_Data_p;
    MEChunkLightVolumeData *LVModel_Data_p;
    MEChunkTriMeshData *Model_Data_p;
    MEChunkTriMeshData *Vertex_Data_p;

    tgtStartTimer();

    background_base_p = Memory_CurrentBlock(gCurrentAllocType);
    output_p = background_base_p;

    model_p = &model_info[gNumberStandardModels];
    model_p->top_sections_p = &sections[model_load_info[gLoadGroup].section_ind];
    model_p->hier_p = &hierarchies[model_load_info[gLoadGroup].hier_ind];
    model_p->model2_f = 1;
    model_p->ninstances = 0;

    for (i = 0; ; i++)
    {
        do
        {
            if (first_time_f)
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_ERR, NULL);
                first_time_f = 0;
            }
            else
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
            }

            IModel_Data_p = (MEChunkInstanceData *) Model_Data_p;
            LVModel_Data_p = (MEChunkLightVolumeData *) Model_Data_p;
        }
        while (Model_Data_p && Model_Data_p->m_Header.eChunkType != ME_CHUNK_TRI_MESH && Model_Data_p->m_Header.eChunkType != ME_CHUNK_LIGHT_VOLUME
                && (IModel_Data_p->m_Header.eChunkType != ME_CHUNK_INSTANCE || !IModel_Data_p->pParent
                    || ((MEChunkDummyData *) IModel_Data_p->pParent)->eChunkType != ME_CHUNK_TRI_MESH));

        if (!Model_Data_p)
        {
            break;
        }

        memset(&model_p->top_sections_p[i], 0, sizeof(model_p->top_sections_p[i]));
    }

    Extract_RenderFlags(&dummy, (VarList_RenderFlags *) gpVarLink->m_pVarLists[PMEVAR_RENDERFLAGS], gpVarLink->m_iVarCount[PMEVAR_RENDERFLAGS],
            model_p);

    gpVarLink->PreCreateDistributeVarLists(0);

    BuildLightDefs();

    memset(gStream, 0, sizeof(gStream));

    first_time_f = 1;

    for (i = 0; ; i++)
    {
        do
        {
            if (first_time_f)
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_ERR, NULL);
                first_time_f = 0;
            }
            else
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
            }

            IModel_Data_p = (MEChunkInstanceData *) Model_Data_p;
            LVModel_Data_p = (MEChunkLightVolumeData *) Model_Data_p;
        }
        while (Model_Data_p && Model_Data_p->m_Header.eChunkType != ME_CHUNK_TRI_MESH && Model_Data_p->m_Header.eChunkType != ME_CHUNK_LIGHT_VOLUME
                && (IModel_Data_p->m_Header.eChunkType != ME_CHUNK_INSTANCE || !IModel_Data_p->pParent
                    || ((MEChunkDummyData *) IModel_Data_p->pParent)->eChunkType != ME_CHUNK_TRI_MESH));

        if (!Model_Data_p)
        {
            break;
        }

        model_p->top_sections_p[i].section = i;

        if (Model_Data_p->m_Header.eChunkType == ME_CHUNK_TRI_MESH)
        {
            Vertex_Data_p = Model_Data_p;

            find_textures_used_vert_alpha_set(&model_p->top_sections_p[i], Vertex_Data_p);
        }
    }

    model_p->nsections = i;
    model_p->nhier = i;

    separate_and_sort_sections(model_p);

    gVRAM_memory_fifo_p = gBackgroundVRAM_start;

    for (i = 0; i < gBackground_Sections.num_non_alpha; i++)
    {
        section_p = gBackground_Sections.non_alpha_sorted_by_texture[i];
        if (i > 0 && check_sections_share_same_textures(section_p, gBackground_Sections.non_alpha_sorted_by_texture[i - 1]))
        {
            section_p->upload_code_palette = gBackground_Sections.non_alpha_sorted_by_texture[i - 1]->upload_code_palette;
            section_p->upload_code_main_texture = gBackground_Sections.non_alpha_sorted_by_texture[i - 1]->upload_code_main_texture;
            section_p->upload_code_mip_texture = gBackground_Sections.non_alpha_sorted_by_texture[i - 1]->upload_code_mip_texture;
            section_p->upload_code_flush_texture = gBackground_Sections.non_alpha_sorted_by_texture[i - 1]->upload_code_flush_texture;
            section_p->texture_info_p = gBackground_Sections.non_alpha_sorted_by_texture[i - 1]->texture_info_p;
        }
        else
        {
            if (section_p->tex_animate_speed != 0.0f)
            {
                for (j = 0; j < section_p->num_textures; j++)
                {
                    output_p = calc_anim_texture_upload(section_p, output_p, i, 0, j);
                }
            }
            else
            {
                output_p = calc_texture_upload(section_p, output_p, i, 0);
            }
        }
    }

    for (i = 0; i < gBackground_Sections.num_alpha; i++)
    {
        section_p = gBackground_Sections.alpha[i];
        if (i > 0 && check_sections_share_same_textures(section_p, gBackground_Sections.alpha[i - 1]))
        {
            section_p->upload_code_palette = gBackground_Sections.alpha[i - 1]->upload_code_palette;
            section_p->upload_code_main_texture = gBackground_Sections.alpha[i - 1]->upload_code_main_texture;
            section_p->upload_code_mip_texture = gBackground_Sections.alpha[i - 1]->upload_code_mip_texture;
            section_p->upload_code_flush_texture = gBackground_Sections.alpha[i - 1]->upload_code_flush_texture;
            section_p->texture_info_p = gBackground_Sections.alpha[i - 1]->texture_info_p;
        }
        else
        {
            if (section_p->tex_animate_speed != 0.0f)
            {
                for (j = 0; j < section_p->num_textures; j++)
                {
                    output_p = calc_anim_texture_upload(section_p, output_p, i, 1, j);
                }
            }
            else
            {
                output_p = calc_texture_upload(section_p, output_p, i, 1);
            }
        }
    }

    first_time_f = 1;

    for (i = 0; ; i++)
    {
        do
        {
            if (first_time_f)
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_ERR, NULL);
                first_time_f = 0;
            }
            else
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
            }

            IModel_Data_p = (MEChunkInstanceData *) Model_Data_p;
            LVModel_Data_p = (MEChunkLightVolumeData *) Model_Data_p;
        }
        while (Model_Data_p && Model_Data_p->m_Header.eChunkType != ME_CHUNK_TRI_MESH && Model_Data_p->m_Header.eChunkType != ME_CHUNK_LIGHT_VOLUME
                && (IModel_Data_p->m_Header.eChunkType != ME_CHUNK_INSTANCE || !IModel_Data_p->pParent
                    || ((MEChunkDummyData *) IModel_Data_p->pParent)->eChunkType != ME_CHUNK_TRI_MESH));

        if (!Model_Data_p)
        {
            break;
        }

        if (IModel_Data_p->m_Header.eChunkType == ME_CHUNK_INSTANCE)
        {
            int jj;
            int parent_id;

            parent_id = -1;
            for (jj = 0; jj < i - 1; jj++)
            {
                if (model_p->top_sections_p[jj].import_chunk_p == IModel_Data_p->pParent)
                {
                    parent_id = jj;
                    break;
                }
            }

            model_p->top_sections_p[i].flags.instance = 1;
            {
                int sorted_section;
                int section;

                sorted_section = model_p->top_sections_p[i].sorted_section;
                section = model_p->top_sections_p[i].section;
                memcpy(&model_p->top_sections_p[i], &model_p->top_sections_p[parent_id], sizeof(model_p->top_sections_p[i]));
                model_p->top_sections_p[i].sorted_section = sorted_section;
                model_p->top_sections_p[i].section = section;
            }

            rot[0] = IModel_Data_p->rot.x;
            rot[1] = IModel_Data_p->rot.y;
            rot[2] = IModel_Data_p->rot.z;
            pxMath_RotMatrix(model_p->hier_p[i].local_rotation, g_matUnit, rot);

            pos[0] = IModel_Data_p->pos.x;
            pos[1] = IModel_Data_p->pos.y;
            pos[2] = IModel_Data_p->pos.z;

            pxMath_CopyVector(model_p->hier_p[i].original_abs_bone, pos);
            rot[0] = TO_PSX_ANGLE(rot[0]);
            rot[1] = TO_PSX_ANGLE(rot[1]);
            rot[2] = TO_PSX_ANGLE(rot[2]);
            pxMath_CopyVector(model_p->hier_p[i].original_rotation, rot);

            continue;
        }
        else
        {
            if (LVModel_Data_p->m_Header.eChunkType == ME_CHUNK_LIGHT_VOLUME)
            {
                model_p->top_sections_p[i].flags.instance = 0;
                model_p->top_sections_p[i].import_chunk_p = (char *) LVModel_Data_p;
                model_p->top_sections_p[i].model_color[0] = LVModel_Data_p->diffuseColor[0];
                model_p->top_sections_p[i].model_color[1] = LVModel_Data_p->diffuseColor[1];
                model_p->top_sections_p[i].model_color[2] = LVModel_Data_p->diffuseColor[2];
                model_p->top_sections_p[i].model_color[3] = LVModel_Data_p->diffuseColor[3];

                rot[0] = LVModel_Data_p->rot.x;
                rot[1] = LVModel_Data_p->rot.y;
                rot[2] = LVModel_Data_p->rot.z;

                pos[0] = LVModel_Data_p->pos.x;
                pos[1] = LVModel_Data_p->pos.y;
                pos[2] = LVModel_Data_p->pos.z;
            }
            else
            {
                model_p->top_sections_p[i].flags.instance = 0;
                model_p->top_sections_p[i].import_chunk_p = (char *) Model_Data_p;
                Vertex_Data_p = Model_Data_p;

                rot[0] = Model_Data_p->rot.x;
                rot[1] = Model_Data_p->rot.y;
                rot[2] = Model_Data_p->rot.z;

                pos[0] = Model_Data_p->pos.x;
                pos[1] = Model_Data_p->pos.y;
                pos[2] = Model_Data_p->pos.z;
            }
        }

        pxMath_UnitMatrix(model_p->hier_p[i].local_rotation);
        pxMath_RotMatrixX(model_p->hier_p[i].local_rotation, model_p->hier_p[i].local_rotation, rot[0]);
        pxMath_RotMatrixZ(model_p->hier_p[i].local_rotation, model_p->hier_p[i].local_rotation, rot[2]);
        pxMath_RotMatrixY(model_p->hier_p[i].local_rotation, model_p->hier_p[i].local_rotation, rot[1]);

        rot[0] = TO_PSX_ANGLE(rot[0]);
        rot[1] = TO_PSX_ANGLE(rot[1]);
        rot[2] = TO_PSX_ANGLE(rot[2]);
        pxMath_CopyVector(model_p->hier_p[i].original_rotation, rot);
        pxMath_CopyVector(model_p->hier_p[i].original_abs_bone, pos);
    }

    BackgroundModel_BuildTransforms(model_p);

    first_time_f = 1;

    for (i = 0; ; i++)
    {
        model_p->top_sections_p[i].versions = 1;

        do
        {
            if (first_time_f)
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchFirst(ME_CHUNK_ERR, NULL);
                first_time_f = 0;
            }
            else
            {
                Model_Data_p = (MEChunkTriMeshData *) dummy.ChunkSearchNext();
            }

            IModel_Data_p = (MEChunkInstanceData *) Model_Data_p;
            LVModel_Data_p = (MEChunkLightVolumeData *) Model_Data_p;
        }
        while (Model_Data_p && Model_Data_p->m_Header.eChunkType != ME_CHUNK_TRI_MESH && Model_Data_p->m_Header.eChunkType != ME_CHUNK_LIGHT_VOLUME
                && (IModel_Data_p->m_Header.eChunkType != ME_CHUNK_INSTANCE || !IModel_Data_p->pParent
                    || ((MEChunkDummyData *) IModel_Data_p->pParent)->eChunkType != ME_CHUNK_TRI_MESH));

        if (!Model_Data_p)
        {
            break;
        }

        // a copy uses the packets of its mesh
        if (IModel_Data_p->m_Header.eChunkType == ME_CHUNK_INSTANCE)
        {
            continue;
        }

        if (LVModel_Data_p->m_Header.eChunkType == ME_CHUNK_LIGHT_VOLUME)
        {
            int ArraySize;    // never read

            vertex_count = LVModel_Data_p->iVertexCount;

            model_p->top_sections_p[i].data = (unsigned int *) output_p;
            model_p->top_sections_p[i].vertex_count = vertex_count;

            model_p->top_sections_p[i].shadeTexHandles = NULL;

            ArraySize = 0;

            output_size = MakeLightVolumeVifFromIntermediate(&model_p->top_sections_p[i], (unsigned int *) output_p,
                    LVModel_Data_p, &vertex_count, &poly_count, &model_p->top_sections_p[i].bounds);

            model_p->top_sections_p[i].vertex_count = vertex_count;
            model_p->top_sections_p[i].poly_count = poly_count;
            model_p->top_sections_p[i].render_type = RENDER_LIGHT_VOLUME;

            if (output_size < 64)
            {
                model_p->top_sections_p[i].render_type = RENDER_NONE;
            }

            output_p += output_size;
        }
        else
        {
            Vertex_Data_p = Model_Data_p;
            vertex_count = Vertex_Data_p->iVertexCount;

            model_p->top_sections_p[i].data = (unsigned int *) output_p;
            model_p->top_sections_p[i].vertex_count = vertex_count;

            if (dummy.m_pBH->bitFlgs.strippedBit && !model_p->top_sections_p[i].flags.outline)
            {
                if (!model_p->top_sections_p[i].flags.celshade)
                {
                    if (gStrip_Display && gPoly_Display)
                    {
                        gCont_Display = 1;
                        output_size = MakeStripVifFromIntermediate(&model_p->top_sections_p[i], (unsigned int *) output_p,
                                Vertex_Data_p, &vertex_count, &poly_count, &model_p->top_sections_p[i].bounds);
                        gCont_Display = 2;
                    }

                    output_size = MakeStripVifFromIntermediate(&model_p->top_sections_p[i], (unsigned int *) output_p,
                            Vertex_Data_p, &vertex_count, &poly_count, &model_p->top_sections_p[i].bounds);
                    model_p->top_sections_p[i].vertex_count = vertex_count;
                    model_p->top_sections_p[i].poly_count = poly_count;

                    model_p->top_sections_p[i].render_type = RENDER_PRELIT_STRIP;
                }
            }

            if (output_size < 64)
            {
                model_p->top_sections_p[i].render_type = RENDER_NONE;
            }

            output_p += output_size;
        }
    }

    g_pTextureManager->SetTextureMemory(gBackgroundVRAM_max);

    model_load_info[gLoadGroup].section_ind += model_p->nsections;
    model_load_info[gLoadGroup].hier_ind += model_p->nhier;

    gNumberStandardModels++;

    printf("Background Geometry Size %d\n", output_p - Memory_CurrentBlock(gCurrentAllocType));
    MEMORY_ALLOC(gCurrentAllocType, output_p - Memory_CurrentBlock(gCurrentAllocType), 14651);

    return model_p;
}

/*
================
New_Process_Character

Makes a character from the file in dummy, and keeps the memory that it needs. Returns the model
================
*/
void *New_Process_Character(void *input_data)
{
    char *output_p = Process_Character_Data(input_data, Memory_CurrentBlock(gCurrentAllocType));
    int size;
    int model_number;

    size = output_p - Memory_CurrentBlock(gCurrentAllocType);

    MEMORY_ALLOC(gCurrentAllocType, size, 14817);

    model_number = gNumberStandardModels++;

    return &model_info[model_number];
}

/*
================
tgtNew_LoadModel

Makes an effect or a sprite from its file and enters it in gRenderModels. Arenas and characters go through tgtProcessObjectModel. player isn't
used
================
*/
void tgtNew_LoadModel(void *file_buffer, MASTER_ENUM model_handle_as_enum, int player)
{
    void *data;
    int size;
    MODEL_HANDLE model_handle;
    char *start_low_address = Memory_CurrentBlock(gCurrentAllocType);
    char *start_high_address = Memory_CurrentBlock(HIGH_MEM);
    char *end_address;

    if (!gModelDataStart)
    {
        gModelDataStart = Memory_CurrentBlock(gCurrentAllocType);
    }

    *(int *) &model_handle = model_handle_as_enum;

    gModelLoad.current.global_enum = model_handle_as_enum;
    gModelLoad.current.global_index = model_handle.number;
    gModelLoad.current.type = model_handle.type;
    gModelLoad.current.sub_type = gModelLoad.current.global_index - gModelTypeStart[model_handle.type];
    gModelLoad.current.number_of_type = gModelLoad.number_of_type[gModelLoad.current.type];

    switch (model_handle.type)
    {
    case 3:     // an effect
        g_pMeshManager->New_ProcessMesh((meshheader_t **) &data, (char *) file_buffer);
        break;
    case 4:     // a sprite
        data = g_pSpriteMan->ProcessSprite((char *) file_buffer);
        break;
    case 5:     // a sprite with a depth (SPRITE25)
        data = g_pSpriteMan->ProcessSprite((char *) file_buffer);
        break;
    case 6:
        break;
    default:
        break;
    }

    gRenderModels[model_handle.number].data = data;

    end_address = Memory_CurrentBlock(gCurrentAllocType);
    size = end_address - start_low_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_low[gModelLoad.current.type] += size;

    end_address = Memory_CurrentBlock(HIGH_MEM);
    size = start_high_address - end_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_high[gModelLoad.current.type] += size;

    gModelLoad.number++;
    gModelLoad.number_of_type[gModelLoad.current.type]++;
}

/*
================
func_001B1670

Forgets the model of an effect, and gives its animation back to the array that it lies in
================
*/
void func_001B1670(MASTER_ENUM eModel)
{
    MODEL_HANDLE model_handle;
    meshheader_t *pMesh;    // our name

    *(int *) &model_handle = eModel;

    pMesh = (meshheader_t *) gRenderModels[model_handle.number].data;
    if (pMesh)
    {
        if (pMesh->pAnimInfo)
        {
            pMesh->pAnimInfo->header.free = 1;
        }
    }

    gRenderModels[model_handle.number].data = NULL;
}

/*
================
tgtLoadModel

The same, always in the low memory. extra_info_p isn't used
================
*/
void tgtLoadModel(void *file_buffer, MASTER_ENUM model_handle_as_enum, void *extra_info_p)
{
    void *data;
    int size;
    MODEL_HANDLE model_handle;
    char *start_low_address = Memory_CurrentBlock(LOW_MEM);
    char *start_high_address = Memory_CurrentBlock(HIGH_MEM);
    char *end_address;

    if (!gModelDataStart)
    {
        gModelDataStart = Memory_CurrentBlock(LOW_MEM);
    }

    *(int *) &model_handle = model_handle_as_enum;

    gModelLoad.current.global_enum = model_handle_as_enum;
    gModelLoad.current.global_index = model_handle.number;
    gModelLoad.current.type = model_handle.type;
    gModelLoad.current.sub_type = gModelLoad.current.global_index - gModelTypeStart[model_handle.type];
    gModelLoad.current.number_of_type = gModelLoad.number_of_type[gModelLoad.current.type];

    switch (model_handle.type)
    {
    case 3:     // an effect
        g_pMeshManager->ProcessMesh((meshheader_t **) &data, (char *) file_buffer);
        break;
    case 4:     // a sprite
        data = g_pSpriteMan->ProcessSprite((char *) file_buffer);
        break;
    case 5:     // a sprite with a depth (SPRITE25)
        data = g_pSpriteMan->ProcessSprite((char *) file_buffer);
        break;
    case 6:
        break;
    default:
        break;
    }

    gRenderModels[model_handle.number].data = data;

    end_address = Memory_CurrentBlock(LOW_MEM);
    size = end_address - start_low_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_low[gModelLoad.current.type] += size;

    end_address = Memory_CurrentBlock(HIGH_MEM);
    size = start_high_address - end_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_high[gModelLoad.current.type] += size;

    gModelLoad.number++;
    gModelLoad.number_of_type[gModelLoad.current.type]++;
}

/*
================
tgtResetLoadingModel

Forgets the models of one group, before it is loaded anew
================
*/
void tgtResetLoadingModel(int group)
{
    gNumberStandardModels = model_load_info[group].group;

    model_load_info[group].hier_ind = model_load_info[group].hier_start;
    gNumHierarchies = model_load_info[group].hier_start;

    memset(&hierarchies[gNumHierarchies], 0, (model_load_info[group].hier_end - model_load_info[group].hier_start) * sizeof(MODEL_HIERARCHY_TYPE));

    if (group == 0)
    {
        model_load_info[group].texture_ind = model_load_info[group].texture_start;
        gNumModelTextureInfo = model_load_info[group].texture_start;

        memset(&ModelTextureInfo[gNumModelTextureInfo], 0,
                (model_load_info[group].texture_end - model_load_info[group].texture_start) * sizeof(MODEL_TEXTURES_TYPE));
    }

    model_load_info[group].section_ind = model_load_info[group].section_start;
    gNumSections = model_load_info[group].section_start;

    memset(&sections[gNumSections], 0, (model_load_info[group].section_end - model_load_info[group].section_start) * sizeof(MODEL_SECTION_TYPE));

    model_load_info[group].pmd_ind = model_load_info[group].pmd_start;
    gNumPmds = model_load_info[group].pmd_start;

    memset(&gModelLoad, 0, sizeof(gModelLoad));

    memset(&model_info[gNumberStandardModels], 0, sizeof(model_info[gNumberStandardModels]));

    model_info[gNumberStandardModels].first_animation_index = -1;

    if (group == 0)
    {
        memset(gStream, 0, sizeof(gStream));
        gStreamCode_p = gStreamCode;
        gTest_biggest_stream_code = 0;
    }
}

/*
================
tgtResetLoadingModels

Forgets all models
================
*/
void tgtResetLoadingModels()
{
    int i;

    memset(hierarchies, 0, sizeof(hierarchies));
    memset(ModelTextureInfo, 0, sizeof(ModelTextureInfo));
    memset(sections, 0, sizeof(sections));
    memset(&gModelLoad, 0, sizeof(gModelLoad));
    memset(model_info, 0, sizeof(model_info));

    gNumberStandardModels = 0;
    gNumHierarchies = 0;
    gNumSections = 0;
    gNumPmds = 0;
    gNumModelTextureInfo = 0;

    memset(gStream, 0, sizeof(gStream));
    gStreamCode_p = gStreamCode;
    gTest_biggest_stream_code = 0;

    for (i = 0; i < MAX_OBJ; i++)
    {
        model_info[i].first_animation_index = -1;
    }
}

/*
================
tgtDeAllocateLoadedData

Left over: nothing calls it, and nothing sets the variable that it needs
================
*/
void tgtDeAllocateLoadedData()
{
    int len = gLoadModelAndTexturesStartHighMemory - Memory_CurrentBlock(HIGH_MEM);

    MEMORY_FREE(HIGH_MEM | 0x20, len, 15610);
}

/*
================
BackgroundModel_BuildTransforms

Works out where the parts of the arena lie, and their boxes. Every section is a part of its own. Returns the model
================
*/
void *BackgroundModel_BuildTransforms(void *model_data_p)
{
    int i;
    int type;
    int part;
    MODEL_TYPE *model_p = (MODEL_TYPE *) model_data_p;
    MODEL_HIERARCHY_TYPE *seg_p;
    int num_parts;

    type = 0;
    num_parts = model_p->nhier;

    seg_p = model_p->hier_p;

    for (part = 0; part < num_parts; part++, seg_p++)
    {
        seg_p->transformed_f = 0;
        links_to_from0[part] = -1;
        use_animation_part[type][part] = -1;
    }

    Set_Animation_Usage(0, model_p, use_animation_part[type], num_parts);
    tgtSetup_Hierarchy(model_p, links_to_from0);
    model_p->pmd_sub_top = pmds;
    Bounds_Make_Box(model_p);
    choose_clip_blockers(model_p);
    for (i = 0; i < model_p->nsections; i++)
    {
        model_p->top_sections_p[i].bone1 = i;
        model_p->top_sections_p[i].bone2 = -1;
        model_p->top_sections_p[i].bone3 = -1;
        model_p->top_sections_p[i].bone4 = -1;
    }

    Update_Position((MODEL_TYPE *) model_data_p);

    return model_data_p;
}

/*
================
Associate_BackgroundModel

The same when the arena is given to its object
================
*/
void *Associate_BackgroundModel(tgt_Object_Type *object_p, void *model_data_p, MASTER_ENUM menum)
{
    int i;
    int type;
    int part;
    MODEL_TYPE *model_p;
    MODEL_HIERARCHY_TYPE *seg_p;
    int num_parts;

    object_p->model_number = object_p->object_number;
    model_p = (MODEL_TYPE *) model_data_p;

    type = 0;
    num_parts = model_p->nhier;
    model_p->menum = menum;

    seg_p = model_p->hier_p;

    for (part = 0; part < num_parts; part++, seg_p++)
    {
        seg_p->transformed_f = 0;
        links_to_from0[part] = -1;
        use_animation_part[type][part] = -1;
    }

    Set_Animation_Usage(0, model_p, use_animation_part[type], num_parts);
    tgtSetup_Hierarchy(model_p, links_to_from0);
    model_p->pmd_sub_top = pmds;
    Bounds_Make_Box(model_p);
    choose_clip_blockers(model_p);
    for (i = 0; i < model_p->nsections; i++)
    {
        model_p->top_sections_p[i].bone1 = i;
        model_p->top_sections_p[i].bone2 = -1;
        model_p->top_sections_p[i].bone3 = -1;
        model_p->top_sections_p[i].bone4 = -1;
    }

    Update_Position((MODEL_TYPE *) model_data_p);

    return model_data_p;
}

/*
================
func_001B1E88

Makes the model of an object a copy of another one, but leaves it its own parts, bones and animation numbers. The packets are shared
================
*/
MODEL_STRUCT *func_001B1E88(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, MASTER_ENUM menum, MODEL_STRUCT *model2_p)
{
    MODEL_STRUCT temp;

    temp.hier_p = model2_p->hier_p;
    temp.top_sections_p = model2_p->top_sections_p;
    temp.pmd_sub_top = model2_p->pmd_sub_top;
    temp.unknown_1C[1] = model2_p->unknown_1C[1];
    temp.unknown_1C[0] = model2_p->unknown_1C[0];

    *model2_p = *model_p;

    model2_p->hier_p = temp.hier_p;
    model2_p->top_sections_p = temp.top_sections_p;
    model2_p->pmd_sub_top = temp.pmd_sub_top;
    model2_p->unknown_1C[1] = temp.unknown_1C[1];
    model2_p->unknown_1C[0] = temp.unknown_1C[0];

    memcpy(model2_p->links_p, model_p->links_p, model_p->nhier * sizeof(int));

    memcpy(model2_p->top_sections_p, model_p->top_sections_p, model_p->nsections * sizeof(MODEL_SECTION_TYPE));

    memcpy(model2_p->hier_p, model_p->hier_p, model_p->nhier * sizeof(MODEL_HIERARCHY_TYPE));

    tgtSetup_Hierarchy(model2_p, model_p->links_p);

    Bounds_Make_Box(model2_p);

    Update_Position(model2_p);

    return model2_p;
}

/*
================
tgtReAssociate

Gives another loaded model to an object that has one already. Only for characters
================
*/
void tgtReAssociate(tgt_Object_Type *object_p, int object_number, MASTER_ENUM modelenum)
{
    RENDER_OBJECT *render_object_p;
    MODEL_HANDLE modelhandle;
    void *data;
    void *model_data_p;

    memcpy(&modelhandle, &modelenum, sizeof(modelhandle));

    render_object_p = &gRenderObjects[object_number];
    model_data_p = gRenderModels[modelhandle.number].data;
    gLoadGroup = gRenderModels[modelhandle.number].group;

    if (modelhandle.type == 6)
    {
        return;
    }

    switch (modelhandle.type)
    {
    case 2:     // a character
        data = func_001B1E88(object_p, (MODEL_STRUCT *) model_data_p, modelenum, (MODEL_STRUCT *) render_object_p->instance_data);
        break;
    default:
        printf("Only charcater models can be reassociated currentlt\n");
        PX_ASSERT(1==0, 16394);
        break;
    }

    render_object_p->type = modelhandle.type;
    render_object_p->model_data = model_data_p;
    render_object_p->instance_data = data;
    render_object_p->unknown_14 = gLoadGroup;
}

/*
================
Associate_CharacterModel

Gives a character's model to an object. When another object has it already (both players took the same one), it gets a copy with bones and
sections of its own; the packets are shared. Returns the model that the object has now
================
*/
void *Associate_CharacterModel(tgt_Object_Type *object_p, void *model_data_p, MASTER_ENUM menum)
{
    MODEL_STRUCT *model_p = (MODEL_STRUCT *) model_data_p;
    MODEL_STRUCT *model2_p;

    model_p->menum = menum;

    if (model_p->ninstances)
    {
        model2_p = &model_info[gNumberStandardModels];
        *model2_p = *model_p;

        model2_p->top_sections_p = &sections[model_load_info[gLoadGroup].section_ind];
        model2_p->hier_p = &hierarchies[model_load_info[gLoadGroup].hier_ind];
        model2_p->pmd_sub_top = &pmds[model_load_info[gLoadGroup].pmd_ind];

        model_load_info[gLoadGroup].section_ind += model_p->nsections;
        model_load_info[gLoadGroup].hier_ind += model_p->nhier;
        model_load_info[gLoadGroup].pmd_ind += model_p->nhier;

        memcpy(model2_p->top_sections_p, model_p->top_sections_p, model2_p->nsections * sizeof(MODEL_SECTION_TYPE));

        memcpy(model2_p->hier_p, model_p->hier_p, model2_p->nhier * sizeof(MODEL_HIERARCHY_TYPE));

        tgtSetup_Hierarchy(model2_p, model_p->links_p);

        gNumberStandardModels++;
        model_p->ninstances++;
        model_p = model2_p;
    }
    else
    {
        model_p->ninstances++;
    }

    Bounds_Make_Box(model_p);

    Update_Position(model_p);
    return model_p;
}

/*
================
tgtGetAssociation

The data of a loaded model by its handle. player isn't used
================
*/
void *tgtGetAssociation(unsigned int modelhandle, int player)
{
    MODEL_HANDLE *pHandle = (MODEL_HANDLE *) &modelhandle;

    return gRenderModels[pHandle->number].data;
}

/*
================
tgtAssociateObjectModel

Gives a loaded model to the object with this number, and makes what an object needs for itself
================
*/
void tgtAssociateObjectModel(tgt_Object_Type *object_p, int object_number, MASTER_ENUM modelenum)
{
    RENDER_OBJECT *render_object_p;
    MODEL_HANDLE modelhandle;
    void *data;
    void *model_data_p;

    memcpy(&modelhandle, &modelenum, sizeof(modelhandle));

    render_object_p = &gRenderObjects[object_number];
    model_data_p = gRenderModels[modelhandle.number].data;
    gLoadGroup = gRenderModels[modelhandle.number].group;       // nothing sets it: always 0

    if (modelhandle.type == 6)
    {
        return;
    }

    switch (modelhandle.type)
    {
    case 1:     // an arena
        data = Associate_BackgroundModel(object_p, model_data_p, modelenum);
        break;
    case 2:     // a character
        data = Associate_CharacterModel(object_p, model_data_p, modelenum);
        break;
    case 3:     // an effect
        data = g_pMeshManager->AssociateInstance(object_p, object_number, model_data_p);
        break;
    case 4:     // a sprite
        data = g_pSpriteMan->AssociateInstance(object_number, model_data_p);
        break;
    case 5:     // a sprite with a depth (SPRITE25)
        data = g_pSpriteMan->AssociateInstance(object_number, model_data_p);
        break;
    default:
        data = gRenderModels[modelhandle.number].data;
        break;
    }

    render_object_p->type = modelhandle.type;
    render_object_p->model_data = model_data_p;
    render_object_p->instance_data = data;
    render_object_p->unknown_14 = gLoadGroup;
}

/*
================
Bounds_Make_Box

The eight corners of the box around each section
================
*/
void Bounds_Make_Box(MODEL_TYPE *model_p)
{
    int i;
    MODEL_SECTION_TYPE *section_p = model_p->top_sections_p;
    BOUNDS_TYPE *bounds_p;

    for (i = 0; i < model_p->nsections; i++, section_p++)
    {
        bounds_p = &section_p->bounds;
        bounds_p->vecs[0][0] = bounds_p->min_x;
        bounds_p->vecs[0][1] = bounds_p->min_y;
        bounds_p->vecs[0][2] = bounds_p->min_z;
        bounds_p->vecs[0][3] = 1.0f;

        bounds_p->vecs[1][0] = bounds_p->min_x;
        bounds_p->vecs[1][1] = bounds_p->min_y;
        bounds_p->vecs[1][2] = bounds_p->max_z;
        bounds_p->vecs[1][3] = 1.0f;

        bounds_p->vecs[2][0] = bounds_p->max_x;
        bounds_p->vecs[2][1] = bounds_p->min_y;
        bounds_p->vecs[2][2] = bounds_p->max_z;
        bounds_p->vecs[2][3] = 1.0f;

        bounds_p->vecs[3][0] = bounds_p->max_x;
        bounds_p->vecs[3][1] = bounds_p->min_y;
        bounds_p->vecs[3][2] = bounds_p->min_z;
        bounds_p->vecs[3][3] = 1.0f;

        bounds_p->vecs[4][0] = bounds_p->max_x;
        bounds_p->vecs[4][1] = bounds_p->max_y;
        bounds_p->vecs[4][2] = bounds_p->min_z;
        bounds_p->vecs[4][3] = 1.0f;

        bounds_p->vecs[5][0] = bounds_p->min_x;
        bounds_p->vecs[5][1] = bounds_p->max_y;
        bounds_p->vecs[5][2] = bounds_p->min_z;
        bounds_p->vecs[5][3] = 1.0f;

        bounds_p->vecs[6][0] = bounds_p->min_x;
        bounds_p->vecs[6][1] = bounds_p->max_y;
        bounds_p->vecs[6][2] = bounds_p->max_z;
        bounds_p->vecs[6][3] = 1.0f;

        bounds_p->vecs[7][0] = bounds_p->max_x;
        bounds_p->vecs[7][1] = bounds_p->max_y;
        bounds_p->vecs[7][2] = bounds_p->max_z;
        bounds_p->vecs[7][3] = 1.0f;
    }
}

/*
================
choose_clip_blockers

Marks the sections that are large enough to hide others: more than 3000 wide and deep and 5000 high
================
*/
void choose_clip_blockers(MODEL_TYPE *model_p)
{
    int i;
    MODEL_SECTION_TYPE *section_p = model_p->top_sections_p;
    BOUNDS_TYPE *bounds_p;

    for (i = 0; i < model_p->nsections; i++, section_p++)
    {
        bounds_p = &section_p->bounds;

        if (bounds_p->max_x - bounds_p->min_x > 3000.0f && bounds_p->max_y - bounds_p->min_y > 5000.0f
                && bounds_p->max_z - bounds_p->min_z > 3000.0f)
        {
            section_p->flags.blocker = 1;
        }
        else
        {
            section_p->flags.blocker = 0;
        }
    }
}

/*
================
SetupBackgroundSectionShadows

Takes over the designers' settings: what can be moved throws a shadow of its own
================
*/
void SetupBackgroundSectionShadows(int object_number, VarList_Physics *pPhyVarList, int iElements)
{
    int i;
    VarList_Physics *copy_ptr;
    MODEL_SECTION_TYPE *section_p;
    MODEL_TYPE *model_p = &model_info[object_number];

    section_p = model_p->top_sections_p;

    if (!pPhyVarList)
    {
        return;
    }

    copy_ptr = pPhyVarList;

    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        section_p = &model_p->top_sections_p[copy_ptr->iRenderedObjectIndex];
        section_p->flags.shadow_caster_out = copy_ptr->iPhysics.bitMovable;
    }
}

/*
================
SetupBackgroundSectionVisibility

Takes over in which areas of the arena each section can be seen, one bit for each, and its fog: 0 none, 1 and 2 the two kinds
================
*/
void SetupBackgroundSectionVisibility(int object_number, VarList_Visible *pVisibleVarList, int iElements)
{
    int i;
    VarList_Visible *copy_ptr;
    MODEL_SECTION_TYPE *section_p;
    MODEL_TYPE *model_p = &model_info[object_number];

    section_p = model_p->top_sections_p;

    if (!pVisibleVarList)
    {
        return;
    }

    copy_ptr = pVisibleVarList;

    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        section_p = &model_p->top_sections_p[copy_ptr->iRenderedObjectIndex];
        section_p->flags.visibility_areas = 0;

        if (copy_ptr->iVisible.bitArea1)
        {
            section_p->flags.visibility_areas |= 1;
        }
        if (copy_ptr->iVisible.bitArea2)
        {
            section_p->flags.visibility_areas |= 2;
        }
        if (copy_ptr->iVisible.bitArea3)
        {
            section_p->flags.visibility_areas |= 4;
        }
        if (copy_ptr->iVisible.bitArea4)
        {
            section_p->flags.visibility_areas |= 8;
        }
        if (copy_ptr->iVisible.bitArea5)
        {
            section_p->flags.visibility_areas |= 0x10;
        }
        if (copy_ptr->iVisible.bitArea6)
        {
            section_p->flags.visibility_areas |= 0x20;
        }
        if (copy_ptr->iVisible.bitArea7)
        {
            section_p->flags.visibility_areas |= 0x40;
        }
        if (copy_ptr->iVisible.bitArea8)
        {
            section_p->flags.visibility_areas |= 0x80;
        }
        if (copy_ptr->iVisible.bitArea9)
        {
            section_p->flags.visibility_areas |= 0x100;
        }

        if (copy_ptr->iVisible.bitFogArea3)
        {
            section_p->fog = 1;
        }
        else if (copy_ptr->iVisible.bitFogArea4)
        {
            section_p->fog = 2;
        }
        else
        {
            section_p->fog = 0;
        }
    }
}

/*
================
SetupBackgroundSectionTexture

Takes over the designers' settings for the textures of single sections
================
*/
void SetupBackgroundSectionTexture(int object_number, VarList_Texture *pTextureVarList, int iElements)
{
    int i;
    VarList_Texture *copy_ptr;
    MODEL_SECTION_TYPE *section_p;
    MODEL_TYPE *model_p = &model_info[object_number];

    section_p = model_p->top_sections_p;

    if (!pTextureVarList)
    {
        return;
    }

    copy_ptr = pTextureVarList;

    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        section_p = &model_p->top_sections_p[copy_ptr->iRenderedObjectIndex];

        section_p->flags.mip_blur = copy_ptr->iTextureFlags.bitBlur;
        section_p->flags.NoMip = copy_ptr->iTextureFlags.bitNoMIP;
        section_p->flags.additive = copy_ptr->iTextureFlags.bitAdditive;
        section_p->flags.subtractive = copy_ptr->iTextureFlags.bitSubtract;
        section_p->flags.inclined_to_camera = copy_ptr->iTextureFlags.bitCamInc;
        if (section_p->flags.NoMip)
        {
            gNoMip_Count++;
        }
    }
}

/*
================
SetupBackgroundSectionVariables

Takes over what stands as text beside a mesh: how fast its texture moves along S and T (USCROLLS, VSCROLLS, for a second), and how fast the
pictures of an animated one change. 999 isn't a speed: the texture mirrors the surroundings
================
*/
void SetupBackgroundSectionVariables(MEFile *pFile)
{
    char *pStr;
    int iSubObject;
    float speed;
    MEChunkDummyData *pChunk;

    num_moving_sections = 0;

    pChunk = (MEChunkDummyData *) pFile->ChunkSearchFirst(ME_CHUNK_ERR, NULL);
    while (pChunk)
    {
        pStr = pFile->GetUserDataFromChunk("USCROLLS", pChunk);
        if (pStr)
        {
            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            moving_sections[num_moving_sections++] = &model_info[0].top_sections_p[iSubObject];
            speed = atof(pStr);
            if (speed == 999.0f)
            {
                model_info[0].top_sections_p[iSubObject].flags.uspecular = 1;
                model_info[0].top_sections_p[iSubObject].flags.tiledS = 1;
                model_info[0].top_sections_p[iSubObject].flags.tiledT = 1;
            }
            else
            {
                model_info[0].top_sections_p[iSubObject].uscroll = speed / 60.0f;
                model_info[0].top_sections_p[iSubObject].flags.tiledS = 1;
                model_info[0].top_sections_p[iSubObject].flags.tiledT = 1;
            }
        }

        pStr = pFile->GetUserDataFromChunk("VSCROLLS", pChunk);
        if (pStr)
        {
            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            moving_sections[num_moving_sections++] = &model_info[0].top_sections_p[iSubObject];
            speed = atof(pStr);
            if (speed == 999.0f)
            {
                model_info[0].top_sections_p[iSubObject].flags.vspecular = 1;
                model_info[0].top_sections_p[iSubObject].flags.tiledS = 1;
                model_info[0].top_sections_p[iSubObject].flags.tiledT = 1;
            }
            else
            {
                model_info[0].top_sections_p[iSubObject].vscroll = speed / 60.0f;
                model_info[0].top_sections_p[iSubObject].flags.tiledS = 1;
                model_info[0].top_sections_p[iSubObject].flags.tiledT = 1;
            }
        }

        pStr = pFile->GetUserDataFromChunk("ANIMATESPEED", pChunk);
        if (pStr)
        {
            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            moving_sections[num_moving_sections++] = &model_info[0].top_sections_p[iSubObject];
            speed = atof(pStr);
            model_info[0].top_sections_p[iSubObject].tex_animate_speed = speed;
            model_info[0].top_sections_p[iSubObject].flags.NoMip = 1;
        }

        pChunk = (MEChunkDummyData *) pChunk->pNext;
    }
}

/*
================
tgtProcessTextureWad

Makes the textures of a loaded WAD, the arena's or another model's. gTimings notes how long that took
================
*/
void tgtProcessTextureWad(int file, char *wad_ptr, int type, MASTER_ENUM model_enum, eTextureFlags free)
{
    MODEL_HANDLE model_handle;

    *(int *) &model_handle = model_enum;

    switch (model_handle.type)
    {
    case 1:     // an arena
        G_MIP_f = 1;

        new_load_texture_sections(file, wad_ptr, type, 0);

        gTimings.load_background_textures = gTimings.load_textures;

        G_MIP_f = 0;

        break;
    case 2:     // a character
    case 3:     // an effect
    case 4:     // a sprite
        tgtNew_LoadTextureRange(file, wad_ptr, type, free, 0);

        gTimings.load_character_textures = gTimings.load_textures;

        break;
    default:
        break;
    }
}

/*
================
tgtProcessObjectModel

Makes a model of any kind from its file, in the memory gCurrentAllocType, and enters it in gRenderModels. gModelLoad counts how much memory each
kind needs
================
*/
void tgtProcessObjectModel(void *file_buffer, MASTER_ENUM model_enum, int group)
{
    MODEL_HANDLE model_handle;
    void *data;
    int num_textures;
    int size;
    char *start_low_address;
    char *start_high_address;
    char *end_address;

    tgtStartTimer();
    gLoadGroup = group;

    start_low_address = Memory_CurrentBlock(gCurrentAllocType);
    start_high_address = Memory_CurrentBlock(HIGH_MEM);

    *(int *) &model_handle = model_enum;

    if (model_handle.type == 1 || model_handle.type == 2)
    {
        dummy.Initialise(file_buffer, true);

        if (model_handle.type == 1)
        {
            gpChunkContainer->Initialise(&dummy);

            gpVarLink->New_Initialise(&dummy);
        }

        dummy.m_pBH = (MEBinaryHeader_V2 *) file_buffer;
        num_textures = dummy.m_pBH->iTextureCount;
    }

    switch (model_handle.type)
    {
    case 1:     // an arena
        data = New_Process_Background(file_buffer, NULL);
        break;
    case 2:     // a character
        data = New_Process_Character(file_buffer);
        break;
    case 3:     // an effect
        g_pMeshManager->New_ProcessMesh((meshheader_t **) &data, (char *) file_buffer);
        break;
    case 4:     // a sprite
        data = g_pSpriteMan->ProcessSprite((char *) file_buffer);
        break;
    case 5:     // a sprite with a depth (SPRITE25)
        data = g_pSpriteMan->ProcessSprite((char *) file_buffer);
        break;
    case 6:
        break;
    default:
        break;
    }

    gRenderModels[model_handle.number].data = data;

    end_address = Memory_CurrentBlock(gCurrentAllocType);
    size = end_address - start_low_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_low[gModelLoad.current.type] += size;

    end_address = Memory_CurrentBlock(HIGH_MEM);
    size = start_high_address - end_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_high[gModelLoad.current.type] += size;

    gModelLoad.number++;
    gModelLoad.number_of_type[gModelLoad.current.type]++;
}

/*
================
tgtProcessObjectModelFaceAndHands

The second step for a fighter, whose first version tgtProcessObjectModel has made from the same file
================
*/
void tgtProcessObjectModelFaceAndHands(void *file_buffer, MASTER_ENUM model_enum, int group)
{
    MODEL_HANDLE model_handle;
    int num_textures;    // never read
    int size;
    char *start_low_address;
    char *start_high_address;
    char *end_address;
    char *output_p;

    gLoadGroup = group;

    start_low_address = Memory_CurrentBlock(gCurrentAllocType);
    start_high_address = Memory_CurrentBlock(HIGH_MEM);

    *(int *) &model_handle = model_enum;

    dummy.m_pBH = (MEBinaryHeader_V2 *) file_buffer;
    num_textures = dummy.m_pBH->iTextureCount;

    output_p = Process_Character_FaceAndHands(file_buffer, Memory_CurrentBlock(gCurrentAllocType));

    size = output_p - Memory_CurrentBlock(gCurrentAllocType);

    MEMORY_ALLOC(gCurrentAllocType, size, 17378);

    end_address = Memory_CurrentBlock(gCurrentAllocType);
    size = end_address - start_low_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_low[gModelLoad.current.type] += size;

    end_address = Memory_CurrentBlock(HIGH_MEM);
    size = start_high_address - end_address;
    gModelLoad.total_size += size;
    gModelLoad.total_size_type[gModelLoad.current.type] += size;
    gModelLoad.total_size_type_high[gModelLoad.current.type] += size;

    gModelLoad.number++;
    gModelLoad.number_of_type[gModelLoad.current.type]++;
}

/*
================
tgtResetBonePositions

Undoes what animations have done to the lengths of the bones
================
*/
void tgtResetBonePositions(int obj_index)
{
    int i;
    MODEL_STRUCT *model_info_p = (MODEL_STRUCT *) gRenderObjects[obj_index].instance_data;
    MODEL_HIERARCHY_TYPE *objP;

    objP = model_info_p->hier_p;

    for (i = 0; i < model_info_p->nhier; i++, objP++)
    {
        objP->local_translation[0] = objP->bone[0];
        objP->local_translation[1] = objP->bone[1];
        objP->local_translation[2] = objP->bone[2];
    }
}
