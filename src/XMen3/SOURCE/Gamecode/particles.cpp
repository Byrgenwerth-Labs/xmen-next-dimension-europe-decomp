// particles.cpp -- the generators of particles: the files that describe them, the commands of animations, and how they make and move particles

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

pxVec4f g_VecZero = { 0.0f, 0.0f, 0.0f, 1.0f };
int load_particle_count;
PARTICLECOMMAND_s g_pGlobalParticleEffects[4][MAX_GLOBAL_EFFECTS];
PARTICLECOMMAND_t g_ParticleCommand;
GENERATOR_ARRAY_DEF_t g_ManagedGens;
PARTICLE_ARRAY_DEF_t m_ManagedParticles;
particle_globals_t g_GlobalParticleVars;
LOAD_PARTICLE_DEF load_particle_info[MAX_LOAD_PARTICLES];

/*
================
New_Particle_Add_Subwad_To_Globals

Reads all kinds of particles from a file. nSlot: 0 those that all share, 1 those of the arena, 2 and 3 those of the two characters
================
*/
void New_Particle_Add_Subwad_To_Globals(char *pLoadAddr, int nSlot)
{
    int nCount;
    int nDataLen;
    char *pData;

    g_GlobalParticleVars.nNumEffects[nSlot] = 0;

    nCount = GetWadFileCount(pLoadAddr);

    switch (nSlot)
    {
    case 2:
        g_GlobalParticleVars.nStartChar1 = g_GlobalParticleVars.nNumEffects[2];
        break;
    case 3:
        g_GlobalParticleVars.nStartChar2 = g_GlobalParticleVars.nNumEffects[3];
        break;
    case 1:
        g_GlobalParticleVars.nStartMap = g_GlobalParticleVars.nNumEffects[1];
        break;
    case 0:
        g_GlobalParticleVars.nStartGlobal = g_GlobalParticleVars.nNumEffects[0];
        break;
    }

    for (int i = 0; i < nCount; i++)
    {
        GetWadFileInformation(pLoadAddr, i, &pData, &nDataLen);

        PX_ASSERT(g_GlobalParticleVars.nNumEffects[nSlot] < MAX_GLOBAL_EFFECTS, 91);

        Particle_Get_Command_From_File(pData, nDataLen, &g_pGlobalParticleEffects[nSlot][g_GlobalParticleVars.nNumEffects[nSlot]++]);
    }

    switch (nSlot)
    {
    case 2:
        g_GlobalParticleVars.nEndChar1 = g_GlobalParticleVars.nNumEffects[2];
        break;
    case 3:
        g_GlobalParticleVars.nEndChar2 = g_GlobalParticleVars.nNumEffects[3];
        break;
    case 1:
        g_GlobalParticleVars.nEndMap = g_GlobalParticleVars.nNumEffects[1];
        break;
    case 0:
        g_GlobalParticleVars.nEndGlobal = g_GlobalParticleVars.nNumEffects[0];
        break;
    }
}

/*
================
ProcessLoadedParticles

A file of particles has been loaded: reads it and gives its memory back
================
*/
int ProcessLoadedParticles(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_PARTICLE_DEF *load_p;

    load_p = (LOAD_PARTICLE_DEF *) file_info_p->data;

    gCurrentAllocType = load_p->mem;

    New_Particle_Add_Subwad_To_Globals(file_info_p->ptr, load_p->type);

    MEMORY_FREE(file_info_p->mem, file_info_p->length, 169);

    return 1;
}

/*
================
Particle_Load_General_Data

Asks for the file of particles that all share. Those that were known before are forgotten
================
*/
void Particle_Load_General_Data()
{
    PX_ASSERT(load_particle_count < MAX_LOAD_PARTICLES, 183);

    memset(&g_GlobalParticleVars, 0, sizeof(g_GlobalParticleVars));

    load_particle_info[load_particle_count].type = 0;
    load_particle_info[load_particle_count].mem = LOW_MEM;

    Async_AddToLoadList(FILE_EFFECTS_GLOBAL_PARTICLES_WAD, NULL, LOW_MEM,
            &load_particle_info[load_particle_count], ProcessLoadedParticles, (ASYNC_FLAGS) 0);

    load_particle_count++;
}

/*
================
Particle_Load_Object_Data

Asks for the particles of the arena (type 1) or a character (2 and 3)
================
*/
void Particle_Load_Object_Data(int file, int type, int mem)
{
    PX_ASSERT(load_particle_count < MAX_LOAD_PARTICLES, 217);

    load_particle_info[load_particle_count].type = type;
    load_particle_info[load_particle_count].mem = mem;

    Async_AddToLoadList(file, NULL, mem, &load_particle_info[load_particle_count], ProcessLoadedParticles, (ASYNC_FLAGS) 0);

    load_particle_count++;
}

/*
================
Particle_Trigger_Event

A command about particles in an animation. The commands fill in g_ParticleCommand, or take one of the known kinds of particles, until
PARTICLE_CREATE_TRIGGER makes a generator of it
================
*/
void Particle_Trigger_Event(G_Object_Type *object_p, unsigned int nTrigger, unsigned int nArg)
{
    CParticleGenerator *pGen;
    PARTICLECOMMAND_t *pStoredCommand;

    if (nTrigger >= PARTICLE_LOADCHARACTER_TRIGGER)
    {
        Particle_Set_Attribute(object_p, nTrigger, nArg);
    }

    switch (nTrigger)
    {
    case PARTICLE_CREATE_TRIGGER:
        g_ParticleCommand.pGObj = object_p;
        Particle_Add_Generator(&g_ParticleCommand);
        memset(&g_ParticleCommand, 0, sizeof(g_ParticleCommand));
        break;
    case PARTICLE_START_TRIGGER:
        if (g_ParticleCommand.pGen)
        {
            g_ParticleCommand.pGen->SetPause(false);
        }
        g_ParticleCommand.bPaused = false;
        break;
    case PARTICLE_STOP_TRIGGER:
        if (g_ParticleCommand.pGen)
        {
            g_ParticleCommand.pGen->SetPause(true);
        }
        g_ParticleCommand.bPaused = true;
        break;
    case PARTICLE_LINK_TRIGGER:
        g_ParticleCommand.nSubObj = nArg;
        break;
    case PARTICLE_KILL_TRIGGER:
        if (g_ParticleCommand.pGen)
        {
            Particle_Destroy_Generator(g_ParticleCommand.pGen);
        }
        break;
    case PARTICLE_RESET_TRIGGER:
        memset(&g_ParticleCommand, 0, sizeof(g_ParticleCommand));
        break;
    case PARTICLE_LABEL_TRIGGER:
        g_ParticleCommand.nUID = nArg;
        break;
    case PARTICLE_LOADCHARACTER_TRIGGER:
        pStoredCommand = Particle_Get_Stored_Effect(object_p->object_number + 1, nArg, NULL);
        if (pStoredCommand)
        {
            g_ParticleCommand = *pStoredCommand;
        }
        break;
    case PARTICLE_LOADMAP_TRIGGER:
        pStoredCommand = Particle_Get_Stored_Effect(1, nArg, NULL);
        if (pStoredCommand)
        {
            g_ParticleCommand = *pStoredCommand;
        }
        break;
    case PARTICLE_LOADGLOBAL_TRIGGER:
        pStoredCommand = Particle_Get_Stored_Effect(0, nArg, NULL);
        if (pStoredCommand)
        {
            g_ParticleCommand = *pStoredCommand;
        }
        break;
    case PARTICLE_GETLABEL_TRIGGER:
        pGen = Particle_Find_Generator(nArg, NULL);
        if (pGen)
        {
            g_ParticleCommand.pGen = pGen;
            Particle_Get_Attributes(&g_ParticleCommand);
        }
        g_ParticleCommand.pGen = pGen;
        break;
    }
}

