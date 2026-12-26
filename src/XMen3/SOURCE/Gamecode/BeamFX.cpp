// BeamFX.cpp -- the beams that characters shoot: how the next one looks, its start, and what it meets

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

/*
================
BeamFX::setColor1

The colour of the next beam, in the order in which the beams have it: alpha, blue, green, red
================
*/
void BeamFX::setColor1(unsigned char alpha, unsigned char red, unsigned char green, unsigned char blue)
{
    color1[0] = alpha;
    color1[1] = blue;
    color1[2] = green;
    color1[3] = red;
}

/*
================
BeamFX::setColor2

Its second colour, in the same order
================
*/
void BeamFX::setColor2(unsigned char alpha, unsigned char red, unsigned char green, unsigned char blue)
{
    color2[0] = alpha;
    color2[1] = blue;
    color2[2] = green;
    color2[3] = red;
}

/*
================
BeamFX::setOffset

Where the next beam starts, relative to the limb
================
*/
void BeamFX::setOffset(short xOffset, short yOffset, short zOffset)
{
    offset[0] = xOffset;
    offset[1] = yOffset;
    offset[2] = zOffset;
    offset[3] = 0;
}

/*
================
BeamFX::setFadeFlags
================
*/
void BeamFX::setFadeFlags(short fadespeed, short beamflags)
{
    flags = beamflags;
    fadeSpeed = fadespeed;
}

/*
================
BeamFX::setScaleAndSizeSizeLim
================
*/
void BeamFX::setScaleAndSizeSizeLim(short beamscale, short sizelimit, short beamsize)
{
    scale = beamscale;
    sizeLimit = sizelimit;
    size = beamsize;
}

/*
================
TriggerBeamHitParticle

Shows the particles of a beam that has hit something. They come from the file of the player who shot it
================
*/
void TriggerBeamHitParticle(GS_Object_Type *pObject, beamdesc_t *pBeam, float *vecPos)
{
    int pfx_type;
    pxVec4f vecDir;

    pxMath_SetFVector(vecDir, 0.0f, 0.0f, 0.0f, 1.0f);

    if (pObject->object_number == 1)
    {
        pfx_type = 2;
    }
    else
    {
        pfx_type = 3;
    }

    tgtAdd_In_Particles(Particle_Get_Stored_Effect(pfx_type, pBeam->nHitParticle, NULL), vecPos, vecDir);
}

/*
================
BeamFX::Beam_HitOccurred

Whether a beam of this fighter has just hit. It shows the beam's particles there and is reported once, and only for beams that have such
particles
================
*/
bool BeamFX::Beam_HitOccurred(G_Object_Type *pObject)
{
    bool flag = false;
    pxVec4f line_start;
    pxVec4f line_end;
    beamdesc_t *pBeam;

    if (BeamSystem_ActiveBeams())
    {
        BeamSystem_ResetStartObjectIterator();

        while ((pBeam = BeamSystem_GetBeamByStartObject(pObject)) != NULL)
        {
            if (pBeam->nFlags & 0x2000)
            {
                if (pBeam->nHitParticle >= 0)
                {
                    flag = true;
                    BeamSystem_BuildBeamLine(pBeam, line_start, line_end);
                    TriggerBeamHitParticle((GS_Object_Type *) pObject, pBeam, line_end);
                }
                pBeam->nFlags &= ~0x2000;
                break;
            }
        }
    }

    return flag;
}

/*
================
BeamFX::KillCharacterBeams

Ends all beams of this fighter
================
*/
void BeamFX::KillCharacterBeams(G_Object_Type *pObject)
{
    if (BeamSystem_ActiveBeams())
    {
        beamdesc_t *pBeam;

        BeamSystem_ResetStartObjectIterator();

        while ((pBeam = BeamSystem_GetBeamByStartObject(pObject)) != NULL)
        {
            BeamSystem_KillBeam(pBeam);
        }
    }
}

