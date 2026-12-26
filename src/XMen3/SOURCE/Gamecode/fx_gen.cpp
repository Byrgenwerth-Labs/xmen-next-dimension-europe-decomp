// fx_gen.cpp -- starts the effects of hits and blocks

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
func_001C1088

The same as StartBlockEffect, for the blows that func_00144120 takes care of
================
*/
void func_001C1088(float x, float y, float z)
{
    pxVec4f vecOrg;
    pxVec4f vecDir;
    PARTICLECOMMAND_t *pCommand;

    pxMath_SetFVector(vecOrg, x, y, z, 1.0f);
    pxMath_SetFVector(vecDir, 0.0f, 0.0f, 0.0f, 1.0f);

    pCommand = Particle_Get_Stored_Effect(0, GLOBAL_PARTICLE_BLOCK_SPRITE, NULL);
    if (!(pCommand->nEffectFlags & 0x2000))
    {
        pCommand->nEffectFlags |= 0x10;
    }

    tgtAdd_In_Particles(pCommand, vecOrg, vecDir);
}

/*
================
StartBlockEffect

Starts the particles of a blocked blow at this place, in front of everything
================
*/
void StartBlockEffect(float x, float y, float z)
{
    pxVec4f vecOrg;
    pxVec4f vecDir;
    PARTICLECOMMAND_t *pCommand;                // our name

    pxMath_SetFVector(vecOrg, x, y, z, 1.0f);
    pxMath_SetFVector(vecDir, 0.0f, 0.0f, 0.0f, 1.0f);

    pCommand = Particle_Get_Stored_Effect(0, GLOBAL_PARTICLE_BLOCK_SPRITE, NULL);
    if (!(pCommand->nEffectFlags & 0x2000))
    {
        pCommand->nEffectFlags |= 0x10;
    }

    tgtAdd_In_Particles(pCommand, vecOrg, vecDir);
}

/*
================
StartHitParticleEffect

Starts a stored particle effect at this place. group: 0 the game's own effects, 1 the arena's, 2 and 3 those of the two characters. type is the
number in the group. It is drawn in front of everything, unless it is one that goes behind
================
*/
void StartHitParticleEffect(int x, int y, int z, int group, int type)
{
    pxVec4f vecOrg;
    pxVec4f vecDir;
    PARTICLECOMMAND_t *pCommand;                // our name

    pxMath_SetFVector(vecOrg, x, y, z, 1.0f);
    pxMath_SetFVector(vecDir, 0.0f, 0.0f, 0.0f, 1.0f);

    pCommand = Particle_Get_Stored_Effect(group, type, NULL);
    if (!(pCommand->nEffectFlags & 0x2000))
    {
        pCommand->nEffectFlags |= 0x10;
    }

    tgtAdd_In_Particles(pCommand, vecOrg, vecDir);
}

/*
================
Start_HitParticle1_Sprite

Starts the particles of a hit at this place, in front of everything. The velocity isn't used
================
*/
void Start_HitParticle1_Sprite(int x, int y, int z, int vx, int vy, int vz)
{
    pxVec4f vecOrg;
    pxVec4f vecDir;
    PARTICLECOMMAND_t *pCommand;                // our name

    pxMath_SetFVector(vecOrg, x, y, z, 1.0f);
    pxMath_SetFVector(vecDir, 0.0f, 0.0f, 0.0f, 1.0f);

    pCommand = Particle_Get_Stored_Effect(0, GLOBAL_PARTICLE_HIT_SPRITE, NULL);
    if (!(pCommand->nEffectFlags & 0x2000))
    {
        pCommand->nEffectFlags |= 0x10;
    }

    tgtAdd_In_Particles(pCommand, vecOrg, vecDir);
}

/*
================
StartHitParticle1Effect

A hit with a random velocity from -16 to 15 in each direction. damage_type isn't used
================
*/
void StartHitParticle1Effect(int x, int y, int z, int damage_type)
{
    Start_HitParticle1_Sprite(x, y, z, (rand_pete() & 0x1F) - 16, (rand_pete() & 0x1F) - 16, (rand_pete() & 0x1F) - 16);
}

/*
================
ClearAllFX

Ends all particles, beams and trails of both characters at once
================
*/
void ClearAllFX()
{
    g_KillEffects_f = 4;

    ProcessCharEffectTrigger(&G_Objects[1], 0, 0, CHARACTER_FX_KILL_PARTICLES_INSTANT, 0, 0, 0, 0);
    ProcessCharEffectTrigger(&G_Objects[2], 0, 0, CHARACTER_FX_KILL_PARTICLES_INSTANT, 0, 0, 0, 0);

    func_00116108();
    func_0017C8C0();

    tgtInit_Particles(0);

    g_KillEffects_f = 0;
}