/*
================
Particle_Set_Attribute

The commands of an animation that change one setting of g_ParticleCommand
================
*/
void Particle_Set_Attribute(G_Object_Type *object_p, unsigned int nTrigger, unsigned int nArg)
{
    switch (nTrigger)
    {
    case PARTICLE_ATTRIB_TEXTURE_TRIGGER:
        g_ParticleCommand.nTextureID = nArg;
        break;
    case PARTICLE_ATTRIB_LIFE_TRIGGER:
        g_ParticleCommand.fLifetime = nArg;
        break;
    case PARTICLE_ATTRIB_DELAY_TRIGGER:
        g_ParticleCommand.nDelay = nArg;
        break;
    case PARTICLE_ATTRIB_MAX_TRIGGER:
        g_ParticleCommand.nMaxParticles = nArg;
        break;
    case PARTICLE_ATTRIB_MULTIPLE_TRIGGER:
        g_ParticleCommand.nMultiple = nArg;
        break;
    case PARTICLE_ATTRIB_STARTSIZE_TRIGGER:
        g_ParticleCommand.fStartSize = nArg;
        break;
    case PARTICLE_ATTRIB_ENDSIZE_TRIGGER:
        g_ParticleCommand.fEndSize = nArg;
        break;
    case PARTICLE_ATTRIB_SPEED_TRIGGER:
        g_ParticleCommand.nSpeed = nArg;
        break;
    case PARTICLE_ATTRIB_ROTSPEED_TRIGGER:
        g_ParticleCommand.fRotationSpeed = nArg;
        break;
    case PARTICLE_ATTRIB_DEVANGLE_TRIGGER:
        g_ParticleCommand.fDevAngle = nArg;
        break;
    case PARTICLE_ATTRIB_DEVFADE_TRIGGER:
        g_ParticleCommand.fDevFade = nArg;
        break;
    case PARTICLE_ATTRIB_DEVORIGIN_TRIGGER:
        g_ParticleCommand.fDevOrg = nArg;
        break;
    case PARTICLE_ATTRIB_DEVSCALE_TRIGGER:
        g_ParticleCommand.fDevScale = nArg;
        break;
    case PARTICLE_ATTRIB_DEVSIZE_TRIGGER:
        g_ParticleCommand.fDevSize = nArg;
        break;
    case PARTICLE_ATTRIB_DEVSPEED_TRIGGER:
        g_ParticleCommand.fDevSpeed = nArg;
        break;
    case PARTICLE_ATTRIB_DEVLIFE_TRIGGER:
        g_ParticleCommand.fDevLife = nArg;
        break;
    case PARTICLE_ATTRIB_DEVROT_TRIGGER:
        g_ParticleCommand.fDevRotate = nArg;
        break;
    case PARTICLE_ATTRIB_COLOR1_TRIGGER:
        g_ParticleCommand.pnColor1[0] = (nArg >> 24) & 0xFF;
        g_ParticleCommand.pnColor1[1] = (nArg >> 16) & 0xFF;
        g_ParticleCommand.pnColor1[2] = (nArg >> 8) & 0xFF;
        g_ParticleCommand.pnColor1[3] = nArg & 0xFF;
        break;
    case PARTICLE_ATTRIB_COLOR2_TRIGGER:
        g_ParticleCommand.pnColor2[0] = (nArg >> 24) & 0xFF;
        g_ParticleCommand.pnColor2[1] = (nArg >> 16) & 0xFF;
        g_ParticleCommand.pnColor2[2] = (nArg >> 8) & 0xFF;
        g_ParticleCommand.pnColor2[3] = nArg & 0xFF;
        break;
    case PARTICLE_ATTRIB_DEVDELAY_TRIGGER:
        g_ParticleCommand.fDevDelay = nArg;
        break;
    case PARTICLE_ATTRIB_TEXEND_TRIGGER:
        g_ParticleCommand.nEndFrame = nArg;
        break;
    case PARTICLE_ATTRIB_TEXANIM_TRIGGER:
        g_ParticleCommand.nAnimSpeed = nArg;
        break;
    case PARTICLE_ATTRIB_FLAGS_TRIGGER:
        g_ParticleCommand.nEffectFlags = nArg;
        break;
    case PARTICLE_ATTRIB_ADDFLAGS_TRIGGER:
        g_ParticleCommand.nEffectFlags |= nArg;
        break;
    case PARTICLE_ATTRIB_REMOVEFLAGS_TRIGGER:
        g_ParticleCommand.nEffectFlags &= ~nArg;
        break;
    case PARTICLE_ATTRIB_GENFLAGS_TRIGGER:
        g_ParticleCommand.nGenFlags = nArg;
        break;
    case PARTICLE_ATTRIB_ADDGENFLAGS_TRIGGER:
        g_ParticleCommand.nGenFlags |= nArg;
        break;
    case PARTICLE_ATTRIB_REMOVEGENFLAGS_TRIGGER:
        g_ParticleCommand.nGenFlags &= ~nArg;
        break;
    case PARTICLE_ATTRIB_LERPDELAY_TRIGGER:
        g_ParticleCommand.nLerpDelay = nArg;
        break;
    case PARTICLE_ATTRIB_EASEIN_TRIGGER:
        g_ParticleCommand.nEaseIn = nArg;
        break;
    case PARTICLE_ATTRIB_WEIGHT_TRIGGER:
        g_ParticleCommand.nWeight = nArg;
        break;
    }
}

/*
================
CParticleGenerator::CParticleGenerator
================
*/
CParticleGenerator::CParticleGenerator()
{
    Constructor();
}

