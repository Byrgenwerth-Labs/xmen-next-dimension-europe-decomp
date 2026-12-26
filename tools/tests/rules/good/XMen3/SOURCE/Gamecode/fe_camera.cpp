// fe_camera.cpp -- the camera of the menus, which a model file moves
// Example for tools/rules.c: nothing here breaks a rule

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "wad.h"

FeCamFile *g_pFeCamFile = NULL;
FeCamFile gFeCamFile;

char *g_cCameraIdName[16] = {
    "CAM_MAIN_STORY_ID", "CAM_MAIN_ARCADE_ID", "CAM_MAIN_VERSUS_ID", "CAM_MAIN_SURV_ID", "CAM_MAIN_ACADEMY_ID", "CAM_MAIN_OPTION_ID", "CAM_MAIN_MEMORY_ID", "CAM_OPTION_AUDIO_ID",
    "CAM_OPTION_SCREEN_ID", "CAM_OPTION_GAMEOPT_ID", "CAM_OPTION_CONTROL_ID", "CAM_OPTION_RECORDS_ID", "CAM_VERSUS_CONTROL_ID", "CAM_VERSUS_MAP_ID", "CAM_VERSUS_OPTION_ID", "CAM_ARCADE_CONTROL_ID",
};

static float fCameraCurrPosZ;
static float fCameraZoomOutZ = 0.0f;
static float fCameraZoomInZ = -1000.0f;
static float fCameraZoomSpeed = 10.0f;

/*
================
FeCamFile::FeCamFile
================
*/
FeCamFile::FeCamFile()
{
    m_pBase = NULL;
}

/*
================
FeCamFile::~FeCamFile
================
*/
FeCamFile::~FeCamFile()
{
}

/*
================
FeCamFile::ReleaseFile

Forgets the file. Its memory belongs to the menu.
================
*/
void FeCamFile::ReleaseFile()
{
    m_pBase = NULL;
}

/*
================
DeleteFeCamera
================
*/
void DeleteFeCamera()
{
    if (g_pFeCamFile) {
        g_pFeCamFile->ReleaseFile();
        g_pFeCamFile = NULL;
    }
}

/*
================
GetFeCamZoomInZ
================
*/
float GetFeCamZoomInZ()
{
    return fCameraZoomInZ;
}

/*
================
GetFeCamZoomOutZ
================
*/
float GetFeCamZoomOutZ()
{
    return fCameraZoomOutZ;
}
