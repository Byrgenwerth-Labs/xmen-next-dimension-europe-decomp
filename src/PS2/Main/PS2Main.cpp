// PS2Main.cpp -- the start of the program: memory, the second processor and its modules, then the game

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"
#include "wad.h"
#include "header_inline.h"

CTextureManager *g_pTextureManager = NULL;
CSprite *g_pSpriteMan = NULL;
CParticleSystem *g_pParticleSystem = NULL;
CMeshManager *g_pMeshManager = NULL;
CBeamDraw *g_pBeamDraw = NULL;
int required_iop_list[7] = {
    FILE_IOP_SIO2MAN_IRX,
    FILE_IOP_PADMAN_IRX,
    FILE_IOP_LIBSD_IRX,
    FILE_IOP_SDRDRV_IRX,
    FILE_IOP_MCMEM_IRX,
    FILE_IOP_MCSERV_IRX,
    FILE_IOP_PXAUDIO_IRX
};
QWdata_t *g_pPacketSpace;

/*
================
SetColour

Shows a screen of one colour for 60 frames
================
*/
void SetColour(int r, int g, int b)
{
    int i;
    int oddFrame = 0;

    PutDispBuffer(pgDblBuff, oddFrame);
    PutDrawBuffer(pgDblBuff, oddFrame == 0, 0, 0);
    SetDispBuffer(pgDblBuff);
    sceGsSyncPath(0, 0);

    oddFrame = 1;
    PutDispBuffer(pgDblBuff, oddFrame);
    PutDrawBuffer(pgDblBuff, oddFrame == 0, 0, 0);
    SetDispBuffer(pgDblBuff);
    sceGsSyncPath(0, 0);

    ClearVRAM((unsigned char) r, (unsigned char) g, (unsigned char) b, 255);

    for (i = 0; i < 60; i++)
    {
        sceGsSyncV(0);
    }
}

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
            printf("Failed to load module %s in FILE %s, LINE %d\n", temp_buffer, __FILE__, 261);

            ASSERT_M(1==0, 266);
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
    g_pPacketSpace = (QWdata_t *) MEMORY_ALLOC(PROTECTED_LOW_MEM, 0x32000, 287);

    g_pTextureManager = (CTextureManager *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CTextureManager), 292);
    g_pTextureManager->Constructor();

    g_pSpriteMan = (CSprite *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CSprite), 296);
    g_pSpriteMan->Constructor();

    g_pParticleSystem = (CParticleSystem *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CParticleSystem), 300);
    g_pParticleSystem->Constructor();

    g_pMeshManager = (CMeshManager *) MEMORY_ALLOC(PROTECTED_LOW_MEM, sizeof(CMeshManager), 305);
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
    g_pBeamDraw = (CBeamDraw *) MEMORY_ALLOC(LOW_MEM, sizeof(CBeamDraw), 317);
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
    char temp_buffer[64];
    char *temp_p = NULL;

    tgtInitSystem();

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

        printf("\n");
        printf("Allocated Game Memory block at %x\n", temp_p);
        printf("Amount of memory available %dk\n", worked / 1024);
        printf("\n");

        // Without memory only a screen in changing colours is left
        if (!temp_p)
        {
            for (;;)
            {
                SetColour(rand() & 0xFF, rand() & 0xFF, rand() & 0xFF);
            }
        }

        Memory_Initialise(temp_p, temp_p + worked);
    }

    G_Pal_Flag = 0;
    GAME_FPS = 60;

    printf("Memory Low/High used %d\n", 0x2000000 - Memory_Available(LOW_MEM));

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
