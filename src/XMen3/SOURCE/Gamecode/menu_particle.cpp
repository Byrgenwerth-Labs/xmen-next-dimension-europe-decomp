// menu_particle.cpp -- the debug menu that edits a particle effect, and its two files on the development host

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

static GS_Object_Type *g_pGenObject = NULL;     // where the effect stands
static GENERATOR_DEF_t *g_pEditGen = NULL;      // the effect that is edited

// The bits of m_nEffectsFlags and m_nGenFlags with their names in the menu
particleflag_s g_pParticleFlags[23] = {
    { "Fade",            0x00000001, false },
    { "Scale",           0x00000004, false },
    { "Gravity",         0x00000020, false },
    { "Reverse Gravity", 0x00004000, false },
    { "Accelerate",      0x00000040, false },
    { "Rev. Accel",      0x00100000, false },
    { "Spark",           0x00000080, false },
    { "Rotate",          0x00000100, false },
    { "Spin",            0x00000200, false },
    { "Additive",        0x00000400, false },
    { "Subtractive",     0x00400000, false },
    { "Wind",            0x00000800, false },
    { "Rain",            0x00001000, false },
    { "Animation",       0x08000000, false },
    { "Trail",           0x00040000, false },
    { "Bounce",          0x00080000, false },
    { "Translate",       0x40000000, false },
    { "Suck",            0x04000000, false },
    { "Delay Lerp",      0x00008000, false },
    { "Sort Back",       0x00002000, false },
    { "Sort Front",      0x00000010, false },
    { "Ease In",         0x00010000, false },
    { "End",             0,          false }
};

particleflag_s g_pEmitterFlags[14] = {
    { "Activetime",      0x00000001, false },
    { "Ignore Facing",   0x00000002, false },
    { "Dev. Origin",     0x00002000, false },
    { "Dev. Life",       0x00004000, false },
    { "Dev. Speed",      0x00008000, false },
    { "Dev. Angle",      0x00020000, false },
    { "Dev. Size",       0x02000000, false },
    { "Dev. Scale",      0x20000000, false },
    { "Dev. Delay",      0x00000004, false },
    { "Dev. Rotate",     0x00800000, false },
    { "Restrict Y Vel.", 0x10000000, false },
    { "Burst",           0x00000008, false },
    { "Line Emitter",    0x80000000, false },
    { "End",             0,          false }
};

keyoffset_s g_pCommandOFS[1] = { { "END", 0, 0 } };
static const float g_fMoveSpeed = 50.0f;        // units of distance, or of an angle, for each frame
int g_nMaxFlags;                                // the entries of the two tables without the last one
int g_nMaxGenFlags;

/*
================
tgt_block_read_file

Reads a file from the development host into a new block of memory. See ps2_block_read_file
================
*/
inline char *tgt_block_read_file(char *filename, MEM_BLOCKS memType, int *pReadLen)
{
    char *pContents = ps2_block_read_file(filename, memType, pReadLen);

    return pContents;
}

/*
================
tgt_open_file_append

Opens a file on the development host to write at its end. See ps2_open_file_append
================
*/
inline int tgt_open_file_append(char *filename)
{
    int fd = ps2_open_file_append(filename);

    return fd;
}

/*
================
tgt_write_to_file

Writes nLen bytes to an open file
================
*/
inline void tgt_write_to_file(int fd, char *pszString, int nLen)
{
    sceWrite(fd, pszString, nLen);
    return;
}

/*
================
tgt_close_file

Closes a file of tgt_open_file_append
================
*/
inline void tgt_close_file(int fd)
{
    sceClose(fd);
}

/*
================
read_particlefile

Starts a generator again with the values of the file particletest.txt, at the place of g_pGenObject. Nothing happens without the file
================
*/
void read_particlefile(CParticleGenerator *pGen)
{
    char *pBuf;
    int nLen;

    if (!pGen)
    {
        return;
    }

    pBuf = NULL;
    nLen = 0;

    pBuf = tgt_block_read_file("particletest.txt", HIGH_MEM, &nLen);

    if (pBuf && nLen > 0)
    {
        PARTICLECOMMAND_t partCommand;

        memset(&partCommand, 0, sizeof(partCommand));
        Particle_Get_Command_From_File(pBuf, nLen, &partCommand);

        partCommand.pGObj = (G_OBJECT_STRUCT *) g_pGenObject;
        partCommand.nSubObj = -2;

        pGen->Initialize(&partCommand);
    }

    return;
}

