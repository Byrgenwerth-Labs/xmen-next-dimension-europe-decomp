// feStreamTex.cpp -- the small films that play inside sprites of the menus, each in a channel of its own

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int g_iTotalTexChannels = 0;        // channels in use: the first ones of g_MovieInfo
IDEC_MOVIE g_MovieInfo[6];

/*
================
DisableTexChannel

Stops the film of a channel. It keeps its memory and the frame it has reached
================
*/
void DisableTexChannel(int iTexChannel)
{
    g_MovieInfo[iTexChannel].bActive = false;
}

/*
================
EnableTexChannel

Lets the film of a channel run, from the frame it has reached
================
*/
void EnableTexChannel(int iTexChannel)
{
    g_MovieInfo[iTexChannel].bActive = true;
}

/*
================
DisableAllTexChannels

Stops the films of all channels in use
================
*/
void DisableAllTexChannels()
{
    IDEC_MOVIE *pMovieInfo;

    for (int i = 0; i < g_iTotalTexChannels; i++)
    {
        pMovieInfo = &g_MovieInfo[i];
        pMovieInfo->bActive = false;
    }
}

/*
================
isTexChannelActive
================
*/
bool isTexChannelActive(int iTexChannel)
{
    return g_MovieInfo[iTexChannel].bActive;
}

/*
================
SetupTexChannel

Loads a film into the next free channel and returns the number of the channel. iTexId is the texture that the film is drawn into, iStrFile
the number of the film's file. The channel doesn't run before EnableTexChannel
================
*/
int SetupTexChannel(int iTexId, int iStrFile)
{
    int iChannel = g_iTotalTexChannels;
    IDEC_MOVIE *pMovieInfo;

    pMovieInfo = &g_MovieInfo[iChannel];

    pMovieInfo->iTex = tgtGet_VRAM_Memory(iTexId);

    LoadStreamTexFile(iStrFile, pMovieInfo);

    SetStreamTexInfo(pMovieInfo);

    g_iTotalTexChannels++;

    return iChannel;
}

/*
================
SetupTexSprite

Notes where the sprite of a channel is, and how large
================
*/
void SetupTexSprite(int iTexChannel, int x, int y, int w, int h)
{
    IDEC_MOVIE *pMovieInfo = &g_MovieInfo[iTexChannel];

    SetStreamTexSprInfo(pMovieInfo, x, y, w, h);
}

/*
================
UpdateTexChannel

Decodes the next frame of a running film into its texture. The film starts again when it comes to its last frame
================
*/
void UpdateTexChannel(int iChannel)
{
    IDEC_MOVIE *pMovieInfo = &g_MovieInfo[iChannel];

    if (!pMovieInfo->bActive)
    {
        return;
    }

    if (pMovieInfo->frame_cnt == pMovieInfo->nframes - 1)
    {
        pMovieInfo->frame_cnt = 0;
    }

    StartDecTex(pMovieInfo);

    EndDecTex(pMovieInfo);
}

/*
================
ResetTexChannel

Sets the film of a channel back to its first frame
================
*/
void ResetTexChannel(int iChannel)
{
    IDEC_MOVIE *pMovieInfo = &g_MovieInfo[iChannel];

    pMovieInfo->frame_cnt = 0;
}

/*
================
DeleteTexChannel

Frees the film of a channel. Memory is given back from its end and the channels are only counted, so the last channel has to go first
================
*/
void DeleteTexChannel(int iTexChannel)
{
    IDEC_MOVIE *pMovieInfo = &g_MovieInfo[iTexChannel];

    DestroyStreamTex(pMovieInfo);
    DisableTexChannel(iTexChannel);

    g_iTotalTexChannels--;
}

/*
================
DeleteAllTexChannels

Frees the films of all channels in use
================
*/
void DeleteAllTexChannels()
{
    IDEC_MOVIE *pMovieInfo;

    for (int i = 0; i < g_iTotalTexChannels; i++)
    {
        pMovieInfo = &g_MovieInfo[i];

        DestroyStreamTex(pMovieInfo);
        DisableTexChannel(i);
    }

    g_iTotalTexChannels = 0;
}