/*
================
CParticleGenerator::Constructor
================
*/
void CParticleGenerator::Constructor()
{
    m_nDelay = 5;
    m_nMaxParticles = 1;
    m_nLastEmission = 0;
    pxMath_SetFVector(m_pfFwd, 0.0f, -1.0f, 0.0f, 0.0f);

    m_pGObj = &G_Objects[1];
    m_bOverridePause = false;
}

/*
================
CParticleGenerator::~CParticleGenerator
================
*/
CParticleGenerator::~CParticleGenerator()
{
}

/*
================
CParticleGenerator::CreateParticle

Makes a new particle with the settings of the generator, each changed by chance as the m_fDev members say (when its flag is set).
nNum: which of the particles of this frame it is; those of a generator that moves are spread over the way that it has gone
================
*/
void CParticleGenerator::CreateParticle(particledesc_t *pParticle, int nNum)
{
    int i;
    pxVec4f vecFwd;

    memset(pParticle, 0, sizeof(particledesc_t));
    pParticle->pGen = this;

    pParticle->nSpeed = m_nSpeed;
    pParticle->fLifetime = m_fLifetime;

    pParticle->fStartSize = m_fStartSize;
    pParticle->fEndSize = m_fEndSize;
    pParticle->fTimestamp = loop;
    pParticle->fTimestamp2 = 0.0f;
    pParticle->nLerpHold = m_nLerpDelay;
    pParticle->nEaseIn = m_nEaseIn;
    pParticle->nWeight = m_nWeight;

    pParticle->fRotationSpeed = m_fRotationSpeed;

    if (m_nGenFlags & 0x4000000)
    {
        m_nEffectsFlags |= 0x40000000;
    }

    pParticle->nEffectFlags = m_nEffectsFlags;

    if (!(m_nGenFlags & 0x1000000))
    {
        if (m_nGenFlags & 0x80000000)
        {
            pxVec4f vec;
            float fLen;
            float fSegLength;

            pxMath_SubVector(vec, m_pfLocation, m_pfOldLocation);
            fLen = pxMath_VectorLength(vec);
            pxMath_Normalize(vec, vec);

            fSegLength = fLen / m_nMultiple;

            pxMath_ScaleVector(vec, vec, fSegLength * nNum);
            pxMath_AddVector(pParticle->pfOrigin, vec, m_pfOldLocation);
        }
        else if (!pParticle->pGen)
        {
            pxMath_CopyVector(pParticle->pfOrigin, m_pfLocation);
        }
        else
        {
            pParticle->pfOrigin[0] = pParticle->pfOrigin[1] = pParticle->pfOrigin[2] = 0.0f;
            pParticle->pfOrigin[3] = 1.0f;
        }
    }
    else
    {
        int nRange;

        // anywhere in the box around the object, at its lower end
        if (!(m_nEffectsFlags & 0x40000000))
        {
            nRange = abs((int) (m_pGObj->maxbounds[0] - m_pGObj->minbounds[0]));
            pParticle->pfOrigin[0] = rand_pete() % nRange + (m_pGObj->minbounds[0] + m_pGObj->x);

            nRange = abs((int) (m_pGObj->maxbounds[2] - m_pGObj->minbounds[2]));
            pParticle->pfOrigin[2] = rand_pete() % nRange + (m_pGObj->minbounds[2] + m_pGObj->z);

            pParticle->pfOrigin[1] = m_pGObj->minbounds[1] + m_pGObj->y;
            pParticle->pfOrigin[3] = 1.0f;
        }
    }

    if (m_nGenFlags & 0x2000000)
    {
        pParticle->fStartSize += rand_pete() % ((int) m_fDevSize * 2) - (int) m_fDevSize;

        if (pParticle->fStartSize <= 0.0f)
        {
            pParticle->fStartSize = 0.0f;
        }
    }

    if (m_nGenFlags & 0x8000)
    {
        pParticle->nSpeed += (int) ((rand_pete() % ((int) m_fDevSpeed * 2) - (int) m_fDevSpeed) * 0.1f);
    }

    pxMath_CopyVector(vecFwd, m_pfFwd);

    if (m_nGenFlags & 0x20000)
    {
        for (i = 0; i < 3; i++)
        {
            vecFwd[i] += (rand_pete() % ((int) m_fDevAngle * 2) - (int) m_fDevAngle) * 0.01f;
        }

        pxMath_Normalize(vecFwd, vecFwd);
    }

    if (m_nGenFlags & 0x2000)
    {
        float fY;

        fY = pParticle->pfOrigin[1];

        for (i = 0; i < 3; i++)
        {
            pParticle->pfOrigin[i] += (rand_pete() % ((int) m_fDevOrg * 2) - (int) m_fDevOrg) * 0.01f;
        }

        if (m_nGenFlags & 0x10000000)
        {
            pParticle->pfOrigin[1] = fY;
        }
    }

    if (m_nGenFlags & 0x4000)
    {
        pParticle->fLifetime += (rand_pete() % ((int) m_fDevLife * 2) - (int) m_fDevLife) * 0.1f;

        if (pParticle->fLifetime <= 0.0f)
        {
            pParticle->fLifetime = 0.0f;
        }
    }

    // BUG: pnColor2 is set again below, so m_fDevFade changes nothing
    if (m_nGenFlags & 0x10000)
    {
        pParticle->pnColor2[3] += (int) ((rand_pete() % ((int) m_fDevFade * 2) - (int) m_fDevFade) * 0.1f);

        if (pParticle->pnColor2[3] < 0)
        {
            pParticle->pnColor2[3] = 1;
        }
    }

    if (m_nGenFlags & 0x20000000)
    {
        pParticle->fEndSize += (rand_pete() % ((int) m_fDevScale * 2) - (int) m_fDevScale) * 0.1f;

        if (pParticle->fEndSize < 0.0f)
        {
            pParticle->fEndSize = 1.0f;
        }
    }

    if (m_nGenFlags & 0x800000)
    {
        pParticle->fRotationSpeed += (rand_pete() % ((int) m_fDevRotate * 2) - (int) m_fDevRotate) * 0.1f;
    }

    if (!(m_nGenFlags & 0x8))
    {
        if (!(m_nEffectsFlags & 0x4000000))
        {
            pxMath_ScaleVector(pParticle->pfVel, vecFwd, m_nSpeed * 0.01f);
        }
        else
        {
            // towards the middle
            pxVec4f tempVec;

            if (pParticle->pGen)
            {
                pxMath_SubVector(tempVec, g_VecZero, pParticle->pfOrigin);
            }
            else
            {
                pxMath_SubVector(tempVec, m_pfLocation, pParticle->pfOrigin);
            }
            pxMath_Normalize(pParticle->pfVel, tempVec);
            pxMath_ScaleVector(pParticle->pfVel, pParticle->pfVel, m_nSpeed * 0.01f);
        }
    }
    else
    {
        // in all directions
        pxMath_CopyVector(pParticle->pfVel, vecFwd);

        for (int i = 0; i < 3; i++)
        {
            pParticle->pfVel[i] = rand_pete() % 512 - 256;
        }

        pxMath_Normalize(pParticle->pfVel, pParticle->pfVel);
        pxMath_ScaleVector(pParticle->pfVel, pParticle->pfVel, m_nSpeed * 0.01f);
    }

    if (m_nGenFlags & 0x10000000)
    {
        pParticle->pfVel[1] = 0.0f;
    }

    pParticle->pnColor[0] = pParticle->pnColor1[0] = m_pnColor1[0];
    pParticle->pnColor[1] = pParticle->pnColor1[1] = m_pnColor1[1];
    pParticle->pnColor[2] = pParticle->pnColor1[2] = m_pnColor1[2];
    pParticle->pnColor[3] = pParticle->pnColor1[3] = m_pnColor1[3];

    pParticle->pnColor2[0] = m_pnColor2[0];
    pParticle->pnColor2[1] = m_pnColor2[1];
    pParticle->pnColor2[2] = m_pnColor2[2];
    pParticle->pnColor2[3] = m_pnColor2[3];

    pParticle->nStartFrame = pParticle->nTextureID = m_nTextureID;
    pParticle->nEndFrame = pParticle->nStartFrame + m_nEndFrame + 1;
    pParticle->nAnimSpeed = m_nAnimSpeed;

    pParticle->fSize = pParticle->fStartSize;

    if (m_nEffectsFlags & 0x100)
    {
        if (m_nEffectsFlags & 0x200)
        {
            pParticle->fAngle = rand_pete() % 360;
        }
        else
        {
            int nRnd;

            nRnd = rand_pete() % 4;
            pParticle->fAngle = nRnd * 2;
        }
    }
    else
    {
        pParticle->fAngle = 0.0f;
    }

    if (m_nGenFlags & 0x4)
    {
        m_nDelay = m_nRealDelay + (int) (float) (rand_pete() % ((int) m_fDevDelay * 2) - (int) m_fDevDelay);

        if (m_nDelay <= 0)
        {
            m_nDelay = 1;
        }
    }

    m_nNumParticles++;

    m_nLastEmission = loop;

    if (!(m_nEffectsFlags & 0x40000000))
    {
        Set_Position(pParticle);
    }
}

