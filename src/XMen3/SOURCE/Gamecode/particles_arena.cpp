// particles_arena.cpp -- the particles of the arenas: which effects each arena has, with their sounds, and what makes them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

// the effects of each arena: the particles, how long they come, and the sound that goes with them
_ARENA_PARTICLE_INFO ManhattanParticleEffectLookup[16] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_WHITE_DUST_BURST, 2, MANHATTAN_STR_BR02_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_BIG_EXPLOSION, 2, PYRO_END_SOUND, 10, 100, 60, 2000, 5000 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_PHONE_BREAK, 2, MANHATTAN_STR_MB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_SENTINEL_SPARK, 2, NO_SOUND, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_CAR_SMOKE, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_RAIL_SPARKS, -1, NO_SOUND, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_SMALL_DUST, 2, MANHATTAN_STR_TB01_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_BOX_BREAK, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_CAR_SMOKE, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_BONES_BREAK, 2, MANHATTAN_STR_BR01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_11, GLOBAL_PARTICLE_WHITE_DUST_BURST, 2, MANHATTAN_STR_TB02_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_BOX_BREAK, 2, MANHATTAN_STR_BR01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_SMALL_GLASS_BREAK, 2, MANHATTAN_STR_BG03_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_14, GLOBAL_PARTICLE_LAMP_SPARK, 2, NO_SOUND, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_15, GLOBAL_PARTICLE_SAVAGE_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_16, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 }
};
_ARENA_PARTICLE_INFO SavageParticleEffectLookup[14] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_WATER_FALL_MIST, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_WATER_FALL_MIST, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_WATER_FALL_MIST, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_WOOD_SPLINTERS, 2, -1, 0, 50, 60, 250, 500 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_SAVAGE_MIST, 2, SAVAGE_SAV_SP01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_SAVAGE_WATER, 2, SAVAGE_SAV_FT01_SOUND, 10, 50, 60, 250, 500 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_SAVAGE_MIST, 2, SAVAGE_SAV_SP01_SOUND, 10, 50, 60, 900, 4000 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_SAVAGE_WATER, 2, SAVAGE_SAV_WF02_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_SAVAGE_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_BONES_BREAK, 2, MANHATTAN_END_SOUND, 10, 75, 60, 1000, 5000 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_FOREST_MIST, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_11, GLOBAL_PARTICLE_ROCK_BREAK, 2, SAVAGE_SAV_RO01_SOUND, 10, 50, 60, 900, 3000 }
};
_ARENA_PARTICLE_INFO XMansionParticleEffectLookup[19] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_WOOD_SPLINTERS, 2, XMANSION_MAN_TB01FF_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_BENCH_SPLINTERS, 2, XMANSION_MAN_TB01FF_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_ELECTRIC_SPARKS, 2, XMANSION_MAN_EL01_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_FIREPLACE_FIRE, -1, XMANSION_MAN_FR01_SOUND, 10, 10, 60, 900, 3000 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_GRASS, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_CANDLE_FLAME, 2, XMANSION_MAN_CF01_SOUND, 5, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_FOUNTAIN_SPLASH, 2, NO_SOUND, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_JET_STEAM, 2, XMANSION_MAN_ST01_SOUND, -1, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_LEAVES_GREEN, 10, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_11, GLOBAL_PARTICLE_BIG_EXPLOSION, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_WOOD_SPLINTERS, 2, XMANSION_MAN_TB01FF_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_14, GLOBAL_PARTICLE_VASE, 2, XMANSION_MAN_VB01_SOUND, 10, 60, 60, 0, 0 },
    { ARENA_PARTICLE_15, GLOBAL_PARTICLE_LARGE_GLASS_BREAK, 2, XMANSION_MAN_BG01_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_16, GLOBAL_PARTICLE_FOUNTAIN_SPLASH2, 2, NO_SOUND, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_17, GLOBAL_PARTICLE_WHITE_DUST_BURST, 2, XMANSION_MAN_CB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_18, GLOBAL_PARTICLE_LEAVES_CONSTANT, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_19, GLOBAL_PARTICLE_JET_STEAM, 2, XMANSION_MAN_ST01_SOUND, 10, 50, 60, 900, 3000 }
};
_ARENA_PARTICLE_INFO DangerParticleEffectLookup[20] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_CLOUDS, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_TRACER_FIRE, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_RAIN, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_EXPLOSIONS, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_MUZZLE_FLASHES, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_GUN_TURRET, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_MIST, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_RAIN_SPLASH, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_BIG_EXPLOSION, 2, DANGER_DAN_CB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_EGYPT_TABLE, 2, DANGER_DAN_CB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_11, GLOBAL_PARTICLE_DARK_WOOD_SPLINTERS, 2, DANGER_DAN_CB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_BLUE_FLAME, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_14, GLOBAL_PARTICLE_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_15, GLOBAL_PARTICLE_SMALL_WATER_SPLASH, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_16, GLOBAL_PARTICLE_LARGE_WATER_SPLASH, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_17, GLOBAL_PARTICLE_DUST_BURST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_18, GLOBAL_PARTICLE_MUD_SPLASH, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_19, GLOBAL_PARTICLE_ARENA_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_20, GLOBAL_PARTICLE_CRATER_EXPLOSION, -1, -1, 0, 50, 60, 0, 0 }
};
_ARENA_PARTICLE_INFO SpaceParticleEffectLookup[6] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_CONSOLE_BREAK, 2, DANGER_END_SOUND, 5, 75, 60, 0, 0 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_BOX_BREAK, 2, SPACE_SPC_CB02_SOUND, 10, 40, 60, 0, 0 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_GAS_TUBE_BREAK, 2, SPACE_SPC_GB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_TUBE_SPARKS, 2, SPACE_SPC_EL02_SOUND, 10, 40, 60, 0, 0 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_ELECTRIC_SPARKS, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_GAS_TUBE_POOF, 2, -1, 0, 50, 60, 0, 0 }
};
_ARENA_PARTICLE_INFO MorlockParticleEffectLookup[22] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_BIRD_STATUE_BREAK, 2, MORLOCK_MOR_TC01_SOUND, 10, 50, 60, 200, 3000 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_BOX_BREAK, 2, SPACE_END_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_RED_BENCH_SPLINTERS, 2, MORLOCK_MOR_TB01_SOUND, 10, 50, 60, 500, 1200 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_RAIL_SPARKS, -1, -1, 0, 50, 60, 700, 10000 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_DIRTY_WATER_MIST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_DIRTY_WATER_SPLASH, 2, MORLOCK_MOR_FT01_SOUND, 9, 50, 40, 700, 3000 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_CRATE_BREAK, 2, MORLOCK_MOR_TB01_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_PHONE_BREAK, 2, MORLOCK_MOR_PH01_SOUND, 10, 50, 95, 700, 3000 },
    { ARENA_PARTICLE_11, GLOBAL_PARTICLE_BOX_BREAK, 2, SPACE_END_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_JET_STEAM, -1, -1, 0, 50, 60, 700, 7000 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_TRAIN_FIRE, -1, MORLOCK_MOR_RF01_SOUND, -1, 50, 60, 2000, 12000 },
    { ARENA_PARTICLE_14, GLOBAL_PARTICLE_DRIPPING_WATER, -1, MORLOCK_MOR_WT01_SOUND, -1, 50, 60, 1000, 7000 },
    { ARENA_PARTICLE_15, GLOBAL_PARTICLE_SENTINEL_SPARK, -1, MORLOCK_MOR_EL01_SOUND, -1, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_16, GLOBAL_PARTICLE_FAST_DRIP_WATER, -1, MORLOCK_MOR_WT02_SOUND, -1, 50, 75, 700, 7000 },
    { ARENA_PARTICLE_17, GLOBAL_PARTICLE_SMALL_GLASS_BREAK, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_18, GLOBAL_PARTICLE_BOX_BREAK, 2, SPACE_END_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_19, GLOBAL_PARTICLE_BRICK_BREAK, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_20, GLOBAL_PARTICLE_WHITE_DUST_BURST, 2, SPACE_END_SOUND, 10, 50, 60, 700, 7000 },
    { ARENA_PARTICLE_21, GLOBAL_PARTICLE_PIPE_STEAM, -1, -1, 0, 50, 60, 700, 7000 },
    { ARENA_PARTICLE_22, GLOBAL_PARTICLE_GROUND_MIST, -1, -1, 0, 50, 60, 0, 0 }
};
_ARENA_PARTICLE_INFO CitadelParticleEffectLookup[9] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_LAVA_BURSTS, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_LAVA_STEAM, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_ROCK_BITS, 2, CITADEL_CIT_RO01_SOUND, 10, 65, 60, 0, 0 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_FOREST_MIST, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_LAVA_BUBBLES, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_BOX_BREAK, 2, MORLOCK_END_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_ROCK_BITS, 2, CITADEL_CIT_RB01_SOUND, 10, 60, 60, 0, 0 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 }
};
_ARENA_PARTICLE_INFO EgyptParticleEffectLookup[13] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_SMALL_DUST, 2, EGYPT_TMB_DS01_SOUND, 10, 10, 70, 700, 3000 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_COFFIN_BITS, 2, EGYPT_TMB_BR02_SOUND, 10, 90, 60, 700, 3000 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_TORCH, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_HUGE_TORCH, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_BLUE_FLAME, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_FIREPLACE_FIRE, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_SMOKE, -1, -1, 0, 50, 60, 0, 0 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_BOX_BREAK, 2, EGYPT_TMB_TB01_SOUND, 10, 80, 60, 700, 3000 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_GOLD_BOX_BREAK, 2, EGYPT_TMB_TB01_SOUND, 10, 80, 50, 700, 3000 },
    { ARENA_PARTICLE_11, GLOBAL_PARTICLE_BIRD_STATUE_BREAK, 2, EGYPT_TMB_BR02_SOUND, 10, 80, 55, 700, 3000 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_EGYPT_TABLE, 2, EGYPT_TMB_TB01_SOUND, 10, 80, 57, 700, 3000 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_BIG_STATUE_BREAK, 2, EGYPT_TMB_BR02_SOUND, 10, 80, 50, 700, 3000 }
};
_ARENA_PARTICLE_INFO BarParticleEffectLookup[14] = {
    { ARENA_PARTICLE_1, GLOBAL_PARTICLE_RED_BENCH_SPLINTERS, 2, BAR_BAR_TB01_SOUND, 10, 50, 60, 500, 1200 },
    { ARENA_PARTICLE_2, GLOBAL_PARTICLE_SMALL_DUST, 2, BAR_BAR_TB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_3, GLOBAL_PARTICLE_WOOD_SPLINTERS, 2, BAR_BAR_BR01_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_4, GLOBAL_PARTICLE_LARGE_GLASS_BREAK, 2, BAR_BAR_BG01_SOUND, 10, 50, 60, 900, 3000 },
    { ARENA_PARTICLE_5, GLOBAL_PARTICLE_DUST_BURST, 2, BAR_BAR_BR02_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_6, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, BAR_BAR_TB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_7, GLOBAL_PARTICLE_VERY_SMALL_DUST, 2, BAR_BAR_PB01_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_8, GLOBAL_PARTICLE_WOOD_SPLINTERS, 2, BAR_BAR_TB01_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_9, GLOBAL_PARTICLE_DUST_BURST, 2, BAR_BAR_TB03_SOUND, 10, 50, 60, 0, 0 },
    { ARENA_PARTICLE_10, GLOBAL_PARTICLE_BOX_BREAK, 2, BAR_BAR_TB03_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_CRATE_BREAK, 2, BAR_BAR_BR01_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_WHITE_DUST_BURST, 2, BAR_BAR_TB03_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_12, GLOBAL_PARTICLE_CRATE_BREAK, 2, BAR_BAR_BR01_SOUND, 10, 50, 60, 700, 3000 },
    { ARENA_PARTICLE_13, GLOBAL_PARTICLE_WHITE_DUST_BURST, 2, BAR_BAR_EB01_SOUND, 10, 50, 60, 700, 3000 }
};

