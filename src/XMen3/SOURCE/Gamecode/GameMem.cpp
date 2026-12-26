// GameMem.cpp -- divides the graphics memory and the main memory into the blocks that the game loads into

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "header_inline.h"

// The blocks of the graphics memory in their order, with their sizes in bytes
VRAM_INIT_DEF vram_init_list[6] = {
    { VRAM1_MEM, 87040, 1 },
    { VRAM4_MEM, 0x64000, 0 },
    { VRAM5_MEM, 0x55000, 0 },
    { VRAM6_MEM, 0x7D000, 0 },
    { VRAM2_MEM, 0x4B000, 0 },
    { VRAM3_MEM, 0x4B000, 0 }
};

/*
================
InitialiseVRAMDataBlocks

Lays the blocks for textures one behind the other in the graphics memory. guess: what lies in front of them are the frame buffers
================
*/
void InitialiseVRAMDataBlocks()
{
    int i;
    int count;
    char *ptr = (char *) 0x21C000;
    VRAM_INIT_DEF *def;

    def = vram_init_list;

    count = 6;

    for (i = 0; i < count; i++)
    {
        Memory_SetBlock(def->type, ptr, def->size, 1, def->resetable);

        ptr += def->size;

        def++;
    }

    // The same memory once more as one block: from the start of block 4 to the end of block 3
    Memory_SetBlock(VRAM7_MEM, Memory_CurrentBlock(VRAM4_MEM),
            Memory_CurrentBlock(VRAM3_MEM) - Memory_CurrentBlock(VRAM4_MEM) + 0x4B000, 1, 0);

    return;
}

/*
================
InitialiseObjectDataBlocks

Reserves the block for the arena and other objects
================
*/
void InitialiseObjectDataBlocks()
{
    char *ptr = MEMORY_ALLOC(LOW_MEM, 0xA32000, 129);

    Memory_SetBlock(USER1_MEM, ptr, 0xA32000, 1, 0);

    return;
}

/*
================
InitialiseCharacterDataBlocks

Reserves a block of main memory and one of the sound chip's memory for each of the two characters
================
*/
void InitialiseCharacterDataBlocks()
{
    char *ptr = MEMORY_ALLOC(LOW_MEM, 0x432000, 151);

    Memory_SetBlock(USER2_MEM, ptr, 0x432000, 1, 0);

    ptr = MEMORY_ALLOC(SPU1_MEM, 0x7D000, 163);

    Memory_SetBlock(SPU2_MEM, ptr, 0x7D000, 1, 0);

    ptr = MEMORY_ALLOC(LOW_MEM, 0x432000, 174);

    Memory_SetBlock(USER3_MEM, ptr, 0x432000, 1, 0);

    ptr = MEMORY_ALLOC(SPU1_MEM, 0x7D000, 186);

    Memory_SetBlock(SPU3_MEM, ptr, 0x7D000, 1, 0);
    return;
}
