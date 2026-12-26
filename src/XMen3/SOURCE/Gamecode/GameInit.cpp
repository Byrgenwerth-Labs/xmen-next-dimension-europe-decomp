// GameInit.cpp -- sets up the game's systems, once at the start of the program and anew for each game, and takes them down again

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"
#include "header_inline.h"

ChunkContainer g_ClassChunkContainer;
VarLink g_ClassVarLink;
GamePhysic g_ClassGamePhysic;
DustSystem g_ClassDustSystem;

/*
================
InitPermanentGameData

What stays as long as the program runs: arrays, the directory of the archive, controllers and sound
================
*/
void InitPermanentGameData()
{
    Array_SystemInitialise();

    Init_WAD_Table();

    InitialiseControllers();

    pxSoundInitialise(BAR_END_SOUND);       // the end of the last group, so the number of all sounds

    PermanentRalphInitialisation();

    InitialiseGameArrays();
}

/*
================
DeInitPermanentGameData
================
*/
void DeInitPermanentGameData()
{
    pxSoundUnInitialise();
}

/*
================
InitGeneralGameData

Sets all systems up for a game, before its data is loaded
================
*/
void InitGeneralGameData()
{
    Memory_ResetBlock(SPU1_MEM);

    if (frontend_f == 0)
    {
        Local_Select_Arena_and_Characters();
    }

    SomeRalphInitialisation();

    RalphsSpriteInitialise();

    tgtInit_Sprites();
    tgtInit_Particles(1);
    tgtInit_Meshes();
    tgtInit_Beams();

    g_ClassGamePhysic.Init();
    InitGameTaskSystem();
    InitGameEventsSystem();

    PhysicsModelInit();

    ArenaParticles_InitGenerators();

    init_event_data();

    init_jump();
    init_default_reaction();
    Init_moves_to_anims();

    FX_InitCharacters();

    G_Free_Camera = 0;

    InitTransitionInstances();

    InitArenaSFX();
}

/*
================
GeneralGameInit4Fe

The part of InitGeneralGameData that the front end needs. Nothing calls it
================
*/
void GeneralGameInit4Fe()
{
    SomeRalphInitialisation();

    RalphsSpriteInitialise();

    tgtInit_Sprites();
    tgtInit_Particles(1);
    tgtInit_Meshes();

    init_event_data();

    init_jump();
    init_default_reaction();
    Init_moves_to_anims();
}

/*
================
PartialGameDataReset

Ends the particles, for a game that goes on with the data that is loaded
================
*/
void PartialGameDataReset()
{
    tgtInit_Particles(0);
}

/*
================
DeInitGeneralGameData

Frees everything that belongs to one game: sprites, textures, sounds, arrays and the blocks of memory
================
*/
void DeInitGeneralGameData()
{
    ReleaseFadeObject();

    ReleaseWideScreenObjects();

    BeamSystem_UnInitialize();

    EffectSystem_UnInitialize();

    tgtStart_Draw();
    tgtEnd_Draw();

    tgtFreeAllTexture();

    pxSound_ReleaseAllVoices(true);

    Array_FreeArrays();

    Array_PartialSystemReset();

    Memory_ResetAllBlocks();
}