/*
================
CParticleGenerator::IsReadyToEmit

Whether it is time for the next particle
================
*/
bool CParticleGenerator::IsReadyToEmit()
{
    if (m_bOverridePause)
    {
        return false;
    }

    if (m_bPaused)
    {
        return false;
    }

    if (m_nGenFlags & 0x1)
    {
        if (m_fGenLife <= 0.0f)
        {
            return false;
        }
    }

    if (m_nNumParticles < m_nMaxParticles)
    {
        return (loop - m_nLastEmission) >= m_nDelay;
    }

    return false;
}

/*
================
CParticleGenerator::Initialize

The settings of a generator that nobody has told anything
================
*/
void CParticleGenerator::Initialize()
{
    m_fLifetime =
    m_fStartSize =
    m_fEndSize =
    m_fDevSize =
    m_fDevFade =
    m_fDevScale =
    m_fDevOrg =
    m_fDevAngle =
    m_fDevSpeed =
    m_fDevLife =
    m_fDevRotate =
    m_fDevDelay = 0.0f;

    m_nEffectsFlags =
    m_nSpeed =
    m_nMultiple =
    m_nEndFrame =
    m_nTextureID =
    m_nLerpDelay =
    m_nEaseIn =
    m_nWeight =
    m_nAnimSpeed =
    m_nUID =
    m_nSubObj =
    m_bPaused = false;

    m_nActiveParticles = 0;
    m_bStopEmitting = false;
    m_bHidden = false;
    m_bArenaParticle = false;

    m_nDelay = m_nRealDelay = 5;
    m_nMaxParticles = 25;
    m_nLastEmission = 0;
    m_nNumParticles = 0;

    pxMath_SetFVector(m_pfFwd, 0.0f, -1.0f, 0.0f, 0.0f);

    m_pGObj = &G_Objects[1];

    m_pfLocation[0] = m_pGObj->x;
    m_pfLocation[1] = m_pGObj->y;
    m_pfLocation[2] = m_pGObj->z;

    m_fDevSize = 1.0f;
    m_fDevFade = 1.0f;
    m_fDevScale = 1.0f;
    m_fDevOrg = 1.0f;
    m_fDevAngle = 1.0f;
    m_fDevSpeed = 1.0f;
    m_fDevRotate = 1.0f;
    m_fDevLife = 1.0f;

    m_nAnimSpeed = 1;
    m_nWeight = 100;

    m_pfLocation[3] = 1.0f;

    pxMath_ScaleVector(m_pfLocation, m_pfLocation, 20.0f);
    pxMath_CopyVector(m_pfOldLocation, m_pfLocation);

    m_bOverridePause = false;
    m_bPaused = false;
    m_pEffect = NULL;
    m_nSubObj = -2;
}

