// PanelLoad.cpp -- example for compare.py and match: a header with an inline function that nothing calls. Its text stands in the constants all the same, and the game has it

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

PANEL_TEXTURE_DEF load_panel_texture_info[2];

/*
================
ProcessPanelTexture

Called when a texture of the panel has been read: makes a texture of the file, notes its number in panel_texture_list and frees the file's memory
================
*/
int ProcessPanelTexture(ASYNC_FILE_DEF *file_info_p)
{
    PANEL_TEXTURE_DEF *load_p;
    PANELTEXTUREINFO *texture_p;

    load_p = (PANEL_TEXTURE_DEF *) file_info_p->data;
    gCurrentAllocType = 0;
    texture_p = &panel_texture_list[load_p->id];
    tgtSetTextureType(load_p->type);
    texture_p->texnum = tgtNew_CreateAndBindTexture(file_info_p->file, file_info_p->ptr, texture_p->type, 1, 0);
    MEMORY_FREE(file_info_p->mem, file_info_p->length, 89);
    return 1;
}

/*
================
LoadPanelTextures

Puts a texture of panel_texture_list on the list of the files to load. iFlag is its index there
================
*/
void LoadPanelTextures(int iFlag)
{
    PANEL_TEXTURE_DEF *load_p;

    load_p = &load_panel_texture_info[iFlag];
    load_p->id = iFlag;
    load_p->type = 9;
    Async_AddToLoadList(panel_texture_list[iFlag].file, NULL, HIGH_MEM, load_p, ProcessPanelTexture, (ASYNC_FLAGS) 0);
}
