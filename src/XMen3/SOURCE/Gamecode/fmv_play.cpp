// fmv_play.cpp -- the list of films, for PAL and for NTSC, and how they are played

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"
#include "sixty.h"

// The file, how it is shown, the last frame, and at the end whether it has sound and its volume in percent. MoviePlayback uses only the file and
// the sound
static StrInfo PalMarvelStr = { CDFILE_PSXDATA_MOVIES_PAL_MARVEL_STR, 1, 1, 320, 0, 8, 320, 240, 271, 0, 1, 100 };    // our name
static StrInfo PalActivisionStr = { CDFILE_PSXDATA_MOVIES_PAL_ACTIVISN_STR, 1, 1, 320, 0, 8, 320, 240, 271, 0, 1, 100 };
static StrInfo PalParadoxStr = { CDFILE_PSXDATA_MOVIES_PAL_PXLOGO_STR, 1, 1, 320, 0, 8, 320, 240, 150, 0, 1, 100 };
static StrInfo PalIntroStr = { CDFILE_PSXDATA_MOVIES_PAL_INTRO_STR, 1, 1, 320, 0, 32, 320, 240, 464, 0, 1, 100 };
static StrInfo PalCreditsStr = { CDFILE_PSXDATA_MOVIES_PAL_CREDITS_STR, 1, 1, 320, 0, 8, 320, 240, 1980, 0, 1, 100 };
static StrInfo MarvelStr = { CDFILE_PSXDATA_MOVIES_NTSC_MARVEL_STR, 1, 0, 320, 0, 0, 320, 240, 271, 0, 1, 100 };    // our name
static StrInfo ActivisionStr = { CDFILE_PSXDATA_MOVIES_NTSC_ACTIVISN_STR, 1, 0, 320, 0, 0, 320, 240, 271, 0, 1, 100 };
static StrInfo ParadoxStr = { CDFILE_PSXDATA_MOVIES_NTSC_PXLOGO_STR, 1, 0, 320, 0, 0, 320, 240, 150, 0, 1, 100 };
static StrInfo IntroStr = { CDFILE_PSXDATA_MOVIES_NTSC_INTRO_STR, 1, 1, 320, 0, 24, 320, 240, 464, 0, 1, 100 };
static StrInfo CreditsStr = { CDFILE_PSXDATA_MOVIES_NTSC_CREDITS_STR, 1, 0, 320, 0, 0, 320, 240, 1980, 0, 1, 100 };
static StrInfo PalStoryFmv01 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY01_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv02 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY02_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv03 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY03_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv04 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY04_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv05 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY05_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv06 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY06_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv07 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY07_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv08 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY08_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv09 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY09_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv10 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY10_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv11a = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY11A_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo PalStoryFmv11b = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY11B_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo PalStoryFmv12 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY12_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv13 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY13_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv14 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY14_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv14b = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY14B_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo PalStoryFmv15 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY15_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };
static StrInfo PalStoryFmv16 = { CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY16_STR, 1, 1, 320, 0, 32, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo PalArcadeCyc = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_CYC_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeWol = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_WOL_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeGam = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_GAM_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeSto = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_STO_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeBea = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_BEA_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadePho = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_PHO_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeToa = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_TOA_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeMys = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_MYS_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeSab = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_SAB_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeMag = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_MAG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeNig = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_NIG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeRog = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_ROG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeFor = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_FOR_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeJug = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_JUG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadePsy = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_PSY_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeHav = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_HAV_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeLad = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_LAD_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeBps = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BET_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeBis = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BIS_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeDar = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_DAR_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadeSna = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_SNA_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo PalArcadeSnb = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_SNB_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo PalArcadeBas = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BAS_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo PalArcadeBlo = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BLO_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo PalArcadePyr = { CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_PYR_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
static StrInfo StoryFmv01 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY01_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv02 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY02_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv03 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY03_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv04 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY04_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv05 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY05_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv06 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY06_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv07 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY07_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv08 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY08_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv09 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY09_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv10 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY10_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv11a = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY11A_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo StoryFmv11b = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY11B_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo StoryFmv12 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY12_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv13 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY13_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv14 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY14_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv14b = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY14B_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo StoryFmv15 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY15_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };
static StrInfo StoryFmv16 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY16_STR, 1, 1, 320, 0, 24, 320, 240, 275, 0, 1, 100 };    // our name
static StrInfo ArcadeCyc = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_CYC_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeWol = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_WOL_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeGam = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_GAM_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeSto = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_STO_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeBea = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_BEA_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadePho = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_PHO_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeToa = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_TOA_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeMys = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_MYS_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeSab = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_SAB_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeMag = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_MAG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeNig = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_NIG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeRog = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_ROG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeFor = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_FOR_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeJug = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_JUG_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadePsy = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_PSY_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeHav = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_HAV_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeLad = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_LAD_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeBps = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BET_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeBis = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BIS_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeDar = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_DAR_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeSna = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_SNA_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeSnb = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_SNB_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeBas = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BAS_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadeBlo = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BLO_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 1, 100 };
static StrInfo ArcadePyr = { CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_PYR_STR, 1, 1, 320, 0, 24, 512, 384, 275, 0, 0, 100 };
// Both lists have the same order; its numbers are what MoviePlayback takes. The last 25 are one for each character, for the end of the arcade mode
StrInfo *pal_movie_list[48] = {
    &PalMarvelStr, &PalActivisionStr, &PalParadoxStr, &PalIntroStr, &PalCreditsStr, &PalStoryFmv01, &PalStoryFmv02,
    &PalStoryFmv03, &PalStoryFmv04, &PalStoryFmv05, &PalStoryFmv06, &PalStoryFmv07, &PalStoryFmv08, &PalStoryFmv09,
    &PalStoryFmv10, &PalStoryFmv11a, &PalStoryFmv11b, &PalStoryFmv12, &PalStoryFmv13, &PalStoryFmv14, &PalStoryFmv14b,
    &PalStoryFmv15, &PalStoryFmv16, &PalArcadeCyc, &PalArcadeWol, &PalArcadeGam, &PalArcadeSto, &PalArcadeBea,
    &PalArcadePho, &PalArcadeToa, &PalArcadeMys, &PalArcadeSab, &PalArcadeMag, &PalArcadeNig, &PalArcadeRog,
    &PalArcadeFor, &PalArcadeJug, &PalArcadeBps, &PalArcadeHav, &PalArcadeLad, &PalArcadePsy, &PalArcadeBis,
    &PalArcadeDar, &PalArcadeSna, &PalArcadeSnb, &PalArcadeBas, &PalArcadeBlo, &PalArcadePyr
};
StrInfo *movie_list[48] = {
    &MarvelStr, &ActivisionStr, &ParadoxStr, &IntroStr, &CreditsStr, &StoryFmv01, &StoryFmv02,
    &StoryFmv03, &StoryFmv04, &StoryFmv05, &StoryFmv06, &StoryFmv07, &StoryFmv08, &StoryFmv09,
    &StoryFmv10, &StoryFmv11a, &StoryFmv11b, &StoryFmv12, &StoryFmv13, &StoryFmv14, &StoryFmv14b,
    &StoryFmv15, &StoryFmv16, &ArcadeCyc, &ArcadeWol, &ArcadeGam, &ArcadeSto, &ArcadeBea,
    &ArcadePho, &ArcadeToa, &ArcadeMys, &ArcadeSab, &ArcadeMag, &ArcadeNig, &ArcadeRog,
    &ArcadeFor, &ArcadeJug, &ArcadeBps, &ArcadeHav, &ArcadeLad, &ArcadePsy, &ArcadeBis,
    &ArcadeDar, &ArcadeSna, &ArcadeSnb, &ArcadeBas, &ArcadeBlo, &ArcadePyr
};