/*
================
CParticleGenerator::Initialize

Takes the settings of a command
================
*/
void CParticleGenerator::Initialize(PARTICLECOMMAND_t *pDesc)
{
    m_nActiveParticles = 0;
    m_bStopEmitting = false;
    m_bArenaParticle = false;

    m_pGObj = pDesc->pGObj;
    m_nDelay = pDesc->nDelay;
    m_nRealDelay = pDesc->nDelay;
    m_nMaxParticles = pDesc->nMaxParticles;
    m_nEffectsFlags = pDesc->nEffectFlags;
    m_nSpeed = pDesc->nSpeed;
    m_fLifetime = pDesc->fLifetime;
    m_fStartSize = pDesc->fStartSize;
    m_fEndSize = pDesc->fEndSize;
    m_nUID = pDesc->nUID;
    m_nSubObj = pDesc->nSubObj;
    m_bPaused = pDesc->bPaused;
    m_nMultiple = pDesc->nMultiple;
    m_nEndFrame = pDesc->nEndFrame;
    m_nTextureID = pDesc->nTextureID;
    m_nLerpDelay = pDesc->nLerpDelay;
    m_nEaseIn = pDesc->nEaseIn;
    m_nWeight = pDesc->nWeight;

    m_nAnimSpeed = pDesc->nAnimSpeed;
    if (!m_nAnimSpeed)
    {
        m_nAnimSpeed = 1;
    }

    m_nNumParticles = 0;

    m_pnColor1[0] = pDesc->pnColor1[0];
    m_pnColor1[1] = pDesc->pnColor1[1];
    m_pnColor1[2] = pDesc->pnColor1[2];
    m_pnColor1[3] = pDesc->pnColor1[3];

    m_pnColor2[0] = pDesc->pnColor2[0];
    m_pnColor2[1] = pDesc->pnColor2[1];
    m_pnColor2[2] = pDesc->pnColor2[2];
    m_pnColor2[3] = pDesc->pnColor2[3];

    m_pfOffset[0] = pDesc->pfOffset[0];
    m_pfOffset[1] = pDesc->pfOffset[1];
    m_pfOffset[2] = pDesc->pfOffset[2];

    m_fDevSize = pDesc->fDevSize;
    m_fDevFade = pDesc->fDevFade;
    m_fDevScale = pDesc->fDevScale;
    m_fDevOrg = pDesc->fDevOrg;
    m_fDevAngle = pDesc->fDevAngle;
    m_fDevSpeed = pDesc->fDevSpeed;
    m_fDevLife = pDesc->fDevLife;
    m_fDevRotate = pDesc->fDevRotate;
    m_fDevDelay = pDesc->fDevDelay;

    if (m_fDevSize <= 0.0f)
    {
        m_fDevSize = 1.0f;
    }
    if (m_fDevFade <= 0.0f)
    {
        m_fDevFade = 1.0f;
    }
    if (m_fDevScale <= 0.0f)
    {
        m_fDevScale = 1.0f;
    }
    if (m_fDevOrg <= 0.0f)
    {
        m_fDevOrg = 1.0f;
    }
    if (m_fDevAngle <= 0.0f)
    {
        m_fDevAngle = 1.0f;
    }
    if (m_fDevSpeed <= 0.0f)
    {
        m_fDevSpeed = 1.0f;
    }
    if (m_fDevLife <= 0.0f)
    {
        m_fDevLife = 1.0f;
    }
    if (m_fDevRotate <= 0.0f)
    {
        m_fDevRotate = 1.0f;
    }
    if (m_fDevDelay <= 0.0f)
    {
        m_fDevDelay = 1.0f;
    }

    m_pfOffset[0] = pDesc->pfOffset[0];
    m_pfOffset[1] = pDesc->pfOffset[1];
    m_pfOffset[2] = pDesc->pfOffset[2];

    m_nGenFlags = pDesc->nGenFlags;

    if (!(m_nGenFlags & 0x01000000))
    {
        pxMath_SetFVector(m_pfFwd, 0.0f, -1.0f, 0.0f, 1.0f);
    }
    else
    {
        pxMath_SetFVector(m_pfFwd, 0.0f, 1.0f, 0.0f, 1.0f);
    }

    if (m_pGObj)
    {
        pxMath_SetFVector(m_pfLocation, m_pGObj->x, m_pGObj->y, m_pGObj->z, 1.0f);
    }

    pxMath_CopyVector(m_pfOldLocation, m_pfLocation);

    if (!pDesc->pGen)
    {
        m_nLastEmission = 0;
        m_nNumParticles = 0;
    }

    m_pEffect = NULL;

    m_nAnim = pDesc->iAnim;
    m_nCollisionRange = pDesc->iCollisionRange;
}

/*
================
CParticleGenerator::Update

Follows the object: the place and direction of its limb, or of the object itself when m_nSubObj is -2, and the offset
================
*/
void CParticleGenerator::Update()
{
    pxVec4f vecLoc;     // nothing reads it
    pxVec4f vecFwd;

    vecLoc[3] = 1.0f;
    vecFwd[3] = 1.0f;

    if (m_nGenFlags & 0x80000000)
    {
        pxMath_CopyVector(m_pfOldLocation, m_pfLocation);
    }

    if (m_pGObj)
    {
        if (m_nSubObj != -2)
        {
            GS_Object_Type tempObj;
            GS_Object_Type tempObj2;

            if (m_nGenFlags & 0x40000000)
            {
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj2, m_nSubObj, 0, 0, 0);
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj, m_nSubObj, 0, 0, 10);

                tempObj2.x += m_pfOffset[0];
                tempObj2.y += m_pfOffset[1];
                tempObj2.z += m_pfOffset[2];
            }
            else
            {
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj2, m_nSubObj,
                        (int) m_pfOffset[0], (int) m_pfOffset[1], (int) m_pfOffset[2]);
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj, m_nSubObj,
                        (int) m_pfOffset[0], (int) m_pfOffset[1], (int) m_pfOffset[2] + 10);
            }

            m_pfLocation[0] = tempObj2.x;
            m_pfLocation[1] = tempObj2.y;
            m_pfLocation[2] = tempObj2.z;

            vecFwd[0] = tempObj.x;
            vecFwd[1] = tempObj.y;
            vecFwd[2] = tempObj.z;
            vecFwd[3] = 1.0f;

            if (!(m_nGenFlags & 0x2))
            {
                pxMath_SubVector(m_pfFwd, m_pfLocation, vecFwd);
                m_pfFwd[3] = 1.0f;
                pxMath_Normalize(m_pfFwd, m_pfFwd);
            }
        }
        else
        {
            if (!(m_nGenFlags & 0x2))
            {
                Get_Sub_Object_Vectors((tgt_Object_Type *) m_pGObj, 0, NULL, NULL, m_pfFwd);
            }

            // BUG: this moves the object itself, by the offset each time
            if (m_nGenFlags & 0x40000000)
            {
                m_pGObj->x += m_pfOffset[0];
                m_pGObj->y += m_pfOffset[1];
                m_pGObj->z += m_pfOffset[2];
            }

            m_pfLocation[0] = m_pGObj->x;
            m_pfLocation[1] = m_pGObj->y;
            m_pfLocation[2] = m_pGObj->z;
        }
    }

    if (m_nGenFlags & 0x1)
    {
        m_fGenLife -= 1.0f;
    }
}

