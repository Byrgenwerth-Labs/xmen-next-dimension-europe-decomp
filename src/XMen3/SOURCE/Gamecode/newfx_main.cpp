// newfx_main.cpp -- the effects of all characters: their models, the commands of animations, and the particles, models and projectiles that these show

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "graphlib.h"

_FX_CHARACTER g_CharacterFX[2];
CharLightFX g_CharLightFX;
BeamFX g_BeamFX[2];
int g_FXCurrentParticleCount;
int g_FXCurrentObjectCount;
int g_KillEffects_f = 0;
const int POST_KILL_RELEASE_TIME = 1;    // nothing uses it

// the models and textures of each character's effects; a character without any has an entry of zeros
_CHARACTER_FX_FILE FX_BASTION_FileList[2] = {
    { FILE_EFFECTS_BASTION_FLASH01_P_PS2_BIN, 0, FILE_EFFECTS_BASTION_ZZFLASH01000_P2N },
    { FILE_EFFECTS_BASTION_COLUMN01_P_PS2_BIN, 1, FILE_EFFECTS_BASTION_ZZCOLUMN01000_P2N }
};
_CHARACTER_FX_FILE FX_BEAST_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_BISHOP_FileList[1] = { { FILE_EFFECTS_BISHOP_GRENADE01_P_PS2_BIN, 0, FILE_EFFECTS_BISHOP_ZZGRENADE01000_P2N } };
_CHARACTER_FX_FILE FX_BLOB_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_BPSYLOC_FileList[1] = { { FILE_EFFECTS_BPSYLOC_KNIFE_P_PS2_BIN, 0, FILE_EFFECTS_BPSYLOC_ZZKNIFE000_P2N } };
_CHARACTER_FX_FILE FX_CYCLOPS_FileList[1] = { { FILE_EFFECTS_CYCLOPS_FLASH01_P_PS2_BIN, 0, FILE_EFFECTS_CYCLOPS_ZZFLASH01000_P2N } };
_CHARACTER_FX_FILE FX_DARKPHO_FileList[9] = {
    { FILE_EFFECTS_DARKPHO_BALL_P_PS2_BIN, 0, FILE_EFFECTS_DARKPHO_ZZBALL000_P2N },
    { FILE_EFFECTS_DARKPHO_RINGS_P_PS2_BIN, 1, FILE_EFFECTS_DARKPHO_ZZRINGS000_P2N },
    { FILE_EFFECTS_DARKPHO_SHIELD_P_PS2_BIN, 2, FILE_EFFECTS_DARKPHO_ZZSHIELD000_P2N },
    { FILE_EFFECTS_DARKPHO_BIRD01_P_PS2_BIN, 3, FILE_EFFECTS_DARKPHO_ZZBIRD01000_P2N },
    { FILE_EFFECTS_DARKPHO_BASE_P_PS2_BIN, 4, FILE_EFFECTS_DARKPHO_ZZBASE000_P2N },
    { FILE_EFFECTS_DARKPHO_MIDDLE_P_PS2_BIN, 5, FILE_EFFECTS_DARKPHO_ZZMIDDLE000_P2N },
    { FILE_EFFECTS_DARKPHO_RIBBON1_P_PS2_BIN, 6, FILE_EFFECTS_DARKPHO_ZZRIBBON1000_P2N },
    { FILE_EFFECTS_DARKPHO_RIBBON2_P_PS2_BIN, 7, FILE_EFFECTS_DARKPHO_ZZRIBBON2000_P2N },
    { FILE_EFFECTS_DARKPHO_MOONRINGS_P_PS2_BIN, 8, FILE_EFFECTS_DARKPHO_ZZMOONRINGS000_P2N }
};
_CHARACTER_FX_FILE FX_FORGE_FileList[7] = {
    { FILE_EFFECTS_FORGE_GRENADE_P_PS2_BIN, 0, FILE_EFFECTS_FORGE_ZZGRENADE000_P2N },
    { FILE_EFFECTS_FORGE_MISSILE_P_PS2_BIN, 1, FILE_EFFECTS_FORGE_ZZMISSILE000_P2N },
    { FILE_EFFECTS_FORGE_TEARGAS_P_PS2_BIN, 2, FILE_EFFECTS_FORGE_ZZTEARGAS000_P2N },
    { FILE_EFFECTS_FORGE_TRAPSHOT_P_PS2_BIN, 3, FILE_EFFECTS_FORGE_ZZTRAPSHOT000_P2N },
    { FILE_EFFECTS_FORGE_BAYONET_P_PS2_BIN, 4, FILE_EFFECTS_FORGE_ZZBAYONET000_P2N },
    { FILE_EFFECTS_FORGE_CABLE01_P_PS2_BIN, 5, FILE_EFFECTS_FORGE_ZZCABLE01000_P2N },
    { FILE_EFFECTS_FORGE_SPIDER01_P_PS2_BIN, 6, FILE_EFFECTS_FORGE_ZZSPIDER01000_P2N }
};
_CHARACTER_FX_FILE FX_GAMBIT_FileList[6] = {
    { FILE_EFFECTS_GAMBIT_CARD_ACE_P_PS2_BIN, 0, FILE_EFFECTS_GAMBIT_ZZCARD_ACE000_P2N },
    { FILE_EFFECTS_GAMBIT_CARD_JACK_P_PS2_BIN, 1, FILE_EFFECTS_GAMBIT_ZZCARD_JACK000_P2N },
    { FILE_EFFECTS_GAMBIT_CARD_JOKER_P_PS2_BIN, 2, FILE_EFFECTS_GAMBIT_ZZCARD_JOKER000_P2N },
    { FILE_EFFECTS_GAMBIT_CARD_KING_P_PS2_BIN, 3, FILE_EFFECTS_GAMBIT_ZZCARD_KING000_P2N },
    { FILE_EFFECTS_GAMBIT_CARD_QUEEN_P_PS2_BIN, 4, FILE_EFFECTS_GAMBIT_ZZCARD_QUEEN000_P2N },
    { FILE_EFFECTS_GAMBIT_DOME01_P_PS2_BIN, 5, FILE_EFFECTS_GAMBIT_ZZDOME01000_P2N }
};
_CHARACTER_FX_FILE FX_HAVOK_FileList[3] = {
    { FILE_EFFECTS_HAVOK_FLASH01_P_PS2_BIN, 0, FILE_EFFECTS_HAVOK_ZZFLASH01000_P2N },
    { FILE_EFFECTS_HAVOK_RING_P_PS2_BIN, 1, FILE_EFFECTS_HAVOK_ZZRING000_P2N },
    { FILE_EFFECTS_HAVOK_BLAST01_P_PS2_BIN, 2, FILE_EFFECTS_HAVOK_ZZBLAST01000_P2N }
};
_CHARACTER_FX_FILE FX_JUGGERN_FileList[1] = { { FILE_EFFECTS_JUGGERN_BASE01_P_PS2_BIN, 0, FILE_EFFECTS_JUGGERN_ZZBASE01000_P2N } };
_CHARACTER_FX_FILE FX_LADYDEA_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_MAGNETO_FileList[6] = {
    { FILE_EFFECTS_MAGNETO_DOME01_P_PS2_BIN, 0, FILE_EFFECTS_MAGNETO_ZZDOME01000_P2N },
    { FILE_EFFECTS_MAGNETO_RINGS01_P_PS2_BIN, 1, FILE_EFFECTS_MAGNETO_ZZRINGS01000_P2N },
    { FILE_EFFECTS_MAGNETO_PILLAR_P_PS2_BIN, 2, FILE_EFFECTS_MAGNETO_ZZPILLAR000_P2N },
    { FILE_EFFECTS_MAGNETO_CONC_P_PS2_BIN, 3, FILE_EFFECTS_MAGNETO_ZZCONC000_P2N },
    { FILE_EFFECTS_MAGNETO_SHIELD01_P_PS2_BIN, 4, FILE_EFFECTS_MAGNETO_ZZSHIELD01000_P2N },
    { FILE_EFFECTS_MAGNETO_ROCK01_P_PS2_BIN, 5, FILE_EFFECTS_MAGNETO_ZZROCK01000_P2N }
};
_CHARACTER_FX_FILE FX_MYSTIQU_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_NIGHTCR_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_PHOENIX_FileList[9] = {
    { FILE_EFFECTS_PHOENIX_BALL_P_PS2_BIN, 0, FILE_EFFECTS_PHOENIX_ZZBALL000_P2N },
    { FILE_EFFECTS_PHOENIX_RINGS_P_PS2_BIN, 1, FILE_EFFECTS_PHOENIX_ZZRINGS000_P2N },
    { FILE_EFFECTS_PHOENIX_SHIELD_P_PS2_BIN, 2, FILE_EFFECTS_PHOENIX_ZZSHIELD000_P2N },
    { FILE_EFFECTS_PHOENIX_BIRD01_P_PS2_BIN, 3, FILE_EFFECTS_PHOENIX_ZZBIRD01000_P2N },
    { FILE_EFFECTS_PHOENIX_BASE_P_PS2_BIN, 4, FILE_EFFECTS_PHOENIX_ZZBASE000_P2N },
    { FILE_EFFECTS_PHOENIX_MIDDLE_P_PS2_BIN, 5, FILE_EFFECTS_PHOENIX_ZZMIDDLE000_P2N },
    { FILE_EFFECTS_PHOENIX_RIBBON1_P_PS2_BIN, 6, FILE_EFFECTS_PHOENIX_ZZRIBBON1000_P2N },
    { FILE_EFFECTS_PHOENIX_RIBBON2_P_PS2_BIN, 7, FILE_EFFECTS_PHOENIX_ZZRIBBON2000_P2N },
    { FILE_EFFECTS_PHOENIX_MOONRINGS_P_PS2_BIN, 8, FILE_EFFECTS_PHOENIX_ZZMOONRINGS000_P2N }
};
_CHARACTER_FX_FILE FX_PSYLOCK_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_PYRO_FileList[1] = { { FILE_EFFECTS_PYRO_SKULL01_P_PS2_BIN, 0, FILE_EFFECTS_PYRO_ZZSKULL01000_P2N } };
_CHARACTER_FX_FILE FX_ROGUE_FileList[1] = { { FILE_EFFECTS_ROGUE_HEART01_P_PS2_BIN, 0, FILE_EFFECTS_ROGUE_ZZHEART01000_P2N } };
_CHARACTER_FX_FILE FX_SABRETO_FileList[1] = { { FILE_EFFECTS_SABRETO_COLUMN_P_PS2_BIN, 0, FILE_EFFECTS_SABRETO_ZZCOLUMN000_P2N } };
_CHARACTER_FX_FILE FX_SENTINA_FileList[1] = { { FILE_EFFECTS_SENTINA_BALL01_P_PS2_BIN, 0, FILE_EFFECTS_SENTINA_ZZBALL01000_P2N } };
_CHARACTER_FX_FILE FX_SENTINB_FileList[4] = {
    { FILE_EFFECTS_SENTINB_BALL01_P_PS2_BIN, 0, FILE_EFFECTS_SENTINB_ZZBALL01000_P2N },
    { FILE_EFFECTS_SENTINB_ORB01_P_PS2_BIN, 1, FILE_EFFECTS_SENTINB_ZZORB01000_P2N },
    { FILE_EFFECTS_SENTINB_SPIKE01_P_PS2_BIN, 2, FILE_EFFECTS_SENTINB_ZZSPIKE01000_P2N },
    { FILE_EFFECTS_SENTINB_SHIELD01_P_PS2_BIN, 3, FILE_EFFECTS_SENTINB_ZZSHIELD01000_P2N }
};
_CHARACTER_FX_FILE FX_STORM_FileList[3] = {
    { FILE_EFFECTS_STORM_ORB01_P_PS2_BIN, 0, FILE_EFFECTS_STORM_ZZORB01000_P2N },
    { FILE_EFFECTS_STORM_PILLAR01_P_PS2_BIN, 1, FILE_EFFECTS_STORM_ZZPILLAR01000_P2N },
    { FILE_EFFECTS_STORM_TORNADO01_P_PS2_BIN, 2, FILE_EFFECTS_STORM_ZZTORNADO01000_P2N }
};
_CHARACTER_FX_FILE FX_TOAD_FileList[1] = { { 0, 0, 0 } };
_CHARACTER_FX_FILE FX_WOLVERI_FileList[1] = { { FILE_EFFECTS_WOLVERINE_COLUMN_P_PS2_BIN, 0, FILE_EFFECTS_WOLVERINE_ZZCOLUMN000_P2N } };

/*
================
FX_InitCharacter

Sets up the effects of the character that this player (0 or 1) has
================
*/
void FX_InitCharacter(int iPlayerID)
{
    G_Object_Type *pGObj;

    pGObj = &G_Objects[iPlayerID + 1];

    switch (pGObj->character_type)
    {
    case 0:
        FX_CYCLOPS_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Cyclops);
        break;

    case 8:
        FX_SABRETOOTH_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Sabretooth);
        break;

    case 2:
        FX_GAMBIT_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Gambit);
        break;

    case 22:
        FX_BASTION_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Bastion);
        break;

    case 4:
        FX_BEAST_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Beast);
        break;

    case 18:
        FX_BISHOP_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Bishop);
        break;

    case 23:
        FX_BLOB_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Blob);
        break;

    case 17:
        FX_BPSYLOCKE_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Bpsylocke);
        break;

    case 19:
        FX_DARKPHOENIX_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Darkphoenix);
        break;

    case 12:
        FX_FORGE_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Forge);
        break;

    case 15:
        FX_HAVOK_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Havok);
        break;

    case 13:
        FX_JUGGERNAUT_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Juggernaut);
        break;

    case 16:
        FX_LADYDEATH_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Ladydeath);
        break;

    case 9:
        FX_MAGNETO_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Magneto);
        break;

    case 7:
        FX_MYSTIQUE_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Mystique);
        break;

    case 10:
        FX_NIGHTCRAWLER_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Nightcrawler);
        break;

    case 5:
        FX_PHOENIX_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Phoenix);
        break;

    case 14:
        FX_PSYLOCKE_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Psylocke);
        break;

    case 24:
        FX_PYRO_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Pyro);
        break;

    case 11:
        FX_ROGUE_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Rogue);
        break;

    case 20:
        FX_SENTINEL_A_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Sentinel_a);
        break;

    case 21:
        FX_SENTINEL_B_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Sentinel_b);
        break;

    case 3:
        FX_STORM_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Storm);
        break;

    case 6:
        FX_TOAD_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Toad);
        break;

    case 1:
        FX_WOLVERINE_Init(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Wolverine);
        break;
    }
}

/*
================
FX_InitCharacters
================
*/
void FX_InitCharacters()
{
    for (int iPlayerID = 0; iPlayerID < 2; iPlayerID++)
    {
        FX_InitCharacter(iPlayerID);
    }

    g_FXCurrentParticleCount = 0;
    g_FXCurrentObjectCount = 0;

    HitFX_Initialize();
    g_BeamFX[0].reset();
    g_BeamFX[1].reset();
}