/*
================
MoviePlayback

Plays a film of the list, in the version for the television standard, with the volume that the player set for films. Returns when it has
ended: 2 when start broke it off, 1 when another button did, otherwise 0
================
*/
int MoviePlayback(int fmv_num)
{
    StrInfo *fmv_Ptr;
    int volume;
    int ret;
    char file_name[64];

    if (G_Pal_Flag)
    {
        fmv_Ptr = pal_movie_list[fmv_num];
    }
    else
    {
        fmv_Ptr = movie_list[fmv_num];
    }

    volume = params2.movie_volume * 16383 / 100;

    volume = fmv_Ptr->VolumeAdjust * volume / 100;

    if (volume >= 0x4000)
    {
        volume = 0x3FFF;
    }

    CreateFileName(file_name, fmv_Ptr->strName, 3);

    SetAudioPlayFlag(fmv_Ptr->isWithAudio != 0);
    ret = ProcessPlayback(file_name, fmv_num, volume, fmv_Ptr->width, fmv_Ptr->height);

    return ret;
}

/*
================
intr_movie_play

Plays the three logos and the introduction. A film that start breaks off leaves out the rest
================
*/
void intr_movie_play()
{
    int ret;

    printf("play movie start here!\n");

    printf("MARVEL_LOGO = %d\n", 0);

    ret = MoviePlayback(0);

    if (ret != 2)
    {
        ret = MoviePlayback(1);

        if (ret != 2)
        {
            ret = MoviePlayback(2);

            if (ret != 2)
            {
                MoviePlayback(3);
            }
        }
    }
}

/*
================
credit_movie_play
================
*/
void credit_movie_play()
{
    MoviePlayback(4);
}

/*
================
ProcessPlayback

movie isn't used. In the menus, the time without a button begins anew behind the film
================
*/
int ProcessPlayback(char *file_name, int movie, int volume, int width, int height)
{
    int ret = func_0018CBE0(file_name, volume, width, height, func_00113D88);

    if (in_frontend_f)
    {
        func_001144D8();
    }

    return ret;
}