/*
================
CParticleGenerator::Set_Position

The same for one new particle: moves it to the object
================
*/
void CParticleGenerator::Set_Position(particledesc_t *pParticle)
{
    pxVec4f vecLoc;     // nothing reads it
    pxVec4f vecFwd;

    vecLoc[3] = 1.0f;
    vecFwd[3] = 1.0f;

    if (m_nGenFlags & 0x80000000)
    {
        pxMath_CopyVector(m_pfOldLocation, m_pfLocation);
    }

    if (m_pGObj)
    {
        if (m_nSubObj != -2)
        {
            GS_Object_Type tempObj;
            GS_Object_Type tempObj2;

            if (m_nGenFlags & 0x40000000)
            {
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj2, m_nSubObj, 0, 0, 0);
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj, m_nSubObj, 0, 0, 10);

                tempObj2.x += m_pfOffset[0];
                tempObj2.y += m_pfOffset[1];
                tempObj2.z += m_pfOffset[2];
            }
            else
            {
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj2, m_nSubObj,
                        (int) m_pfOffset[0], (int) m_pfOffset[1], (int) m_pfOffset[2]);
                tgtGet_Sub_Object_PositionFast((tgt_Object_Type *) m_pGObj, (tgt_Object_Type *) &tempObj, m_nSubObj,
                        (int) m_pfOffset[0], (int) m_pfOffset[1], (int) m_pfOffset[2] + 10);
            }

            pParticle->pfOrigin[0] += tempObj2.x;
            pParticle->pfOrigin[1] += tempObj2.y;
            pParticle->pfOrigin[2] += tempObj2.z;

            vecFwd[0] = tempObj.x;
            vecFwd[1] = tempObj.y;
            vecFwd[2] = tempObj.z;
            vecFwd[3] = 1.0f;

            if (!(m_nGenFlags & 0x2))
            {
                pxMath_SubVector(m_pfFwd, m_pfLocation, vecFwd);
                m_pfFwd[3] = 1.0f;
                pxMath_Normalize(m_pfFwd, m_pfFwd);
            }
        }
        else
        {
            if (!(m_nGenFlags & 0x2))
            {
                Get_Sub_Object_Vectors((tgt_Object_Type *) m_pGObj, 0, NULL, NULL, m_pfFwd);
            }

            // BUG: this moves the object itself, by the offset each time
            if (m_nGenFlags & 0x40000000)
            {
                m_pGObj->x += m_pfOffset[0];
                m_pGObj->y += m_pfOffset[1];
                m_pGObj->z += m_pfOffset[2];
            }

            pParticle->pfOrigin[0] += m_pGObj->x;
            pParticle->pfOrigin[1] += m_pGObj->y;
            pParticle->pfOrigin[2] += m_pGObj->z;
        }
    }
    else
    {
        pParticle->pfOrigin[0] += m_pfLocation[0];
        pParticle->pfOrigin[1] += m_pfLocation[1];
        pParticle->pfOrigin[2] += m_pfLocation[2];
    }

    if (m_nGenFlags & 0x1)
    {
        m_fGenLife -= 1.0f;
    }
}

/*
================
CParticleGenerator::SetPause
================
*/
void CParticleGenerator::SetPause(bool bPaused)
{
    if (!bPaused)
    {
        m_fGenLife = m_fActiveTime;
    }

    m_bPaused = bPaused;
}

/*
================
CParticleGenerator::GetAttribs

Reads the settings of the generator into a command
================
*/
void CParticleGenerator::GetAttribs(PARTICLECOMMAND_t *pDesc)
{
    pDesc->pGObj = m_pGObj;
    pDesc->nDelay = m_nDelay;
    pDesc->nMaxParticles = m_nMaxParticles;
    pDesc->nEffectFlags = m_nEffectsFlags;
    pDesc->nSpeed = m_nSpeed;
    pDesc->fLifetime = m_fLifetime;
    pDesc->fStartSize = m_fStartSize;
    pDesc->fEndSize = m_fEndSize;
    pDesc->nUID = m_nUID;
    pDesc->nSubObj = m_nSubObj;
    pDesc->nAnimSpeed = m_nAnimSpeed;
    pDesc->nEndFrame = m_nEndFrame;
    pDesc->fRotationSpeed = m_fRotationSpeed;

    pDesc->pnColor1[0] = m_pnColor1[0];
    pDesc->pnColor1[1] = m_pnColor1[1];
    pDesc->pnColor1[2] = m_pnColor1[2];
    pDesc->pnColor1[3] = m_pnColor1[3];

    pDesc->pnColor2[0] = m_pnColor2[0];
    pDesc->pnColor2[1] = m_pnColor2[1];
    pDesc->pnColor2[2] = m_pnColor2[2];
    pDesc->pnColor2[3] = m_pnColor2[3];

    pDesc->fDevSize = m_fDevSize;
    pDesc->fDevFade = m_fDevFade;
    pDesc->fDevScale = m_fDevScale;
    pDesc->fDevOrg = m_fDevOrg;
    pDesc->fDevAngle = m_fDevAngle;
    pDesc->fDevSpeed = m_fDevSpeed;
    pDesc->fDevLife = m_fDevLife;
    pDesc->fDevRotate = m_fDevRotate;
}

/*
================
CParticleGenerator::SetOrigin
================
*/
void CParticleGenerator::SetOrigin(float *vecOrg)
{
    pxMath_CopyVector(m_pfLocation, vecOrg);
}

/*
================
CParticleGenerator::SetDir

The direction in which the particles fly
================
*/
void CParticleGenerator::SetDir(float *vecDir)
{
    pxMath_CopyVector(m_pfFwd, vecDir);
}

/*
================
CParticleGenerator::GetLocation
================
*/
void CParticleGenerator::GetLocation(float *vecPos)
{
    vecPos[0] = m_pfLocation[0];
    vecPos[1] = m_pfLocation[1];
    vecPos[2] = m_pfLocation[2];
}

/*
================
CParticleGenerator::SetLocation

vecAngs isn't used
================
*/
void CParticleGenerator::SetLocation(float *vecLoc, float *vecAngs)
{
    if (vecLoc)
    {
        SetLocation(vecLoc[0], vecLoc[1], vecLoc[2]);
    }
}

/*
================
CParticleGenerator::SetLocation
================
*/
void CParticleGenerator::SetLocation(float fX, float fY, float fZ)
{
    m_pfLocation[0] = fX;
    m_pfLocation[1] = fY;
    m_pfLocation[2] = fZ;
}

/*
================
CParticleGenerator::IncrementLocation

Sets the place, like SetLocation. Nothing is added
================
*/
void CParticleGenerator::IncrementLocation(float fX, float fY, float fZ)
{
    m_pfLocation[0] = fX;
    m_pfLocation[1] = fY;
    m_pfLocation[2] = fZ;
}

/*
================
CParticleGenerator::ParticleReleased
================
*/
void CParticleGenerator::ParticleReleased()
{
    m_nActiveParticles--;
}

/*
================
CParticleGenerator::ParticleAdded
================
*/
void CParticleGenerator::ParticleAdded()
{
    m_nActiveParticles++;
}

/*
================
Particle_Add_Generator

Makes a generator with these settings, or gives them to the one that the command has already (then the result is NULL). NULL when there is
no room, too
================
*/
GENERATOR_DEF_t *Particle_Add_Generator(PARTICLECOMMAND_t *pDesc)
{
    CParticleGenerator *pGen;
    GENERATOR_DEF_t *pElement = NULL;

    if (pDesc && pDesc->pGen)
    {
        pGen = pDesc->pGen;
    }
    else
    {
        pElement = (GENERATOR_DEF_t *) Array_GetNewMember(&g_ManagedGens, 3, NULL, 0);
        if (!pElement)
        {
            return NULL;
        }

        pGen = &pElement->generator;
        pGen->Constructor();
    }

    pGen->m_nSubObj = -2;

    if (pDesc)
    {
        pGen->Initialize(pDesc);
    }
    else
    {
        pGen->Initialize();
    }

    return pElement;
}