/*
================
write_particlefile

Writes all values of a generator to the end of the file particlesettings.txt, in the form that read_particlefile understands
================
*/
void write_particlefile(CParticleGenerator *pGen)
{
    int fd;
    char pszString[64];

    if (!pGen)
    {
        return;
    }

    fd = tgt_open_file_append("particlesettings.txt");

    sprintf(pszString, "PARTICLE SETTINGS:\n---\n\n");
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Texture\" <%d>\n", pGen->m_nTextureID);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Life\" <%.2f>\n", pGen->m_fLifetime);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Delay\" <%d>\n", pGen->m_nRealDelay);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Max\" <%d>\n", pGen->m_nMaxParticles);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Multiple\" <%d>\n", pGen->m_nMultiple);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"StartSize\" <%.2f>\n", pGen->m_fStartSize);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"EndSize\" <%.2f>\n", pGen->m_fEndSize);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Speed\" <%d>\n", pGen->m_nSpeed);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"RotSpeed\" <%.2f>\n", pGen->m_fRotationSpeed);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevAngle\" <%.2f>\n", pGen->m_fDevAngle);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevFade\" <%.2f>\n", pGen->m_fDevFade);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevOrigin\" <%.2f>\n", pGen->m_fDevOrg);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevScale\" <%.2f>\n", pGen->m_fDevScale);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevSize\" <%.2f>\n", pGen->m_fDevSize);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevSpeed\" <%.2f>\n", pGen->m_fDevSpeed);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevLife\" <%.2f>\n", pGen->m_fDevLife);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevRot\" <%.2f>\n", pGen->m_fDevRotate);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"DevDelay\" <%.2f>\n", pGen->m_fDevDelay);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"R\" <%d>\n", pGen->m_pnColor1[0]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"G\" <%d>\n", pGen->m_pnColor1[1]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"B\" <%d>\n", pGen->m_pnColor1[2]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"A\" <%d>\n", pGen->m_pnColor1[3]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"R2\" <%d>\n", pGen->m_pnColor2[0]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"G2\" <%d>\n", pGen->m_pnColor2[1]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"B2\" <%d>\n", pGen->m_pnColor2[2]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"A2\" <%d>\n", pGen->m_pnColor2[3]);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"TexEnd\" <%d>\n", pGen->m_nEndFrame);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"TexAnim\" <%d>\n", pGen->m_nAnimSpeed);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Flags\"<%u>\n", pGen->m_nEffectsFlags);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"EmitterFlags\"<%u>\n", pGen->m_nGenFlags);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"LerpDelay\"<%u>\n", pGen->m_nLerpDelay);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"EaseIn\"<%d>\n", pGen->m_nEaseIn);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    sprintf(pszString, "\"Weight\"<%d>\n", pGen->m_nWeight);
    tgt_write_to_file(fd, pszString, strlen(pszString));

    tgt_close_file(fd);
}

/*
================
process_particleflags

Sets bSwitch in the two tables of flags as the generator's bits are, and counts the tables
================
*/
void process_particleflags(CParticleGenerator *pGen)
{
    particleflag_t *pFlag = g_pParticleFlags;
    unsigned int nFlags = pGen->m_nEffectsFlags;

    g_nMaxFlags = 0;

    while (pFlag->nValue)
    {
        if (nFlags & pFlag->nValue)
        {
            pFlag->bSwitch = true;
        }
        else
        {
            pFlag->bSwitch = false;
        }

        pFlag++;
        g_nMaxFlags++;
    }

    nFlags = pGen->m_nGenFlags;
    g_nMaxGenFlags = 0;
    pFlag = g_pEmitterFlags;

    while (pFlag->nValue)
    {
        if (nFlags & pFlag->nValue)
        {
            pFlag->bSwitch = true;
        }
        else
        {
            pFlag->bSwitch = false;
        }

        pFlag++;
        g_nMaxGenFlags++;
    }
}

/*
================
makeflagvalue

The other way round: puts the generator's bits together from the two tables
================
*/
void makeflagvalue(CParticleGenerator *pGen)
{
    particleflag_t *pFlag = g_pParticleFlags;
    unsigned int nFlags = 0;

    while (pFlag->nValue)
    {
        if (pFlag->bSwitch == true)
        {
            nFlags |= pFlag->nValue;
        }

        pFlag++;
    }

    pGen->m_nEffectsFlags = nFlags;

    nFlags = 0;
    pFlag = g_pEmitterFlags;

    while (pFlag->nValue)
    {
        if (pFlag->bSwitch == true)
        {
            nFlags |= pFlag->nValue;
        }

        pFlag++;
    }

    pGen->m_nGenFlags = nFlags;
}

