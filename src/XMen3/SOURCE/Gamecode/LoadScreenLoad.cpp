// LoadScreenLoad.cpp -- loads the picture that stands on the screen while the game loads

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "sixty.h"
#include "header_inline.h"

/*
================
ProcessLoadingScreen

Makes a texture of the loaded picture, frees the file and has the picture drawn from now on. Called by the loader when the file is in memory
================
*/
int ProcessLoadingScreen(ASYNC_FILE_DEF *file_info_p)
{
    int textid;

    gCurrentAllocType = LOW_MEM;

    tgtSetTextureType(VRAM6_MEM);

    textid = tgtNew_CreateAndBindTexture(file_info_p->file, file_info_p->ptr, P2N_FILE, 1, 0);

    MEMORY_FREE(file_info_p->mem, file_info_p->length, 71);

    AddLoadingScreenUpdate(textid);

    return 1;
}

/*
================
LoadScreenStart

Puts the picture of the loading screen on the list of files to load
================
*/
void LoadScreenStart()
{
    Async_AddToLoadList(FILE_FRONT_SPRITES_LOADING_P2N, NULL, HIGH_MEM, NULL, ProcessLoadingScreen, (ASYNC_FLAGS) 0);
}
