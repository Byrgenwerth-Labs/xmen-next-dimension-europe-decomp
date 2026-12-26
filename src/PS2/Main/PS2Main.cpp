// PS2Main.cpp -- the start of the program: memory, the second processor and its modules, then the game

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"
#include "../../PS2/Renderer/path3.h"
#include "../renderer/character/Edge.h"
#include "wad.h"
#include "hierarchy.h"
#include "header_inline.h"

CTextureManager *g_pTextureManager = NULL;
CSprite *g_pSpriteMan = NULL;
CParticleSystem *g_pParticleSystem = NULL;
CMeshManager *g_pMeshManager = NULL;
CBeamDraw *g_pBeamDraw = NULL;
QWdata_t *g_pPacketSpace;

int required_iop_list[7] = {
    FILE_IOP_SIO2MAN_IRX,
    FILE_IOP_PADMAN_IRX,
    FILE_IOP_LIBSD_IRX,
    FILE_IOP_SDRDRV_IRX,
    FILE_IOP_MCMEM_IRX,
    FILE_IOP_MCSERV_IRX,
    FILE_IOP_PXAUDIO_IRX
};

/*
================
LoadIOPModules

Loads the programs of the second processor: pads, sound and memory card
================
*/
void LoadIOPModules()
{
    int i;
    char temp_buffer[64];

    if (!sceSifGetSreg(0))
    {
        printf("SIF was not initialised\n");
        sceSifInitRpc(0);
    }

    for (i = 0; i < sizeof(required_iop_list) / sizeof(required_iop_list[0]); i++)
    {
        CreateFileName(temp_buffer, required_iop_list[i], FILE_HEADER | FILE_TAIL);

        if (sceSifLoadModule(temp_buffer, 0, "") < 0)
        {
            printf("Failed to load module %s in FILE %s, LINE %d\n", temp_buffer, __FILE__, 277);
        }
    }

    return;
}

/*
================
PermanentRalphInitialisation

Makes the managers of textures, sprites, particles and meshes, which stay as long as the program runs, and the memory for their packets
================
*/
void PermanentRalphInitialisation()
{
    g_pPacketSpace = (QWdata_t *) MEMORY_ALLOC(PROTECTED_LOW_MEM, 0x32000, 303);

    g_pTextureManager = (CTextureManager *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CTextureManager), 308);
    g_pTextureManager->Constructor();

    g_pSpriteMan = (CSprite *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CSprite), 312);
    g_pSpriteMan->Constructor();

    g_pParticleSystem = (CParticleSystem *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CParticleSystem), 316);
    g_pParticleSystem->Constructor();

    g_pMeshManager = (CMeshManager *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CMeshManager), 321);
    g_pMeshManager->Constructor();
}

/*
================
SomeRalphInitialisation

Makes the manager of beams. Its memory is given back after each game, so this is called at the start of each
================
*/
void SomeRalphInitialisation()
{
    g_pBeamDraw = (CBeamDraw *) MEMORY_ALLOC(LOW_MEM, sizeof(CBeamDraw), 333);
    g_pBeamDraw->Constructor();
}

/*
================
main

First the memory, then the second processor with its programs, then the game. argc and argv aren't used
================
*/
int main(int argc, char **argv)
{
    char *temp_p = NULL;
    char temp_buffer[64];

    tgtInitSystem();

    // The European television picture
    G_Pal_Flag = 1;
    GAME_FPS = 50;
    SCREEN_HEIGHT = 256;

    tgtInitGraphics();
    tgtSet_Resolution(SCREEN_WIDTH, SCREEN_HEIGHT);
    ClearVRAM(0, 0, 0, 0);

    // Find the largest block of memory that can be had: one more step as long as it works, and after a failure half the step
    {
        int worked;
        int start;
        int size;
        int max;
        int adjust;

        worked = 0;
        start = 0;
        size = 0x1A00000;
        max = 0x1FFBC00;
        adjust = 0x40000;

        for (;;)
        {
            if (max > start + size)
            {
                temp_p = (char *) malloc(size);
            }

            if (!temp_p)
            {
                if (worked)
                {
                    if (adjust == 0x2000)
                    {
                        // Leave 16 KB to malloc
                        worked -= 0x4000;

                        temp_p = (char *) malloc(worked);

                        break;
                    }
                    else
                    {
                        adjust /= 2;
                    }
                }

                size -= adjust;
            }
            else
            {
                worked = size;

                start = (int) temp_p;

                free(temp_p);

                size += adjust;

                temp_p = NULL;
            }
        }


        Memory_Initialise(temp_p, temp_p + worked);
    }


    CD_Initialise(0);

    sceSifInitRpc(0);

    // Start the second processor again, with the system that is on the disc
    CreateFileName(temp_buffer, FILE_IOP_IOP_IMG, FILE_HEADER | FILE_TAIL);

    while (!sceSifRebootIop(temp_buffer))
    {
    }

    while (!sceSifSyncIop())
    {
    }

    CD_Initialise(0);

    sceSifInitRpc(0);

    LoadIOPModules();

    sceSifInitRpc(0);

    CD_Initialise(1);

    tgtInitTimer();

    InitPermanentGameData();

    GameMain();

    DeInitPermanentGameData();
}