/*
================
particle_menu

The particle editor. It puts an object in front of the camera with the first global effect on it, and lets one change every value of the effect
while it runs. The first pad works as in the other menus; on the lines "Flag" and "Gen Flag" L2 switches the chosen flag on and R2 off. The second
pad moves and turns the object, writes the values to a file (R2), reads them from one (R1), stops the effect (L1), lets it go on (L2), and adds
another one (select)
================
*/
void particle_menu()
{
    bool bInit = false;
    int y;
    int currentflag;
    int currentgenflag;
    int line;
    static int index = 0;
    static int ind_character = 0;       // nothing uses it
    int index_max;
    int inc;
    int inc2;                           // nothing reads it
    int loopx;                          // nothing reads it
    int oldloop;                        // nothing reads it
    int padd;
    int padd2;
    pxVec4f vecOrg;
    pxVec4f vecFwd;
    pxVec4f vecRight;
    PARTICLECOMMAND_t particleCom;
    char pszFlagString[64];

    if (!g_pGenObject)
    {
        g_pGenObject = GetAvailableObject();
        bInit = true;

        vecOrg[0] = G_Camera.x;
        vecOrg[1] = G_Camera.y;
        vecOrg[2] = G_Camera.z;
        vecOrg[3] = 1.0f;

        tgtGet_Camera_VectorFwd(vecFwd);
        pxMath_ScaleVector(vecFwd, vecFwd, 2000.0f);
        pxMath_AddVector(vecOrg, vecOrg, vecFwd);

        tgtGet_Camera_VectorRight(vecRight);
        pxMath_ScaleVector(vecRight, vecRight, 120.0f);

        pxMath_AddVector(vecOrg, vecOrg, vecRight);

        g_pGenObject->x = vecOrg[0];
        g_pGenObject->y = vecOrg[1];
        g_pGenObject->z = vecOrg[2];
    }

    g_pGenObject->hidden_f = 0;

    if (bInit)
    {
        memcpy(&particleCom, &g_pGlobalParticleEffects[0][0], sizeof(particleCom));

        particleCom.nDelay = 15;
        particleCom.nMaxParticles = 50;
        particleCom.nMultiple = 0;
        particleCom.nSpeed = 15;

        particleCom.pGObj = (G_OBJECT_STRUCT *) g_pGenObject;
        particleCom.nSubObj = -2;

        g_pEditGen = Particle_Add_Generator(&particleCom);
    }

    oldloop = loop;
    currentflag = 0;
    currentgenflag = 0;
    sub_exited_f = 0;
    index_max = 32;
    SetJoystickRepeatDelayAndRate(8, 4);

    for (loopx = 0;; loopx++)
    {
        Array_ProcessArrays();

        process_particleflags(&g_pEditGen->generator);

        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        if (menu_general_two(&index, &inc2, &padd2))
        {
            break;
        }

        index = WRAP(index, 0, index_max);

        switch (index)
        {
        case 0:
            g_pEditGen->generator.m_nTextureID += inc;
            break;
        case 1:
            g_pEditGen->generator.m_fLifetime += inc;
            if (g_pEditGen->generator.m_fLifetime < 0.0f)
            {
                g_pEditGen->generator.m_fLifetime = 0.0f;
            }
            break;
        case 2:
            g_pEditGen->generator.m_nDelay += inc;
            if (g_pEditGen->generator.m_nDelay < 0)
            {
                g_pEditGen->generator.m_nDelay = 0;
            }

            g_pEditGen->generator.m_nRealDelay = g_pEditGen->generator.m_nDelay;
            break;
        case 3:
            g_pEditGen->generator.m_nMaxParticles += inc;
            if (g_pEditGen->generator.m_nMaxParticles < 0)
            {
                g_pEditGen->generator.m_nMaxParticles = 0;
            }
            break;
        case 4:
            g_pEditGen->generator.m_nMultiple += inc;
            if (g_pEditGen->generator.m_nMultiple < 0)
            {
                g_pEditGen->generator.m_nMultiple = 0;
            }
            break;
        case 5:
            g_pEditGen->generator.m_fStartSize += inc * 0.1f;
            if (g_pEditGen->generator.m_fStartSize < 0.0f)
            {
                g_pEditGen->generator.m_fStartSize = 0.0f;
            }
            break;
        case 6:
            g_pEditGen->generator.m_fEndSize += inc * 0.1f;
            if (g_pEditGen->generator.m_fEndSize < 0.0f)
            {
                g_pEditGen->generator.m_fEndSize = 0.0f;
            }
            break;
        case 7:
            g_pEditGen->generator.m_nSpeed += inc;
            break;
        case 8:
            g_pEditGen->generator.m_fRotationSpeed += inc * 0.01f;
            break;
        case 9:
            g_pEditGen->generator.m_fDevAngle += inc;
            if (g_pEditGen->generator.m_fDevAngle < 1.0f)
            {
                g_pEditGen->generator.m_fDevAngle = 1.0f;
            }
            break;
        case 10:
            g_pEditGen->generator.m_fDevFade += inc;
            if (g_pEditGen->generator.m_fDevFade < 1.0f)
            {
                g_pEditGen->generator.m_fDevFade = 1.0f;
            }
            break;
        case 11:
            g_pEditGen->generator.m_fDevOrg += inc;
            if (g_pEditGen->generator.m_fDevOrg < 1.0f)
            {
                g_pEditGen->generator.m_fDevOrg = 1.0f;
            }
            break;
        case 12:
            g_pEditGen->generator.m_fDevScale += inc;
            if (g_pEditGen->generator.m_fDevScale < 1.0f)
            {
                g_pEditGen->generator.m_fDevScale = 1.0f;
            }
            break;
        case 13:
            g_pEditGen->generator.m_fDevSize += inc;
            if (g_pEditGen->generator.m_fDevSize < 1.0f)
            {
                g_pEditGen->generator.m_fDevSize = 1.0f;
            }
            break;
        case 14:
            g_pEditGen->generator.m_fDevSpeed += inc;
            if (g_pEditGen->generator.m_fDevSpeed < 1.0f)
            {
                g_pEditGen->generator.m_fDevSpeed = 1.0f;
            }
            break;
        case 15:
            g_pEditGen->generator.m_fDevLife += inc;
            if (g_pEditGen->generator.m_fDevLife < 1.0f)
            {
                g_pEditGen->generator.m_fDevLife = 1.0f;
            }
            break;
        case 16:
            g_pEditGen->generator.m_fDevRotate += inc;
            if (g_pEditGen->generator.m_fDevRotate < 1.0f)
            {
                g_pEditGen->generator.m_fDevRotate = 1.0f;
            }
            break;
        case 17:
            g_pEditGen->generator.m_pnColor1[0] += inc;
            if (g_pEditGen->generator.m_pnColor1[0] < 0)
            {
                g_pEditGen->generator.m_pnColor1[0] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor1[0] > 255)
            {
                g_pEditGen->generator.m_pnColor1[0] = 255;
            }
            break;
        case 18:
            g_pEditGen->generator.m_pnColor1[1] += inc;
            if (g_pEditGen->generator.m_pnColor1[1] < 0)
            {
                g_pEditGen->generator.m_pnColor1[1] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor1[1] > 255)
            {
                g_pEditGen->generator.m_pnColor1[1] = 255;
            }
            break;
        case 19:
            g_pEditGen->generator.m_pnColor1[2] += inc;
            if (g_pEditGen->generator.m_pnColor1[2] < 0)
            {
                g_pEditGen->generator.m_pnColor1[2] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor1[2] > 255)
            {
                g_pEditGen->generator.m_pnColor1[2] = 255;
            }
            break;
        case 20:
            g_pEditGen->generator.m_pnColor1[3] += inc;
            if (g_pEditGen->generator.m_pnColor1[3] < 0)
            {
                g_pEditGen->generator.m_pnColor1[3] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor1[3] > 255)
            {
                g_pEditGen->generator.m_pnColor1[3] = 255;
            }
            break;
        case 21:
            g_pEditGen->generator.m_pnColor2[0] += inc;
            if (g_pEditGen->generator.m_pnColor2[0] < 0)
            {
                g_pEditGen->generator.m_pnColor2[0] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor2[0] > 255)
            {
                g_pEditGen->generator.m_pnColor2[0] = 255;
            }
            break;
        case 22:
            g_pEditGen->generator.m_pnColor2[1] += inc;
            if (g_pEditGen->generator.m_pnColor2[1] < 0)
            {
                g_pEditGen->generator.m_pnColor2[1] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor2[1] > 255)
            {
                g_pEditGen->generator.m_pnColor2[1] = 255;
            }
            break;
        case 23:
            g_pEditGen->generator.m_pnColor2[2] += inc;
            if (g_pEditGen->generator.m_pnColor2[2] < 0)
            {
                g_pEditGen->generator.m_pnColor2[2] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor2[2] > 255)
            {
                g_pEditGen->generator.m_pnColor2[2] = 255;
            }
            break;
        case 24:
            g_pEditGen->generator.m_pnColor2[3] += inc;
            if (g_pEditGen->generator.m_pnColor2[3] < 0)
            {
                g_pEditGen->generator.m_pnColor2[3] = 0;
            }
            else if (g_pEditGen->generator.m_pnColor2[3] > 255)
            {
                g_pEditGen->generator.m_pnColor2[3] = 255;
            }
            break;
        case 25:
            g_pEditGen->generator.m_fDevDelay += inc;
            if (g_pEditGen->generator.m_fDevDelay < 1.0f)
            {
                g_pEditGen->generator.m_fDevDelay = 1.0f;
            }
            break;
        case 26:
            g_pEditGen->generator.m_nEndFrame += inc;
            if (g_pEditGen->generator.m_nEndFrame > 255)
            {
                g_pEditGen->generator.m_nEndFrame = 255;
            }
            break;
        case 27:
            g_pEditGen->generator.m_nAnimSpeed += inc;
            if (g_pEditGen->generator.m_nAnimSpeed >= 255)
            {
                g_pEditGen->generator.m_nAnimSpeed = 255;
            }
            break;
        case 28:
            currentflag += inc;
            if (currentflag < 0)
            {
                currentflag = 0;
            }
            else if (currentflag >= g_nMaxFlags)
            {
                currentflag = g_nMaxFlags - 1;
            }

            if (padd & SCE_PADR2)
            {
                g_pParticleFlags[currentflag].bSwitch = false;
            }
            else if (padd & SCE_PADL2)
            {
                g_pParticleFlags[currentflag].bSwitch = true;
            }

            makeflagvalue(&g_pEditGen->generator);
            break;
        case 29:
            currentgenflag += inc;
            if (currentgenflag < 0)
            {
                currentgenflag = 0;
            }
            else if (currentgenflag >= g_nMaxGenFlags)
            {
                currentgenflag = g_nMaxGenFlags - 1;
            }

            if (padd & SCE_PADR2)
            {
                g_pEmitterFlags[currentgenflag].bSwitch = false;
            }
            else if (padd & SCE_PADL2)
            {
                g_pEmitterFlags[currentgenflag].bSwitch = true;
            }

            makeflagvalue(&g_pEditGen->generator);
            break;
        case 30:
            g_pEditGen->generator.m_nLerpDelay += inc;
            if (g_pEditGen->generator.m_nLerpDelay < 0)
            {
                g_pEditGen->generator.m_nLerpDelay = 0;
            }
            else if (g_pEditGen->generator.m_nLerpDelay > 100)
            {
                g_pEditGen->generator.m_nLerpDelay = 100;
            }
            break;
        case 31:
            g_pEditGen->generator.m_nEaseIn += inc;
            if (g_pEditGen->generator.m_nEaseIn < 0)
            {
                g_pEditGen->generator.m_nEaseIn = 0;
            }
            else if (g_pEditGen->generator.m_nEaseIn > 100)
            {
                g_pEditGen->generator.m_nEaseIn = 100;
            }
            break;
        case 32:
            g_pEditGen->generator.m_nWeight += inc;
            if (g_pEditGen->generator.m_nWeight < 0)
            {
                g_pEditGen->generator.m_nWeight = 0;
            }
            break;
        default:
            break;
        }

        if (padd2 & SCE_PADLleft)
        {
            g_pGenObject->x -= g_fMoveSpeed;
        }

        if (padd2 & SCE_PADLright)
        {
            g_pGenObject->x += g_fMoveSpeed;
        }

        if (padd2 & SCE_PADLup)
        {
            if (padd2 & SCE_PADR1)
            {
                g_pGenObject->z -= g_fMoveSpeed;
            }
            else
            {
                g_pGenObject->y -= g_fMoveSpeed;
            }
        }

        if (padd2 & SCE_PADLdown)
        {
            if (padd2 & SCE_PADR1)
            {
                g_pGenObject->z += g_fMoveSpeed;
            }
            else
            {
                g_pGenObject->y += g_fMoveSpeed;
            }
        }

        if (padd2 & SCE_PADR2)
        {
            write_particlefile(&g_pEditGen->generator);
        }

        if (padd2 & SCE_PADR1)
        {
            read_particlefile(&g_pEditGen->generator);
        }

        if (padd2 & SCE_PADL1)
        {
            g_pEditGen->generator.SetPause(true);
        }

        if (padd2 & SCE_PADL2)
        {
            g_pEditGen->generator.SetPause(false);
        }

        if (padd2 & SCE_PADRup)
        {
            g_pEditGen->generator.m_pGObj->xr += g_fMoveSpeed;
        }

        if (padd2 & SCE_PADRdown)
        {
            g_pEditGen->generator.m_pGObj->xr -= g_fMoveSpeed;
        }

        if (padd2 & SCE_PADRleft)
        {
            g_pEditGen->generator.m_pGObj->zr += g_fMoveSpeed;
        }

        if (padd2 & SCE_PADRright)
        {
            // BUG: surely meant to subtract; the square turns it the same way
            g_pEditGen->generator.m_pGObj->zr += g_fMoveSpeed;
        }

        if (padd2 & SCE_PADi)
        {
            g_pEditGen->generator.m_pGObj->yr += g_fMoveSpeed;
        }

        if (padd2 & SCE_PADj)
        {
            g_pEditGen->generator.m_pGObj->yr -= g_fMoveSpeed;
        }

        if (padd2 & SCE_PADselect)
        {
            GENERATOR_DEF_t *pGen;

            // BUG: particleCom has its values only when the editor was opened for the first time
            particleCom.nSubObj = -2;
            pGen = Particle_Add_Generator(&particleCom);
            read_particlefile(&pGen->generator);
        }

        if (g_pEditGen)
        {
            g_pEditGen->generator.m_nSubObj = -2;
        }

        particleCom.nSubObj = -2;

        tgtUpdate_All_Particles();

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "");
        MENU_LINE_SMALL((stringBuffer, "Texture %d", g_pEditGen->generator.m_nTextureID));
        MENU_LINE_SMALL((stringBuffer, "Life %.2f", g_pEditGen->generator.m_fLifetime));
        MENU_LINE_SMALL((stringBuffer, "Delay %d", g_pEditGen->generator.m_nRealDelay));
        MENU_LINE_SMALL((stringBuffer, "Max %d", g_pEditGen->generator.m_nMaxParticles));
        MENU_LINE_SMALL((stringBuffer, "Multiple %d", g_pEditGen->generator.m_nMultiple));
        MENU_LINE_SMALL((stringBuffer, "Start Size %.2f", g_pEditGen->generator.m_fStartSize));
        MENU_LINE_SMALL((stringBuffer, "End Size %.2f", g_pEditGen->generator.m_fEndSize));
        MENU_LINE_SMALL((stringBuffer, "Speed %d", g_pEditGen->generator.m_nSpeed));
        MENU_LINE_SMALL((stringBuffer, "Rot. Speed %.2f", g_pEditGen->generator.m_fRotationSpeed));
        MENU_LINE_SMALL((stringBuffer, "Dev. Angle %.2f", g_pEditGen->generator.m_fDevAngle));
        MENU_LINE_SMALL((stringBuffer, "Dev. Fade %.2f", g_pEditGen->generator.m_fDevFade));
        MENU_LINE_SMALL((stringBuffer, "Dev. Origin %.2f", g_pEditGen->generator.m_fDevOrg));
        MENU_LINE_SMALL((stringBuffer, "Dev. Scale %.2f", g_pEditGen->generator.m_fDevScale));
        MENU_LINE_SMALL((stringBuffer, "Dev. Size %.2f", g_pEditGen->generator.m_fDevSize));
        MENU_LINE_SMALL((stringBuffer, "Dev. Speed %.2f", g_pEditGen->generator.m_fDevSpeed));
        MENU_LINE_SMALL((stringBuffer, "Dev. Life %.2f", g_pEditGen->generator.m_fDevLife));
        MENU_LINE_SMALL((stringBuffer, "Dev. Rot %.2f", g_pEditGen->generator.m_fDevRotate));
        MENU_LINE_SMALL((stringBuffer, "R %d", g_pEditGen->generator.m_pnColor1[0]));
        MENU_LINE_SMALL((stringBuffer, "G %d", g_pEditGen->generator.m_pnColor1[1]));
        MENU_LINE_SMALL((stringBuffer, "B %d", g_pEditGen->generator.m_pnColor1[2]));
        MENU_LINE_SMALL((stringBuffer, "A %d", g_pEditGen->generator.m_pnColor1[3]));
        MENU_LINE_SMALL((stringBuffer, "R2 %d", g_pEditGen->generator.m_pnColor2[0]));
        MENU_LINE_SMALL((stringBuffer, "G2 %d", g_pEditGen->generator.m_pnColor2[1]));
        MENU_LINE_SMALL((stringBuffer, "B2 %d", g_pEditGen->generator.m_pnColor2[2]));
        MENU_LINE_SMALL((stringBuffer, "A2 %d", g_pEditGen->generator.m_pnColor2[3]));
        MENU_LINE_SMALL((stringBuffer, "Dev. Delay %.2f", g_pEditGen->generator.m_fDevDelay));
        MENU_LINE_SMALL((stringBuffer, "Tex End %d", g_pEditGen->generator.m_nEndFrame));
        MENU_LINE_SMALL((stringBuffer, "Tex Anim %d", g_pEditGen->generator.m_nAnimSpeed));

        sprintf(pszFlagString, "%s", g_pParticleFlags[currentflag].pszName);

        if (g_pParticleFlags[currentflag].bSwitch)
        {
            MENU_LINE_SMALL((stringBuffer, "Flag: %s *", pszFlagString));
        }
        else
        {
            MENU_LINE_SMALL((stringBuffer, "Flag: %s", pszFlagString));
        }

        sprintf(pszFlagString, "%s", g_pEmitterFlags[currentgenflag].pszName);

        if (g_pEmitterFlags[currentgenflag].bSwitch)
        {
            MENU_LINE_SMALL((stringBuffer, "Gen Flag: %s *", pszFlagString));
        }
        else
        {
            MENU_LINE_SMALL((stringBuffer, "Gen Flag: %s", pszFlagString));
        }

        MENU_LINE_SMALL((stringBuffer, "Lerp Delay %d", g_pEditGen->generator.m_nLerpDelay));
        MENU_LINE_SMALL((stringBuffer, "Ease In %d", g_pEditGen->generator.m_nEaseIn));
        MENU_LINE_SMALL((stringBuffer, "Weight %d", g_pEditGen->generator.m_nWeight));
        MENU_LINE_SMALL((stringBuffer, "Flags Value %u", g_pEditGen->generator.m_nEffectsFlags));
        MENU_LINE_SMALL((stringBuffer, "Gen Flags Value %u", g_pEditGen->generator.m_nGenFlags));

        tgtEnd_Draw();

        loop++;
    }

    g_pGenObject->hidden_f = 1;
}