ARENA_PARTICLE_SOUND g_ArenaParticleSounds[27];
_ARENA_PARTICLE_GEN g_ArenaParticleGens[100];

/*
================
ArenaParticles_InitGenerators
================
*/
void ArenaParticles_InitGenerators()
{
    memset(g_ArenaParticleGens, 0, sizeof(g_ArenaParticleGens));
    memset(g_ArenaParticleSounds, 0, sizeof(g_ArenaParticleSounds));

    AddGameTask(ArenaParticles_UpdateGenerators);
}

/*
================
ArenaParticles_AddGenerator

Makes a generator with these settings at vecPos, for 30 frames at first. vecEnd isn't used. NULL when there is no room
================
*/
ARENA_PARTICLE_GEN *ArenaParticles_AddGenerator(float *vecPos, float *vecEnd, PARTICLECOMMAND_t *pDesc)
{
    ARENA_PARTICLE_GEN *pGen;

    pGen = g_ArenaParticleGens;

    for (int iGen = 0; iGen < 100; iGen++, pGen++)
    {
        if (!pGen->bAlive)
        {
            if (pDesc)
            {
                pDesc->pGObj = NULL;
                pDesc->nSubObj = -2;
            }

            pGen->pGenerator = Particle_Add_Generator(pDesc);
            if (!pGen->pGenerator)
            {
                return NULL;
            }

            pGen->pGenerator->generator.SetLocation(vecPos[0], vecPos[1], vecPos[2]);
            pGen->bAlive = true;
            pGen->iLifeTimer = 30;
            pGen->fnUpdateHandler = NULL;
            pGen->fnRemoveHandler = NULL;
            return pGen;
        }
    }

    return NULL;
}