/*
================
BeamFX::startBeam

Shoots a beam from a limb as the last commands have set it, and clears the settings. It goes through aimedSubObject, or in the
direction of setBeamDirection when that was called. False when there is no room
================
*/
bool BeamFX::startBeam(G_Object_Type *pObject, unsigned char subObject, unsigned char aimedSubObject, short lifeTime,
        int texture)
{
    GS_Object_Type *pTargetObject;
    beamdesc_t beamDesc;
    GS_Object_Type aimObj;
    GS_Object_Type firingObj;
    float beamScale;
    beamdesc_t *pSysBeam;

    pTargetObject = GetAvailableObject();

    if (!pTargetObject)
    {
        return false;
    }

    pTargetObject->hidden_f = 1;
    memset(&beamDesc, 0, sizeof(beamdesc_t));

    beamDesc.nSubObject1 = subObject;
    beamDesc.fLifetime = lifeTime;
    beamDesc.nTexNum = tgtGetTextureHandle(texture);

    memcpy(beamDesc.pnColor, color1, sizeof(pxVec4i));
    memcpy(beamDesc.pnColor2, color2, sizeof(pxVec4i));

    beamDesc.fScale = scale * 0.5f;
    beamDesc.fSize = size;
    beamDesc.fSizeLimit = sizeLimit;
    beamDesc.nFlags = flags;
    beamDesc.nFadeSpeed = fadeSpeed;

    if (pObject->flipped_f)
    {
        offset[0] = -offset[0];
    }

    beamDesc.pfOffset[0] = offset[0];
    beamDesc.pfOffset[1] = offset[1];
    beamDesc.pfOffset[2] = offset[2];
    beamDesc.pfOffset[3] = offset[3];

    tgtGet_Sub_Object_Position(pObject, &firingObj, subObject, offset[0], offset[1], offset[2]);

    beamScale = 6144.0f;

    if (!useDirection)
    {
        tgtGet_Sub_Object_Position(pObject, &aimObj, aimedSubObject, 0, 0, 0);
        beamDesc.nSubObject2 = aimedSubObject;

        direction[0] = aimObj.x - firingObj.x;
        direction[1] = aimObj.y - firingObj.y;
        direction[2] = aimObj.z - firingObj.z;

        beamScale = -6144.0f;
    }
    else
    {
        float fx;
        float fz;
        float fSinY;
        float fCosY;

        if (pObject->flipped_f)
        {
            direction[2] = -direction[2];
        }

        aimObj.x = firingObj.x;
        aimObj.y = firingObj.y;
        aimObj.z = firingObj.z;

        fSinY = rsin(pObject->yr);
        fCosY = rcos(pObject->yr);

        fx = (fSinY * direction[0] + fCosY * direction[2]) / 4096.0f;
        fz = (fCosY * direction[0] + (-fSinY * direction[2])) / 4096.0f;

        direction[0] = fx;
        direction[2] = fz;
    }

    pxMath_Normalize(direction, direction);
    pxMath_ScaleVector(direction, direction, beamScale);

    pTargetObject->x = aimObj.x + direction[0];
    pTargetObject->y = aimObj.y + direction[1];
    pTargetObject->z = aimObj.z + direction[2];

    beamDesc.pStartObject = pObject;
    beamDesc.pEndObject = pTargetObject;
    beamDesc.nPriority = 3;

    beamDesc.nHitParticle = hit_particle;
    beamDesc.nHitBeamTime = hit_beamtime;
    beamDesc.nHitFadef = hit_fade_f;

    BeamSystem_SetBeamLine(&beamDesc);
    CheckInitialBeamToCharacterCollision(&beamDesc, pObject);

    pSysBeam = BeamSystem_CreateBeam(&beamDesc);

    reset();

    return pSysBeam != NULL;
}

/*
================
BeamFX::setBeamDirection

The next beam goes in this direction, relative to that of the fighter
================
*/
void BeamFX::setBeamDirection(short x, short y, short z)
{
    useDirection = true;

    direction[0] = x;
    direction[1] = y;
    direction[2] = z;
}

/*
================
BeamFX::setHitParticle

The particles that the next beam shows when it hits (-1: none), and how it goes on after that
================
*/
void BeamFX::setHitParticle(int particle, int lifetime, int fade_f)
{
    hit_particle = particle;
    hit_beamtime = lifetime;
    hit_fade_f = fade_f;
}

/*
================
BeamFX::reset

Clears the settings for the next beam
================
*/
void BeamFX::reset()
{
    useDirection = false;
    fadeSpeed = sizeLimit = 0;
    texture = 0;
    flags = distance = 0;
    scaleSpeed = scale = size = 0.0f;
    memset(color1, 0, sizeof(pxVec4i));
    memset(color2, 0, sizeof(pxVec4i));
    memset(offset, 0, sizeof(pxVec4i));
    memset(direction, 0, sizeof(pxVec4f));
    hit_particle = -1;
    hit_beamtime = 0;
    hit_fade_f = 0;
}