/*
================
ps2_block_read_file

Reads a file from the development host into a new block of the given kind and returns it. Its length goes to *pReadLen, unless that is NULL. Returns
NULL when the file doesn't exist
================
*/
char *ps2_block_read_file(char *filename, MEM_BLOCKS memType, int *pReadLen)
{
    char *pBuf = NULL;
    char pathname[256] = "host0:";
    int fd;
    int nLen;

    strcat(pathname, filename);
    fd = sceOpen(pathname, SCE_RDONLY);
    if (fd < 0)
    {
        printf("%s() ERROR: %s file does not exist!\n", __FUNCTION__, pathname);
        return NULL;
    }

    nLen = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);
    pBuf = MEMORY_ALLOC(memType, nLen, 917);

    sceRead(fd, pBuf, nLen);

    if (pReadLen)
    {
        *pReadLen = nLen;
    }

    sceClose(fd);

    return pBuf;
}

/*
================
ps2_open_file_append

Opens a file on the development host, or makes it, to write at its end. Returns Sony's number of the file, below 0 when it didn't work
================
*/
int ps2_open_file_append(char *filename)
{
    char pathname[256] = "host0:";
    int fd;

    strcat(pathname, filename);

    fd = sceOpen(pathname, SCE_RDWR | SCE_CREAT);

    if (fd >= 0)
    {
        sceLseek(fd, 0, SCE_SEEK_END);
    }

    return fd;
}
