// fmv_play.cpp -- the list of films, for PAL and for NTSC, and how they are played

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"

// The file, how it is shown, the last frame, and at the end whether it has sound and its volume in percent. MoviePlayback uses only the file and
// the sound
static StrInfo PalActivisionStr = { CDFILE_PSXDATA_MOVIES_PAL_ACTIVISN_STR, 1, 1, 320, 0, 8, 320, 240, 271, 0, 1, 100 };
static StrInfo PalParadoxStr = { CDFILE_PSXDATA_MOVIES_PAL_PXLOGO_STR, 1, 1, 320, 0, 8, 320, 240, 150, 0, 1, 100 };
static StrInfo PalIntroStr = { CDFILE_PSXDATA_MOVIES_PAL_INTRO_STR, 1, 1, 320, 0, 32, 320, 192, 464, 0, 1, 100 };
static StrInfo PalCreditsStr = { CDFILE_PSXDATA_MOVIES_PAL_CREDITS_STR, 1, 1, 320, 0, 8, 320, 240, 1980, 0, 1, 100 };
static StrInfo ActivisionStr = { CDFILE_PSXDATA_MOVIES_NTSC_ACTIVISN_STR, 1, 0, 320, 0, 0, 320, 240, 271, 0, 1, 400 };
static StrInfo ParadoxStr = { CDFILE_PSXDATA_MOVIES_NTSC_PXLOGO_STR, 1, 0, 320, 0, 0, 320, 240, 150, 0, 1, 200 };
static StrInfo IntroStr = { CDFILE_PSXDATA_MOVIES_NTSC_INTRO_STR, 1, 1, 320, 0, 24, 320, 192, 464, 0, 1, 100 };
static StrInfo CreditsStr = { CDFILE_PSXDATA_MOVIES_NTSC_CREDITS_STR, 1, 0, 320, 0, 0, 320, 240, 1980, 0, 1, 100 };
static StrInfo PalStoryFmv01 = { CDFILE_PSXDATA_MOVIES_PAL_STORY01_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv02 = { CDFILE_PSXDATA_MOVIES_PAL_STORY02_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv03 = { CDFILE_PSXDATA_MOVIES_PAL_STORY03_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv04 = { CDFILE_PSXDATA_MOVIES_PAL_STORY04_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv05 = { CDFILE_PSXDATA_MOVIES_PAL_STORY05_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv06 = { CDFILE_PSXDATA_MOVIES_PAL_STORY06_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalStoryFmv07 = { CDFILE_PSXDATA_MOVIES_PAL_STORY07_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv08 = { CDFILE_PSXDATA_MOVIES_PAL_STORY08_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalStoryFmv09 = { CDFILE_PSXDATA_MOVIES_PAL_STORY09_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv10 = { CDFILE_PSXDATA_MOVIES_PAL_STORY10_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 1, 100 };
static StrInfo PalStoryFmv11 = { CDFILE_PSXDATA_MOVIES_PAL_STORY11_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalStoryFmv12 = { CDFILE_PSXDATA_MOVIES_PAL_STORY12_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalStoryFmv13 = { CDFILE_PSXDATA_MOVIES_PAL_STORY13_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalStoryFmv14 = { CDFILE_PSXDATA_MOVIES_PAL_STORY14_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalStoryFmv15 = { CDFILE_PSXDATA_MOVIES_PAL_STORY15_STR, 1, 1, 320, 0, 32, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeCyc = { CDFILE_PSXDATA_MOVIES_PAL_ARC_CYC_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeWol = { CDFILE_PSXDATA_MOVIES_PAL_ARC_WOL_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeGam = { CDFILE_PSXDATA_MOVIES_PAL_ARC_GAM_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeSto = { CDFILE_PSXDATA_MOVIES_PAL_ARC_STO_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeBea = { CDFILE_PSXDATA_MOVIES_PAL_ARC_BEA_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadePho = { CDFILE_PSXDATA_MOVIES_PAL_ARC_PHO_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeToa = { CDFILE_PSXDATA_MOVIES_PAL_ARC_TOA_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeMys = { CDFILE_PSXDATA_MOVIES_PAL_ARC_MYS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeSab = { CDFILE_PSXDATA_MOVIES_PAL_ARC_SAB_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeMag = { CDFILE_PSXDATA_MOVIES_PAL_ARC_MAG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeNig = { CDFILE_PSXDATA_MOVIES_PAL_ARC_NIG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeRog = { CDFILE_PSXDATA_MOVIES_PAL_ARC_ROG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeFor = { CDFILE_PSXDATA_MOVIES_PAL_ARC_FOR_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeJug = { CDFILE_PSXDATA_MOVIES_PAL_ARC_JUG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadePsy = { CDFILE_PSXDATA_MOVIES_PAL_ARC_PSY_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeHav = { CDFILE_PSXDATA_MOVIES_PAL_ARC_HAV_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeLad = { CDFILE_PSXDATA_MOVIES_PAL_ARC_LAD_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeBps = { CDFILE_PSXDATA_MOVIES_PAL_ARC_BPS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeBis = { CDFILE_PSXDATA_MOVIES_PAL_ARC_BIS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeDar = { CDFILE_PSXDATA_MOVIES_PAL_ARC_DAR_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeSna = { CDFILE_PSXDATA_MOVIES_PAL_ARC_SNA_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeSnb = { CDFILE_PSXDATA_MOVIES_PAL_ARC_SNB_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeBas = { CDFILE_PSXDATA_MOVIES_PAL_ARC_BAS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadeBlo = { CDFILE_PSXDATA_MOVIES_PAL_ARC_BLO_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo PalArcadePyr = { CDFILE_PSXDATA_MOVIES_PAL_ARC_PYR_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv01 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY01_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 1, 100 };
static StrInfo StoryFmv02 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY02_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 1, 100 };
static StrInfo StoryFmv03 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY03_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 1, 100 };
static StrInfo StoryFmv04 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY04_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 1, 100 };
static StrInfo StoryFmv05 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY05_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 1, 100 };
static StrInfo StoryFmv06 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY06_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv07 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY07_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv08 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY08_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv09 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY09_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv10 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY10_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv11 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY11_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv12 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY12_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv13 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY13_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv14 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY14_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo StoryFmv15 = { CDFILE_PSXDATA_MOVIES_NTSC_STORY15_STR, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeCyc = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_CYC_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeWol = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_WOL_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeGam = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_GAM_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeSto = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_STO_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeBea = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_BEA_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadePho = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_PHO_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeToa = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_TOA_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeMys = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_MYS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeSab = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_SAB_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeMag = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_MAG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeNig = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_NIG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeRog = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_ROG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeFor = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_FOR_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeJug = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_JUG_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadePsy = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_PSY_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeHav = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_HAV_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeLad = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_LAD_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeBps = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_BPS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeBis = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_BIS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeDar = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_DAR_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeSna = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_SNA_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeSnb = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_SNB_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeBas = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_BAS_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadeBlo = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_BLO_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
static StrInfo ArcadePyr = { CDFILE_PSXDATA_MOVIES_NTSC_ARC_PYR_PSS, 1, 1, 320, 0, 24, 320, 192, 275, 0, 0, 100 };
// Both lists have the same order; its numbers are what MoviePlayback takes. The last 25 are one for each character, for the end of the arcade mode
StrInfo *pal_movie_list[44] = {
    &PalActivisionStr, &PalParadoxStr, &PalIntroStr, &PalCreditsStr, &PalStoryFmv01, &PalStoryFmv02,
    &PalStoryFmv03, &PalStoryFmv04, &PalStoryFmv05, &PalStoryFmv06, &PalStoryFmv07, &PalStoryFmv08, &PalStoryFmv09,
    &PalStoryFmv10, &PalStoryFmv11, &PalStoryFmv12, &PalStoryFmv13, &PalStoryFmv14, &PalStoryFmv15, &PalArcadeCyc,
    &PalArcadeWol, &PalArcadeGam, &PalArcadeSto, &PalArcadeBea, &PalArcadePho, &PalArcadeToa, &PalArcadeMys,
    &PalArcadeSab, &PalArcadeMag, &PalArcadeNig, &PalArcadeRog, &PalArcadeFor, &PalArcadeJug, &PalArcadePsy,
    &PalArcadeHav, &PalArcadeLad, &PalArcadeBps, &PalArcadeBis, &PalArcadeDar, &PalArcadeSna, &PalArcadeSnb,
    &PalArcadeBas, &PalArcadeBlo, &PalArcadePyr
};
StrInfo *movie_list[44] = {
    &ActivisionStr, &ParadoxStr, &IntroStr, &CreditsStr, &StoryFmv01, &StoryFmv02, &StoryFmv03, &StoryFmv04,
    &StoryFmv05, &StoryFmv06, &StoryFmv07, &StoryFmv08, &StoryFmv09, &StoryFmv10, &StoryFmv11, &StoryFmv12,
    &StoryFmv13, &StoryFmv14, &StoryFmv15, &ArcadeCyc, &ArcadeWol, &ArcadeGam, &ArcadeSto, &ArcadeBea, &ArcadePho,
    &ArcadeToa, &ArcadeMys, &ArcadeSab, &ArcadeMag, &ArcadeNig, &ArcadeRog, &ArcadeFor, &ArcadeJug, &ArcadePsy,
    &ArcadeHav, &ArcadeLad, &ArcadeBps, &ArcadeBis, &ArcadeDar, &ArcadeSna, &ArcadeSnb, &ArcadeBas, &ArcadeBlo,
    &ArcadePyr
};

/*
================
MoviePlayback

Plays a film of the list, in the version for the television standard, with the volume that the player set for music. Returns when it has ended:
-1 when it was broken off, otherwise 0
================
*/
int MoviePlayback(int fmv_num)
{
    StrInfo *fmv_Ptr;
    int len = 0;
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

    volume = params2.music_vol * 8191 / 100;

    volume = fmv_Ptr->VolumeAdjust * volume / 100;

    if (volume >= 0x4000)
    {
        volume = 0x3FFF;
    }

    CreateFileName(file_name, fmv_Ptr->strName, 3);

    SetAudioPlayFlag(fmv_Ptr->isWithAudio != 0);
    ret = ProcessPlayback(file_name, len, fmv_num, volume);

    gDebounce_f = 3;

    return ret;
}

/*
================
intr_movie_play

Plays the two logos and the introduction. Breaking one off leaves out the rest
================
*/
void intr_movie_play()
{
    int ret;

    printf("play movie start here!\n");

    printf("ACTIVISION_LOGO = %d\n", 0);

    ret = MoviePlayback(0);

    if (ret >= 0)
    {
        ret = MoviePlayback(1);

        if (ret >= 0)
        {
            MoviePlayback(2);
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
    int ret;    // never read

    printf("play movie start here!\n");

    // 1 is the logo of Paradox. The credits are number 3
    ret = MoviePlayback(1);
}

/*
================
ProcessPlayback

len and movie aren't used
================
*/
int ProcessPlayback(char *file_name, int len, int movie, int volume)
{
    int ret = mpegmovie(file_name, volume);

    return ret;
}