/*
================
FX_DeInitCharacter

Ends the effects of the character that this player has
================
*/
void FX_DeInitCharacter(int iPlayerID)
{
    G_Object_Type *pGObj;
    FX_CHARACTER *pCFX;    // our name

    pGObj = &G_Objects[iPlayerID + 1];

    switch (pGObj->character_type)
    {
    case 0:
        FX_CYCLOPS_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Cyclops);
        break;

    case 8:
        FX_SABRETOOTH_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Sabretooth);
        break;

    case 2:
        FX_GAMBIT_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Gambit);
        break;

    case 22:
        FX_BASTION_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Bastion);
        break;

    case 4:
        FX_BEAST_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Beast);
        break;

    case 18:
        FX_BISHOP_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Bishop);
        break;

    case 23:
        FX_BLOB_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Blob);
        break;

    case 17:
        FX_BPSYLOCKE_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Bpsylocke);
        break;

    case 19:
        FX_DARKPHOENIX_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Darkphoenix);
        break;

    case 12:
        FX_FORGE_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Forge);
        break;

    case 15:
        FX_HAVOK_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Havok);
        break;

    case 13:
        FX_JUGGERNAUT_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Juggernaut);
        break;

    case 16:
        FX_LADYDEATH_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Ladydeath);
        break;

    case 9:
        FX_MAGNETO_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Magneto);
        break;

    case 7:
        FX_MYSTIQUE_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Mystique);
        break;

    case 10:
        FX_NIGHTCRAWLER_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Nightcrawler);
        break;

    case 5:
        FX_PHOENIX_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Phoenix);
        break;

    case 14:
        FX_PSYLOCKE_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Psylocke);
        break;

    case 24:
        FX_PYRO_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Pyro);
        break;

    case 11:
        FX_ROGUE_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Rogue);
        break;

    case 20:
        FX_SENTINEL_A_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Sentinel_a);
        break;

    case 21:
        FX_SENTINEL_B_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Sentinel_b);
        break;

    case 3:
        FX_STORM_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Storm);
        break;

    case 6:
        FX_TOAD_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Toad);
        break;

    case 1:
        FX_WOLVERINE_DeInit(iPlayerID, &g_CharacterFX[iPlayerID].charFX.Wolverine);
        break;
    }

    pCFX = &g_CharacterFX[iPlayerID];

    for (int i = 0; i < pCFX->iFileCount; i++)
    {
        CHARACTER_FX_FILE *pFile = &pCFX->pFileList[i];    // our name

        if (pFile->iMeshFileID)
        {
            func_001B1670((MASTER_ENUM) (pCFX->iBaseMeshID + pFile->iMeshID));
        }
    }
}

