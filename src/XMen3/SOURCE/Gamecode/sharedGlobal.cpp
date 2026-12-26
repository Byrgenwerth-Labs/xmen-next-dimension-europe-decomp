// sharedGlobal.cpp -- the settings of controllers and sound at the start of the game

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

sCtrlConfig g_sCtrlConfig =
        { { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, 0, 0, { 0 }, 0, { 0 }, { { 1, 1 } }, { { 0 } }, { 0 }, { 0 } };
sAudioSetting g_sAudioSettingInfo = { 4, 100, Sound_Digital, 0, { 100, 30, 100, 50 }, { 100, 30, 100, 50 }, Sound_Mono, 50, 1 };