/*
================
Particle_Destroy_Generator

The generator makes no more particles. It is given back when its last one has gone
================
*/
void Particle_Destroy_Generator(CParticleGenerator *pGenerator)
{
    GENERATOR_DEF_t *pGens;

    if (!pGenerator)
    {
        return;
    }

    pGens = (GENERATOR_DEF_t *) g_ManagedGens.header.used;
    while (pGens)
    {
        if (&pGens->generator == pGenerator)
        {
            pGens->generator.m_bStopEmitting = true;
            break;
        }
        pGens = (GENERATOR_DEF_t *) pGens->header.next;
    }
}

/*
================
Particle_Find_Generator

The generator with this label, and of this object unless pObject is NULL. NULL when there is none
================
*/
CParticleGenerator *Particle_Find_Generator(int nUID, G_Object_Type *pObject)
{
    GENERATOR_DEF_t *pGens;

    pGens = (GENERATOR_DEF_t *) g_ManagedGens.header.used;
    while (pGens)
    {
        if (!pGens->generator.m_bStopEmitting)
        {
            if (pGens->generator.m_nUID == nUID)
            {
                if (!pObject || pGens->generator.m_pGObj == pObject)
                {
                    return &pGens->generator;
                }
            }
        }
        pGens = (GENERATOR_DEF_t *) pGens->header.next;
    }

    return NULL;
}

/*
================
Particle_Find_Generator

The first generator of an object, or NULL
================
*/
CParticleGenerator *Particle_Find_Generator(G_Object_Type *pObject)
{
    GENERATOR_DEF_t *pGens;

    pGens = (GENERATOR_DEF_t *) g_ManagedGens.header.used;
    while (pGens)
    {
        if (!pGens->generator.m_bStopEmitting)
        {
            if (pGens->generator.m_pGObj == pObject)
            {
                return &pGens->generator;
            }
        }
        pGens = (GENERATOR_DEF_t *) pGens->header.next;
    }

    return NULL;
}

/*
================
Particle_Find_Generator

The first generator of an effect, or NULL
================
*/
CParticleGenerator *Particle_Find_Generator(effectdesc_s *pEffect)
{
    GENERATOR_DEF_t *pGens;

    pGens = (GENERATOR_DEF_t *) g_ManagedGens.header.used;
    while (pGens)
    {
        if (!pGens->generator.m_bStopEmitting)
        {
            if (pGens->generator.m_pEffect == pEffect)
            {
                return &pGens->generator;
            }
        }
        pGens = (GENERATOR_DEF_t *) pGens->header.next;
    }

    return NULL;
}

/*
================
Particle_Get_Attributes

Reads the settings of the command's generator into the command
================
*/
void Particle_Get_Attributes(PARTICLECOMMAND_t *pGenCom)
{
    if (pGenCom && pGenCom->pGen)
    {
        pGenCom->pGen->GetAttribs(pGenCom);
    }
}

/*
================
Particle_Get_Stored_Effect

The settings of particles of a file (nType: 0 to 3, as in New_Particle_Add_Subwad_To_Globals), also copied to pCom unless that is NULL
================
*/
PARTICLECOMMAND_t *Particle_Get_Stored_Effect(int nType, int nNum, PARTICLECOMMAND_t *pCom)
{
    PARTICLECOMMAND_t *pStored;

    switch (nType)
    {
    case 0:
        pStored = &g_pGlobalParticleEffects[nType][nNum + g_GlobalParticleVars.nStartGlobal];
        break;
    case 1:
        pStored = &g_pGlobalParticleEffects[nType][nNum + g_GlobalParticleVars.nStartMap];
        break;
    case 2:
        pStored = &g_pGlobalParticleEffects[nType][nNum + g_GlobalParticleVars.nStartChar1];
        break;
    case 3:
        pStored = &g_pGlobalParticleEffects[nType][nNum + g_GlobalParticleVars.nStartChar2];
        break;
    default:
        return NULL;
    }

    if (pCom && pStored)
    {
        *pCom = *pStored;
    }

    return pStored;
}