/*
================
ArenaParticles_RemoveGenerator
================
*/
void ArenaParticles_RemoveGenerator(ARENA_PARTICLE_GEN *pGen)
{
    Particle_Destroy_Generator(&pGen->pGenerator->generator);

    if (pGen->pGenerator->generator.m_pGObj)
    {
        pGen->pGenerator->generator.m_pGObj->header.free = 1;
    }

    pGen->bAlive = false;
    pGen->iLifeTimer = 0;
    pGen->pGenerator = NULL;
    pGen->pUserData = NULL;
}

/*
================
ArenaParticles_UpdateGenerators

Game task: a generator makes particles only while the fight is in a part of the arena where it can be seen. It goes when its time is
over (-1: never). Each effect plays its sound in intervals, from the first generator that asks for it
================
*/
void ArenaParticles_UpdateGenerators(GameTask *pGameTask)
{
    ARENA_PARTICLE_GEN *pGen;
    ARENA_PARTICLE_SOUND *pArenaSound;

    pGen = g_ArenaParticleGens;

    for (int iGen = 0; iGen < 100; iGen++, pGen++)
    {
        ARENA_PARTICLE_INFO *pArenaParticleInfo;

        if (pGen->bAlive)
        {
            if ((pGen->iVisibleFlags >> Background_Sub_Number) & 1)
            {
                pGen->pGenerator->generator.m_bPaused = false;
            }
            else
            {
                pGen->pGenerator->generator.m_bPaused = true;
                continue;
            }

            if (pGen->fnUpdateHandler)
            {
                pGen->fnUpdateHandler(pGen);
            }

            pArenaParticleInfo = pGen->pArenaParticleInfo;
            if (pArenaParticleInfo && pArenaParticleInfo->iSoundEffectID != -1)
            {
                int iArenaParticleEffectID = pArenaParticleInfo->eArenaParticleEffect;

                pArenaSound = &g_ArenaParticleSounds[iArenaParticleEffectID];
                if (!pArenaSound->bActive)
                {
                    pArenaSound->bActive = true;
                    pArenaSound->iSoundEffectID = pArenaParticleInfo->iSoundEffectID;
                    pArenaSound->iSoundFrameInterval = pArenaParticleInfo->iSoundFrameInterval;
                    pArenaSound->iSoundFrameIntervalCurrent = pArenaParticleInfo->iSoundFrameInterval;
                    pArenaSound->iSoundVolume = pArenaParticleInfo->iSoundVolume;
                    pArenaSound->iSoundPitch = pArenaParticleInfo->iSoundPitch;
                    pArenaSound->iSoundMinDist = pArenaParticleInfo->iSoundMinDist;
                    pArenaSound->iSoundMaxDist = pArenaParticleInfo->iSoundMaxDist;

                    pxMath_CopyVector(pArenaSound->vecPosition, pGen->vecPosition);
                }
            }

            if (pGen->iLifeTimer != -1)
            {
                pGen->iLifeTimer--;
                if (pGen->iLifeTimer == 0)
                {
                    if (pGen->fnRemoveHandler)
                    {
                        pGen->fnRemoveHandler(pGen);
                        pGen->bAlive = false;
                    }

                    ArenaParticles_RemoveGenerator(pGen);
                }
            }
        }
    }

    pArenaSound = g_ArenaParticleSounds;

    for (int iSoundEffect = 0; iSoundEffect < ARENA_PARTICLE_TOTAL_COUNT; iSoundEffect++, pArenaSound++)
    {
        if (pArenaSound->bActive == true)
        {
            if (pArenaSound->iSoundFrameIntervalCurrent == pArenaSound->iSoundFrameInterval)
            {
                PlayPositionalSound(pArenaSound->iSoundEffectID, pArenaSound->iSoundVolume, pArenaSound->iSoundPitch,
                        pArenaSound->iSoundMinDist, pArenaSound->iSoundMaxDist, pArenaSound->vecPosition);
            }

            if (pArenaSound->iSoundFrameIntervalCurrent > 0)
            {
                pArenaSound->iSoundFrameIntervalCurrent--;
                if (pArenaSound->iSoundFrameIntervalCurrent == 0)
                {
                    pArenaSound->bActive = false;
                }
            }
            else if (pArenaSound->iSoundFrameIntervalCurrent < 0)
            {
                pArenaSound->iSoundFrameIntervalCurrent++;
            }
        }
    }
}