/*
================
FX_HitOccurred

A hit of this player's projectile: shows the particles that belong to it. True when a model with such particles was found
================
*/
bool FX_HitOccurred(int iPlayerID, int iHit_Sprite_Height)
{
    bool bRet;
    G_Object_Type *pGObj;
    CharGSObjectFXContainer *pCOFC;
    CharParticleFXContainer *pCPFC;
    CharGSObjectFX *pCOFX;

    bRet = false;
    pGObj = &G_Objects[iPlayerID + 1];

    switch (pGObj->character_type)
    {
    case 22:
    {
        BastionFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bastion;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 4:
    {
        BeastFX *pFX = &g_CharacterFX[iPlayerID].charFX.Beast;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 18:
    {
        BishopFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bishop;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 23:
    {
        BlobFX *pFX = &g_CharacterFX[iPlayerID].charFX.Blob;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 17:
    {
        BpsylockeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bpsylocke;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 0:
    {
        CyclopsFX *pFX = &g_CharacterFX[iPlayerID].charFX.Cyclops;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 19:
    {
        DarkphoenixFX *pFX = &g_CharacterFX[iPlayerID].charFX.Darkphoenix;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 12:
    {
        ForgeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Forge;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 2:
    {
        GambitFX *pFX = &g_CharacterFX[iPlayerID].charFX.Gambit;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 15:
    {
        HavokFX *pFX = &g_CharacterFX[iPlayerID].charFX.Havok;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 13:
    {
        JuggernautFX *pFX = &g_CharacterFX[iPlayerID].charFX.Juggernaut;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 16:
    {
        LadydeathFX *pFX = &g_CharacterFX[iPlayerID].charFX.Ladydeath;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 9:
    {
        MagnetoFX *pFX = &g_CharacterFX[iPlayerID].charFX.Magneto;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 7:
    {
        MystiqueFX *pFX = &g_CharacterFX[iPlayerID].charFX.Mystique;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 10:
    {
        NightcrawlerFX *pFX = &g_CharacterFX[iPlayerID].charFX.Nightcrawler;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 5:
    {
        PhoenixFX *pFX = &g_CharacterFX[iPlayerID].charFX.Phoenix;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 14:
    {
        PsylockeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Psylocke;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 24:
    {
        PyroFX *pFX = &g_CharacterFX[iPlayerID].charFX.Pyro;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 11:
    {
        RogueFX *pFX = &g_CharacterFX[iPlayerID].charFX.Rogue;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 8:
    {
        SabretoothFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sabretooth;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 20:
    {
        Sentinel_aFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sentinel_a;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 21:
    {
        Sentinel_bFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sentinel_b;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 3:
    {
        StormFX *pFX = &g_CharacterFX[iPlayerID].charFX.Storm;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 6:
    {
        ToadFX *pFX = &g_CharacterFX[iPlayerID].charFX.Toad;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    case 1:
    {
        WolverineFX *pFX = &g_CharacterFX[iPlayerID].charFX.Wolverine;

        pCOFC = &pFX->objectContainer;
        pCPFC = &pFX->particleContainer;
        break;
    }

    default:
        return false;
    }

    pCOFX = FX_FindGSObjHit(pCOFC->pObjectList, pCOFC->iMaxObjects);
    if (pCOFX)
    {
        pGObj->remulti_delay = abs(anim_p_info[pCOFX->pPhysicsModel->iAnimID]->remultihit_delay);

        if (pCOFX->iHitParticleCount > 0)
        {
            pCPFC->iHit_Sprite_Height = iHit_Sprite_Height;
            FX_ShowHitParticle(pCOFX, pCPFC, pGObj);
            bRet = true;
        }
    }

    return bRet;
}

/*
================
FX_LoadCharacterModels

Loads the models and textures of the effects that this player's character has, and the texture of its beam
================
*/
void FX_LoadCharacterModels(int iPlayerID, int iPlayerMem, unsigned int iVram)
{
    G_Object_Type *pGObj;
    int iBaseMeshID;
    int iFilesCount;
    CHARACTER_FX_FILE *pFileList;
    FX_CHARACTER *pCFX;

    pGObj = &G_Objects[iPlayerID + 1];
    pCFX = &g_CharacterFX[iPlayerID];

    if (pGObj->object_number == 1)
    {
        iBaseMeshID = PLAYER_ONE_FX_MESH;
    }
    else
    {
        iBaseMeshID = PLAYER_TWO_FX_MESH;
    }

    switch (pGObj->character_type)
    {
    case 22:
        LoadObjectTexture(g_nBeamTextures[0], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_BASTION_FileList;
        iFilesCount = 2;
        break;

    case 4:
        pFileList = FX_BEAST_FileList;
        iFilesCount = 1;
        break;

    case 18:
        LoadObjectTexture(g_nBeamTextures[1], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_BISHOP_FileList;
        iFilesCount = 1;
        break;

    case 23:
        pFileList = FX_BLOB_FileList;
        iFilesCount = 1;
        break;

    case 17:
        pFileList = FX_BPSYLOC_FileList;
        iFilesCount = 1;
        break;

    case 0:
        LoadObjectTexture(g_nBeamTextures[2], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_CYCLOPS_FileList;
        iFilesCount = 1;
        break;

    case 19:
        pFileList = FX_DARKPHO_FileList;
        iFilesCount = 9;
        break;

    case 12:
        LoadObjectTexture(g_nBeamTextures[3], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_FORGE_FileList;
        iFilesCount = 7;
        break;

    case 2:
        pFileList = FX_GAMBIT_FileList;
        iFilesCount = 6;
        break;

    case 15:
        LoadObjectTexture(g_nBeamTextures[4], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_HAVOK_FileList;
        iFilesCount = 3;
        break;

    case 13:
        pFileList = FX_JUGGERN_FileList;
        iFilesCount = 1;
        break;

    case 16:
        pFileList = FX_LADYDEA_FileList;
        iFilesCount = 1;
        break;

    case 9:
        LoadObjectTexture(g_nBeamTextures[5], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_MAGNETO_FileList;
        iFilesCount = 6;
        break;

    case 7:
        LoadObjectTexture(g_nBeamTextures[6], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        LoadObjectTexture(FILE_EFFECTS_MYSTIQU_ZZMYSTIQUSCOPE001_P2N, 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_MYSTIQU_FileList;
        iFilesCount = 1;
        break;

    case 10:
        pFileList = FX_NIGHTCR_FileList;
        iFilesCount = 1;
        break;

    case 5:
        pFileList = FX_PHOENIX_FileList;
        iFilesCount = 9;
        break;

    case 14:
        pFileList = FX_PSYLOCK_FileList;
        iFilesCount = 1;
        break;

    case 24:
        pFileList = FX_PYRO_FileList;
        iFilesCount = 1;
        break;

    case 11:
        pFileList = FX_ROGUE_FileList;
        iFilesCount = 1;
        break;

    case 8:
        pFileList = FX_SABRETO_FileList;
        iFilesCount = 1;
        break;

    case 20:
        LoadObjectTexture(g_nBeamTextures[7], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        LoadObjectTexture(FILE_EFFECTS_TOAD_ZZTOADGLASS001_P2N, 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);

        pFileList = FX_SENTINA_FileList;
        iFilesCount = 1;
        break;

    case 21:
        LoadObjectTexture(g_nBeamTextures[8], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_SENTINB_FileList;
        iFilesCount = 4;
        break;

    case 3:
        LoadObjectTexture(g_nBeamTextures[9], 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_STORM_FileList;
        iFilesCount = 3;
        break;

    case 6:
        LoadObjectTexture(FILE_EFFECTS_TOAD_ZZTOADGLASS001_P2N, 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
        pFileList = FX_TOAD_FileList;
        iFilesCount = 1;
        break;

    case 1:
        pFileList = FX_WOLVERI_FileList;
        iFilesCount = 1;
        break;

    default:
        pFileList = NULL;
        break;
    }

    pCFX->iBaseMeshID = iBaseMeshID;
    pCFX->iFileCount = iFilesCount;
    pCFX->pFileList = pFileList;

    if (pFileList)
    {
        for (int iFile = 0; iFile < iFilesCount; iFile++)
        {
            if (pFileList->iTextureFileID && pFileList->iMeshFileID)
            {
                LoadObjectTexture(pFileList->iTextureFileID, 5, iPlayerMem, iVram, (ASYNC_FLAGS) 0);
                LoadObjectEffect(pFileList->iMeshFileID, iPlayerID, (MASTER_ENUM) (iBaseMeshID + pFileList->iMeshID), iPlayerMem);
            }
            pFileList++;
        }
    }
}

/*
================
ProcessEffectTrigger

Carries out an effect that the data of an animation asks for. type says what ptr is: 0 a fighter (G_Object_Type), 1 a model. The last
three arguments are 16 bits with a sign
================
*/
void ProcessEffectTrigger(void *ptr, int type, int iAnim, int iFrame, int iEffectID, int iArg1, int iArg2, int iArg3, int iArg4)
{
    if (iArg2 & 0x8000)
    {
        iArg2 |= 0xFFFF0000;
    }
    if (iArg3 & 0x8000)
    {
        iArg3 |= 0xFFFF0000;
    }
    if (iArg4 & 0x8000)
    {
        iArg4 |= 0xFFFF0000;
    }

    if (type == 0)
    {
        ProcessCharEffectTrigger((G_Object_Type *) ptr, iAnim, iFrame, iEffectID, iArg1, iArg2, iArg3, iArg4);
    }
    else if (type == 1)
    {
        ProcessModelEffectTrigger(ptr, iAnim, iFrame, iEffectID, iArg1, iArg2, iArg3, iArg4);
    }
}

/*
================
ProcessGlobalCharEffectTrigger

The effects that every character can ask for. Most commands only set what the next particle, model, projectile or beam will be like, and
those with LIMB or START in their names show it
================
*/
void ProcessGlobalCharEffectTrigger(CharParticleFXContainer *pCPFC, CharGSObjectFXContainer *pCOFC, G_Object_Type *pGObj, int iAnim, int iFrame,
        CHARACTER_FX_COMMANDS eEffect, int iArg1, int iArg2, int iArg3, int iArg4)
{
    // the particles come from the player's own file, or from the opponent's while the character uses the opponent's effects
    if (pCPFC->iParticleWadType == 2 || pCPFC->iParticleWadType == 3)
    {
        if (pGObj->character_type != pGObj->sUse_Opp_Effect_Data)
        {
            if (pGObj->object_number == 1)
            {
                pCPFC->iParticleWadType = 3;
            }
            else
            {
                pCPFC->iParticleWadType = 2;
            }
        }
        else
        {
            if (pGObj->object_number == 1)
            {
                pCPFC->iParticleWadType = 2;
            }
            else
            {
                pCPFC->iParticleWadType = 3;
            }
        }
    }

    switch (eEffect)
    {
    case CHARACTER_FX_KILL_PARTICLES:
        FX_ParticlesRemoveAll(pCPFC, false, pGObj);
        break;

    case CHARACTER_FX_KILL_PARTICLES_INSTANT:
        FX_ParticlesRemoveAll(pCPFC, true, pGObj);
        break;

    case CHARACTER_FX_LIMB_PARTICLE:
        FX_AttachParticleToLimb(pCPFC, pGObj, iArg1, iArg4, iArg2, 0);
        break;

    case CHARACTER_FX_LIMB_GPARTICLE:
        FX_AttachParticleToLimb(pCPFC, pGObj, iArg1, iArg4, iArg2, 1);
        break;

    case CHARACTER_FX_HIT_LIMB_PARTICLE:
    {
        int offset[4];

        offset[0] = pCPFC->iParticleOffset[0];
        offset[1] = pCPFC->iParticleOffset[1];
        offset[2] = pCPFC->iParticleOffset[2];

        if (pCOFC->iHitParticleCount < 5)
        {
            HitFX *pTempHitFX;

            pTempHitFX = FX_AddHitParticle((char) iArg1, iArg2, iArg3, iArg4, iAnim, pCPFC->iParticleLifeTime,
                    pCPFC->fParticleDirectionAngle, offset);
            if (pTempHitFX)
            {
                pCOFC->m_ppHitFX[pCOFC->iHitParticleCount++] = pTempHitFX;
            }
        }
        break;
    }

    case CHARACTER_FX_HIT_OFF:
        pCOFC->iHitParticleCount = 0;
        break;

    case CHARACTER_FX_SET_PARTICLE_LIFETIME:
        FX_SetParticleLifeTime(pCPFC, iArg2);
        break;

    case CHARACTER_FX_SET_PARTICLE_COLLISION:
        FX_SetParticleCollision(pCPFC, iArg2, iArg3);
        break;

    case CHARACTER_FX_SET_PARTICLE_DIR:
        FX_SetParticleDirection(pCPFC, iArg2);
        break;

    case CHARACTER_FX_SET_PARTICLE_OFFSET:
        FX_SetParticleOffset(pCPFC, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SETUP_PROJECTILE_WAVELENGTH:
        FX_SetParticleWavelength(pCPFC, iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SETUP_PROJECTILE_HOMING:
        FX_SetParticleHoming(pCPFC, iArg1, iArg2);
        break;

    case CHARACTER_FX_LIMB_MODEL:
        FX_AttachModelToLimb(pCOFC, pGObj, iArg1, iArg4, iArg2, iArg3);
        break;

    case CHARACTER_FX_SET_MODEL_PARAMS:
    {
        float fScale;

        fScale = iArg4;
        fScale /= 4096.0f;
        FX_SetModelParams(pCOFC, iArg1, iArg2, iArg3, fScale);
        break;
    }

    case CHARACTER_FX_SET_MODEL_SCALE:
        FX_SetModelScale(pCOFC, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_MODEL_OFFSET:
        FX_SetModelOffset(pCOFC, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_MODEL_ANGLES:
        FX_SetModelAngles(pCOFC, iArg2, iArg3, iArg4, pGObj);
        break;

    case CHARACTER_FX_SET_MODEL_ROT:
        FX_SetModelRotate(pCOFC, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_MODEL_FADE:
        FX_SetModelFade(pCOFC, iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_MODEL_FLEX_UP:
        FX_SetModelFlexUp(pCOFC, iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_MODEL_FLEX_DOWN:
        FX_SetModelFlexDown(pCOFC, iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_PROJECTILE:
    {
        float fGravity;

        fGravity = iArg3;
        fGravity /= 4096.0f;
        FX_SetProjectileParams(pCPFC, fGravity, iArg2, iArg1, iArg4);
        break;
    }

    case CHARACTER_FX_SET_LIGHT:
        FX_SetLight(iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_PROJECTILE_DIR:
        FX_SetProjectileDirection(pCPFC, iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_FLOOR_BOMB:
        FX_Set_Floor_Bomb(pCPFC, iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_START_PROJECTILE:
        FX_StartProjectile(pCPFC, pCOFC, pGObj, iArg4, iArg2, iArg3, iArg1, iAnim);
        break;

    case CHARACTER_FX_BREAKGROUP:
        if (iArg1 == Background_Number && G_Transition_Number == iArg4 && iArg2 == Background_Sub_Number)
        {
            gpGamePhysic->InitiateBreakGroup(iArg3);
        }
        break;

    case CHARACTER_FX_TIMEBOMB:
        gpGamePhysic->TimeBomb(pGObj, iArg2);
        break;

    case CHARACTER_FX_MIND_CONTROL:
        gpGamePhysic->InitiateMindControl(pGObj, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_BEAM_COLOR1:
        g_BeamFX[pGObj->object_number - 1].setColor1(iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_BEAM_COLOR2:
        g_BeamFX[pGObj->object_number - 1].setColor2(iArg1, iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_BEAM_OFFSET:
        g_BeamFX[pGObj->object_number - 1].setOffset(iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_BEAM_FADE_FLAGS:
        g_BeamFX[pGObj->object_number - 1].setFadeFlags(iArg3, iArg2);
        break;

    case CHARACTER_FX_SET_BEAM_SIZE_SIZELIMIT_SCALE:
        g_BeamFX[pGObj->object_number - 1].setScaleAndSizeSizeLim(iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_BEAM_DIRECTION:
        g_BeamFX[pGObj->object_number - 1].setBeamDirection(iArg2, iArg3, iArg4);
        break;

    case CHARACTER_FX_SET_BEAM_HIT_PARTICLE:
        g_BeamFX[pGObj->object_number - 1].setHitParticle(iArg1, iArg2, iArg3);
        break;

    case CHARACTER_FX_START_BEAM:
    {
        unsigned char subObject = iArg1;         // our name
        unsigned char aimedSubObject = iArg2;    // our name

        subObject = GeneralSub2CharacterSub(pGObj, subObject);
        aimedSubObject = GeneralSub2CharacterSub(pGObj, aimedSubObject);

        g_BeamFX[pGObj->object_number - 1].startBeam(pGObj, subObject, aimedSubObject, iArg3, g_nBeamTextures[iArg4]);
        break;
    }
    }
}

/*
================
FX_KillCharacterEffects

Takes this fighter's beams away
================
*/
void FX_KillCharacterEffects(G_Object_Type *object_p)
{
    g_BeamFX[object_p->object_number - 1].KillCharacterBeams(object_p);
}

/*
================
FX_ShowHitParticle

Shows the particles that a model has for the case that it hits, each where and as it was asked for, and takes them off the model's list.
What the next particle of the character will be like stays as it was
================
*/
bool FX_ShowHitParticle(CharGSObjectFX *pCOFX, CharParticleFXContainer *pCPFC, G_Object_Type *pGObj)
{
    int used;

    used = 0;

    for (int counter = 0; counter < pCOFX->iHitParticleCount; counter++)
    {
        HitFX *pCurHitFX;

        pCurHitFX = pCOFX->m_ppHitFX[counter];

        if (pCurHitFX && pCOFX->pPhysicsModel->iAnimID == pCurHitFX->m_nHitAnimID)
        {
            int iParticleLifeTime;
            int iParticleOffset[3];
            float fParticleDirectionAngle;

            iParticleLifeTime = pCPFC->iParticleLifeTime;
            fParticleDirectionAngle = pCPFC->fParticleDirectionAngle;
            iParticleOffset[0] = pCPFC->iParticleOffset[0];
            iParticleOffset[1] = pCPFC->iParticleOffset[1];
            iParticleOffset[2] = pCPFC->iParticleOffset[2];

            pCPFC->iParticleLifeTime = pCurHitFX->m_nHitParticleLifeTime;
            pCPFC->fParticleDirectionAngle = pCurHitFX->m_fHitParticleDirectionAngle;
            pCPFC->iParticleOffset[0] = pCurHitFX->m_pnHitParticleOffset[0];
            pCPFC->iParticleOffset[1] = pCurHitFX->m_pnHitParticleOffset[1];
            pCPFC->iParticleOffset[2] = pCurHitFX->m_pnHitParticleOffset[2];

            FX_AttachParticleToLimb(pCPFC, pGObj, pCurHitFX->m_nHitLimb, pCurHitFX->m_nHitLifeTime, pCurHitFX->m_nHitParticleID, 2);

            pCPFC->iParticleLifeTime = iParticleLifeTime;
            pCPFC->fParticleDirectionAngle = fParticleDirectionAngle;
            pCPFC->iParticleOffset[0] = iParticleOffset[0];
            pCPFC->iParticleOffset[1] = iParticleOffset[1];
            pCPFC->iParticleOffset[2] = iParticleOffset[2];

            HitFX_FreeHitFX(pCurHitFX);
            pCOFX->m_ppHitFX[counter] = NULL;
            used++;
        }
        else
        {
            pCOFX->m_ppHitFX[counter] = NULL;
            used++;
        }
    }

    pCOFX->iHitParticleCount -= used;

    return true;
}

/*
================
ProcessCharEffectTrigger

Carries out an effect of a fighter: one that all characters have, or, from CHARACTER_FX_COMMAND_MAX on, one of the character's own
================
*/
void ProcessCharEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, int iEffectID, int iArg1, int iArg2, int iArg3, int iArg4)
{
    switch (pGObj->character_type)
    {
    case 0:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            CyclopsFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Cyclops;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_CYCLOPS_ProcessEffectTrigger(pGObj, iAnim, iFrame, (CYCLOPS_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 8:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            SabretoothFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Sabretooth;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_SABRETOOTH_ProcessEffectTrigger(pGObj, iAnim, iFrame, (SABRETOOTH_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 2:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            GambitFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Gambit;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_GAMBIT_ProcessEffectTrigger(pGObj, iAnim, iFrame, (GAMBIT_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 22:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            BastionFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Bastion;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_BASTION_ProcessEffectTrigger(pGObj, iAnim, iFrame, (BASTION_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 4:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            BeastFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Beast;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_BEAST_ProcessEffectTrigger(pGObj, iAnim, iFrame, (BEAST_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 18:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            BishopFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Bishop;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_BISHOP_ProcessEffectTrigger(pGObj, iAnim, iFrame, (BISHOP_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 23:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            BlobFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Blob;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_BLOB_ProcessEffectTrigger(pGObj, iAnim, iFrame, (BLOB_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 17:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            BpsylockeFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Bpsylocke;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_BPSYLOCKE_ProcessEffectTrigger(pGObj, iAnim, iFrame, (BPSYLOCKE_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 19:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            DarkphoenixFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Darkphoenix;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_DARKPHOENIX_ProcessEffectTrigger(pGObj, iAnim, iFrame, (DARKPHOENIX_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 12:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            ForgeFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Forge;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_FORGE_ProcessEffectTrigger(pGObj, iAnim, iFrame, (FORGE_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 15:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            HavokFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Havok;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_HAVOK_ProcessEffectTrigger(pGObj, iAnim, iFrame, (HAVOK_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 13:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            JuggernautFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Juggernaut;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_JUGGERNAUT_ProcessEffectTrigger(pGObj, iAnim, iFrame, (JUGGERNAUT_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 16:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            LadydeathFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Ladydeath;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_LADYDEATH_ProcessEffectTrigger(pGObj, iAnim, iFrame, (LADYDEATH_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 9:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            MagnetoFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Magneto;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_MAGNETO_ProcessEffectTrigger(pGObj, iAnim, iFrame, (MAGNETO_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 7:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            MystiqueFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Mystique;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_MYSTIQUE_ProcessEffectTrigger(pGObj, iAnim, iFrame, (MYSTIQUE_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 10:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            NightcrawlerFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Nightcrawler;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_NIGHTCRAWLER_ProcessEffectTrigger(pGObj, iAnim, iFrame, (NIGHTCRAWLER_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 5:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            PhoenixFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Phoenix;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_PHOENIX_ProcessEffectTrigger(pGObj, iAnim, iFrame, (PHOENIX_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 14:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            PsylockeFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Psylocke;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_PSYLOCKE_ProcessEffectTrigger(pGObj, iAnim, iFrame, (PSYLOCKE_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 24:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            PyroFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Pyro;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_PYRO_ProcessEffectTrigger(pGObj, iAnim, iFrame, (PYRO_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 11:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            RogueFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Rogue;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_ROGUE_ProcessEffectTrigger(pGObj, iAnim, iFrame, (ROGUE_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 20:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            Sentinel_aFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Sentinel_a;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_SENTINEL_A_ProcessEffectTrigger(pGObj, iAnim, iFrame, (SENTINEL_A_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 21:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            Sentinel_bFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Sentinel_b;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_SENTINEL_B_ProcessEffectTrigger(pGObj, iAnim, iFrame, (SENTINEL_B_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 3:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            StormFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Storm;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_STORM_ProcessEffectTrigger(pGObj, iAnim, iFrame, (STORM_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 6:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            ToadFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Toad;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_TOAD_ProcessEffectTrigger(pGObj, iAnim, iFrame, (TOAD_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;

    case 1:
        if (iEffectID < CHARACTER_FX_COMMAND_MAX)
        {
            WolverineFX *pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Wolverine;

            ProcessGlobalCharEffectTrigger(&pFX->particleContainer, &pFX->objectContainer, pGObj, iAnim, iFrame,
                    (CHARACTER_FX_COMMANDS) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        else
        {
            FX_WOLVERINE_ProcessEffectTrigger(pGObj, iAnim, iFrame, (WOLVERINE_FX) iEffectID, iArg1, iArg2, iArg3, iArg4);
        }
        break;
    }
}

/*
================
ProcessModelEffectTrigger

Models have no effects of their own
================
*/
void ProcessModelEffectTrigger(void *ptr, int iAnim, int iFrame, int iEffectID, int iArg1, int iArg2, int iArg3, int iArg4)
{
}

/*
================
FX_AssociateModelToGSObject

Gives an object one of the models of this player's effects, with its texture. False when the character has no such model
================
*/
bool FX_AssociateModelToGSObject(int iPlayerID, GS_Object_Type *pGSObj, int iModelID)
{
    int iTextureID;
    FX_CHARACTER *pCFX;
    CHARACTER_FX_FILE *pCFF;

    pCFX = &g_CharacterFX[iPlayerID];

    if (!pCFX->pFileList)
    {
        return false;
    }
    if (iModelID > pCFX->iFileCount)
    {
        return false;
    }

    pCFF = &pCFX->pFileList[iModelID];
    iTextureID = pCFF->iTextureFileID;

    tgtAssociateObjectModel((tgt_Object_Type *) pGSObj, pGSObj->object_number, (MASTER_ENUM) (pCFX->iBaseMeshID + pCFF->iMeshID));
    pGSObj->nTex = tgtGetTextureHandle(iTextureID);

    return true;
}

/*
================
FX_CreatePhysics

Makes a model of the physics that flies from pfOrg in the direction pfDir for at most 300 frames, and lets it move pGSModel. NULL when
there is none left
================
*/
PHYSICS_MODEL *FX_CreatePhysics(GS_Object_Type *pGSObj, GS_Object_Type *pGSModel, float *pfOrg, float *pfDir, float fSpeedMPS, float fGravity,
        int iAnimID)
{
    PHYSICS_MODEL *pPM;
    float fVelocity;

    pPM = PhysicsModelCreate((G_Object_Type *) pGSObj, PB_MOVE, NULL);
    if (!pPM)
    {
        return NULL;
    }

    fVelocity = fSpeedMPS * 1.667f / 0.204f;

    pPM->pGSObj = pGSModel;

    pPM->vecPos[0] = pfOrg[0];
    pPM->vecPos[1] = pfOrg[1];
    pPM->vecPos[2] = pfOrg[2];

    pxMath_Normalize(pPM->vecDir, pfDir);

    pPM->vecVel[0] = fVelocity;
    pPM->vecVel[1] = fVelocity;
    pPM->vecVel[2] = fVelocity;

    pPM->fGravityAdjust = fGravity;
    pPM->iKillFrame = 300;

    return pPM;
}

/*
================
FX_GetSubObjectPosition

Where one of a fighter's limbs is
================
*/
void FX_GetSubObjectPosition(G_Object_Type *pGObj, int iSubObj, float *vecPos)
{
    GS_Object_Type tempObj;

    tgtGet_Sub_Object_Position(pGObj, &tempObj, body_part[pGObj->object_number - 1][iSubObj], 0, 0, 0);

    vecPos[0] = tempObj.x;
    vecPos[1] = tempObj.y;
    vecPos[2] = tempObj.z;
}

/*
================
GeneralSub2CharacterSub

Turns the number of a general limb into the part of this character's model. Left and right are exchanged while the character is
mirrored. Limb 17 of Mystique has a part of its own
================
*/
int GeneralSub2CharacterSub(G_Object_Type *object_p, int sub)
{
    int value;

    value = sub;

    if (value == 17)
    {
        switch (object_p->character_type)
        {
        case 3:        // Storm
            break;

        case 7:        // Mystique
            return 116;
        }
    }

    if (object_p->flipped_f)
    {
        value = right_left_flip[value];
    }

    return body_part[object_p->object_number - 1][value];
}

/*
================
GeneralSub2CharacterSubAndOffset

The same, and vecOffset says how far from that part the effect has to be
================
*/
int GeneralSub2CharacterSubAndOffset(G_Object_Type *object_p, int sub, float *vecOffset)
{
    int value;

    value = sub;

    vecOffset[0] = 0.0f;
    vecOffset[1] = 0.0f;
    vecOffset[2] = 0.0f;

    if (value == 17)
    {
        switch (object_p->character_type)
        {
        case 3:        // Storm
            break;

        case 7:        // Mystique
            vecOffset[0] = -160.0f;
            vecOffset[1] = 0.0f;
            vecOffset[2] = -50.0f;
            return 116;
        }
    }

    if (object_p->flipped_f)
    {
        value = right_left_flip[sub];
    }

    return body_part[object_p->object_number - 1][value];
}

/*
================
FX_InitParticleContainer

Sets up a character's list of particles. iPFXType is the file that they come from: 2 and 3 are those of the two characters
================
*/
void FX_InitParticleContainer(CharParticleFXContainer *pCPFC, CharParticleFX *pCPFX, int iMaxParticles, int iPFXType)
{
    pCPFC->iActiveCount = 0;
    pCPFC->iMaxParticles = iMaxParticles;
    pCPFC->iParticleWadType = iPFXType;
    pCPFC->pParticleList = pCPFX;

    FX_SetProjectileParams(pCPFC, 1.0f, 0, 8, 0);
    FX_SetParticleOffset(pCPFC, 0, 0, 0);
    FX_SetParticleDirection(pCPFC, 0);
    FX_SetProjectileDirection(pCPFC, 0, 0, 0, 1);
}

/*
================
FX_InitGSObjectContainer

Sets up a character's list of models. Each gets its object at once, which stays hidden until the model is used
================
*/
void FX_InitGSObjectContainer(CharGSObjectFXContainer *pCOFC, CharGSObjectFX *pCOFX, int iMaxObjects)
{
    pCOFC->iActiveCount = 0;
    pCOFC->iMaxObjects = iMaxObjects;
    pCOFC->pObjectList = pCOFX;

    for (int i = 0; i < iMaxObjects; i++)
    {
        memset(pCOFX, 0, sizeof(CharGSObjectFX));
        pCOFX->pGSObject = GetAvailableObject();
        pCOFX->pGSObject->hidden_f = 1;
        pCOFX++;
    }

    FX_SetModelParams(pCOFC, 0, 0, 128, 1.0f);
    FX_SetModelOffset(pCOFC, 0, 0, 0);
}

/*
================
FX_DeInitGSObjectContainer

Gives the objects of the models back
================
*/
void FX_DeInitGSObjectContainer(CharGSObjectFXContainer *pCOFC, CharGSObjectFX *pCOFX)
{
    int i;
    int count;

    count = pCOFC->iMaxObjects;

    for (i = 0; i < count; i++)
    {
        if (pCOFX->pGSObject)
        {
            pCOFX->pGSObject->header.free = 1;
        }
        pCOFX++;
    }
}

/*
================
FX_GetAvailableParticleStruct

Takes a free place in the list and counts it. NULL when all are in use
================
*/
CharParticleFX *FX_GetAvailableParticleStruct(CharParticleFXContainer *pCPFC)
{
    int iPID = 0;
    CharParticleFX *pCPFX;

    pCPFX = pCPFC->pParticleList;

    while (pCPFX->bOn && iPID < pCPFC->iMaxParticles)
    {
        pCPFX++;
        iPID++;
    }

    if (iPID >= pCPFC->iMaxParticles)
    {
        pCPFX = NULL;
    }
    else
    {
        pCPFC->iActiveCount++;
        g_FXCurrentParticleCount++;
    }

    return pCPFX;
}

/*
================
FX_GetAvailableGSObjectStruct

Takes a free place in the list, shows its object and clears what the last model left. NULL when all are in use
================
*/
CharGSObjectFX *FX_GetAvailableGSObjectStruct(CharGSObjectFXContainer *pCOFC)
{
    int iPID = 0;
    CharGSObjectFX *pCOFX;

    pCOFX = pCOFC->pObjectList;

    while ((pCOFX->bOn || pCOFX->iReuseDelay) && iPID < pCOFC->iMaxObjects)
    {
        if (pCOFX->iReuseDelay)
        {
            pCOFX->iReuseDelay--;
        }

        pCOFX++;
        iPID++;
    }

    if (iPID >= pCOFC->iMaxObjects)
    {
        pCOFX = NULL;
    }
    else
    {
        GS_Object_Type *pGSObj;

        pGSObj = pCOFX->pGSObject;
        pGSObj->UpdateRoutine = NULL;
        pGSObj->trans_offset[0] = 0.0f;
        pGSObj->trans_offset[1] = 0.0f;
        pGSObj->trans_offset[2] = 0.0f;

        g_FXCurrentObjectCount++;

        pCOFC->iActiveCount++;
        pCOFX->bOn = true;
        pCOFX->pGSObject->hidden_f = 0;
        pCOFX->vecRot[0] = 0.0f;
        pCOFX->vecRot[1] = 0.0f;
        pCOFX->vecRot[2] = 0.0f;
        pCOFX->iFadeFrames[0] = 0;
        pCOFX->iFadeFrames[1] = 0;
        pCOFX->iLifeTime = 1;
        pCOFX->bTrackPos = false;
        pCOFX->pPhysicsModel = NULL;
    }

    return pCOFX;
}

/*
================
FX_AttachParticleToLimb

Shows particles at a limb of the fighter for iLifeTime frames; they stay with the limb unless the flags say otherwise. A negative limb
is the place of the last hit. iParticleID is the number of the particles with flags (PART_FLG_...). With iFlexVar 1 the
particles come from the file that all characters share. NULL when there is no room
================
*/
CharParticleFX *FX_AttachParticleToLimb(CharParticleFXContainer *pCPFC, G_Object_Type *pGObj, int iLimb, int iLifeTime, int iParticleID, int iFlexVar)
{
    int iSubObj;
    GENERATOR_DEF_t *pParGen;
    PARTICLECOMMAND_t parCom;
    pxVec4f vecOffset;
    CharParticleFX *pCPFX;
    G_Object_Type *pGSModel;
    int iParticleWadType;
    GS_Object_Type tempObj;

    if (!(pCPFX = FX_GetAvailableParticleStruct(pCPFC)))
    {
        return NULL;
    }

    if (iParticleID & PART_FLG_OPPONENT)
    {
        pGSModel = &G_Objects[3 - pGObj->object_number];
    }
    else
    {
        pGSModel = pGObj;
    }

    if (iLimb < 0)
    {
        iSubObj = -1;    // vecOffset has no value then
    }
    else
    {
        iSubObj = GeneralSub2CharacterSubAndOffset(pGSModel, iLimb, vecOffset);
    }

    iParticleWadType = pCPFC->iParticleWadType;
    if (iFlexVar == 1)
    {
        iParticleWadType = 0;
    }

    Particle_Get_Stored_Effect(iParticleWadType, iParticleID & PART_FLG_ID_MASK, &parCom);

    if (iSubObj < 0 || (iParticleID & (PART_FLG_UNLINK | PART_FLG_TRACK_POS_ONLY)))
    {
        parCom.pGObj = NULL;
        parCom.nSubObj = -2;
    }
    else
    {
        parCom.pGObj = pGSModel;
        parCom.nSubObj = iSubObj;
    }

    if (iParticleID & PART_FLG_SORT_BEHIND)
    {
        parCom.nEffectFlags |= 0x2000;
        parCom.nEffectFlags &= ~0x10;
    }
    else if (!(parCom.nEffectFlags & 0x2000))
    {
        parCom.nEffectFlags |= 0x10;
    }

    if (iParticleID & PART_FLG_OFFSET)
    {
        float fX;
        float fZ;
        float fAngle;

        fAngle = pGObj->yr * 6.2831855f / 4096.0f;

        vecOffset[0] += pCPFC->iParticleOffset[0];
        vecOffset[1] += pCPFC->iParticleOffset[1];
        vecOffset[2] += pCPFC->iParticleOffset[2];

        fX = vecOffset[2] * cosf(fAngle) + vecOffset[0] * sinf(fAngle);
        fZ = vecOffset[0] * cosf(fAngle) - vecOffset[2] * sinf(fAngle);
        vecOffset[0] = fX;
        vecOffset[2] = fZ;

        parCom.nGenFlags |= 0x40000000;
    }
    else if (iParticleID & PART_FLG_ROT_OFFSET)
    {
        if (pGObj->flipped_f)
        {
            vecOffset[0] -= pCPFC->iParticleOffset[0];
            vecOffset[1] += pCPFC->iParticleOffset[1];
            vecOffset[2] += pCPFC->iParticleOffset[2];
        }
        else
        {
            vecOffset[0] += pCPFC->iParticleOffset[0];
            vecOffset[1] += pCPFC->iParticleOffset[1];
            vecOffset[2] += pCPFC->iParticleOffset[2];
        }

        parCom.nGenFlags &= ~0x40000000;
    }

    if (pCPFC->iParticleCollision)
    {
        if (pCPFC->iParticleCollision & PART2_FLG_COLLISION_OPPONENT)
        {
            if (pGObj->object_number == 2)
            {
                parCom.nGenFlags |= 0x100;
            }
            else
            {
                parCom.nGenFlags |= 0x200;
            }
        }
        if (pCPFC->iParticleCollision & PART2_FLG_COLLISION_PARTICLE)
        {
            if (pGObj->object_number == 2)
            {
                parCom.nGenFlags |= 0x400;
            }
            else
            {
                parCom.nGenFlags |= 0x800;
            }
        }

        parCom.iAnim = pGObj->animation_info.current_animation;
        parCom.iCollisionRange = pCPFC->iParticleCollisionRange;

        pCPFC->iParticleCollision = 0;
    }

    parCom.pfOffset[0] = vecOffset[0];
    parCom.pfOffset[1] = vecOffset[1];
    parCom.pfOffset[2] = vecOffset[2];

    pParGen = Particle_Add_Generator(&parCom);
    if (!pParGen)
    {
        pCPFC->iActiveCount--;
        g_FXCurrentParticleCount--;
        return NULL;
    }

    pCPFX->iLifeTime = iLifeTime;
    pCPFX->iLifeTimeStart = iLifeTime;
    pCPFX->iParticleID = iParticleID;
    pCPFX->iSubObj = iSubObj;
    pCPFX->pGObj = pGSModel;
    pCPFX->pParGen = pParGen;
    pCPFX->bOn = true;
    pCPFX->bObjectParticle = false;
    pCPFX->bPosParticle = false;
    pCPFX->bSubObj = false;

    if (iSubObj < 0)
    {
        tempObj.x = attack_part.x;
        tempObj.y = attack_part.y;
        tempObj.z = attack_part.z;
    }
    else
    {
        tgtGet_Sub_Object_Position(pGSModel, &tempObj, iSubObj, 0, 0, 0);
    }

    // BUG: this never happens, because iParticleCollision was cleared above
    if (pCPFC->iParticleCollision & PART2_FLG_USE_COLLISION_HEIGHT)
    {
        tempObj.y = attack_part.y;
    }

    if (iParticleID & PART_FLG_TRACK_POS_ONLY)
    {
        pCPFX->bSubObj = true;
    }
    else if (iParticleID & PART_FLG_UNLINK)
    {
        tempObj.x += vecOffset[0];
        tempObj.y += vecOffset[1];
        tempObj.z += vecOffset[2];

        pParGen->generator.m_pfOffset[0] = 0.0f;
        pParGen->generator.m_pfOffset[1] = 0.0f;
        pParGen->generator.m_pfOffset[2] = 0.0f;

        pParGen->generator.SetLocation(tempObj.x, tempObj.y, tempObj.z);
    }

    if (iSubObj < 0)
    {
        pParGen->generator.SetLocation(tempObj.x, tempObj.y, tempObj.z);
    }

    pCPFX->vecPos[0] = tempObj.x;
    pCPFX->vecPos[1] = tempObj.y;
    pCPFX->vecPos[2] = tempObj.z;

    if (iParticleID & PART_FLG_TRANSLATE)
    {
        pParGen->generator.m_nGenFlags |= 0x4000000;
    }

    if (iParticleID & PART_FLG_FORWARD_DIR)
    {
        pxVec4f vecDir;

        FX_GetForwardDirVector(pGSModel, pCPFX->vecPos, vecDir);
        pParGen->generator.SetDir(vecDir);
    }
    else if (iParticleID & PART_FLG_DIRECTION)
    {
        pxVec4f vecDir;
        float fAngle;

        FX_GetForwardDirVector(pGSModel, pCPFX->vecPos, vecDir);

        fAngle = pCPFC->fParticleDirectionAngle - 2048.0f;
        if (fAngle >= 2048.0f)
        {
            fAngle -= 4096.0f;
        }
        else if (fAngle > -1024.0f && fAngle <= 1024.0f)
        {
            vecDir[0] = -vecDir[0];
            vecDir[2] = -vecDir[2];
        }

        vecDir[1] = sinf(fAngle * 6.2831855f / 4096.0f);
        vecDir[3] = 1.0f;

        if (vecDir[1] > 0.8f || vecDir[1] < -0.8f)
        {
            if (vecDir[1] == 1.0f || vecDir[1] == -1.0f)
            {
                vecDir[0] = vecDir[2] = 0.0f;
            }
            else
            {
                vecDir[1] *= 2.0f;
            }
        }

        pParGen->generator.SetDir(vecDir);
    }

    return pCPFX;
}

/*
================
FX_AttachModelToLimb

Shows a model at a limb of the fighter for iLifeTime frames, as the last commands have set it. iModelID is the number of the model with
flags (MODEL_LIMB_FLG_...), iArgument its distance in the direction of the opponent when the flags ask for one. NULL when there is
no room
================
*/
GS_Object_Type *FX_AttachModelToLimb(CharGSObjectFXContainer *pCOFC, G_Object_Type *pGObj, int iLimb, int iLifeTime, int iModelID, int iArgument)
{
    int iSubObj;
    pxVec4f vecOffset;
    G_Object_Type *pGSChar;
    GS_Object_Type *pGSModel;
    CharGSObjectFX *pCOFX;
    GS_Object_Type tempObj;

    if (!(pCOFX = FX_GetAvailableGSObjectStruct(pCOFC)))
    {
        return NULL;
    }
    if (!(pGSModel = pCOFX->pGSObject))
    {
        return NULL;
    }

    pCOFX->iModelID = iModelID;

    if (iModelID & MODEL_LIMB_FLG_USE_LIGHT)
    {
        FX_AddModelLight(pCOFX);
    }

    FX_AssociateModelToGSObject(Get_Model_Data_Origin(pGObj), pGSModel, iModelID & MODEL_LIMB_FLG_ID_MASK);
    FX_SetupModel(pCOFC, pCOFX, pGSModel, (int) pGObj->yr);

    if (iModelID & MODEL_LIMB_FLG_OPPONENT)
    {
        pGSChar = &G_Objects[3 - pGObj->object_number];
    }
    else
    {
        pGSChar = pGObj;
    }

    iSubObj = GeneralSub2CharacterSubAndOffset(pGSChar, iLimb, vecOffset);

    if (iModelID & MODEL_LIMB_FLG_GROUND)
    {
        iModelID |= MODEL_LIMB_FLG_UNLINK;
    }

    if (iModelID & (MODEL_LIMB_FLG_UNLINK | MODEL_LIMB_FLG_TRACK_POS))
    {
        pGSModel->pLinkmain = NULL;
        pGSModel->linksub = 0;
    }
    else
    {
        pGSModel->pLinkmain = pGSChar;
        pGSModel->linksub = iSubObj;
    }

    tgtGet_Sub_Object_Position(pGSChar, &tempObj, iSubObj, (int) vecOffset[0], (int) vecOffset[1], (int) vecOffset[2]);

    if (iModelID & MODEL_LIMB_FLG_GROUND)
    {
        tempObj.y = pGSChar->floor_height;
    }

    if (iModelID & MODEL_LIMB_FLG_DISTANCE)
    {
        pxVec4f vecDir;

        FX_GetOpponentDirVector(pGSChar, vecDir);
        pxMath_ScaleVector(vecDir, vecDir, (float) iArgument);

        tempObj.x += vecDir[0];
        tempObj.y += vecDir[1];
        tempObj.z += vecDir[2];
    }

    // a linked model has its place relative to the limb
    if (pGSModel->pLinkmain)
    {
        tempObj.x = vecOffset[0];
        tempObj.y = vecOffset[1];
        tempObj.z = vecOffset[2];

        if (pGSChar->flipped_f && iLimb != right_left_flip[iLimb])
        {
            pGSModel->trans_offset[0] = -pGSModel->trans_offset[0];

            pGSModel->xr2 += 3.1415927f;
            pGSModel->zr2 += 3.1415927f;

            if (pGSModel->xr2 > 3.1415927f)
            {
                pGSModel->xr2 -= 6.2831855f;
            }
            if (pGSModel->zr2 > 3.1415927f)
            {
                pGSModel->zr2 -= 6.2831855f;
            }
        }
    }

    if (iModelID & MODEL_LIMB_FLG_UNLINK)
    {
        pGSModel->yr = pGObj->yr * 6.2831855f / 4096.0f;
    }

    pCOFX->bOn = true;
    pCOFX->bTrackPos = false;
    pCOFX->iLifeTime = iLifeTime;
    pCOFX->iLifeTimeStart = iLifeTime;

    if (iModelID & MODEL_LIMB_FLG_TRACK_POS)
    {
        pCOFX->bTrackPos = true;
        pGSModel->linksub = iSubObj;
    }

    pGSModel->x = tempObj.x;
    pGSModel->y = tempObj.y;
    pGSModel->z = tempObj.z;

    return pGSModel;
}

/*
================
FX_AttachParticleToObject

Shows particles that move with an object for iLifeTime frames. NULL when there is no room
================
*/
CharParticleFX *FX_AttachParticleToObject(CharParticleFXContainer *pCPFC, GS_Object_Type *pGSObj, int iLifeTime, int iParticleID)
{
    PARTICLECOMMAND_t parCom;
    CharParticleFX *pCPFX;
    GENERATOR_DEF_t *pParGen;    // our name

    if (!(pCPFX = FX_GetAvailableParticleStruct(pCPFC)))
    {
        return NULL;
    }

    Particle_Get_Stored_Effect(pCPFC->iParticleWadType, iParticleID & PART_FLG_ID_MASK, &parCom);
    parCom.pGObj = NULL;
    parCom.nSubObj = -2;

    if (iParticleID & PART_FLG_SORT_BEHIND)
    {
        parCom.nEffectFlags |= 0x2000;
        parCom.nEffectFlags &= ~0x10;
    }
    else if (!(parCom.nEffectFlags & 0x2000))
    {
        parCom.nEffectFlags |= 0x10;
    }

    pParGen = Particle_Add_Generator(&parCom);
    if (!pParGen)
    {
        // BUG: the place is counted in iActiveCount and g_FXCurrentParticleCount all the same
        pCPFX->bOn = false;
        return NULL;
    }

    pCPFX->iLifeTime = iLifeTime;
    pCPFX->iLifeTimeStart = iLifeTime;
    pCPFX->iParticleID = iParticleID;
    pCPFX->iSubObj = -2;
    pCPFX->pGObj = (G_Object_Type *) pGSObj;
    pCPFX->pParGen = pParGen;
    pCPFX->bOn = true;
    pCPFX->bObjectParticle = true;
    pCPFX->bPosParticle = false;
    pCPFX->bSubObj = false;

    return pCPFX;
}

/*
================
GetCharParticleFXContainer

The list of a player's particles. iPlayerType is the character
================
*/
CharParticleFXContainer *GetCharParticleFXContainer(int iPlayerID, int iPlayerType)
{
    CharParticleFXContainer *pCPFC;

    switch (iPlayerType)
    {
    case 22:
    {
        BastionFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bastion;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 4:
    {
        BeastFX *pFX = &g_CharacterFX[iPlayerID].charFX.Beast;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 18:
    {
        BishopFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bishop;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 23:
    {
        BlobFX *pFX = &g_CharacterFX[iPlayerID].charFX.Blob;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 17:
    {
        BpsylockeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bpsylocke;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 0:
    {
        CyclopsFX *pFX = &g_CharacterFX[iPlayerID].charFX.Cyclops;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 19:
    {
        DarkphoenixFX *pFX = &g_CharacterFX[iPlayerID].charFX.Darkphoenix;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 12:
    {
        ForgeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Forge;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 2:
    {
        GambitFX *pFX = &g_CharacterFX[iPlayerID].charFX.Gambit;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 15:
    {
        HavokFX *pFX = &g_CharacterFX[iPlayerID].charFX.Havok;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 13:
    {
        JuggernautFX *pFX = &g_CharacterFX[iPlayerID].charFX.Juggernaut;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 16:
    {
        LadydeathFX *pFX = &g_CharacterFX[iPlayerID].charFX.Ladydeath;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 9:
    {
        MagnetoFX *pFX = &g_CharacterFX[iPlayerID].charFX.Magneto;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 7:
    {
        MystiqueFX *pFX = &g_CharacterFX[iPlayerID].charFX.Mystique;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 10:
    {
        NightcrawlerFX *pFX = &g_CharacterFX[iPlayerID].charFX.Nightcrawler;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 5:
    {
        PhoenixFX *pFX = &g_CharacterFX[iPlayerID].charFX.Phoenix;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 14:
    {
        PsylockeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Psylocke;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 24:
    {
        PyroFX *pFX = &g_CharacterFX[iPlayerID].charFX.Pyro;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 11:
    {
        RogueFX *pFX = &g_CharacterFX[iPlayerID].charFX.Rogue;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 8:
    {
        SabretoothFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sabretooth;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 20:
    {
        Sentinel_aFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sentinel_a;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 21:
    {
        Sentinel_bFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sentinel_b;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 3:
    {
        StormFX *pFX = &g_CharacterFX[iPlayerID].charFX.Storm;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 6:
    {
        ToadFX *pFX = &g_CharacterFX[iPlayerID].charFX.Toad;

        pCPFC = &pFX->particleContainer;
        break;
    }

    case 1:
    {
        WolverineFX *pFX = &g_CharacterFX[iPlayerID].charFX.Wolverine;

        pCPFC = &pFX->particleContainer;
        break;
    }

    default:
    {
        static bool bMessageSent = false;
        CyclopsFX *pFX;

        if (!bMessageSent)
        {
            bMessageSent = true;
            printf("Using default fx character - please add character specific case %d\n", 3290);
        }

        pFX = &g_CharacterFX[iPlayerID].charFX.Cyclops;
        pCPFC = &pFX->particleContainer;
        break;
    }
    }

    return pCPFC;
}

/*
================
GetCharGSObjFXContainer

The list of a player's models. iPlayerType is the character
================
*/
CharGSObjectFXContainer *GetCharGSObjFXContainer(int iPlayerID, int iPlayerType)
{
    CharGSObjectFXContainer *pCOFC;

    switch (iPlayerType)
    {
    case 22:
    {
        BastionFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bastion;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 4:
    {
        BeastFX *pFX = &g_CharacterFX[iPlayerID].charFX.Beast;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 18:
    {
        BishopFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bishop;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 23:
    {
        BlobFX *pFX = &g_CharacterFX[iPlayerID].charFX.Blob;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 17:
    {
        BpsylockeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Bpsylocke;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 0:
    {
        CyclopsFX *pFX = &g_CharacterFX[iPlayerID].charFX.Cyclops;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 19:
    {
        DarkphoenixFX *pFX = &g_CharacterFX[iPlayerID].charFX.Darkphoenix;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 12:
    {
        ForgeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Forge;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 2:
    {
        GambitFX *pFX = &g_CharacterFX[iPlayerID].charFX.Gambit;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 15:
    {
        HavokFX *pFX = &g_CharacterFX[iPlayerID].charFX.Havok;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 13:
    {
        JuggernautFX *pFX = &g_CharacterFX[iPlayerID].charFX.Juggernaut;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 16:
    {
        LadydeathFX *pFX = &g_CharacterFX[iPlayerID].charFX.Ladydeath;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 9:
    {
        MagnetoFX *pFX = &g_CharacterFX[iPlayerID].charFX.Magneto;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 7:
    {
        MystiqueFX *pFX = &g_CharacterFX[iPlayerID].charFX.Mystique;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 10:
    {
        NightcrawlerFX *pFX = &g_CharacterFX[iPlayerID].charFX.Nightcrawler;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 5:
    {
        PhoenixFX *pFX = &g_CharacterFX[iPlayerID].charFX.Phoenix;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 14:
    {
        PsylockeFX *pFX = &g_CharacterFX[iPlayerID].charFX.Psylocke;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 24:
    {
        PyroFX *pFX = &g_CharacterFX[iPlayerID].charFX.Pyro;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 11:
    {
        RogueFX *pFX = &g_CharacterFX[iPlayerID].charFX.Rogue;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 20:
    {
        Sentinel_aFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sentinel_a;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 21:
    {
        Sentinel_bFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sentinel_b;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 8:
    {
        SabretoothFX *pFX = &g_CharacterFX[iPlayerID].charFX.Sabretooth;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 3:
    {
        StormFX *pFX = &g_CharacterFX[iPlayerID].charFX.Storm;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 6:
    {
        ToadFX *pFX = &g_CharacterFX[iPlayerID].charFX.Toad;

        pCOFC = &pFX->objectContainer;
        break;
    }

    case 1:
    {
        WolverineFX *pFX = &g_CharacterFX[iPlayerID].charFX.Wolverine;

        pCOFC = &pFX->objectContainer;
        break;
    }

    default:
    {
        static bool bMessageSent = false;
        CyclopsFX *pFX;

        if (!bMessageSent)
        {
            bMessageSent = true;
            printf("Using default fx character - please add character specific case %d\n", 3346);
        }

        pFX = &g_CharacterFX[iPlayerID].charFX.Cyclops;
        pCOFC = &pFX->objectContainer;
        break;
    }
    }

    return pCOFC;
}

/*
================
GetTarget

Which fighter this physics model can hit: 0 or 1
================
*/
int GetTarget(PHYSICS_MODEL *pPM)
{
    if (pPM->bitFlgs.iBitCollChar1)
    {
        return 0;
    }
    return 1;
}

/*
================
CollisionCheck

Looks whether a projectile has met the fighter that it can hit, and notes the part that was hit
================
*/
void CollisionCheck(PHYSICS_MODEL *pPM)
{
    int target;
    pxVec4f position;
    pxVec4f tolerance;
    int part;

    target = GetTarget(pPM);

    New_Char_Get_Tolerance(target, tolerance);
    New_Char_Reset_Part_Itr();

    part = New_Char_Get_Next_Part();
    while (part != -1)
    {
        New_Char_Get_Part_Position(target, part, position);
        if (PhysicsModelCheckCollision(position, tolerance, pPM))
        {
            pPM->pExtraUserData[1] = (void *) part;
        }

        part = New_Char_Get_Next_Part();
    }
}

/*
================
FX_UpdateProjectileCollisions

Checks the projectiles of both characters, models and particles, that can hit a fighter and haven't yet
================
*/
void FX_UpdateProjectileCollisions()
{
    for (int iCharID = 0; iCharID < 2; iCharID++)
    {
        int i;
        CharGSObjectFXContainer *pCOFC;
        CharParticleFXContainer *pCPFC;

        pCOFC = GetCharGSObjFXContainer(iCharID, G_Objects[iCharID + 1].character_type);
        if (pCOFC->iActiveCount)
        {
            CharGSObjectFX *pCOFX;

            for (i = 0, pCOFX = pCOFC->pObjectList; i < pCOFC->iMaxObjects; i++, pCOFX++)
            {
                if (pCOFX->bOn && pCOFX->iLifeTime && pCOFX->pPhysicsModel)
                {
                    if ((pCOFX->pPhysicsModel->bitFlgs.iBitCollChar1 || pCOFX->pPhysicsModel->bitFlgs.iBitCollChar2)
                            && !pCOFX->pPhysicsModel->bitFlgs.iBitHitChar)
                    {
                        CollisionCheck(pCOFX->pPhysicsModel);
                    }
                }
            }
        }

        pCPFC = GetCharParticleFXContainer(iCharID, G_Objects[iCharID + 1].character_type);
        if (pCPFC->iActiveCount)
        {
            CharParticleFX *pCPFX;

            for (i = 0, pCPFX = pCPFC->pParticleList; i < pCPFC->iMaxParticles; i++, pCPFX++)
            {
                if (pCPFX->bOn && pCPFX->iLifeTime && pCPFX->pPhysicsModel)
                {
                    if ((pCPFX->pPhysicsModel->bitFlgs.iBitCollChar1 || pCPFX->pPhysicsModel->bitFlgs.iBitCollChar2)
                            && !pCPFX->pPhysicsModel->bitFlgs.iBitHitChar)
                    {
                        CollisionCheck(pCPFX->pPhysicsModel);
                    }
                }
            }
        }
    }
}

/*
================
FX_ClearEffectHitTriggers

Drops the particles that a model would have shown when it hits
================
*/
void FX_ClearEffectHitTriggers(CharGSObjectFX *pCOFX)
{
    int i;

    for (i = 0; i < pCOFX->iHitParticleCount; i++)
    {
        if (pCOFX->m_ppHitFX[i])
        {
            HitFX_FreeHitFX(pCOFX->m_ppHitFX[i]);
            pCOFX->m_ppHitFX[i] = NULL;
        }
    }

    pCOFX->iHitParticleCount = 0;
}

/*
================
FX_GSObjectsUpdate

Moves the models of a character on by one frame: they turn, grow and shrink, follow their limb, fade in and out, and go when their time
is over. With iDeathToObjects or g_KillEffects_f set they all go, and kill_model of the fighter is the number of a model that has to
go (-1: none). Nothing moves while the fighter is held in place
================
*/
void FX_GSObjectsUpdate(CharGSObjectFXContainer *pCOFC, int iPlayerID)
{
    CharGSObjectFX *pCOFX;
    int iAliveTime;
    int iAlpha;

    if (!pCOFC->iActiveCount)
    {
        G_Objects[iPlayerID + 1].kill_model = -1;
        return;
    }

    if (G_Objects[iPlayerID + 1].hold_frame_cnt)
    {
        return;
    }

    pCOFX = pCOFC->pObjectList;

    for (int i = 0; i < pCOFC->iMaxObjects; i++, pCOFX++)
    {
        if (pCOFX->bOn)
        {
            int iFlexTime;
            int iFlexMod;

            iAliveTime = pCOFX->iLifeTimeStart - pCOFX->iLifeTime;

            pCOFX->pGSObject->xr2 += pCOFX->vecRot[0];
            pCOFX->pGSObject->yr2 += pCOFX->vecRot[1];
            pCOFX->pGSObject->zr2 += pCOFX->vecRot[2];

            iFlexTime = pCOFX->iFlexFrames[0] + pCOFX->iFlexFrames[1];
            iFlexMod = 0;
            if (iFlexTime && iAliveTime)
            {
                iFlexMod = iAliveTime % iFlexTime;
            }

            if (iFlexMod < pCOFX->iFlexFrames[0])
            {
                pCOFX->pGSObject->xs += pCOFX->fXFlexScale[0];
                pCOFX->pGSObject->ys += pCOFX->fYFlexScale[0];
                pCOFX->pGSObject->zs += pCOFX->fZFlexScale[0];
            }
            else
            {
                pCOFX->pGSObject->xs -= pCOFX->fXFlexScale[1];
                pCOFX->pGSObject->ys -= pCOFX->fYFlexScale[1];
                pCOFX->pGSObject->zs -= pCOFX->fZFlexScale[1];
            }

            if (pCOFX->bTrackPos)
            {
                GS_Object_Type tempObj;
                GS_Object_Type *pGSObject;

                pGSObject = pCOFX->pGSObject;

                tgtGet_Sub_Object_Position(&G_Objects[iPlayerID + 1], &tempObj, pGSObject->linksub, 0, 0, 0);

                tempObj.x += pGSObject->trans_offset[0];
                tempObj.y += pGSObject->trans_offset[1];
                tempObj.z += pGSObject->trans_offset[2];
                pCOFX->pGSObject->x = tempObj.x;
                pCOFX->pGSObject->y = tempObj.y;
                pCOFX->pGSObject->z = tempObj.z;
            }

            if (iAliveTime < pCOFX->iFadeFrames[0])
            {
                iAlpha = pCOFX->pGSObject->alpha + pCOFX->iFadeAlpha[0];
                if (iAlpha > 255)
                {
                    iAlpha = 255;
                }
                pCOFX->pGSObject->alpha = iAlpha;
            }

            if (pCOFX->iLifeTime < pCOFX->iFadeFrames[1])
            {
                iAlpha = pCOFX->pGSObject->alpha - pCOFX->iFadeAlpha[1];
                if (iAlpha < 0)
                {
                    iAlpha = 0;
                }
                pCOFX->pGSObject->alpha = iAlpha;
            }

            if (pCOFC->iDeathToObjects)
            {
                pCOFX->iLifeTime = 1;
            }

            if (G_Objects[iPlayerID + 1].kill_model != -1
                    && (pCOFX->iModelID & MODEL_LIMB_FLG_ID_MASK) == G_Objects[iPlayerID + 1].kill_model)
            {
                pCOFX->iLifeTime = 1;
            }

            if (pCOFX->iLifeTime)
            {
                pCOFX->iLifeTime--;
                pCOFX->pGSObject->animation_info.frame++;

                if (!pCOFX->iLifeTime || g_KillEffects_f)
                {
                    pCOFX->bOn = false;
                    pCOFX->iReuseDelay = 4;
                    pCOFC->iActiveCount--;

                    pCOFX->pGSObject->hidden_f = 1;

                    if (pCOFX->pPhysicsModel)
                    {
                        pCOFX->pPhysicsModel->bitFlgs.iBitDestroy = 1;
                    }

                    if (pCOFX->iHitParticleCount)
                    {
                        FX_ClearEffectHitTriggers(pCOFX);
                    }

                    g_FXCurrentObjectCount--;
                }
            }
        }
    }

    g_KillEffects_f = 0;
    G_Objects[iPlayerID + 1].kill_model = -1;
}

/*
================
FX_ParticlesUpdate

Moves the particles of a character on by one frame: they follow their object or limb, and are released when their time is over. The
model that flew with them goes, too. With iDeathToParticles set they all go. Nothing moves while the fighter is held in place
================
*/
void FX_ParticlesUpdate(CharParticleFXContainer *pCPFC, int iPlayerID)
{
    CharParticleFX *pCPFX;

    if (!pCPFC->iActiveCount)
    {
        return;
    }

    if (G_Objects[iPlayerID + 1].hold_frame_cnt)
    {
        return;
    }

    pCPFX = pCPFC->pParticleList;

    for (int i = 0; i < pCPFC->iMaxParticles; i++, pCPFX++)
    {
        if (pCPFX->bOn)
        {
            if (pCPFX->bObjectParticle == true)
            {
                GS_Object_Type *pGSObj;

                pGSObj = (GS_Object_Type *) pCPFX->pGObj;
                pCPFX->pParGen->generator.IncrementLocation(pGSObj->x, pGSObj->y, pGSObj->z);
            }
            else if (pCPFX->bPosParticle == true)
            {
                pCPFX->pParGen->generator.SetLocation(pCPFX->vecPos[0], pCPFX->vecPos[1], pCPFX->vecPos[2]);
            }
            else if (pCPFX->bSubObj == true)
            {
                GS_Object_Type tempObj;

                tgtGet_Sub_Object_Position(pCPFX->pGObj, &tempObj, pCPFX->iSubObj, 0, 0, 0);

                tempObj.x += pCPFX->pParGen->generator.m_pfOffset[0];
                tempObj.y += pCPFX->pParGen->generator.m_pfOffset[1];
                tempObj.z += pCPFX->pParGen->generator.m_pfOffset[2];
                pCPFX->pParGen->generator.SetLocation(tempObj.x, tempObj.y, tempObj.z);
            }

            if (pCPFC->iDeathToParticles)
            {
                pCPFX->iReleaseTime = 1;
            }

            if (pCPFX->iReleaseTime)
            {
                pCPFX->iReleaseTime--;
                if (!pCPFX->iReleaseTime)
                {
                    Particle_Destroy_Generator(&pCPFX->pParGen->generator);
                    pCPFX->pParGen = NULL;
                    pCPFX->bOn = false;

                    pCPFC->iActiveCount--;
                    g_FXCurrentParticleCount--;

                    if (pCPFX->pPhysicsModel)
                    {
                        PHYSICS_MODEL *pPM = pCPFX->pPhysicsModel;    // our name
                        CharGSObjectFX *pCOFX;

                        if (pPM->pGSObj)
                        {
                            pPM->pGSObj->hidden_f = 1;
                            pPM->pGSObj = NULL;
                        }

                        pCOFX = (CharGSObjectFX *) pPM->pExtraUserData[0];
                        if (pCOFX)
                        {
                            pCOFX->iLifeTime = 1;
                        }

                        pPM->bitFlgs.iBitDestroy = 1;
                        pCPFX->pPhysicsModel = NULL;
                    }
                }
            }
            else if (pCPFX->iLifeTime)
            {
                pCPFX->iLifeTime--;
                if (!pCPFX->iLifeTime)
                {
                    CharGSObjectFX *pCOFX;

                    pCPFX->iReleaseTime = 1;

                    if (pCPFX->pPhysicsModel)
                    {
                        pCOFX = (CharGSObjectFX *) pCPFX->pPhysicsModel->pExtraUserData[0];
                        if (pCOFX)
                        {
                            pCOFX->iLifeTime = 1;
                        }
                    }
                }
            }
        }
    }
}

/*
================
FX_SetProjectileParams

How the next projectiles fly. iControl is made of PROJ_CTRL_FLG_... flags
================
*/
void FX_SetProjectileParams(CharParticleFXContainer *pCPFC, float fGravity, int iControl, int iSpeed, int iExtraArg)
{
    pCPFC->fProjectileGravity = fGravity;
    pCPFC->iProjectileControl = iControl;
    pCPFC->iProjectileSpeed = iSpeed;
    pCPFC->iProjectileExtraArg = iExtraArg;
}

/*
================
FX_SetParticleCollision

What the next particles collide with (PART2_FLG_...) and how near they have to come
================
*/
void FX_SetParticleCollision(CharParticleFXContainer *pCPFC, int iCollision, int iRange)
{
    pCPFC->iParticleCollision = iCollision;
    pCPFC->iParticleCollisionRange = iRange;
}

/*
================
FX_Set_Floor_Bomb

The next projectile becomes a bomb when it reaches the floor: it stays there for some time with the first particles, then the other two
show its explosion
================
*/
void FX_Set_Floor_Bomb(CharParticleFXContainer *pCPFC, int time, int iParticleID1, int iParticleID2, int iParticleID3)
{
    pCPFC->iContinuationTime = time;
    pCPFC->iContiuationParticle1 = iParticleID1;
    pCPFC->iContiuationParticle2 = iParticleID2;
    pCPFC->iContiuationParticle3 = iParticleID3;
}

/*
================
FX_SetProjectileDirection

Where the next projectiles fly, seen from the fighter; 4096 is 1. With iFlip_f a fighter who is flipped sends them to the other side
================
*/
void FX_SetProjectileDirection(CharParticleFXContainer *pCPFC, int iFlip_f, int iXDir, int iYDir, int iZDir)
{
    pCPFC->iProjectileFlip_f = iFlip_f;
    pCPFC->iProjectileDirection[0] = iXDir;
    pCPFC->iProjectileDirection[1] = iYDir;
    pCPFC->iProjectileDirection[2] = iZDir;
}

/*
================
FX_SetModelFade

How the next models appear and go: in the first iInFrames frames alpha grows by iInAlpha each, in the last iOutFrames it falls by
iOutAlpha
================
*/
void FX_SetModelFade(CharGSObjectFXContainer *pCOFC, int iInFrames, int iInAlpha, int iOutFrames, int iOutAlpha)
{
    pCOFC->iModelFadeFrames[0] = iInFrames;
    pCOFC->iModelFadeFrames[1] = iOutFrames;
    pCOFC->iModelFadeAlpha[0] = iInAlpha;
    pCOFC->iModelFadeAlpha[1] = iOutAlpha;
}

/*
================
FX_SetModelFlexUp

The next models grow for iFlexFrames frames, by these amounts each. 4096 is 1.0
================
*/
void FX_SetModelFlexUp(CharGSObjectFXContainer *pCOFC, int iFlexFrames, int iXScale, int iYScale, int iZScale)
{
    pCOFC->iFlexFrames[0] = iFlexFrames;
    pCOFC->fXFlexScale[0] = iXScale / 4096.0f;
    pCOFC->fYFlexScale[0] = iYScale / 4096.0f;
    pCOFC->fZFlexScale[0] = iZScale / 4096.0f;
}

/*
================
FX_SetModelFlexDown

After that they shrink for iFlexFrames frames. Both repeat
================
*/
void FX_SetModelFlexDown(CharGSObjectFXContainer *pCOFC, int iFlexFrames, int iXScale, int iYScale, int iZScale)
{
    pCOFC->iFlexFrames[1] = iFlexFrames;
    pCOFC->fXFlexScale[1] = iXScale / 4096.0f;
    pCOFC->fYFlexScale[1] = iYScale / 4096.0f;
    pCOFC->fZFlexScale[1] = iZScale / 4096.0f;
}

/*
================
FX_SetModelParams

The model that the next projectiles show, and how models are drawn. iFlags is made of MODEL_... flags. A scale of 0 leaves the old one
================
*/
void FX_SetModelParams(CharGSObjectFXContainer *pCOFC, int iID, int iFlags, int iAlpha, float fScale)
{
    pCOFC->iModelID = iID;
    pCOFC->iModelAlpha = iAlpha;
    pCOFC->iModelFlgs = iFlags;

    if (fScale != 0.0f)
    {
        pCOFC->fModelScale[0] = fScale;
        pCOFC->fModelScale[1] = fScale;
        pCOFC->fModelScale[2] = fScale;
    }
}

/*
================
FX_SetModelScale

4096 is the model's own size
================
*/
void FX_SetModelScale(CharGSObjectFXContainer *pCOFC, int iXScale, int iYScale, int iZScale)
{
    pCOFC->fModelScale[0] = iXScale / 4096.0f;
    pCOFC->fModelScale[1] = iYScale / 4096.0f;
    pCOFC->fModelScale[2] = iZScale / 4096.0f;
}

/*
================
FX_SetModelOffset
================
*/
void FX_SetModelOffset(CharGSObjectFXContainer *pCOFC, int iXOffset, int iYOffset, int iZOffset)
{
    pCOFC->iModelOffset[0] = iXOffset;
    pCOFC->iModelOffset[1] = iYOffset;
    pCOFC->iModelOffset[2] = iZOffset;
}

/*
================
FX_SetModelAngles

Turns the next models by these angles, seen from the fighter: the turns around x and z go with the direction that the fighter faces.
4096 is a full turn
================
*/
void FX_SetModelAngles(CharGSObjectFXContainer *pCOFC, int iXAngle, int iYAngle, int iZAngle, G_Object_Type *pGObj)
{
    float fSin;    // our name
    float fCos;    // our name

    fSin = rsin(pGObj->yr);
    fCos = rcos(pGObj->yr);

    pxMath_SetFVector(pCOFC->fModelAngles,
            (fCos * iXAngle + fSin * iZAngle) / 4096.0f * 6.2831855f / 4096.0f,
            iYAngle * 6.2831855f / 4096.0f,
            (-fSin * iXAngle + fCos * iZAngle) / 4096.0f * 6.2831855f / 4096.0f, 0.0f);
}

/*
================
FX_SetParticleOffset
================
*/
void FX_SetParticleOffset(CharParticleFXContainer *pCPFC, int iXOffset, int iYOffset, int iZOffset)
{
    pCPFC->iParticleOffset[0] = iXOffset;
    pCPFC->iParticleOffset[1] = iYOffset;
    pCPFC->iParticleOffset[2] = iZOffset;
}

/*
================
FX_SetModelRotate

How far the next models turn in each frame. 4096 is a full turn
================
*/
void FX_SetModelRotate(CharGSObjectFXContainer *pCOFC, int iXAngle, int iYAngle, int iZAngle)
{
    pCOFC->fModelRotate[0] = iXAngle * 6.2831855f / 4096.0f;
    pCOFC->fModelRotate[1] = iYAngle * 6.2831855f / 4096.0f;
    pCOFC->fModelRotate[2] = iZAngle * 6.2831855f / 4096.0f;
}

/*
================
FX_SetParticleDirection
================
*/
void FX_SetParticleDirection(CharParticleFXContainer *pCPFC, int iAngle)
{
    pCPFC->fParticleDirectionAngle = iAngle;
}

/*
================
FX_SetParticleLifeTime
================
*/
void FX_SetParticleLifeTime(CharParticleFXContainer *pCPFC, int iLifeTime)
{
    pCPFC->iParticleLifeTime = iLifeTime;
}

/*
================
FX_SetParticleWavelength

The next projectile flies in a wave of iY_Steps frames up and down, and one of iZ_Steps to the sides. The lower 10 bits of a radius
are the radius, the 6 above them the step where the wave begins
================
*/
void FX_SetParticleWavelength(CharParticleFXContainer *pCPFC, int iY_Steps, int iY_Radius, int iZ_Steps, int iZ_Radius)
{
    pCPFC->iParticleWaveYStart = (iY_Radius >> 10) & 0x3F;
    pCPFC->iParticleWaveYRadius = iY_Radius & 0x3FF;
    pCPFC->iParticleWaveYSteps = iY_Steps;
    pCPFC->iParticleWaveZStart = (iZ_Radius >> 10) & 0x3F;
    pCPFC->iParticleWaveZRadius = iZ_Radius & 0x3FF;
    pCPFC->iParticleWaveZSteps = iZ_Steps;
}

/*
================
FX_SetParticleHoming

The next projectile follows the opponent for iHomingFrameCount frames
================
*/
void FX_SetParticleHoming(CharParticleFXContainer *pCPFC, int iHomingFrameCount, int iHomingSpeed)
{
    pCPFC->iHomingFrameCount = iHomingFrameCount;
    pCPFC->iHomingSpeed = iHomingSpeed;
}

/*
================
FX_EndParticleProjectile

A projectile has hit: it can't hit again, becomes slower and goes after 2 frames, or after 7 when that was asked for
================
*/
void FX_EndParticleProjectile(PHYSICS_MODEL *pPM)
{
    CharParticleFX *pCPFX;
    CharGSObjectFX *pCOFX;

    pCPFX = (CharParticleFX *) pPM->pUserData;
    pCOFX = (CharGSObjectFX *) pPM->pExtraUserData[0];

    pPM->bitFlgs.iBitCollChar1 = 0;
    pPM->bitFlgs.iBitCollChar2 = 0;

    pPM->vecVel[0] *= 0.3f;
    pPM->vecVel[1] *= 0.3f;
    pPM->vecVel[2] *= 0.3f;

    if (pCPFX)
    {
        pCPFX->pPhysicsModel = pPM;
        pCPFX->iLifeTime = 2;

        if (pPM->bitFlgs.iBitDelay5Frames)
        {
            pCPFX->iLifeTime = 7;
        }
    }
    else if (pCOFX)
    {
        pCOFX->iLifeTime = 2;

        if (pPM->bitFlgs.iBitDelay5Frames)
        {
            pCOFX->iLifeTime = 7;
        }
    }
}

/*
================
FX_StartBomb

A projectile has reached the floor as a bomb (see FX_Set_Floor_Bomb): it stops there and starts its first particles
================
*/
void FX_StartBomb(PHYSICS_MODEL *pPM)
{
    CharParticleFX *pCPFX;
    CharGSObjectFX *pCOFX;

    pCPFX = (CharParticleFX *) pPM->pUserData;
    pCOFX = (CharGSObjectFX *) pPM->pExtraUserData[0];

    pPM->vecVel[0] = 0.0f;
    pPM->vecVel[1] = 0.0f;
    pPM->vecVel[2] = 0.0f;
    pPM->fGravityAdjust = 0.0f;

    pPM->vecPos[1] = G_Objects[1].floor_height;

    pPM->iKillFrame = pPM->iContinuationTime;
    pPM->iActiveFrameCount = 0;

    if (pCPFX)
    {
        pCPFX->pPhysicsModel = pPM;
        pCPFX->iLifeTime = pPM->iContinuationTime;
    }
    else if (pCOFX)
    {
        pCOFX->iLifeTime = pPM->iContinuationTime;
    }

    if (pPM->iContinuationParticle1 != -1)
    {
        int player;
        pxVec4f vecOrg;
        pxVec4f vecDir;
        PARTICLECOMMAND_t Com;
        GENERATOR_DEF_t *pParGen;

        // the file of the character's particles
        if (pPM->player == 1)
        {
            player = 2;
        }
        if (pPM->player == 2)
        {
            player = 3;
        }

        vecOrg[0] = pPM->vecPos[0];
        vecOrg[1] = pPM->vecPos[1];
        vecOrg[2] = pPM->vecPos[2];
        vecOrg[3] = 1.0f;

        vecDir[0] = 0.0f;
        vecDir[1] = -1.0f;
        vecDir[2] = 0.0f;
        vecDir[3] = 1.0f;

        Particle_Get_Stored_Effect(player, pPM->iContinuationParticle1, &Com);
        pParGen = Particle_Add_Generator(&Com);

        pParGen->generator.SetOrigin(vecOrg);
        pParGen->generator.SetDir(vecDir);

        pPM->pBombData = pParGen;
    }
}

/*
================
Bomb_Check

Whether a bomb explodes now, in the last frame of its time
================
*/
int Bomb_Check(PHYSICS_MODEL *pPM)
{
    CharParticleFX *pCPFX;
    CharGSObjectFX *pCOFX;

    pCPFX = (CharParticleFX *) pPM->pUserData;
    pCOFX = (CharGSObjectFX *) pPM->pExtraUserData[0];

    if (pPM->iContinuationTime == 0)
    {
        return 0;
    }

    if (pCPFX)
    {
        if (pCPFX->iLifeTime < 2)
        {
            return 1;
        }
    }
    else if (pCOFX)
    {
        if (pCOFX->iLifeTime < 2)
        {
            return 1;
        }
    }

    return 0;
}

/*
================
Explode_Bomb

Shows the explosion of a bomb with its other two particles, with the sounds of the attack that it belongs to, and ends the first. It
can't hit any more
================
*/
void Explode_Bomb(PHYSICS_MODEL *pPM)
{
    GENERATOR_DEF_t *pParGen;
    int player;
    pxVec4f vecOrg;
    pxVec4f vecDir;

    pParGen = (GENERATOR_DEF_t *) pPM->pBombData;

    pPM->bitFlgs.iBitCollChar1 = 0;
    pPM->bitFlgs.iBitCollChar2 = 0;

    vecOrg[0] = pPM->vecPos[0];
    vecOrg[1] = pPM->vecPos[1];
    vecOrg[2] = pPM->vecPos[2];
    vecOrg[3] = 1.0f;

    vecDir[0] = 0.0f;
    vecDir[1] = -1.0f;
    vecDir[2] = 0.0f;
    vecDir[3] = 1.0f;

    if (pPM->player == 1)
    {
        player = 2;
    }
    if (pPM->player == 2)
    {
        player = 3;
    }

    if (pPM->iContinuationParticle2 != -1)
    {
        tgtAdd_In_Particles(Particle_Get_Stored_Effect(player, pPM->iContinuationParticle2, NULL), vecOrg, vecDir);
    }
    if (pPM->iContinuationParticle3 != -1)
    {
        tgtAdd_In_Particles(Particle_Get_Stored_Effect(player, pPM->iContinuationParticle3, NULL), vecOrg, vecDir);
    }

    switch (pPM->iAnimID)
    {
    case BISHOP_L30_SPCL_ANIM:
        PlayPositionalSound(435, 35, 50, 0, 0, pPM->vecPos);
        PlayPositionalSound(429, 55, 70, 0, 0, pPM->vecPos);
        break;

    case FORGE_L66_SPCL_ANIM:
        PlayPositionalSound(305, 40, 60, 0, 0, pPM->vecPos);
        break;

    case FORGE_L80_MISC_ANIM:
        PlayPositionalSound(305, 30, 60, 0, 0, pPM->vecPos);
        PlayPositionalSound(310, 30, 60, 0, 0, pPM->vecPos);
        PlayPositionalSound(311, 30, 60, 0, 0, pPM->vecPos);
        break;

    case GAMBIT_L20_SPCL_ANIM:
        PlayPositionalSound(74, 70, 60, 0, 0, pPM->vecPos);
        break;
    }

    pPM->iContinuationTime = 0;

    Particle_Destroy_Generator(&pParGen->generator);
}

/*
================
FX_CollisionHitProjectile
================
*/
void FX_CollisionHitProjectile(PHYSICS_MODEL *pPM)
{
    FX_EndParticleProjectile(pPM);
}

/*
================
FX_SetupModel

Gives a model what the last commands have set: how it is drawn, how it turns, fades and grows, its size, angles and offset.
iYAngle is the direction of the fighter; it changes nothing
================
*/
void FX_SetupModel(CharGSObjectFXContainer *pCOFC, CharGSObjectFX *pCOFX, GS_Object_Type *pGSModel, int iYAngle)
{
    int iFlags;

    iFlags = pCOFC->iModelFlgs;

    pGSModel->hidden_f = 0;
    pGSModel->pLinkmain = NULL;

    if (iFlags & MODEL_INVIS_FLG)
    {
        pGSModel->warp_bg_f = 1;
    }
    else
    {
        pGSModel->warp_bg_f = 0;
    }

    if (iFlags & MODEL_FACE_CAMERA)
    {
        pGSModel->face_camera_f = 1;
    }
    else
    {
        pGSModel->face_camera_f = 0;
    }

    if (iFlags & MODEL_ALPHA_ON)
    {
        pGSModel->alpha = pCOFC->iModelAlpha;
        pGSModel->alpha_type = 1;
    }
    else if (iFlags & MODEL_ALPHA_SUB)
    {
        pGSModel->alpha = pCOFC->iModelAlpha;
        pGSModel->alpha_type = 2;
    }
    else
    {
        pGSModel->alpha = 128;
        pGSModel->alpha_type = 0;
    }

    if (iFlags & MODEL_USE_ROTATE)
    {
        pCOFX->vecRot[0] = pCOFC->fModelRotate[0];
        pCOFX->vecRot[1] = pCOFC->fModelRotate[1];
        pCOFX->vecRot[2] = pCOFC->fModelRotate[2];
    }
    else
    {
        pCOFX->vecRot[0] = 0.0f;
        pCOFX->vecRot[1] = 0.0f;
        pCOFX->vecRot[2] = 0.0f;
    }

    if (iFlags & MODEL_USE_FADE)
    {
        pCOFX->iFadeAlpha[0] = pCOFC->iModelFadeAlpha[0];
        pCOFX->iFadeAlpha[1] = pCOFC->iModelFadeAlpha[1];
        pCOFX->iFadeFrames[0] = pCOFC->iModelFadeFrames[0];
        pCOFX->iFadeFrames[1] = pCOFC->iModelFadeFrames[1];
    }

    if (iFlags & MODEL_USE_FLEX)
    {
        pCOFX->iFlexFrames[0] = pCOFC->iFlexFrames[0];
        pCOFX->fXFlexScale[0] = pCOFC->fXFlexScale[0];
        pCOFX->fYFlexScale[0] = pCOFC->fYFlexScale[0];
        pCOFX->fZFlexScale[0] = pCOFC->fZFlexScale[0];
        pCOFX->iFlexFrames[1] = pCOFC->iFlexFrames[1];
        pCOFX->fXFlexScale[1] = pCOFC->fXFlexScale[1];
        pCOFX->fYFlexScale[1] = pCOFC->fYFlexScale[1];
        pCOFX->fZFlexScale[1] = pCOFC->fZFlexScale[1];
    }
    else
    {
        pCOFX->iFlexFrames[0] = 0;
        pCOFX->fXFlexScale[0] = 0.0f;
        pCOFX->fYFlexScale[0] = 0.0f;
        pCOFX->fZFlexScale[0] = 0.0f;
        pCOFX->iFlexFrames[1] = 0;
        pCOFX->fXFlexScale[1] = 0.0f;
        pCOFX->fYFlexScale[1] = 0.0f;
        pCOFX->fZFlexScale[1] = 0.0f;
    }

    if (iFlags & MODEL_USE_SCALE)
    {
        pGSModel->xs = pCOFC->fModelScale[0];
        pGSModel->ys = pCOFC->fModelScale[1];
        pGSModel->zs = pCOFC->fModelScale[2];
    }
    else
    {
        pGSModel->xs = 1.0f;
        pGSModel->ys = 1.0f;
        pGSModel->zs = 1.0f;
    }

    pGSModel->xr = 0.0f;
    pGSModel->yr = 0.0f;
    pGSModel->zr = 0.0f;

    if (iFlags & MODEL_USE_ANGLES)
    {
        pGSModel->xr2 = pCOFC->fModelAngles[0];
        pGSModel->yr2 = pCOFC->fModelAngles[1];
        pGSModel->zr2 = pCOFC->fModelAngles[2];

        if (pGSModel->xr2 > 3.1415927f)
        {
            pGSModel->xr2 -= 6.2831855f;
        }
        if (pGSModel->yr2 > 3.1415927f)
        {
            pGSModel->yr2 -= 6.2831855f;
        }
        if (pGSModel->zr2 > 3.1415927f)
        {
            pGSModel->zr2 -= 6.2831855f;
        }
        if (pGSModel->xr2 < -3.1415927f)
        {
            pGSModel->xr2 += 6.2831855f;
        }
        if (pGSModel->yr2 < -3.1415927f)
        {
            pGSModel->yr2 += 6.2831855f;
        }
        if (pGSModel->zr2 < -3.1415927f)
        {
            pGSModel->zr2 += 6.2831855f;
        }
    }
    else
    {
        pGSModel->xr2 = 0.0f;
        pGSModel->yr2 = 0.0f;
        pGSModel->zr2 = 0.0f;
    }

    if (iFlags & MODEL_USE_OFFSET)
    {
        pxVec4f vecOffset;
        static float fAngle = 0.0f;

        fAngle = iYAngle * 6.2831855f / 4096.0f;
        if (fAngle > 3.1415927f)
        {
            fAngle -= 6.2831855f;
        }
        if (fAngle < -3.1415927f)
        {
            fAngle += 6.2831855f;
        }

        vecOffset[0] = pCOFC->iModelOffset[0];
        vecOffset[1] = pCOFC->iModelOffset[1];
        vecOffset[2] = pCOFC->iModelOffset[2];

        pGSModel->trans_offset[0] = vecOffset[0];
        pGSModel->trans_offset[1] = vecOffset[1];
        pGSModel->trans_offset[2] = vecOffset[2];
    }
    else
    {
        pGSModel->trans_offset[0] = 0.0f;
        pGSModel->trans_offset[1] = 0.0f;
        pGSModel->trans_offset[2] = 0.0f;
    }
}

/*
================
FX_StartProjectile

Sends a projectile from a limb of the fighter, as the last commands have set it: particles, a model or both, for iLifetime frames.
iSpecificFlags is made of PROJ_... flags. The particles that it shows when it hits are taken over from the container. NULL when there
is no room
================
*/
PHYSICS_MODEL *FX_StartProjectile(CharParticleFXContainer *pCPFC, CharGSObjectFXContainer *pCOFC, G_Object_Type *pGObj, int iSpecificFlags,
        int iParticleID, int iLifetime, int iLimb, int iAnimID)
{
    pxVec4f vecOffset;
    pxVec4f vecDir;
    pxVec4f vecPos;
    CharParticleFX *pCPFX;
    CharGSObjectFX *pCOFX;
    PHYSICS_MODEL *pPM;
    GS_Object_Type *pGSModel;
    float fAngle;
    float fx;
    float fz;
    int nHitFX;
    GS_Object_Type tempObj;
    int iSubObj;    // our name

    nHitFX = pCOFC->iHitParticleCount;
    pCOFC->iHitParticleCount = 0;

    if (!(pCOFX = FX_GetAvailableGSObjectStruct(pCOFC)))
    {
        return NULL;
    }

    pCOFX->bOn = true;
    pCOFX->iLifeTime = iLifetime;
    pCOFX->iLifeTimeStart = iLifetime;

    pCOFX->iHitParticleCount = nHitFX;
    for (int counter = 0; counter < nHitFX; counter++)
    {
        pCOFX->m_ppHitFX[counter] = pCOFC->m_ppHitFX[counter];
    }

    if (!(pGSModel = pCOFX->pGSObject))
    {
        // BUG: the place stays counted in iActiveCount and g_FXCurrentObjectCount, here and in the two other cases of this kind
        pCOFX->bOn = false;
        return NULL;
    }

    fx = rsin(pGObj->yr) * -4096.0f / 4096.0f;
    fz = rcos(pGObj->yr) * -4096.0f / 4096.0f;
    vecDir[0] = fx;
    vecDir[1] = 0.0f;
    vecDir[2] = fz;
    vecDir[3] = 1.0f;
    pxMath_Normalize(vecDir, vecDir);

    iSubObj = GeneralSub2CharacterSubAndOffset(pGObj, iLimb, vecOffset);

    tgtGet_Sub_Object_Position(pGObj, &tempObj, iSubObj, (int) vecOffset[0], (int) vecOffset[1], (int) vecOffset[2]);

    vecPos[0] = tempObj.x;
    vecPos[1] = tempObj.y;
    vecPos[2] = tempObj.z;

    pGSModel->x = vecPos[0];
    pGSModel->y = vecPos[1];
    pGSModel->z = vecPos[2];
    pGSModel->animation_info.frame = 0;

    if (pCPFC->iProjectileControl & PROJ_CTRL_FLG_XYZ_DIR)
    {
        float iXDir;
        float iYDir;
        float iZDir;
        float fx;
        float fz;
        int iSinY;
        int iCosY;    // our name

        iXDir = pCPFC->iProjectileDirection[0];
        iYDir = pCPFC->iProjectileDirection[1];
        iZDir = pCPFC->iProjectileDirection[2];

        if (pGObj->flipped_f && pCPFC->iProjectileFlip_f)
        {
            iZDir = -iZDir;
        }

        iSinY = rsin(pGObj->yr);
        iCosY = rcos(pGObj->yr);

        fx = (iSinY * iXDir + iCosY * iZDir) / 4096.0f;
        fz = (iCosY * iXDir + -iSinY * iZDir) / 4096.0f;

        vecDir[0] = fx;
        vecDir[1] = iYDir;
        vecDir[2] = fz;
    }
    else
    {
        pxVec4f vecDirNew;
        int iXDir;
        int iYDir;
        float fx;
        float fz;

        iXDir = pCPFC->iProjectileDirection[0];
        iYDir = pCPFC->iProjectileDirection[1];

        vecDirNew[0] = vecDirNew[1] = vecDirNew[2] = 0.0f;

        if ((pCPFC->iProjectileControl & PROJ_CTRL_FLG_XZ_DIR) && iXDir)
        {
            fx = rsin(pGObj->yr) * (float) iXDir / 4096.0f;
            fz = rcos(pGObj->yr) * (float) iXDir / 4096.0f;
            vecDirNew[0] = fx;
            vecDirNew[2] = fz;
        }
        else if (pCPFC->iProjectileControl & PROJ_CTRL_FLG_Y_DIR)
        {
            vecDirNew[1] = iYDir / 4096;
        }

        vecDirNew[3] = 1.0f;
        pxMath_Normalize(vecDirNew, vecDirNew);

        vecDir[0] += vecDirNew[0];
        vecDir[1] += vecDirNew[1];
        vecDir[2] += vecDirNew[2];
    }

    vecDir[3] = 1.0f;
    pxMath_Normalize(vecDir, vecDir);

    if (iSpecificFlags & PROJ_MODEL_ON)
    {
        FX_SetupModel(pCOFC, pCOFX, pGSModel, (int) pGObj->yr);

        if (!(pCOFC->iModelFlgs & MODEL_FACE_CAMERA))
        {
            float fAngle;

            pGSModel->face_camera_f = 0;

            fAngle = atan2f(vecDir[0], vecDir[2]);
            if (fAngle < -3.1415927f)
            {
                fAngle += 6.2831855f;
            }
            else if (fAngle > 3.1415927f)
            {
                fAngle -= 6.2831855f;
            }
            pGSModel->yr = fAngle;
        }

        FX_AssociateModelToGSObject(Get_Model_Data_Origin(pGObj), pGSModel, pCOFC->iModelID);
    }
    else
    {
        pGSModel->hidden_f = 1;
        pGSModel->pLinkmain = NULL;
    }

    if (!(pPM = FX_CreatePhysics((GS_Object_Type *) pGObj, pGSModel, vecPos, vecDir, pCPFC->iProjectileSpeed,
                    pCPFC->fProjectileGravity, iAnimID)))
    {
        pCOFX->bOn = false;
        pGSModel->hidden_f = 1;
        return NULL;
    }

    if (pCOFX)
    {
        pPM->pExtraUserData[0] = pCOFX;
        pCOFX->pPhysicsModel = pPM;
    }
    else
    {
        pPM->pExtraUserData[0] = NULL;
    }

    pPM->fRadius = pGObj->hit_range;
    pPM->fYRadius = pGObj->hit_y_range;
    pPM->fZRadius = pGObj->hit_z_range;

    pPM->iAnimID = iAnimID;
    pPM->iKillFrame = iLifetime;
    pPM->fnDestroyHandler = FX_EndParticleProjectile;

    if (pCPFC->iProjectileControl & (PROJ_CTRL_FLG_COLLISION | PROJ_CTRL_DESTROY_ON_COLLIDE))
    {
        // the other fighter is the one that it can hit
        if (pGObj->object_number == 1)
        {
            pPM->bitFlgs.iBitCollChar2 = 1;
        }
        else
        {
            pPM->bitFlgs.iBitCollChar1 = 1;
        }

        if (pCPFC->iProjectileControl & PROJ_CTRL_NO_DESTROY)
        {
            pPM->fnCollisionHandler = NULL;
        }
        else
        {
            pPM->fnCollisionHandler = FX_EndParticleProjectile;
        }

        if (pCPFC->iProjectileControl & PROJ_CTRL_FLG_COLLISION)
        {
            pPM->bitFlgs.iBitDoesDamage = 1;
        }
        if (pCPFC->iProjectileControl & PROJ_CTRL_DESTROY_ON_COLLIDE)
        {
            pPM->bitFlgs.iBitDoesDamage = 0;
        }
    }

    // BUG: without particles pCPFX has no value, and PROJ_USE_LIGHT reads it below
    if (iSpecificFlags & PROJ_PARTICLES_ON)
    {
        pCPFX = FX_AttachParticleToObject(pCPFC, pGSModel, iLifetime, iParticleID);
        pPM->pUserData = pCPFX;

        if (!pCPFX)
        {
            pCOFX->bOn = false;
            pGSModel->hidden_f = 1;
            PhysicsModelDestroy(pPM);
            return NULL;
        }

        if (iSpecificFlags & PROJ_PARTICLES_LIFETIME)
        {
            pCPFX->pParGen->generator.m_fLifetime = pCPFC->iParticleLifeTime;
        }

        if (iSpecificFlags & PROJ_PARTICLES_OFFSET)
        {
            float fX;
            float fZ;
            float fAngle;
            pxVec4f vecOffset;

            fAngle = pGObj->yr * 6.2831855f / 4096.0f;

            vecOffset[0] = pCPFC->iParticleOffset[0];
            vecOffset[1] = pCPFC->iParticleOffset[1];
            vecOffset[2] = pCPFC->iParticleOffset[2];

            fX = vecOffset[2] * cosf(fAngle) + vecOffset[0] * sinf(fAngle);
            fZ = vecOffset[0] * cosf(fAngle) - vecOffset[2] * sinf(fAngle);
            vecOffset[0] = fX;
            vecOffset[2] = fZ;

            pCPFX->pParGen->generator.m_nGenFlags |= 0x40000000;

            pCPFX->pParGen->generator.m_pfOffset[0] = vecOffset[0];
            pCPFX->pParGen->generator.m_pfOffset[1] = vecOffset[1];
            pCPFX->pParGen->generator.m_pfOffset[2] = vecOffset[2];

            pPM->vecPos[0] += vecOffset[0];
            pPM->vecPos[1] += vecOffset[1];
            pPM->vecPos[2] += vecOffset[2];
        }

        fAngle = pCPFC->fParticleDirectionAngle - 2048.0f;
        if (fAngle >= 2048.0f)
        {
            fAngle -= 4096.0f;
        }
        else if (fAngle > -1024.0f && fAngle <= 1024.0f)
        {
            vecDir[0] = -vecDir[0];
            vecDir[2] = -vecDir[2];
        }

        vecDir[1] = sinf(fAngle * 6.2831855f / 4096.0f);
        vecDir[3] = 1.0f;

        if (vecDir[1] > 0.8f || vecDir[1] < -0.8f)
        {
            if (vecDir[1] == 1.0f || vecDir[1] == -1.0f)
            {
                vecDir[0] = vecDir[2] = 0.0f;
            }
            else
            {
                vecDir[1] *= 2.0f;
            }
        }

        pCPFX->pParGen->generator.SetDir(vecDir);

        if (pCPFC->iProjectileControl & PROJ_CTRL_TRANSLATE)
        {
            pCPFX->pParGen->generator.m_nGenFlags |= 0x4000000;
        }
        else if (pCPFC->iProjectileControl & PROJ_CTRL_TRANSLATE_OFF)
        {
            pCPFX->pParGen->generator.m_nGenFlags &= ~0x4000000;
        }

        pCPFX->iReleaseTime = 0;
    }

    if (pCPFC->iProjectileControl & PROJ_CTRL_CORRECT_GRAVITY)
    {
        pPM->bitFlgs.iBitGravityPull = 1;
        pPM->vecVel[0] *= pPM->vecDir[0];
        pPM->vecVel[1] *= pPM->vecDir[1];
        pPM->vecVel[2] *= pPM->vecDir[2];
    }

    if (pCPFC->iProjectileControl & PROJ_CTRL_COLLIDE_FLOOR)
    {
        pPM->bitFlgs.iBitCollFloor = 1;
    }

    if (pCPFC->iContinuationTime)
    {
        pPM->fnFloorCollisionHandler = FX_StartBomb;
        pPM->iContinuationTime = pCPFC->iContinuationTime;
        pPM->iContinuationParticle1 = pCPFC->iContiuationParticle1;
        pPM->iContinuationParticle2 = pCPFC->iContiuationParticle2;
        pPM->iContinuationParticle3 = pCPFC->iContiuationParticle3;
        pCPFC->iContinuationTime = 0;
        pCPFC->iContiuationParticle1 = 0;
        pCPFC->iContiuationParticle2 = 0;
        pCPFC->iContiuationParticle3 = 0;
    }
    else
    {
        pPM->fnFloorCollisionHandler = NULL;
        pPM->iContinuationTime = 0;
        pPM->iContinuationParticle1 = 0;
        pPM->iContinuationParticle2 = 0;
        pPM->iContinuationParticle3 = 0;
    }

    if (iSpecificFlags & PROJ_USE_LIGHT)
    {
        if (pCPFX)
        {
            FX_AddParticleLight(pCPFX);
        }
        else
        {
            FX_AddModelLight(pCOFX);
        }
    }

    pPM->player = pGObj->object_number;

    if (pCPFC->iProjectileControl & PROJ_CTRL_PAD_Y)
    {
        pPM->bitFlgs.iBitYControl = 1;
    }
    if (pCPFC->iProjectileControl & PROJ_CTRL_PAD_Z)
    {
        pPM->bitFlgs.iBitZControl = 1;
    }

    if (pCPFC->iProjectileControl & PROJ_CTRL_DELAY_5_FRAMES)
    {
        pPM->bitFlgs.iBitDelay5Frames = 1;
    }
    else
    {
        pPM->bitFlgs.iBitDelay5Frames = 0;
    }

    if (pCPFC->iParticleWaveYSteps)
    {
        pPM->fWaveYRadius = pCPFC->iParticleWaveYRadius;
        pPM->fWaveYStep = 6.2831855f / pCPFC->iParticleWaveYSteps;
        pPM->fWaveYAngle = pPM->fWaveYStep * pCPFC->iParticleWaveYStart;
        pPM->iWaveInit = 1;

        pCPFC->iParticleWaveYRadius = 0;
        pCPFC->iParticleWaveYSteps = 0;
        pCPFC->iParticleWaveYStart = 0;
    }
    else
    {
        pPM->fWaveYRadius = 0.0f;
    }

    if (pCPFC->iParticleWaveZSteps)
    {
        pPM->fWaveZRadius = pCPFC->iParticleWaveZRadius;
        pPM->fWaveZStep = 6.2831855f / pCPFC->iParticleWaveZSteps;
        pPM->fWaveZAngle = pPM->fWaveZStep * pCPFC->iParticleWaveZStart;
        pPM->iWaveInit = 1;

        pCPFC->iParticleWaveZRadius = 0;
        pCPFC->iParticleWaveZSteps = 0;
        pCPFC->iParticleWaveZStart = 0;
    }
    else
    {
        pPM->fWaveZRadius = 0.0f;
    }

    if (pCPFC->iHomingFrameCount)
    {
        pPM->iHoming_f = 0;
        pPM->iHomingFrameCount = pCPFC->iHomingFrameCount;
        pPM->iHomingSpeed = pCPFC->iHomingSpeed;

        pCPFC->iHomingFrameCount = 0;
    }
    else
    {
        pPM->iHoming_f = 0;
        pPM->iHomingFrameCount = 0;
    }

    return pPM;
}

/*
================
FX_ParticlesRemoveAll

Ends all particles of a character: at once, or they stop and get 30 frames to go out. What Phoenix and Dark Phoenix show around an
opponent whose controls are reversed stays until they are right again
================
*/
void FX_ParticlesRemoveAll(CharParticleFXContainer *pCPFC, bool bKillInstant, G_Object_Type *pGObj)
{
    CharParticleFX *pCPFX;

    if (!pCPFC->iActiveCount)
    {
        return;
    }

    pCPFX = pCPFC->pParticleList;

    for (int i = 0; i < pCPFC->iMaxParticles; i++, pCPFX++)
    {
        if (pCPFX->bOn)
        {
            if (pGObj->character_type == 5 || pGObj->character_type == 19)
            {
                G_Object_Type *pOpp = &G_Objects[pGObj->object_number ^ 3];    // our name

                if (pOpp->reverse_controls_count && pCPFX->pGObj == pOpp && (pCPFX->iParticleID & 0x3F) == PHOENIX_PARTICLE_CONFUSION)
                {
                    continue;
                }
            }

            if (bKillInstant)
            {
                pCPFX->iLifeTime = 0;
                pCPFX->iReleaseTime = 1;
                if (pCPFX->pParGen)
                {
                    pCPFX->pParGen->generator.m_bPaused = true;
                }
            }
            else if (pCPFX->iReleaseTime == 0 && pCPFX->iLifeTime)
            {
                pCPFX->iLifeTime = 0;
                pCPFX->iReleaseTime = 30;
                if (pCPFX->pParGen)
                {
                    pCPFX->pParGen->generator.m_bPaused = true;
                }
            }
        }
    }
}

/*
================
FX_GetOpponentDirVector

The direction from a fighter to the other one
================
*/
void FX_GetOpponentDirVector(G_Object_Type *pGMe, float *vecDir)
{
    G_Object_Type *pGOpponent;
    pxVec4f vPos;
    pxVec4f vEnd;

    pGOpponent = &G_Objects[3 - pGMe->object_number];

    vPos[0] = pGMe->x;
    vPos[1] = pGMe->y;
    vPos[2] = pGMe->z;
    vPos[3] = 1.0f;

    vEnd[0] = pGOpponent->x;
    vEnd[1] = pGOpponent->y;
    vEnd[2] = pGOpponent->z;
    vEnd[3] = 1.0f;

    pxMath_SubVector(vecDir, vEnd, vPos);
    vecDir[3] = 1.0f;
    pxMath_Normalize(vecDir, vecDir);
}

/*
================
FX_GetForwardDirVector

The direction from pfPos to a point 1000000 units in front of the fighter, level with pfPos
================
*/
void FX_GetForwardDirVector(G_Object_Type *pGObj, float *pfPos, float *pfDir)
{
    GS_Object_Type tempObj;
    pxVec4f vEnd;

    tgtGet_Sub_Object_Position(pGObj, &tempObj, -1, 0, 0, -1000000);

    vEnd[0] = tempObj.x;
    vEnd[1] = pfPos[1];
    vEnd[2] = tempObj.z;
    vEnd[3] = 1.0f;

    pxMath_SubVector(pfDir, vEnd, pfPos);
    pfDir[3] = 1.0f;
    pxMath_Normalize(pfDir, pfDir);
}

/*
================
FX_SetLight

The colour of the light that comes from the next effect with a light
================
*/
void FX_SetLight(int red, int green, int blue)
{
    g_CharLightFX.r = red;
    g_CharLightFX.g = green;
    g_CharLightFX.b = blue;
}

/*
================
FX_LightCallback

Game task: lights the characters from the place of the particles or the model, until these end
================
*/
void FX_LightCallback(GameTask *pGT)
{
    CharLightFX *pCL;
    pxVec4f vecPos;

    pCL = (CharLightFX *) pGT->pUserData;

    if (pCL->pParticleFX)
    {
        if (pCL->pParticleFX->iReleaseTime)
        {
            pCL->pParticleFX = NULL;
            pGT->iBitFlgs.bitDestroy = 1;
            return;
        }
        pCL->pParticleFX->pParGen->generator.GetLocation(vecPos);
    }
    else if (pCL->pObjectFX)
    {
        if (!pCL->pObjectFX->bOn)
        {
            pCL->pObjectFX = NULL;
            pGT->iBitFlgs.bitDestroy = 1;
            return;
        }
        vecPos[0] = pCL->pObjectFX->pGSObject->x;
        vecPos[1] = pCL->pObjectFX->pGSObject->y;
        vecPos[2] = pCL->pObjectFX->pGSObject->z;
    }
    else
    {
        pGT->iBitFlgs.bitDestroy = 1;
        return;
    }

    tgtOverride_Character_Lighting(1, 1, vecPos, pCL->r, pCL->g, pCL->b, 0.0f, 0.0f);
}

/*
================
FX_AddParticleLight

The particles get the light, unless another effect has it. There is only one
================
*/
void FX_AddParticleLight(CharParticleFX *pCPFX)
{
    CharLightFX *pCL;

    pCL = &g_CharLightFX;

    if (!pCL->pObjectFX && !pCL->pParticleFX)
    {
        pCL->pParticleFX = pCPFX;
        AddGameTask(FX_LightCallback)->pUserData = pCL;
    }
}

/*
================
FX_AddModelLight

The same for a model
================
*/
void FX_AddModelLight(CharGSObjectFX *pCOFX)
{
    CharLightFX *pCL;

    pCL = &g_CharLightFX;

    if (!pCL->pObjectFX && !pCL->pParticleFX)
    {
        pCL->pObjectFX = pCOFX;
        AddGameTask(FX_LightCallback)->pUserData = pCL;
    }
}

/*
================
FX_AddHitParticle

Notes particles that are shown when a projectile hits. NULL when there is no room
================
*/
HitFX *FX_AddHitParticle(int limb, int particleID, int extraArg, int lifeTime, int iAnim, int particleLife, float dirAngle, int *offset)
{
    HitFX *pHit;

    pHit = HitFX_GetHitFX();
    if (pHit)
    {
        pHit->m_nHitAnimID = iAnim;
        pHit->m_nHitParticleID = particleID;
        pHit->m_nHitExtraArgument = extraArg;
        pHit->m_nHitLifeTime = lifeTime;
        pHit->m_nHitLimb = limb;
        pHit->m_nHitSpriteHeight = 0;
        pHit->m_nHitParticleLifeTime = particleLife;
        pHit->m_fHitParticleDirectionAngle = dirAngle;
        pHit->m_pnHitParticleOffset[0] = offset[0];
        pHit->m_pnHitParticleOffset[1] = offset[1];
        pHit->m_pnHitParticleOffset[2] = offset[2];
    }

    return pHit;
}

/*
================
FX_FindGSObjHit

The first of these models that has hit a character, or NULL
================
*/
CharGSObjectFX *FX_FindGSObjHit(CharGSObjectFX *pObjectArray, int maxObjects)
{
    CharGSObjectFX *pItr;

    pItr = pObjectArray;

    for (int counter = 0; counter < maxObjects; counter++, pItr++)
    {
        if (pItr->bOn && pItr->pPhysicsModel && pItr->pPhysicsModel->bitFlgs.iBitHitChar)
        {
            return pItr;
        }
    }

    return NULL;
}

/*
================
Get_Model_Data_Origin

Which player's effect models a fighter uses: its own, or the opponent's once it has that one's effects (sUse_Opp_Effect_Data)
================
*/
int Get_Model_Data_Origin(G_Object_Type *pGObj)
{
    if (pGObj->object_number > 0)
    {
        if (pGObj->character_type != pGObj->sUse_Opp_Effect_Data)
        {
            if (pGObj->object_number == 1)
            {
                return 1;
            }
            return 0;
        }
        return pGObj->object_number - 1;
    }
    return pGObj->object_number - 1;
}