/*
================
Particle_Get_Command_From_File

Reads the text that describes a kind of particles. It begins with PAR and has pairs of a name and a value, up to EOV
================
*/
void Particle_Get_Command_From_File(char *pBuf, int nBufSize, PARTICLECOMMAND_t *pCommand)
{
    int nBytes;
    int i = 0;
    valuepair_t *pPairs;

    if (pBuf && pBuf[0] == 'P' && pBuf[1] == 'A' && pBuf[2] == 'R')
    {
        pPairs = ReadPair_Parse_Value_Block(pBuf, nBufSize, &nBytes);

        if (pPairs)
        {
            while (strcmp(pPairs[i].pszKey, "EOV"))
            {
                if (!strcmp(pPairs[i].pszKey, "Texture"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nTextureID = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nTextureID = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Life"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fLifetime = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fLifetime = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Delay"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nDelay = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nDelay = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Max"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nMaxParticles = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nMaxParticles = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Multiple"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nMultiple = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nMultiple = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "StartSize"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fStartSize = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fStartSize = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "EndSize"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fEndSize = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fEndSize = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Speed"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nSpeed = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nSpeed = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "RotSpeed"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fRotationSpeed = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fRotationSpeed = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevAngle"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevAngle = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevAngle = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevFade"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevFade = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevFade = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevOrigin"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevOrg = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevOrg = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevScale"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevScale = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevScale = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevSize"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevSize = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevSize = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevSpeed"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevSpeed = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevSpeed = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevLife"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevLife = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevLife = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevRot"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevRotate = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevRotate = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "DevDelay"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->fDevDelay = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->fDevDelay = pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "R"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor1[0] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor1[0] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "G"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor1[1] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor1[1] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "B"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor1[2] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor1[2] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "A"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor1[3] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor1[3] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "R2"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor2[0] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor2[0] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "G2"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor2[1] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor2[1] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "B2"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor2[2] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor2[2] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "A2"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->pnColor2[3] = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->pnColor2[3] = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "TexEnd"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nEndFrame = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nEndFrame = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "TexAnim"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nAnimSpeed = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nAnimSpeed = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Flags"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nEffectFlags = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nEffectFlags = (u_int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "EmitterFlags"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nGenFlags = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nGenFlags = (u_int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "LerpDelay"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nLerpDelay = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nLerpDelay = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "EaseIn"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nEaseIn = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nEaseIn = (int) pPairs[i].fValue;
                    }
                }
                else if (!strcmp(pPairs[i].pszKey, "Weight"))
                {
                    if (pPairs[i].bUseInt)
                    {
                        pCommand->nWeight = pPairs[i].iValue;
                    }
                    else
                    {
                        pCommand->nWeight = (int) pPairs[i].fValue;
                    }
                }

                i++;
            }

            MEMORY_FREE(gCurrentAllocType, nBytes, 1708);
        }
    }
}

/*
================
Particle_Get_Object_Location

Where an object is, with its offset, the limb that it is linked to and the turn of its effect
================
*/
void Particle_Get_Object_Location(tgt_Object_Type *object_p, float *vecPosition)
{
    pxMatrix44 rotation;

    vecPosition[0] = object_p->x + object_p->trans_offset[0];
    vecPosition[1] = object_p->y + object_p->trans_offset[1];
    vecPosition[2] = object_p->z + object_p->trans_offset[2];
    vecPosition[3] = 1.0f;

    if (object_p->pLinkmain)
    {
        pxMath_UnitMatrix(rotation);
        tgtGet_Sub_Object_Matrix((tgt_Object_Type *) object_p->pLinkmain, &rotation, object_p->linksub);
        pxMath_ApplyMatrix(vecPosition, rotation, vecPosition);
    }

    if (object_p->pEffect && (((effectdesc_t *) object_p->pEffect)->nFlags & 0x1000))
    {
        pxMath_ApplyMatrix(vecPosition, ((effectdesc_t *) object_p->pEffect)->pfRotMat, vecPosition);
    }
}

/*
================
TriggerParticleHitEffect

The particle has hit something and goes
================
*/
void TriggerParticleHitEffect(PARTICLE_DEF_t *pParticle)
{
    pParticle->header.free = 1;
}

/*
================
CheckParticleToCharacterCollisions

Whether particles of fighter i (0 or 1) hit part k of fighter j. The first that does goes, and the commands of its animation are read,
as if the attack itself had hit. Gives 2, or 0 when nothing was hit. attacking_part is 16 for particles; no other part counts
================
*/
int CheckParticleToCharacterCollisions(int i, int attacking_part, int j, int k)
{
    int flag;
    int hit_flag = 0;
    char *p1;
    char *p2;
    PARTICLE_DEF_t *pParticle1;
    CParticleGenerator *pGenerator1;
    G_Object_Type *attacker_p;

    if (attacking_part != 16)
    {
        return 0;
    }

    attacker_p = &G_Objects[i + 1];

    if (attacker_p->object_number == 1)
    {
        flag = 0x200;
    }
    else
    {
        flag = 0x100;
    }

    pParticle1 = (PARTICLE_DEF_t *) m_ManagedParticles.header.used;

    while (pParticle1)
    {
        pGenerator1 = pParticle1->particle.pGen;

        if (pGenerator1->m_nGenFlags & flag)
        {
            float range;
            pxVec4f obj_pos;

            range = pGenerator1->m_nCollisionRange * pGenerator1->m_nCollisionRange;

            obj_pos[0] = Spheres[j][k].x;
            obj_pos[1] = Spheres[j][k].y;
            obj_pos[2] = Spheres[j][k].z;
            obj_pos[3] = 0.0f;

            if (pxMath_DistanceSquared(pParticle1->particle.pfOrigin, obj_pos) < range)
            {
                pParticle1->header.free = 1;

                attack_part.x = pParticle1->particle.pfOrigin[0];
                attack_part.y = pParticle1->particle.pfOrigin[1];
                attack_part.z = pParticle1->particle.pfOrigin[2];

                g_hit_part = k;

                p1 = (char *) attacker_p->gen_distance;
                p2 = (char *) &attacker_p->gen_end;
                memset(p1, 0, p2 - p1);

                Scan_Triggers_To_Frame(attacker_p, pGenerator1->m_nAnim, -1, Get_Number_Of_Frames(pGenerator1->m_nAnim));

                attacker_p->last_attack_anim = pGenerator1->m_nAnim;
                attacker_p->last_attack_type = 1;

                pGenerator1->m_nGenFlags &= ~flag;    // the others of this generator don't hit any more

                hit_flag = 2;
                break;
            }
        }

        pParticle1 = (PARTICLE_DEF_t *) pParticle1->header.next;
    }

    return hit_flag;
}

/*
================
func_001CF4C0

Hides the particles of the arena that are on the camera's side of the line between two points (the fighters), so that they don't cover
the fight, and those of parts of the arena that can't be seen. In the introduction, and for one kind in the first part of
Egypt, the side doesn't count
================
*/
void func_001CF4C0(float x1, float z1, float x2, float z2, float camera_x, float camera_z)
{
    pxVec4f vecPoint;
    pxVec4f vecLineStart;
    pxVec4f vecLineEnd;
    float fCameraSide;
    GENERATOR_DEF_t *pGen;

    pxMath_SetFVector(vecPoint, camera_x, 0.0f, camera_z, 1.0f);
    pxMath_SetFVector(vecLineStart, x1, 0.0f, z1, 1.0f);
    pxMath_SetFVector(vecLineEnd, x2, 0.0f, z2, 1.0f);

    fCameraSide = tgtSideOfLine2D(vecPoint, vecLineStart, vecLineEnd);

    pGen = (GENERATOR_DEF_t *) Array_GetFirstUsedElement(&g_ManagedGens);
    while (pGen)
    {
        if (pGen->generator.m_bArenaParticle == true)
        {
            if (((pGen->generator.m_nVisibleFlags >> Visibility_Sub_Number) & 1) == 0)
            {
                pGen->generator.m_bHidden = true;
            }
            else
            {
                bool bAlways = false;

                if (Background_Number == 11 && Background_Sub_Number == 0)
                {
                    if (pGen->generator.m_nTextureID == 18)
                    {
                        bAlways = true;
                    }
                }

                if (!intro_f && !bAlways)
                {
                    pGen->generator.GetLocation(vecPoint);
                    vecPoint[1] = 0.0f;
                    vecPoint[3] = 0.0f;

                    if (tgtSideOfLine2D(vecPoint, vecLineStart, vecLineEnd) == fCameraSide || G_Objects[0].hidden_f)
                    {
                        pGen->generator.m_bHidden = true;
                    }
                    else
                    {
                        pGen->generator.m_bHidden = false;
                    }
                }
                else if (G_Objects[0].hidden_f)
                {
                    pGen->generator.m_bHidden = true;
                }
                else
                {
                    pGen->generator.m_bHidden = false;
                }
            }
        }

        pGen = (GENERATOR_DEF_t *) Array_GetNextUsedElement(&g_ManagedGens);
    }
}