/*
================
ArenaParticles_StartEffect

Starts an effect of the arena that is loaded: the first entry of its table with this number. Bit n of iVisibleFlags: it can be seen from
part n. False when it couldn't be started
================
*/
bool ArenaParticles_StartEffect(ARENA_PARTICLE_EFFECT eArenaParticleEffect, float *vecPosition, float *vecDir,
        int iVisibleFlags, void *pUserData, void (*pUpdateFunction)(_ARENA_PARTICLE_GEN *),
        void (*pRemoveFunction)(_ARENA_PARTICLE_GEN *))
{
    int iEffectListCount;
    PARTICLECOMMAND_t parCom;
    ARENA_PARTICLE_GEN *pArenaGen;
    ARENA_PARTICLE_INFO *pParticleEffect;
    pxVec4f vecEnd;

    switch (Background_Number)
    {
    case 4:
        iEffectListCount = sizeof(ManhattanParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = ManhattanParticleEffectLookup;
        break;
    case 5:
        iEffectListCount = sizeof(SavageParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = SavageParticleEffectLookup;
        break;
    case 6:
        iEffectListCount = sizeof(XMansionParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = XMansionParticleEffectLookup;
        break;
    case 7:
        iEffectListCount = sizeof(DangerParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = DangerParticleEffectLookup;
        break;
    case 8:
        iEffectListCount = sizeof(SpaceParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = SpaceParticleEffectLookup;
        break;
    case 9:
        iEffectListCount = sizeof(MorlockParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = MorlockParticleEffectLookup;
        break;
    case 10:
        iEffectListCount = sizeof(CitadelParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = CitadelParticleEffectLookup;
        break;
    case 11:
        iEffectListCount = sizeof(EgyptParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = EgyptParticleEffectLookup;
        break;
    case 12:
        iEffectListCount = sizeof(BarParticleEffectLookup) / sizeof(ARENA_PARTICLE_INFO);
        pParticleEffect = BarParticleEffectLookup;
        break;
    }

    pxMath_AddVector(vecEnd, vecPosition, vecDir);

    for (int iEffect = 0; iEffect < iEffectListCount; iEffect++, pParticleEffect++)
    {
        if (pParticleEffect->eArenaParticleEffect == eArenaParticleEffect)
        {
            if (!Particle_Get_Stored_Effect(0, pParticleEffect->eGlobalParticleID, &parCom))
            {
                return false;
            }

            pArenaGen = ArenaParticles_AddGenerator(vecPosition, vecEnd, &parCom);
            if (!pArenaGen)
            {
                return false;
            }

            pArenaGen->pUserData = pUserData;
            pArenaGen->fnUpdateHandler = pUpdateFunction;
            pArenaGen->fnRemoveHandler = pRemoveFunction;
            pArenaGen->iLifeTimer = pParticleEffect->iFrameLifeTime;
            pArenaGen->iVisibleFlags = iVisibleFlags;
            pArenaGen->iArenaParticleEffect = iEffect;
            pArenaGen->pArenaParticleInfo = pParticleEffect;

            pxMath_CopyVector(pArenaGen->vecPosition, vecPosition);

            if (gParticleBodge)
            {
                pArenaGen->pGenerator->generator.m_bArenaParticle = true;
                pArenaGen->pGenerator->generator.m_nVisibleFlags = iVisibleFlags;
            }

            return true;
        }
    }

    return true;
}

/*
================
ArenaParticles_VariablesSetup

Starts the effects that the file of the arena asks for, each at a thing of the arena or at the first point of a path
================
*/
void ArenaParticles_VariablesSetup(VarList_Particles *pParticlesList, int iParticlesListCount,
        VarList_Visible *pVisibleList, int iVisibleListCount)
{
    int iVisible;
    int iParticleEffectBits;
    int iParticleEffectID;
    GS_Object_Type tempObj;
    pxVec4f vecPosition;
    pxVec4f vecDirection = { 0.0f, -1.0f, 0.0f, 1.0f };

    for (int iCount = 0; iCount < iParticlesListCount; iCount++, pParticlesList++)
    {
        VarList_Visible *pVisList;

        iParticleEffectBits = *(int *) &pParticlesList->iParticles;
        iParticleEffectBits >>= 2;

        for (int iBits = 0; iBits < 32; iBits++, iParticleEffectBits >>= 1)
        {
            if (iParticleEffectBits & 1)
            {
                iParticleEffectID = iBits;
                break;
            }
        }

        if (!gpChunkContainer->IsGameChunkPtrASpline(pParticlesList->iChunkIndex))
        {
            tgtGet_Sub_Object_Position(&G_Objects[0], &tempObj, pParticlesList->iRenderedObjectIndex, 0, 0, 0);

            vecPosition[0] = tempObj.x;
            vecPosition[1] = tempObj.y;
            vecPosition[2] = tempObj.z;
        }
        else
        {
            GAME_CHUNK_SPLINE *pSplineData;

            pSplineData = (GAME_CHUNK_SPLINE *) gpChunkContainer->GetGameChunkPtrFromChunkID(
                    pParticlesList->iChunkIndex)->pData;
            if (pSplineData)
            {
                vecPosition[0] = pSplineData->pPoints[0].x;
                vecPosition[1] = pSplineData->pPoints[0].y;
                vecPosition[2] = pSplineData->pPoints[0].z;
            }
        }

        pVisList = pVisibleList;
        iVisible = 0;

        for (int iVisCount = 0; iVisCount < iVisibleListCount; iVisCount++, pVisList++)
        {
            if (pVisList->iChunkIndex == pParticlesList->iChunkIndex)
            {
                iVisible = *(int *) &pVisList->iVisible;
                break;
            }
        }

        if (iVisible)
        {
            ArenaParticles_StartEffect((ARENA_PARTICLE_EFFECT) iParticleEffectID, vecPosition, vecDirection,
                    iVisible, NULL, NULL, NULL);
        }
    }
}
