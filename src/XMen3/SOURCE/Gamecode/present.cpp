// present.cpp -- the words that slide through the picture ("Ready", "Wins"), and the menu that stops a match: pause, rematch, options of the practice

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

// The files of the PRES_MESH models, in their order from FIRST_PRES_MESH on; two for each word, the front one and the one behind it
_PRES_MODEL_LOOKUP g_PM_Lookup[79] = {
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_READY01_READY01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_READY02_READY02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_FIGHT01_FIGHT01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_FIGHT02_FIGHT02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_KO01_KO01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_KO02_KO02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_WINS01_WINS01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_WINS02_WINS02_P_PS2_BIN, -1, 0, 0 },
    { -1, -1, -1, 60, 100 },
    { -1, -1, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_DRAW01_DRAW01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_DRAW02_DRAW02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PERFEC01_PERFECT01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PERFEC02_PERFECT02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_GAMEOV01_GAMEOVER01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_GAMEOV02_GAMEOVER02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_TIMEOV01_TIMEOVER01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_TIMEOV02_TIMEOVER02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_CYCLOP01_CYCLOP01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_CYCLOP02_CYCLOP02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_WOLVER01_WOLVERINE01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_WOLVER02_WOLVERINE02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_GAMBIT01_GAMBIT01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_GAMBIT02_GAMBIT02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_STORM01_STORM01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_STORM02_STORM02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BEAST01_BEAST01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BEAST02_BEAST02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PHOENI01_PHOENIX01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PHOENI02_PHOENIX02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_TOAD01_TOAD01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_TOAD02_TOAD02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_MYSTIQ01_MYSTIQUE01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_MYSTIQ02_MYSTIQUE02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_SABRET01_SABRE01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_SABRET02_SABRE02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_MAGNET01_MAGNETO01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_MAGNET02_MAGNETO02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_NIGHTC01_NIGHT01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_NIGHTC02_NIGHT02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_ROGUE01_ROGUE01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_ROGUE02_ROGUE02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_FORGE01_FORGE01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_FORGE02_FORGE02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_JUGGER01_JUGGER01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_JUGGER02_JUGGER02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PSYLOC01_PSYLOCKE01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PSYLOC02_PSYLOCKE02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_HAVOK01_HAVOK02_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_HAVOK02_HAVOK02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_LADYDE01_LADYDEATH01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_LADYDE02_LADYDEATH02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BPSYLO01_PSYLOCKEB01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BPSYLO02_PSYLOCKEB02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BISHOP01_BISHOP01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BISHOP02_BISHOP02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_DARKPH01_DARKPHOENIX01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_DARKPH02_DARKPHOENIX02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_SENTIA01_SENTINEL01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_SENTIA02_SENTINEL02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_SENTIB01_SENINELB01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_SENTIB02_SENINELB02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BASTIO01_BASTION01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BASTIO02_BASTION02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BLOB01_BLOB01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_BLOB02_BLOB02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PYRO01_PYRO01_P_PS2_BIN, -1, 60, 100 },
    { FILE_PRESENT_READY01_ZZREA000_P2N, FILE_PRESENT_PYRO02_PYRO02_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ1_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ1_CONTINUEOBJ1_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ2_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ2_CONTINUEOBJ2_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ3_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ3_CONTINUEOBJ3_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ4_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ4_CONTINUEOBJ4_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ5_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ5_CONTINUEOBJ5_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ6_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ6_CONTINUEOBJ6_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ7_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ7_CONTINUEOBJ7_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ8_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ8_CONTINUEOBJ8_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ9_ZZCON000_P2N, FILE_PRESENT_CONTINUEOBJ9_CONTINUEOBJ9_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ5_ZZCON000_P2N, FILE_PRESENT_CONTROLBOX01_COBJ1_P_PS2_BIN, -1, 0, 0 },
    { FILE_PRESENT_CONTINUEOBJ1_ZZCON000_P2N, FILE_PRESENT_CONTROLBOX02_COBJ2_P_PS2_BIN, -1, 0, 0 }
};
// By character_type: the model of the name, and how large it is
_PRES_CHAR_LOOKUP g_Char_Pres_Lookup[50] = {
    { CYCLOP01_PRES_MESH, 0.9f },
    { WOLVER01_PRES_MESH, 0.8f },
    { GAMBIT01_PRES_MESH, 0.9f },
    { STORM01_PRES_MESH, 0.9f },
    { BEAST01_PRES_MESH, 0.9f },
    { PHOENI01_PRES_MESH, 0.9f },
    { TOAD01_PRES_MESH, 0.9f },
    { MYSTIQ01_PRES_MESH, 0.8f },
    { SABRET01_PRES_MESH, 0.7f },
    { MAGNET01_PRES_MESH, 0.9f },
    { NIGHTC01_PRES_MESH, 0.55f },
    { ROGUE01_PRES_MESH, 0.9f },
    { FORGE01_PRES_MESH, 0.9f },
    { JUGGER01_PRES_MESH, 0.7f },
    { PSYLOC01_PRES_MESH, 0.8f },
    { HAVOK01_PRES_MESH, 0.9f },
    { LADYDE01_PRES_MESH, 0.45f },
    { BPSYLO01_PRES_MESH, 0.7f },
    { BISHOP01_PRES_MESH, 0.9f },
    { DARKPH01_PRES_MESH, 0.7f },
    { SENTIA01_PRES_MESH, 0.8f },
    { SENTIB01_PRES_MESH, 0.8f },
    { BASTIO01_PRES_MESH, 0.9f },
    { BLOB01_PRES_MESH, 0.9f },
    { PYRO01_PRES_MESH, 0.9f }
};
CONTINUE g_Con = {
    { 0.0f, 0.0f, 600.0f, 0 },
    { 0.0f, 15.0f, 0, 0 },
    { 136.0f, 500.0f, 0, 0 },
    { 160.0f, 17.0f, 0, 0 },
    20, 15, 12, 30, 9, 60,
    { 320, 240 },
    0.85f, 1.0f, -3.0f,
    { 80.0f, 63.0f, 60.0f, 0 },
    { 1.0f, 9.0f, 0, 0 },
    { 10.0f, 10.0f, 10.0f, 105.0f },
    { 2.5f, 2.5f, 2.5f, 0 },
    { 5.0f, 7.0f, 0, 0 },
    { 128.0f, 128.0f, 128.0f, 128.0f },
    { 0.0f, 0.075f, 0, 0 },
    {
        { -109.0f, 500.0f, 0, 0 },
        { 109.0f, 500.0f, 0, 0 }
    },
    {
        { -109.0f, 26.0f, 0, 0 },
        { 109.0f, 25.0f, 0, 0 }
    },
    {
        { 120.0f, 142.0f, 1.0f, 0 },
        { 118.0f, 139.0f, 1.0f, 0 }
    },
    { 0.0f, -28.0f, 0, 0 },
    {
        {
            { 0.0f, -300.0f, 0, 0 },
            { 0.0f, -92.0f, -23.0f, 0 },
            { 0 },
            { 64.0f, 64.0f, 32.0f, 128.0f },
            1.32f, CONTINUEOBJ8_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 0.0f, -300.0f, 0, 0 },
            { 0.0f, -92.0f, -22.0f, 0 },
            { 0 },
            { 128.0f, 128.0f, 128.0f, 85.0f },
            1.32f, CONTINUEOBJ9_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 0.0f, -300.0f, 0, 0 },
            { 0.0f, -94.0f, -21.0f, 0 },
            { 0 },
            { 64.0f, 64.0f, 100.0f, 64.0f },
            1.32f, CONTINUEOBJ5_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 0.0f, -300.0f, 0, 0 },
            { 0.0f, -92.0f, -20.0f, 0 },
            { 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.32f, CONTINUEOBJ3_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { -300.0f, -300.0f, 0, 0 },
            { -70.0f, -25.0f, 0, 0 },
            { 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.0f, CONTINUEOBJ1_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 300.0f, -300.0f, 0, 0 },
            { 78.0f, -26.0f, -10.0f, 0 },
            { 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.0f, CONTINUEOBJ2_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { -300.0f, 300.0f, 0, 0 },
            { -89.0f, 42.0f, -10.0f, 0 },
            { 0.0f, 0.0f, 3.14f, 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.0f, CONTINUEOBJ2_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 300.0f, 300.0f, 0, 0 },
            { 84.0f, 42.0f, -3.0f, 0 },
            { 0.0f, 0.0f, 3.14f, 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.0f, CONTINUEOBJ1_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { -300.0f, -300.0f, 0, 0 },
            { -70.0f, -25.0f, 0, 0 },
            { 0 },
            { 64.0f, 64.0f, 64.0f, 180.0f },
            1.0f, CONTINUEOBJ6_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 300.0f, -300.0f, 0, 0 },
            { 70.0f, -25.0f, 0, 0 },
            { 0 },
            { 64.0f, 64.0f, 64.0f, 180.0f },
            1.0f, CONTINUEOBJ7_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { -300.0f, 300.0f, 0, 0 },
            { -81.0f, 41.0f, 0, 0 },
            { 0.0f, 0.0f, 3.14f, 0 },
            { 64.0f, 64.0f, 64.0f, 180.0f },
            1.0f, CONTINUEOBJ7_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 300.0f, 300.0f, 0, 0 },
            { 82.0f, 42.0f, 0, 0 },
            { 0.0f, 0.0f, 3.14f, 0 },
            { 64.0f, 64.0f, 64.0f, 180.0f },
            1.0f, CONTINUEOBJ6_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 300.0f, 8.0f, 50.0f, 0 },
            { 240.5f, 9.0f, 43.0f, 0 },
            { 0.0f, 3.14f, 0, 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.095f, CONTROLBOX02_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { -300.0f, 8.0f, 50.0f, 0 },
            { -240.5f, 9.0f, 31.0f, 0 },
            { 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.095f, CONTROLBOX02_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 300.0f, 8.0f, 50.0f, 0 },
            { 290.0f, 10.5f, 39.0f, 0 },
            { 0.0f, 3.14f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 180.0f },
            1.1f, CONTROLBOX01_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { -300.0f, 8.0f, 50.0f, 0 },
            { -290.0f, 10.5f, 39.0f, 0 },
            { 0 },
            { 64.0f, 64.0f, 64.0f, 180.0f },
            1.1f, CONTROLBOX01_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        },
        {
            { 0 },
            { 0.0f, 8.0f, 0, 0 },
            { 0 },
            { 48.0f, 48.0f, 48.0f, 180.0f },
            1.1f, CONTINUEOBJ4_PRES_MESH,
            { 0 },
            { 0 },
            NULL
        }
    },
    {
        { 32, { 0.0f, -28.0f, 0, 0 } },
        { 33, { 0 } },
        { 34, { 0.0f, 30.0f, 0, 0 } }
    },
    {
        { 130, { 2.0f, 2.0f, 0, 0 } },
        { 129, { 0.0f, 30.0f, 0, 0 } }
    },
    {
        25, 0.75f,
        { -110.0f, -123.0f, 0, 0 },
        {
            { 1.0f, -165.0f, 0, 0 },
            { 1.0f, -162.0f, 0, 0 }
        },
        {
            {
                "super gut punch", "\007\023+\007\003", "~", "power roundhouse", "\007\023\007\023+\007\002", "~", "spinning double fist",
                "\007\023\007\023+\007\004", "~", "beam bolt", "\007\030+\007\003", "~", "anti-air beam bolt", "\007\030+\007\004", "~",
                "low beam bolt", "\007\030+\007\001", "~", "optic uppercut 1", "\007\031+\007\003", "~", "optic uppercut 2", "\007\031+\007\004",
                "~", "power flash kick 1", "\007\031+\007\001", "~", "power flash kick 2", "\007\031+\007\002", "~", "beam sweep 1",
                "\007\022\007\023+\007\003", "~", "beam sweep 2", "\007\022\007\023+\007\004", "~", "air beam bolt", "while jumping",
                "\007\030+\007\003 OR \007\004", "~", "air beam sweep", "while jumping", "\007\031+\007\003 OR \007\004", "~", "hyper flash kick",
                "\007\001+\007\002    LEVEL 1", "~", "hyper rush combo", "\007\023+\007\003+\007\004 LEVEL 2", "~", "ground shot",
                "\007\003+\007\004    LEVEL 3", "~", "air concussion beam", "while jumping", "\007\003+\007\004    LEVEL 3", "~",
                "concussion beam", "\007\022\007\003+\007\004  LEVEL 4", "~", "visor clean", "\007\004+\007\001", "~", "!"
            },
            {
                "upper claws", "\007\022+\007\004", "~", "rolling stab", "\007\027+\007\004", "~", "claw catapult", "\007\023+\007\003", "~",
                "adamantium", "\007\023\007\023+\007\004", "~", "leap short", "\007\031+\007\001", "~", "leap long", "\007\031+\007\002", "~",
                "claw slice", "during leap", "\007\003", "~", "claw dive", "during leap", "\007\004", "~", "swivel kick", "during leap",
                "\007\001 OR \007\002", "~", "slash frenzy", "upper", "\007\030+\007\003", "~", "slash frenzy", "knockdown", "\007\030+\007\004",
                "~", "slicing tumble", "\007\023\007\023+\007\003", "~", "frenzy slashes", "while jumping", "\007\030+\007\003 OR \007\004", "~",
                "animal instinct", "\007\022+\007\003+\007\004 LEVEL 1", "~", "precise cut", "\007\003+\007\004    LEVEL 2", "~", "spiral slice",
                "while jumping", "\007\003+\007\004    LEVEL 2", "~", "berserker fury", "\007\023\007\003+\007\004  LEVEL 3", "~", "regeneration",
                "\007\001+\007\002    LEVEL 4", "~", "come, get it", "\007\004+\007\001", "~", "!"
            },
            {
                "jambalaya", "alternate stance", "\007\001+\007\002", "~", "black jack 1", "\007\022\007\023+\007\003", "~", "black jack 2",
                "\007\022\007\023+\007\004", "~", "surging staff 1", "\007\022\007\023+\007\001", "~", "surging staff 2",
                "\007\022\007\023+\007\002", "~", "anti up 1", "\007\030+\007\003", "~", "anti up 2", "\007\030+\007\004", "~", "pick a card",
                "\007\031+\007\004", "~", "straight", "after pick a card", "\007\003", "~", "low card", "after pick a card", "\007\004", "~",
                "fold", "after pick a card", "\007\001", "~", "full house", "after pick a card", "\007\002", "~", "magic wand",
                "\007\031+\007\003", "~", "spinning roundhouse", "\007\023\007\023+\007\002", "~", "outta here", "\007\023\007\023+\007\004", "~",
                "air black jack", "while jumping", "\007\030+\007\003 OR \007\004", "~", "air black jack 2", "while jumping",
                "\007\031+\007\003 OR \007\004", "~", "charged staff", "\007\003+\007\004       LEVEL 1", "~", "aces high", "while jumping",
                "\007\003+\007\004       LEVEL 1", "~", "one eyed jack", "\007\022+\007\003+\007\004    LEVEL 2", "~", "52 card pick up",
                "\007\023+\007\003+\007\004    LEVEL 3", "~", "kinetic holocaust", "\007\021+\007\003+\007\004     LEVEL 4", "~", "shoulder check",
                "\007\021+\007\007", "~", "card shark", "\007\004+\007\001", "~", "!"
            },
            {
                "flying", "while jumping", "\007\006", "~", "rising roundhouse", "\007\026+\007\001", "~", "gale force",
                "\007\022\007\022+\007\003", "~", "windstorm", "\007\022+\007\004", "~", "ball lightning", "\007\031+\007\003", "~",
                "2 ball lightning ", "\007\031+\007\004", "~", "ball lightning 2", "\007\031+\007\001", "~", "lightning bolt", "\007\030+\007\004",
                "~", "lightning summon", "\007\022\007\023+\007\001", "~", "lightning summon 2", "\007\022\007\023+\007\002", "~", "wind scroll",
                "\007\023\007\023+\007\003", "~", "air ball lightning", "while jumping", "\007\030+\007\003", "~", "air ball lightning 2",
                "while jumping", "\007\030+\007\004", "~", "gale force", "while jumping", "\007\030+\007\001", "~", "gale force 2",
                "WHILE JUMPING", "\007\030+\007\002", "~", "high voltage", "\007\001+\007\002     LEVEL 1", "~", "the cyclone",
                "\007\022+\007\001+\007\002  LEVEL 1", "~", "eye of the storm", "while jumping", "\007\001+\007\002     LEVEL 1", "~",
                "hyper bolt", "\007\003+\007\004     LEVEL 2", "~", "air hyper bolt", "while jumping", "\007\003+\007\004     LEVEL 2", "~",
                "el nino", "\007\022\007\003+\007\004   LEVEL 3", "~", "drenched", "\007\023+\007\001+\007\002  LEVEL 4", "~", "black cloud",
                "\007\004+\007\001", "~", "!"
            },
            {
                "hand stand", "alternate stance", "\007\001+\007\002", "~", "beast stand", "\007\021+\007\001+\007\002", "~", "beast roll",
                "\007\023\007\023+\007\003", "~", "air beast roll", "while jumping", "\007\030+\007\002", "~", "flip kick", "\007\022+\007\001",
                "~", "flop kick", "\007\022+\007\001,\007\001", "~", "flying slaps", "\007\023\007\023+\007\004", "~", "double slaps",
                "\007\023\007\023+\007\004,\007\004", "~", "cartwheel", "\007\023\007\023+\007\001", "~", "spring kick 1", "\007\031+\007\003",
                "~", "spring kick 2", "\007\031+\007\004", "~", "stumbled up", "\007\022+\007\002", "~", "sling shot left",
                "\007\022\007\022+\007\001", "~", "sling shot right", "\007\022\007\022+\007\002", "~", "paw pounce 1", "\007\022+\007\003", "~",
                "paw pounce 2", "\007\022+\007\004", "~", "cyclone hammer", "\007\030+\007\003", "~", "cyclone loft", "\007\030+\007\004", "~",
                "hand plant hell", "\007\003+\007\004     LEVEL 1", "~", "flat out", "\007\021+\007\003+\007\004   LEVEL 2", "~",
                "ballistic beast", "while jumping", "\007\003+\007\004      LEVEL 2", "~", "seismic slam", "\007\023+\007\003+\007\004   LEVEL 3",
                "~", "furry flurry", "\007\022+\007\003+\007\004   LEVEL 4", "~", "fascinating", "\007\004+\007\001", "~", "!"
            },
            {
                "flying", "while jumping", "\007\006", "~", "psy force", "\007\023+\007\004", "~", "psy bolts", "\007\023+\007\004,\007\004", "~",
                "earth ember", "\007\022+\007\002", "~", "firebird", "\007\030+\007\003", "~", "twin firebird", "\007\030+\007\004", "~",
                "solar flare", "\007\022\007\022+\007\002", "~", "firebird", "while jumping", "\007\030+\007\003", "~", "firebird 2",
                "while jumping", "\007\030+\007\004", "~", "blazing arrow", "while jumping", "\007\030+\007\001", "~", "blazing arrow",
                "while jumping", "\007\030+\007\002", "~", "confusion", "\007\003+\007\004     LEVEL 1", "~", "searing arrow", "while jumping",
                "\007\001+\007\002     LEVEL 1", "~", "searing flight", "\007\023\007\003+\007\004   LEVEL 2", "follow up with",
                "\007\003,\007\003,\007\004,\007\003+\007\004", "~", "air searing flight", "while jumping", "\007\003+\007\004   LEVEL 2", "~",
                "empathy shell", "\007\001+\007\002     LEVEL 3", "~", "spiral inferno", "\007\022\007\003+\007\004   LEVEL 4", "~",
                "psychic toss up", "\007\031+\007\004", "~", "feel the burn", "\007\004+\007\001", "~", "!"
            },
            {
                "frog stance", "\007\001+\007\002", "~", "saliva slap", "\007\031+\007\003", "~", "amphibious spin", "\007\023\007\023+\007\002",
                "~", "venomous spew", "\007\030+\007\003", "~", "acid stun", "\007\030+\007\004", "~", "back flop", "\007\022\007\022+\007\001",
                "~", "front flop", "\007\022\007\022+\007\002", "~", "ponder skipper l", "\007\031+\007\001", "~", "ponder skipper r",
                "\007\030+\007\001", "~", "fly trap", "\007\030+\007\002", "~", "tongue lash", "\007\021,\007\004", "~", "frogleg drill",
                "while jumping", "\007\030+\007\001 OR \007\002", "~", "bullfrog boot", "\007\003+\007\004     LEVEL 1", "~", "flying toad",
                "while jumping", "\007\001+\007\002      LEVEL 1", "~", "crazy legs", "\007\023+\007\003+\007\004  LEVEL 2", "~", "swamp stomp ",
                "\007\021+\007\003+\007\004   LEVEL 3", "~", "paddle tongue", "\007\022+\007\003+\007\004  LEVEL 4", "~", "toad bored",
                "\007\004+\007\001", "~", "chest flip", "\007\021+\007\007", "~", "!"
            },
            {
                "cold steel", "\007\023+\007\004", "~", "ground blast", "\007\030+\007\002", "~", "concussion shot", "\007\022\007\022+\007\003",
                "~", "two step", "\007\023\007\023+\007\002", "~", "leg sweeper r", "\007\022\007\022+\007\001", "~", "leg sweeper l",
                "\007\022\007\022+\007\002", "~", "beam scheme", "\007\030+\007\003", "~", "high beam scheme", "\007\030+\007\004", "~",
                "low beam scheme", "\007\030+\007\001", "~", "trick shot 1", "\007\031+\007\003", "~", "trick shot 2", "\007\031+\007\004", "~",
                "omni sweep", "\007\022\007\023+\007\001", "~", "air beam scheme", "while jumping", "\007\030+\007\003 or \007\004", "~",
                "gun shot", "\007\001+\007\002     LEVEL 1", "~", "carried away", "\007\023\007\001+\007\002   LEVEL 2", "~", "revolver rush",
                "\007\003+\007\004     LEVEL 3", "~", "air revolver", "while jumping", "\007\003+\007\004     LEVEL 3", "~", "the assasination",
                "\007\021+\007\003+\007\004   LEVEL 4", "~", "hurricane flip", "\007\031+\007\002", "~", "pathetic", "\007\004+\007\001", "~", "!"
            },
            {
                "kick the door down", "\007\023\007\023+\007\002", "~", "cruel aggression", "\007\031+\007\003", "~", "raging bulldog",
                "\007\031+\007\004", "~", "torment", "\007\030+\007\003", "~", "tormented", "during torment", "\007\022\007\023+\007\003+\007\004",
                "~", "torture device", "during tormented ", "\007\020\007\021+\007\003+\007\004", "~", "feral ddt", "\007\030+\007\004", "~",
                "ill treatment", "\007\030+\007\001", "~", "body shredder 1", "\007\022+\007\003", "~", "body shredder 2",
                "\007\022\007\023+\007\004", "~", "dusty scratch 1", "\007\031+\007\001", "~", "dusty scratch 2", "\007\031+\007\002", "~",
                "razor stampede 1", "\007\023\007\023+\007\003", "~", "razor stampede 2", "\007\023\007\023+\007\004", "~", "meat grinder",
                "while jumping", "\007\030+\007\003 OR \007\004", "~", "spin cycle", "\007\003+\007\004   LEVEL 1", "~", "power hammer",
                "while jumping", "\007\003+\007\004   LEVEL 1", "~", "ground pound", "\007\023+\007\003+\007\004   LEVEL 2", "~", "feral beatdown",
                "\007\022+\007\003+\007\004   LEVEL 2", "~", "rampant strength", "\007\001+\007\002   LEVEL 3", "~", "berserk rage",
                "\007\022+\007\001+\007\002   LEVEL 4", "~", "flying power slam", "\007\007", "~", "neck ringer", "during power slam",
                "\007\022+\007\003", "~", "upward toss", "during neck ringer", "\007\020+\007\003", "~", "suplex", "\007\022+\007\007", "~",
                "aerial death", "while jumping", "\007\007", "~", "ground death", "during aerial death", "\007\020\007\021+\007\003", "~",
                "fight me", "\007\004+\007\001", "~", "!"
            },
            {
                "flying", "while jumping", "\007\006", "~", "dash knee", "\007\023\007\023+\007\002", "~", "vicious hook",
                "\007\023\007\023+\007\004", "~", "magnetic gush", "\007\030+\007\004", "~", "force boost", "\007\022\007\023+\007\004", "~",
                "core press 1", "\007\031+\007\001", "~", "core press 2", "\007\030+\007\001", "~", "magnetic lure", "\007\030+\007\002", "~",
                "hyper magnetic gush", "\007\003+\007\004    LEVEL 1", "~", "ion stream", "\007\023\007\003+\007\004  LEVEL 2", "~",
                "projectile shield", "\007\001+\007\002    LEVEL 2", "~", "air ion stream", "while jumping", "\007\003+\007\004    LEVEL 2", "~",
                "toss across", "\007\022\007\003+\007\004  LEVEL 3", "~", "em concussion", "\007\021\007\001+\007\002   LEVEL 4", "~",
                "magnetic vertigo", "\007\021+\007\007", "~", "narcosis slam", "\007\022+\007\007", "~", "lacerating lariat", "\007\023+\007\007",
                "~", "!"
            },
            {
                "vault kick", "\007\021,\007\002", "~", "blurring steel", "\007\023,\007\023+\007\004", "~", "slide and slash",
                "\007\030+\007\001", "~", "rolling rapier", "\007\030+\007\003", "~", "ground bamf", "\007\031+\007\001",
                "then \007\022 or \007\023", "~", "air bamf", "\007\031+\007\002", "then \007\022 or \007\023", "~", "ground bamf",
                "while jumping", "\007\031+\007\001", "then \007\022 or \007\023", "~", "air bamf", "while jumping", "\007\031+\007\002",
                "then \007\022 or \007\023", "~", "tele-slash", "\007\030+\007\004", "~", "reverse divekick", "\007\022,\007\023+\007\002", "~",
                "acrobatic evade 1", "\007\022,\007\022+\007\001", "~", "acrobatic evade 2", "\007\022,\007\022+\007\002", "~", "bamf confusion",
                "\007\003+\007\004      LEVEL 1", "~", "chaotic combo", "\007\001+\007\002      LEVEL 2", "~", "high in the sky",
                "\007\022+\007\003+\007\004   LEVEL 3", "~", "dimensional rage", "\007\023+\007\003+\007\004   LEVEL 4", "~", "swashbuckler",
                "\007\021+\007\007", "~", "tail taunt", "\007\004+\007\001", "~", "!"
            },
            {
                "flying", "while jumping", "\007\006", "~", "rogue rush 1", "\007\023+\007\003", "~", "southern charm", "\007\030+\007\002", "~",
                "absorbed ability", "post southern charm", "\007\031+\007\001", "~", "jaw splitter 1", "\007\030+\007\003", "~", "jaw splitter 1",
                "\007\030+\007\004", "~", "belle ringer 1", "\007\031+\007\003", "~", "belle ringer 2", "\007\031+\007\004", "~",
                "sugar and spice", "while jumping", "\007\030+\007\003 or \007\004", "~", "blue grass bash", "while jumping", "\007\030+\007\002",
                "~", "take your breath", "\007\001+\007\002     LEVEL 1", "~", "hyper belle ringer", "while jumping",
                "\007\003+\007\004     LEVEL 1", "~", "brown sugar", "\007\022\007\003+\007\004    LEVEL 2", "~", "bone breaking blows",
                "\007\021+\007\003+\007\004   LEVEL 2", "~", "meteor punch", "\007\023\007\003+\007\004    LEVEL 3", "~", "around the world",
                "\007\023\007\001+\007\002    LEVEL 4", "~", "kiss me", "\007\004+\007\001", "~", "!"
            },
            {
                "duck and cover", "\007\031+\007\002", "~", "shell discharge", "\007\030+\007\004", "~", "low shell discharge",
                "\007\030+\007\003", "~", "deadly spider", "\007\031+\007\004", "~", "pistol trap", "\007\031+\007\003", "~", "reload",
                "\007\031+\007\001", "~", "mine toss", "\007\030+\007\002", "~", "semi-automatic", "\007\003+\007\004     LEVEL 1", "~",
                "blazing barrel", "while jumping", "\007\003+\007\004     LEVEL 2", "~", "the neutralizer", "\007\023\007\003+\007\004   LEVEL 2",
                "~", "outer orbit", "\007\001+\007\002   LEVEL 3", "~", "sharpshooter", "\007\021\007\003+\007\004   LEVEL 3", "follow up with",
                "\007\003 or \007\004 or \007\001 or \007\002", "~", "tribal spirits", "\007\022\007\003+\007\004   LEVEL 4", "~",
                "air shell discharge", "while jumping", "\007\030+\007\003 OR \007\004", "~", "mine drop", "while jumping",
                "\007\031+\007\003 OR \007\004", "~", "i'm shocked", "\007\021+\007\007", "~", "gun cock", "\007\004+\007\001", "~", "!"
            },
            {
                "hammer head", "\007\027,\007\004", "~", "upper burst", "\007\022,\007\023+\007\001", "~", "overhead slam",
                "\007\022,\007\023+\007\002", "~", "rush punch", "\007\022,\007\023+\007\004", "~", "double smash", "\007\022,\007\023+\007\003",
                "~", "cyttorak grip", "\007\030+\007\002", "~", "ramming speed", "\007\030+\007\001", "~", "get down here", "\007\031+\007\004",
                "~", "hammer fists", "while jumping", "\007\030+\007\003", "~", "steamroller", "\007\001+\007\002      LEVEL 1", "~",
                "air rampage", "while jumping", "\007\003+\007\004      LEVEL 1", "~", "jackhammers", "\007\003+\007\004      LEVEL 2", "~",
                "annihilation", "\007\022+\007\003+\007\004   LEVEL 3", "~", "insanity", "\007\023+\007\003+\007\004   LEVEL 4", "~",
                "triple smash", "\007\021+\007\007", "~", "come-on", "\007\004+\007\001", "~", "!"
            },
            {
                "severing swirl", "\007\030+\007\001", "~", "kendo hop 1", "\007\022\007\022+\007\001", "~", "kendo hop 2",
                "\007\022\007\022+\007\002", "~", "dragon tooth", "\007\031+\007\001 , \007\001 , \007\001", "~", "ninja assault 1",
                "\007\030+\007\003", "~", "ninja assault 2", "\007\030+\007\004", "~", "silken dagger", "while jumping",
                "\007\030+\007\003 or\007\004", "~", "needle palm", "while jumping", "\007\031+\007\003 or\007\004", "~", "ninja fury",
                "\007\003+\007\004    LEVEL 1", "~", "heaven's dagger", "while jumping", "\007\003+\007\004    LEVEL 1", "~", "ninja wrath",
                "\007\001+\007\002    LEVEL 2", "~", "steel slaying", "\007\023\007\003+\007\004   LEVEL 3", "~", "ninja light show",
                "\007\022\007\003+\007\004    LEVEL 4", "~", "bow of honor", "\007\004+\007\001", "~", "!"
            },
            {
                "rushing chaos", "\007\023\007\023+\007\003", "~", "twin chaos rush", "\007\023\007\023+\007\004", "~", "chaos combo",
                "\007\022\007\022+\007\003", "~", "swinging uppercut", "\007\022\007\022+\007\004", "~", "chaos uppercut",
                "\007\022\007\022+\007\004,\007\004", "~", "spear kick", "\007\023\007\023+\007\002", "~", "lateral blows", "\007\022+\007\004",
                "~", "havok hammer", "\007\022+\007\004,\007\004", "~", "high plasma blast", "\007\030+\007\003", "~", "low plasma blast",
                "\007\030+\007\004", "~", "plasma splitter", "\007\031+\007\004", "~", "sensational kicks", "\007\031+\007\002", "~",
                "plasma blast 1", "while jumping", "\007\030+\007\003 OR \007\004", "~", "plasma blast 2", "while jumping",
                "\007\031+\007\003 OR \007\004", "~", "universal meltdown", "\007\023+\007\003+\007\004   LEVEL 1", "~", "cosmic burst",
                "\007\003+\007\004   LEVEL 2", "~", "air cosmic burst", "while jumping", "\007\003+\007\004   LEVEL 2", "~", "omni blast",
                "\007\001+\007\002   LEVEL 3", "~", "plasma bomb", "\007\022+\007\001+\007\002   LEVEL 4", "~", "plasma knuckles",
                "\007\004+\007\001", "~", "plasma pulse", "\007\022\007\023+\007\002", "~", "!"
            },
            {
                "piston kicks", "\007\023\007\023+\007\002", "~", "deadly needle", "\007\023\007\023+\007\004", "~", "deadly roll",
                "\007\030+\007\003", "during roll", "\007\003 OR \007\001 OR \007\002", "~", "samurai charge", "\007\023\007\023+\007\003", "~",
                "reaver strike", "\007\031+\007\002", "during kick", "\007\021+\007\001", "~", "telescoping lash", "\007\030+\007\004", "~",
                "deadly flip", "\007\031+\007\001", "~", "ninja pull in", "\007\023+\007\003", "upon hit", "\007\022+\007\003", "~", "skewered 1",
                "\007\031+\007\003", "~", "skewered 2", "\007\031+\007\004", "~", "reaver spin", "while jumping", "\007\030+\007\003 OR \007\004",
                "~", "ravaged", "\007\003+\007\004   LEVEL 1", "~", "reaver rage", "\007\001+\007\002   LEVEL 2", "~", "violent extremeties",
                "\007\023+\007\003+\007\004   LEVEL 3", "~", "lotus blossom", "\007\022+\007\003+\007\004   LEVEL 4", "~", "loathing",
                "\007\004+\007\001", "~", "!"
            },
            {
                "rifling fists", "\007\030+\007\003", "~", "severing swirl", "\007\030+\007\001", "~", "kendo hop 1", "\007\022\007\022+\007\001",
                "~", "kendo hop 2", "\007\022\007\022+\007\002", "~", "piercing knife", "\007\031+\007\004", "~", "dragon tooth",
                "\007\031+\007\001", "~", "ninja assault", "\007\030+\007\004", "~", "air dragon fang", "while jumping", "\007\031+\007\001", "~",
                "psionic wings", "\007\003+\007\004    LEVEL 1", "~", "ninja fury", "\007\001+\007\002    LEVEL 2", "~", "head trauma",
                "\007\022\007\003+\007\004    LEVEL 3", "~", "mental embrace", "\007\023\007\003+\007\004    LEVEL 4", "~", "telepathic link",
                "\007\021\007\007", "~", "bow of honor", "\007\004+\007\001", "~", "!"
            },
            {
                "single blast", "\007\030+\007\003", "~", "staggered blast", "\007\030+\007\004", "~", "advancing fire", "\007\030+\007\002", "~",
                "retreating fire", "\007\031+\007\002", "~", "simage blast", "\007\031+\007\004", "~", "jaw breaker", "\007\023\007\023+\007\003",
                "~", "love handles", "\007\023\007\023+\007\004", "~", "snap axe kick", "\007\023\007\023+\007\002", "~", "concussive breach",
                "\007\031+\007\003", "~", "taking no chances", "\007\031+\007\003 OR \007\004", "~", "channeled parry",
                "\007\003+\007\004     LEVEL 1", "~", "bullet crazy", "\007\001+\007\002     LEVEL 2", "~", "don't jump at me",
                "\007\022+\007\001+\007\002     LEVEL 2", "~", "mutant tumble", "\007\023+\007\003+\007\004     LEVEL 3", "~", "professional hit",
                "\007\023+\007\001+\007\002     LEVEL 4", "~", "chuckle", "\007\004+\007\001", "~", "!"
            },
            {
                "flying", "while jumping", "\007\006", "~", "fire starter", "\007\023+\007\004,\007\004", "~", "turn and burn",
                "\007\023\007\023+\007\004,\007\004", "~", "ember kick", "\007\023\007\023+\007\001,\007\001", "~", "fire revolution",
                "\007\022\007\022+\007\004", "~", "ember ignition", "\007\022+\007\003", "~", "blazing vigor", "\007\022\007\022+\007\003", "~",
                "fire bird", "\007\030+\007\003", "~", "fire birds", "\007\030+\007\004", "~", "cosmic radiation", "\007\022\007\022+\007\002",
                "~", "air fire bird 1", "while jumping", "\007\030+\007\003", "~", "air firebird 2", "while jumping", "\007\030+\007\004", "~",
                "searing corkscrew 1", "while jumping", "\007\030+\007\001", "~", "searing corkscrew 2", "while jumping", "\007\030+\007\002", "~",
                "tk confusion", "\007\022\007\003+\007\004   LEVEL 1", "~", "searing arrow", "while jumping", "\007\001+\007\002    LEVEL 1", "~",
                "mosu cell", "\007\023\007\003+\007\004   LEVEL 2", "~", "ember column", "\007\022\007\001+\007\002   LEVEL 2", "~",
                "scorched sun", "\007\003+\007\004   LEVEL 3", "~", "phoenix embodiment", "\007\001+\007\002   LEVEL 3", "~", "air scorched sun",
                "while jumping", "\007\003+\007\004   LEVEL 3", "~", "cosmic comet chaos", "\007\023\007\001+\007\002   LEVEL 4", "~",
                "caustic resonance", "\007\004+\007\001", "~", "!"
            },
            {
                "gut buster", "\007\023\007\023+\007\001", "~", "jaz knee", "\007\022\007\022+\007\002", "~", "mini tremor", "\007\031+\007\001",
                "~", "major tremor", "\007\031+\007\002", "~", "dashing fist", "\007\023\007\023+\007\003", "~", "dashing fists",
                "\007\023\007\023+\007\004", "~", "death hammer", "\007\022\007\022+\007\004", "~", "six-two slam", "\007\030+\007\004", "~",
                "low mutant macabre", "\007\031+\007\003", "follow up with", "\007\003", "~", "high mutant macabre", "\007\031+\007\004",
                "follow up with", "\007\004", "~", "binary orbs", "\007\030+\007\003", "~", "ground pound",
                "\007\021+\007\003+\007\004    LEVEL 1", "~", "air death hammer", "while jumping", "\007\003+\007\004    LEVEL 1", "~",
                "macabre mash", "\007\022+\007\003+\007\004    LEVEL 2", "follow up with", "\007\003,\007\003,\007\003,\007\003,\007\004", "~",
                "hyper beam", "\007\003+\007\004    LEVEL 2", "~", "power up", "\007\001+\007\002    LEVEL 3", "~", "mutant massacre",
                "\007\023+\007\003+\007\004    LEVEL 3", "~", "dial-a-combo", "\007\023+\007\001+\007\002    LEVEL 4", "~", "disapproval",
                "\007\004+\007\001", "~", "!"
            },
            {
                "flying", "while jumping", "\007\006", "~", "shoulder smack", "\007\023\007\023+\007\004", "~", "side kicks of doom",
                "\007\023\007\023+\007\002", "~", "homing orbs", "\007\022\007\022+\007\003", "~", "ion beam", "\007\022\007\022+\007\004", "~",
                "ion uppercut", "\007\031+\007\003", "~", "ion fountain", "\007\030+\007\004", "~", "ion dart", "\007\022\007\023+\007\004", "~",
                "binary orbs", "\007\022\007\022+\007\002", "~", "projectile shield", "\007\022+\007\001", "~", "ion stream", "\007\030+\007\003",
                "~", "ion ball", "while jumping", "\007\030+\007\003", "~", "air ion beam", "WHILE JUMPING", "\007\030+\007\004", "~", "ion arrow",
                "while jumping", "\007\030+\007\001", "~", "ion catch", "while jumping", "\007\030+\007\002", "~", "ion beat down",
                "\007\023\007\003+\007\004    LEVEL 1", "~", "hyper ion dart", "while jumping", "\007\001+\007\002    LEVEL 1", "~",
                "hyper ion beam", "\007\022\007\003+\007\004    LEVEL 2", "~", "air hyper ion beam", "while jumping",
                "\007\003+\007\004    LEVEL 2", "~", "power up", "\007\022\007\001+\007\002    LEVEL 3", "~", "ion macabre",
                "\007\001+\007\002    LEVEL 4", "~", "set, serve", "\007\031+\007\001", "~", "going down", "\007\004+\007\001", "~", "!"
            },
            {
                "spin kick", "\007\023\007\023+\007\002", "~", "homing orbs", "\007\031+\007\003", "~", "low beam", "\007\030+\007\003", "~",
                "high beam", "\007\030+\007\004", "~", "crazy kicks", "\007\031+\007\002", "~", "death stab", "\007\031+\007\004", "~", "uppercut",
                "\007\023\007\023+\007\003", "~", "gut buster uppercut", "\007\023\007\023+\007\004", "~", "crouch dash", "\007\030+\007\001", "~",
                "crouch evade", "\007\031+\007\001", "~", "air beam 1", "while jumping", "\007\030+\007\003 or \007\004", "~", "air beam 2",
                "while jumping", "\007\031+\007\003 or \007\004", "~", "search light", "\007\003+\007\004    LEVEL 1", "~", "hyper beam",
                "\007\023\007\003+\007\004    LEVEL 2", "~", "hyper ground pound", "\007\001+\007\002    LEVEL 3", "~", "celestial death",
                "\007\022\007\003+\007\004    LEVEL 4", "~", "you're next", "\007\004+\007\001", "~", "!"
            },
            {
                "two scoops", "\007\021,\007\004", "~", "blunder run", "\007\023\007\023+\007\002", "~", "belly bump", "\007\023\007\023+\007\004",
                "~", "sit down slam", "\007\031+\007\003", "~", "aftershock", "\007\022,\007\023+\007\001", "~", "tremor",
                "\007\022,\007\023+\007\002", "~", "cranium crash", "\007\022,\007\023+\007\004", "~", "belly flop", "\007\003+\007\004   LEVEL 1",
                "~", "g-force", "\007\023+\007\003+\007\004   LEVEL 2", "~", "seismic stomps", "\007\001+\007\002   LEVEL 3", "~", "bottoms up",
                "\007\021+\007\001+\007\002   LEVEL 4", "~", "teeter-totter", "\007\021+\007\007", "~", "truffle shuffle", "\007\004+\007\001",
                "~", "!"
            },
            {
                "flame shot", "\007\022+\007\003", "~", "fire brand", "\007\023\007\023+\007\003", "~", "flame thrower", "\007\030+\007\003", "~",
                "air flame thrower", "\007\030+\007\004", "~", "ground flame thrower", "\007\030+\007\001", "~", "heat discharge right",
                "\007\031+\007\003", "~", "heat discharge left", "\007\031+\007\004", "~", "skull shot", "\007\022\007\022+\007\004", "~",
                "fire skewer", "\007\022\007\022+\007\003", "~", "air flame shot", "while jumping", "\007\031+\007\003 or \007\004", "~",
                "forward flame tumble", "while jumping", "\007\030+\007\003", "~", "upward flame tumble", "while jumping", "\007\030+\007\004",
                "~", "downward flame tumble", "while jumping", "\007\030+\007\001", "~", "explosive flame tumble", "while jumping",
                "\007\030+\007\002", "~", "firestorm ", "\007\022+\007\003+\007\004    LEVEL 1", "~", "incinerator",
                "\007\003+\007\004    LEVEL 2", "~", "heat wave", "\007\023+\007\003+\007\004    LEVEL 2", "~", "spontaneous combustion",
                "\007\001+\007\002    LEVEL 3", "~", "ignition factor", "while jumping", "\007\003+\007\004    LEVEL 3", "~", "incendiary effect",
                "\007\021+\007\003+\007\004    LEVEL 4", "~", "sneer", "\007\004+\007\001", "~", "!"
            }
        },
        { 0, 0 },
        0
    },
    {
        {
            { 0.0f, -10.0f, 0, 0 },
            { 0.0f, 32.0f, 0, 0 },
            { 0.0f, -3.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 0.85f, 0.85f, 0, 0 },
            { 1.0f, 1.0f, 0, 0 },
            { 32, 33, 82, 81, 116, 34 },
            {
                { 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        {
            { 0.0f, -20.0f, 0, 0 },
            { 0.0f, 23.0f, 0, 0 },
            { 0.0f, -2.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 0.85f, 0.85f, 0, 0 },
            { 1.1f, 1.2f, 0, 0 },
            { 108, 111, 114, 83, 67, 68, 115 },
            {
                { 3, { 71, 109, 110 }, 0 },
                { 4, { 71, 106, 112, 113 }, 0 },
                { 2, { 71, 70 }, 0 },
                { 12, { 71, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94 }, 0 },
                { 13, { 71, 73, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105 }, 0 },
                { 5, { 71, 106, 107, 124, 75 }, 0 },
                { 2, { 71, 70 }, 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        {
            { 0.0f, -65.0f, 0, 0 },
            { 0.0f, 35.0f, 0, 0 },
            { 0.0f, -4.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 0.86f, 1.2f, 0, 0 },
            { 0.9f, 1.6f, 0, 0 },
            { 118, 117, 119, 120 },
            {
                { 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        {
            { 0.0f, -50.0f, 0, 0 },
            { 0.0f, 35.0f, 0, 0 },
            { 0.0f, -4.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 0.86f, 1.2f, 0, 0 },
            { 0.9f, 1.6f, 0, 0 },
            { 121, 122, 123 },
            {
                { 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        {
            { 0.0f, -123.0f, 0, 0 },
            { 0.0f, 25.0f, 0, 0 },
            { 0.0f, -2.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 1.0f, 1.2f, 0, 0 },
            { 1.1f, 1.4f, 0, 0 },
            { 0 },
            {
                { 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        {
            { 0.0f, -120.0f, 0, 0 },
            { 0.0f, 30.0f, 0, 0 },
            { 0.0f, -2.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 0.8f, 1.2f, 0, 0 },
            { 0.85f, 1.4f, 0, 0 },
            { 0 },
            {
                { 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        {
            { 0.0f, -10.0f, 0, 0 },
            { 0.0f, 32.0f, 0, 0 },
            { 0.0f, -2.0f, 0, 0 },
            { 64.0f, 64.0f, 64.0f, 0 },
            { 255.0f, 255.0f, 0, 0 },
            { 1.0f, 1.1f, 0, 0 },
            { 1.0f, 1.3f, 0, 0 },
            { 130, 129 },
            {
                { 0 }
            },
            0, 0,
            { 0 },
            {
                { 0 }
            }
        },
        IGM_PRACTICE_MENU_MAIN, 0, 0, 0, 0, 0, IGM_LAST_PL_REC_NULL
    },
    0, 0, 0, 0, 0, 0, 0, 0,
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    {
        { 0 },
        { 0 }
    },
    {
        { 0 },
        { 0 }
    },
    0.0f, 0.0f, 0.0f, IGM_EXIT_ASAP_NULL, 0,
    { 0 }
};
WS_MOVE g_WS_Move = {
    600.0f, { 0.0f, 2.0f }, { 0.0f }, -1000.0f, 0.0f, 25.0f, 20, 5, { 1500.0f },
    {
        { 64, 64 },
        { 32, 32, 64 }
    },
    {
        { WS_RIGHT, -60.0f, 0.9f, 80, 0 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_LEFT, 30.0f, 0.9f, 20, 60 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_CENTER, 0.0f, 1.5f, 50, 3 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_LEFT, 30.0f, 0.9f, 100, 0 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_LEFT, 30.0f, 0.9f, 20, 80 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_CENTER, 20.0f, 0.9f, 50, 0 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_CENTER, 0.0f, 1.0f, 50, 0 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_CENTER, 0.0f, 0.75f, 200, 0 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 },
        { WS_CENTER, 0.0f, 0.9f, 50, 0 },
        { (enWS_SIDE) -1, 0.0f, 0.0f, 0, 0 }
    },
    { WS_RIGHT, -60.0f, 0.9f, 100, 0 }
};
_WORD_SLIDE g_Word_Slide[5];

/*
================
Load_General_Presentation

Loads the models of the words that every match needs, and those of the menu that stops a match, with their textures
================
*/
void Load_General_Presentation()
{
    int ii;
    int iIndex;                 // our name

    LoadObjectTexture(g_PM_Lookup[0].iTex_Id, P2N_FILE, USER1_MEM, VRAM5_MEM, (ASYNC_FLAGS) 0);

    for (ii = 0; ii < LAST_GENERAL_PRES_MESH - FIRST_GENERAL_PRES_MESH; ii++)
    {
        if (g_PM_Lookup[ii].iTex_Id != -1)
        {
            LoadObjectModel(g_PM_Lookup[ii].iModel_Id, (MASTER_ENUM) (ii + FIRST_GENERAL_PRES_MESH), -1, USER1_MEM, VRAM5_MEM, 0);
        }
    }

    for (ii = 0; ii < LAST_MISC_PRES_MESH - FIRST_MISC_PRES_MESH; ii++)
    {
        iIndex = ii + FIRST_MISC_PRES_MESH - FIRST_PRES_MESH;

        if (g_PM_Lookup[iIndex].iTex_Id != -1)
        {
            // BUG: iIndex is a line of the table and not a mesh, so this is always true, and the two textures that the control boxes share with other
            // parts are loaded twice
            if (iIndex != CONTROLBOX01_PRES_MESH && iIndex != CONTROLBOX02_PRES_MESH)
            {
                LoadObjectTexture(g_PM_Lookup[iIndex].iTex_Id, P2N_FILE, USER1_MEM, VRAM5_MEM, (ASYNC_FLAGS) 0);
            }

            LoadObjectModel(g_PM_Lookup[iIndex].iModel_Id, (MASTER_ENUM) (ii + FIRST_MISC_PRES_MESH), -1, USER1_MEM, VRAM5_MEM, 0);
        }
    }
}

/*
================
Load_Character_Presentation

Loads the two models of the name of the player's character into the player's own memory
================
*/
void Load_Character_Presentation(int iPlayer)
{
    int iType;
    int iModel_Id;
    int iIndex;

    iType = G_Objects[iPlayer + 1].character_type;
    iModel_Id = g_Char_Pres_Lookup[iType].iModel_Id;
    iIndex = iModel_Id - FIRST_PRES_MESH;

    if (g_PM_Lookup[iIndex].iTex_Id != -1)
    {
        if (iPlayer == 0)
        {
            LoadObjectModel(g_PM_Lookup[iIndex].iModel_Id, (MASTER_ENUM) iModel_Id, -1, USER2_MEM, VRAM2_MEM, 0);
            LoadObjectModel(g_PM_Lookup[iIndex + 1].iModel_Id, (MASTER_ENUM) (iModel_Id + 1), -1, USER2_MEM, VRAM2_MEM, 0);
        }
        else
        {
            LoadObjectModel(g_PM_Lookup[iIndex].iModel_Id, (MASTER_ENUM) iModel_Id, -1, USER3_MEM, VRAM3_MEM, 0);
            LoadObjectModel(g_PM_Lookup[iIndex + 1].iModel_Id, (MASTER_ENUM) (iModel_Id + 1), -1, USER3_MEM, VRAM3_MEM, 0);
        }
    }
}

/*
================
func_0016FAD0

Lets go of the two models that Load_Character_Presentation has loaded for the player
================
*/
void func_0016FAD0(int player)
{
    int iType;                  // our name
    int iModel_Id;              // our name
    int iIndex;                 // our name

    iType = G_Objects[player + 1].character_type;
    iModel_Id = g_Char_Pres_Lookup[iType].iModel_Id;
    iIndex = iModel_Id - FIRST_PRES_MESH;

    if (g_PM_Lookup[iIndex].iTex_Id != -1)
    {
        func_001B1670((MASTER_ENUM) iModel_Id);
    }

    iModel_Id++;
    if (g_PM_Lookup[iIndex + 1].iTex_Id != -1)
    {
        func_001B1670((MASTER_ENUM) iModel_Id);
    }
}

/*
================
Init_Presentation

Prepares the menu that stops a match, and the words that slide through the picture
================
*/
void Init_Presentation()
{
    Init_Continue();
    Init_Word_Slide();
}

/*
================
Update_Presentation

Works both for one frame
================
*/
void Update_Presentation()
{
    Update_Continue();
    Update_Word_Slide();
}

/*
================
Init_Word_Slide

Makes the objects of the words, two for each of the five that can be there at a time, all hidden
================
*/
void Init_Word_Slide()
{
    int ii;
    int jj;

    for (ii = 0; ii < 5; ii++)
    {
        for (jj = 0; jj < 2; jj++)
        {
            g_Word_Slide[ii].pGSObject[jj] = GetAvailableObject();
            g_Word_Slide[ii].pGSObject[jj]->hidden_f = 1;
            g_Word_Slide[ii].iModel_Id[jj] = UNASSIGNED_HANDLE;
        }
    }
}

/*
================
Start_Word_Slide

Lets a word come in from the left or from the right, or appear in the middle, where the screen flashes with it unless it is "Game over". iModel_Id
is its front model, the one behind it follows. While five words are there nothing happens
================
*/
void Start_Word_Slide(MASTER_ENUM iModel_Id, enWS_SIDE iDir, float fHeight, float fScale, int iFade_Delay, int iStart_Delay)
{
    int ii;
    int iSlot;

    iSlot = 0;

    for (ii = 0; ii < 5; ii++)
    {
        if (g_Word_Slide[ii].iModel_Id[0] == UNASSIGNED_HANDLE)
        {
            iSlot = ii;
            break;
        }
    }

    if (ii >= 5)
    {
        return;
    }

    g_Word_Slide[iSlot].iModel_Id[0] = iModel_Id;
    g_Word_Slide[iSlot].iModel_Id[1] = (MASTER_ENUM) (iModel_Id + 1);
    g_Word_Slide[iSlot].iDirection = iDir;
    g_Word_Slide[iSlot].iFade_Delay = iFade_Delay;
    g_Word_Slide[iSlot].iStart_Delay = iStart_Delay;
    g_Word_Slide[iSlot].fHeight = fHeight;
    g_Word_Slide[iSlot].fScale = fScale;
    g_Word_Slide[iSlot].iState = 1;

    if (g_Word_Slide[iSlot].iDirection == WS_LEFT)
    {
        g_Word_Slide[iSlot].fXStart = -g_WS_Move.fXStart;
        g_Word_Slide[iSlot].fXVel = -g_WS_Move.fXVel;
        g_Word_Slide[iSlot].fXEnd[0] = -g_WS_Move.fXEnd[0];
        g_Word_Slide[iSlot].fXEnd[1] = -g_WS_Move.fXEnd[1];
    }
    else if (g_Word_Slide[iSlot].iDirection == WS_RIGHT)
    {
        g_Word_Slide[iSlot].fXStart = g_WS_Move.fXStart;
        g_Word_Slide[iSlot].fXVel = g_WS_Move.fXVel;
        g_Word_Slide[iSlot].fXEnd[0] = g_WS_Move.fXEnd[0];
        g_Word_Slide[iSlot].fXEnd[1] = g_WS_Move.fXEnd[1];
    }
    else if (g_Word_Slide[iSlot].iDirection == WS_CENTER)
    {
        g_Word_Slide[iSlot].fXStart = g_WS_Move.fXEnd[1];
        g_Word_Slide[iSlot].fXVel = 0.0f;
        g_Word_Slide[iSlot].fXEnd[0] = g_WS_Move.fXEnd[1];
        g_Word_Slide[iSlot].fXEnd[1] = g_WS_Move.fXEnd[1];

        if (iModel_Id != GAMEOV01_PRES_MESH)
        {
            Start_Screen_Flash(40, 0, 128, 128, 128);
        }
    }
}

/*
================
Update_Word_Slide

Moves the words like "Ready" on. After its delay a word appears (1), slides in with the second model behind it until it is in its place (2), stands
still for a while (3), and slides out or fades away (4)
================
*/
void Update_Word_Slide()
{
    int ii;
    int jj;
    GS_Object_Type *pGSObject;

    for (ii = 0; ii < 5; ii++)
    {
        if (g_Word_Slide[ii].iModel_Id[0] != UNASSIGNED_HANDLE && g_Word_Slide[ii].iModel_Id[1] != UNASSIGNED_HANDLE)
        {
            switch (g_Word_Slide[ii].iState)
            {
            case 0:
                break;

            case 1:
                g_Word_Slide[ii].iStart_Delay--;
                if (g_Word_Slide[ii].iStart_Delay <= 0)
                {
                    for (jj = 0; jj < 2; jj++)
                    {
                        pGSObject = g_Word_Slide[ii].pGSObject[jj];

                        tgtAssociateObjectModel((tgt_Object_Type *) pGSObject, pGSObject->object_number, g_Word_Slide[ii].iModel_Id[jj]);
                        pGSObject->nTex = tgtGetTextureHandle(g_PM_Lookup[g_Word_Slide[ii].iModel_Id[jj] - FIRST_PRES_MESH].iTex_Id);

                        pGSObject->face_camera_f = 1;
                        pGSObject->sort_adjust = 1;
                        pGSObject->xr = g_WS_Move.fXRot;
                        pGSObject->xs = g_Word_Slide[ii].fScale;
                        pGSObject->ys = g_Word_Slide[ii].fScale;
                        pGSObject->zs = g_Word_Slide[ii].fScale;
                        pGSObject->alpha = 128;
                        pGSObject->red = g_WS_Move.iColor[jj][0];
                        pGSObject->green = g_WS_Move.iColor[jj][1];
                        pGSObject->blue = g_WS_Move.iColor[jj][2];
                        pGSObject->hidden_f = 0;

                        g_Word_Slide[ii].fXCur_Pos[jj] = g_Word_Slide[ii].fXStart;
                    }

                    Position_Word_Slide(&g_Word_Slide[ii]);

                    g_Word_Slide[ii].iPause_Count = 0;
                    g_Word_Slide[ii].iState = 2;
                }
                break;

            case 2:
                for (jj = 0; jj < 2; jj++)
                {
                    g_Word_Slide[ii].fXCur_Pos[jj] += g_Word_Slide[ii].fXVel;

                    if ((g_Word_Slide[ii].fXCur_Pos[jj] >= g_Word_Slide[ii].fXEnd[jj] && g_Word_Slide[ii].iDirection == WS_RIGHT)
                            || (g_Word_Slide[ii].fXCur_Pos[jj] <= g_Word_Slide[ii].fXEnd[jj] && g_Word_Slide[ii].iDirection == WS_LEFT)
                            || g_Word_Slide[ii].iDirection == WS_CENTER)
                    {
                        g_Word_Slide[ii].fXCur_Pos[jj] = g_Word_Slide[ii].fXEnd[jj];
                        g_Word_Slide[ii].iState = 3;

                        Start_Sprite_Flash(g_Word_Slide[ii].pGSObject[0], FL_128);
                        Start_Sprite_Flash(g_Word_Slide[ii].pGSObject[1], FL_128);
                    }
                }

                Position_Word_Slide(&g_Word_Slide[ii]);
                break;

            case 3:
                g_Word_Slide[ii].iPause_Count++;
                if (g_Word_Slide[ii].iPause_Count >= g_WS_Move.iPause)
                {
                    g_Word_Slide[ii].iState = 4;
                    g_Word_Slide[ii].iPause_Count = 0;
                }

                Position_Word_Slide(&g_Word_Slide[ii]);
                break;

            case 4:
                g_Word_Slide[ii].fXCur_Pos[0] += g_Word_Slide[ii].fXVel;

                if ((g_Word_Slide[ii].fXCur_Pos[0] >= g_Word_Slide[ii].fXEnd[0] && g_Word_Slide[ii].iDirection == WS_RIGHT)
                        || (g_Word_Slide[ii].fXCur_Pos[0] <= g_Word_Slide[ii].fXEnd[0] && g_Word_Slide[ii].iDirection == WS_LEFT))
                {
                    g_Word_Slide[ii].fXCur_Pos[0] = g_Word_Slide[ii].fXEnd[0];
                }

                g_Word_Slide[ii].iFade_Delay--;
                if (g_Word_Slide[ii].iFade_Delay <= 0)
                {
                    g_Word_Slide[ii].iFade_Delay = 0;

                    g_Word_Slide[ii].pGSObject[0]->alpha -= g_WS_Move.iFade;
                    g_Word_Slide[ii].pGSObject[1]->alpha -= g_WS_Move.iFade;

                    if (g_Word_Slide[ii].pGSObject[1]->alpha <= 0)
                    {
                        g_Word_Slide[ii].pGSObject[0]->alpha = 1;
                        g_Word_Slide[ii].pGSObject[1]->alpha = 1;

                        g_Word_Slide[ii].pGSObject[0]->hidden_f = 1;
                        g_Word_Slide[ii].pGSObject[1]->hidden_f = 1;
                        g_Word_Slide[ii].iModel_Id[0] = UNASSIGNED_HANDLE;
                        g_Word_Slide[ii].iModel_Id[1] = UNASSIGNED_HANDLE;
                        g_Word_Slide[ii].iState = 0;
                    }
                }

                Position_Word_Slide(&g_Word_Slide[ii]);
                break;
            }
        }
    }
}

/*
================
Position_Word_Slide

Puts both models of a word where they are at the moment, as the camera sees it
================
*/
void Position_Word_Slide(WORD_SLIDE *pSlide)
{
    int ii;
    pxVec4f vecInput;
    pxVec4f vecOutput;

    for (ii = 0; ii < 2; ii++)
    {
        vecInput[0] = pSlide->fXCur_Pos[ii];
        vecInput[1] = g_WS_Move.fYObj_Offset[ii] + pSlide->fHeight;
        vecInput[2] = g_WS_Move.fZCam_Offset + g_WS_Move.fZObj_Offset[ii];
        vecInput[3] = 1.0f;

        tgtMake_Vector_Relative_Camera(vecOutput, vecInput);

        pSlide->pGSObject[ii]->x = vecOutput[0];
        pSlide->pGSObject[ii]->y = vecOutput[1];
        pSlide->pGSObject[ii]->z = vecOutput[2];
    }
}

/*
================
Clear_Word_Slides

Takes all words away
================
*/
void Clear_Word_Slides()
{
    int ii;

    for (ii = 0; ii < 5; ii++)
    {
        g_Word_Slide[ii].pGSObject[0]->alpha = 1;
        g_Word_Slide[ii].pGSObject[1]->alpha = 1;
        g_Word_Slide[ii].pGSObject[0]->hidden_f = 1;
        g_Word_Slide[ii].pGSObject[1]->hidden_f = 1;
        g_Word_Slide[ii].iModel_Id[0] = UNASSIGNED_HANDLE;
        g_Word_Slide[ii].iModel_Id[1] = UNASSIGNED_HANDLE;
        g_Word_Slide[ii].iState = 0;
    }
}

/*
================
Init_Continue

Makes the objects of the menu that stops a match, all hidden: its parts, the number that counts down, and the dark sprites behind the menu and the
list of moves. Moves the menu's base height down in PAL mode
================
*/
void Init_Continue()
{
    int ii;
    GS_Object_Type *pGSObject;

    if (G_Pal_Flag)
    {
        g_Con.vecBase_Pos[1] = -15.0f;
    }

    for (ii = 0; ii < 17; ii++)
    {
        g_Con.pPart[ii].pGSObject = GetAvailableObject();

        tgtAssociateObjectModel((tgt_Object_Type *) g_Con.pPart[ii].pGSObject, g_Con.pPart[ii].pGSObject->object_number, g_Con.pPart[ii].Model_Id);
        g_Con.pPart[ii].pGSObject->nTex = tgtGetTextureHandle(g_PM_Lookup[g_Con.pPart[ii].Model_Id - FIRST_PRES_MESH].iTex_Id);

        g_Con.pPart[ii].pGSObject->face_camera_f = 1;
        g_Con.pPart[ii].pGSObject->hidden_f = 1;
        g_Con.pPart[ii].pGSObject->sort_adjust = 1;
    }

    g_Con.pGSObject[0] = GetAvailableObject();
    pGSObject = g_Con.pGSObject[0];

    AssignPanelSprite(pGSObject, 1, 71, TIMER_BACKGROUND_SPRITE);
    pGSObject->flags = 0x830;
    pGSObject->sort_adjust = 7;
    pGSObject->hidden_f = 1;

    // BUG: the array has four elements, so pGSObject[4] is stored behind its end. Nothing uses it
    for (ii = 1; ii < 5; ii++)
    {
        g_Con.pGSObject[ii] = GetAvailableObject();
        pGSObject = g_Con.pGSObject[ii];

        AssignPanelSprite(pGSObject, 0, 41, TIMER_BACKGROUND_SPRITE);
        pGSObject->flags = 0x830;
        pGSObject->sort_adjust = 6;
        pGSObject->hidden_f = 1;
    }
}

/*
================
Update_Continue

Works the menu that stops a match for one frame, step by step (IGM_STATE_...): its parts fly in, the seconds count down unless it is a pause, a
choice opens a second page or closes the menu, and the parts fly out again. Returns 0 once the menu is closed
================
*/
int Update_Continue()
{
    int ii;
    int jj;

    switch (g_Con.iState)
    {
    case IGM_STATE_CLOSED:
        Hide_Unhide_Continue_Parts(CON_HIDDEN);
        return 0;

    case IGM_STATE_START:
        Hide_Unhide_Continue_Parts(CON_HIDDEN);

        if (Story_Continue.iType == IGM_TYPE_PAUSE)
        {
            g_Con.iIntro_Time = g_Con.iPause_Intro_Time;
        }
        else
        {
            g_Con.iIntro_Time = g_Con.iCon_Rem_Intro_Time;
        }

        for (ii = 0; ii < 17; ii++)
        {
            g_Con.pPart[ii].vecCurrent_Pos[0] = g_Con.pPart[ii].vecStart_Pos[0];
            g_Con.pPart[ii].vecCurrent_Pos[1] = g_Con.pPart[ii].vecStart_Pos[1];

            g_Con.pPart[ii].vecAdjust_Pos[0] = g_Con.pPart[ii].vecStart_Pos[0] / g_Con.iIntro_Time;
            g_Con.pPart[ii].vecAdjust_Pos[1] = g_Con.pPart[ii].vecStart_Pos[1] / g_Con.iIntro_Time;
        }

        g_Con.vecBackground_Current_Scale[0] = g_Con.vecBackground_Scale[0];
        g_Con.vecBackground_Current_Scale[1] = g_Con.vecBackground_Scale[1];
        g_Con.vecBackground_Current_Scale[2] = g_Con.vecBackground_Scale[2];
        g_Con.vecNumber_Current_Scale[1] = g_Con.vecNum_Scale[1];
        g_Con.fTop_Panel_Current_Scale = g_Con.pPart[16].fScale;

        g_Con.vecBackground_Scale_Adj[0] = g_Con.vecBackground_Scale[0] / g_Con.iIntro_Time;
        g_Con.vecBackground_Scale_Adj[1] = g_Con.vecBackground_Scale[1] / g_Con.iIntro_Time;
        g_Con.vecBackground_Scale_Adj[2] = g_Con.vecBackground_Scale[2] / g_Con.iIntro_Time;
        g_Con.fTop_Panel_Scale_Adj = g_Con.pPart[16].fScale / g_Con.iIntro_Time;

        if (Story_Continue.iType == IGM_TYPE_PAUSE)
        {
            g_Con.vecCurrent_Pause_Offset[0] = g_Con.vecPause_Offset[0];
            g_Con.vecCurrent_Pause_Offset[1] = g_Con.vecPause_Offset[1];
            g_Con.vecCurrent_Pause_Offset[2] = g_Con.vecPause_Offset[2];
            g_Con.vecCurrent_Pause_Offset[3] = g_Con.vecPause_Offset[3];

            g_Con.vecCurrent_Sprite_Pause_Offset[0] = 0.0f;
            g_Con.vecCurrent_Sprite_Pause_Offset[1] = g_Con.vecSprite_Pause_Offset[1];
            g_Con.vecCurrent_Sprite_Pause_Offset[2] = g_Con.vecSprite_Pause_Offset[2];
        }
        else
        {
            g_Con.vecCurrent_Pause_Offset[0] = 0.0f;
            g_Con.vecCurrent_Pause_Offset[1] = 0.0f;
            g_Con.vecCurrent_Pause_Offset[2] = 0.0f;

            g_Con.vecCurrent_Sprite_Pause_Offset[0] = 0.0f;
            g_Con.vecCurrent_Sprite_Pause_Offset[1] = 0.0f;
            g_Con.vecCurrent_Sprite_Pause_Offset[2] = 0.0f;
        }

        g_Con.fPause_Menu_Moves_Font_Slide_Offset = 0.0f;
        g_Con.iChoice_Confirmed = 0;
        g_Con.iPause_Option_Selected = 0;
        g_Con.iPause_Confirm_Option_Selected = 0;
        g_Con.iIntro_Count = g_Con.iIntro_Time;
        g_Con.iContinue_Count = g_Con.iContinue_Time;
        g_Con.iFinal_Count = g_Con.iFinal_Time;
        g_Con.iState = IGM_STATE_SLIDE_IN;
        g_Con.iNum_State = 0;
        break;

    case IGM_STATE_SLIDE_IN:
        g_Con.iIntro_Count--;
        if (g_Con.iIntro_Count < 0)
        {
            for (ii = 0; ii < 17; ii++)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] = 0.0f;
                g_Con.pPart[ii].vecCurrent_Pos[1] = 0.0f;
            }

            g_Con.vecBackground_Current_Scale[0] = 0.0f;
            g_Con.vecBackground_Current_Scale[1] = 0.0f;
            g_Con.vecBackground_Current_Scale[2] = 0.0f;
            g_Con.fTop_Panel_Current_Scale = 0.0f;

            g_Con.iState = IGM_STATE_OPEN;
        }
        else
        {
            for (ii = 0; ii < 17; ii++)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] -= g_Con.pPart[ii].vecAdjust_Pos[0];
                g_Con.pPart[ii].vecCurrent_Pos[1] -= g_Con.pPart[ii].vecAdjust_Pos[1];
            }

            g_Con.vecBackground_Current_Scale[0] -= g_Con.vecBackground_Scale_Adj[0];
            g_Con.vecBackground_Current_Scale[1] -= g_Con.vecBackground_Scale_Adj[1];
            g_Con.vecBackground_Current_Scale[2] -= g_Con.vecBackground_Scale_Adj[2];
            g_Con.fTop_Panel_Current_Scale -= g_Con.fTop_Panel_Scale_Adj;
        }

        Hide_Unhide_Continue_Parts(CON_UNHIDDEN);
        Update_Continue_Default();
        g_Con.pGSObject[0]->hidden_f = CON_HIDDEN;
        break;

    case IGM_STATE_OPEN:
        if (Story_Continue.iType != IGM_TYPE_PAUSE)
        {
            // The number shrinks (0), and the next one grows (1)
            switch (g_Con.iNum_State)
            {
            case 0:
                g_Con.vecNumber_Current_Scale[1] -= g_Con.vecNumber_Scale_Adj[1];
                if (g_Con.vecNumber_Current_Scale[1] < 0.0f)
                {
                    g_Con.vecNumber_Current_Scale[1] = 0.0f;
                    g_Con.iNum_State = 1;

                    if (g_Con.iContinue_Count - 1 < 0)
                    {
                        g_Con.iContinue_Count = 0;
                        g_Con.iState = IGM_STATE_TIME_OVER;
                    }
                }
                break;

            case 1:
                g_Con.vecNumber_Current_Scale[1] += g_Con.vecNumber_Scale_Adj[1];
                if (g_Con.vecNumber_Current_Scale[1] >= g_Con.vecNum_Scale[1])
                {
                    g_Con.vecNumber_Current_Scale[1] = g_Con.vecNum_Scale[1];
                    g_Con.iNum_State = 0;
                    g_Con.iContinue_Count--;
                }
                break;
            }
        }

        ReAssignPanelSprite(g_Con.pGSObject[0], g_Con.iContinue_Count + 71);
        Hide_Unhide_Continue_Parts(CON_UNHIDDEN);
        Update_Continue_Default();

        // A choice that opens the second page
        if (g_Con.iChoice_Confirmed == 1
                && ((g_Con.iPause_Option_Selected == 1 && g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_NULL)
                    || ((g_Con.Practice.Main_Menu.iIndex == 1 || g_Con.Practice.Main_Menu.iIndex == 2 || g_Con.Practice.Main_Menu.iIndex == 3
                            || g_Con.Practice.Main_Menu.iIndex == 4)
                        && g_Con.Practice.iMenu_Index != IGM_PRACTICE_MENU_NULL)))
        {
            for (ii = 0; ii < 17; ii++)
            {
                if (g_sInGameMenuInfo.iActivePad == 0)
                {
                    g_Con.pPart[ii].vecAdjust_Pos[0] = g_Con.vecPause_Offset_Move_List[0] / g_Con.iPause_Move_List_Intro_Time;
                }
                else
                {
                    g_Con.pPart[ii].vecAdjust_Pos[0] = -(g_Con.vecPause_Offset_Move_List[0] / g_Con.iPause_Move_List_Intro_Time);
                }

                if (ii >= 12 && ii <= 15)
                {
                    g_Con.pPart[ii].vecAdjust_Pos[1] = -(g_Con.vecPause_Offset_Move_List[1] / g_Con.iPause_Move_List_Intro_Time);
                    g_Con.pPart[ii].vecCurrent_Pos[1] = g_Con.vecPause_Offset_Move_List[1];
                }
            }

            g_Con.vecSprite_Pause_Offset_Adj[0] = g_Con.vecSprite_Pause_Offset[0] / g_Con.iPause_Move_List_Intro_Time;

            for (ii = 0; ii < 2; ii++)
            {
                g_Con.vecCurrent_Move_List_Background[ii][0] = g_Con.vecStart_Move_List_Background[ii][0];
                g_Con.vecCurrent_Move_List_Background[ii][1] = g_Con.vecStart_Move_List_Background[ii][1];
                g_Con.vecMove_List_Background_Adj[ii][1] = (g_Con.vecEnd_Move_List_Background[ii][1] - g_Con.vecStart_Move_List_Background[ii][1])
                        / g_Con.iPause_Move_List_Intro_Time;
            }

            g_Con.iIntro_Count = g_Con.iPause_Move_List_Intro_Time;
            Set_Moves_List();
            g_Con.iState = IGM_STATE_SUB_SLIDE_IN;

            if (g_Con.Practice.iMenu_Index != IGM_PRACTICE_MENU_NULL)
            {
                switch (g_Con.Practice.Main_Menu.iIndex)
                {
                case 1:
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_MOVES;
                    break;

                case 2:
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_OPTIONS;

                    for (jj = 0; jj < 20; jj++)
                    {
                        g_Con.Practice.Options_Menu.pBackup_List_Hor_Id[jj].iIndex = g_Con.Practice.Options_Menu.pList_Hor_Id[jj].iIndex;
                    }
                    break;

                case 3:
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_TOGGLE_MAIN;
                    break;

                case 4:
                    g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_RECORD;
                    g_Con.iNo_Choice_Count = 0;
                    break;
                }
            }
        }

        // To end the match has to be confirmed
        if (g_Con.iChoice_Confirmed == 1
                && ((g_Con.iPause_Option_Selected == 2 && g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_NULL)
                    || (g_Con.Practice.Main_Menu.iIndex == 5 && g_Con.Practice.iMenu_Index != IGM_PRACTICE_MENU_NULL)))
        {
            if (Story_Continue.iConfirm_f == 1)
            {
                if (g_Con.iPause_Confirm_Option_Selected == 1)
                {
                    g_Con.iState = IGM_STATE_CLOSE;
                }
                else
                {
                    Story_Continue.iConfirm_f = 0;
                    g_Con.iPause_Confirm_Option_Selected = 0;
                    g_Con.iChoice_Confirmed = 0;
                }
            }
            else
            {
                Story_Continue.iConfirm_f = 1;
                g_Con.iPause_Confirm_Option_Selected = 0;
                g_Con.iChoice_Confirmed = 0;
            }
        }
        else if (g_Con.iChoice_Confirmed == 2 && Story_Continue.iConfirm_f == 1)
        {
            Story_Continue.iConfirm_f = 0;
            g_Con.iPause_Confirm_Option_Selected = 0;
            g_Con.iChoice_Confirmed = 0;
        }
        else if (g_Con.iChoice_Confirmed && g_Con.iState == IGM_STATE_OPEN)
        {
            g_Con.iState = IGM_STATE_CLOSE;
        }
        break;

    case IGM_STATE_SUB_SLIDE_IN:
    {
        static int iFrame_f = 0;

        g_Con.iIntro_Count--;
        if (g_Con.iIntro_Count < 0)
        {
            for (ii = 0; ii < 17; ii++)
            {
                if (g_sInGameMenuInfo.iActivePad == 0)
                {
                    g_Con.pPart[ii].vecCurrent_Pos[0] = g_Con.vecPause_Offset_Move_List[0];
                }
                else
                {
                    g_Con.pPart[ii].vecCurrent_Pos[0] = -g_Con.vecPause_Offset_Move_List[0];
                }
                g_Con.pPart[ii].vecCurrent_Pos[1] = 0.0f;
            }

            for (ii = 0; ii < 2; ii++)
            {
                g_Con.vecCurrent_Move_List_Background[ii][1] = g_Con.vecEnd_Move_List_Background[ii][1];
            }

            if (g_sInGameMenuInfo.iActivePad == 0)
            {
                g_Con.vecCurrent_Sprite_Pause_Offset[0] = g_Con.vecSprite_Pause_Offset[0];
                g_Con.fPause_Menu_Moves_Font_Slide_Offset = g_Con.vecSprite_Pause_Offset[0] + 4.0f;
            }
            else
            {
                g_Con.vecCurrent_Sprite_Pause_Offset[0] = -g_Con.vecSprite_Pause_Offset[0];
                g_Con.fPause_Menu_Moves_Font_Slide_Offset = -(g_Con.vecSprite_Pause_Offset[0] + 4.0f);
            }

            g_Con.iState = IGM_STATE_SUB_OPEN;
        }
        else
        {
            for (ii = 0; ii < 17; ii++)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] += g_Con.pPart[ii].vecAdjust_Pos[0];
            }

            if (g_sInGameMenuInfo.iActivePad == 0)
            {
                g_Con.vecCurrent_Sprite_Pause_Offset[0] += g_Con.vecSprite_Pause_Offset_Adj[0];
                if (g_Con.iIntro_Count < g_Con.iPause_Move_List_Intro_Time - 1)
                {
                    g_Con.fPause_Menu_Moves_Font_Slide_Offset += g_Con.vecSprite_Pause_Offset_Adj[0];
                }
            }
            else
            {
                g_Con.vecCurrent_Sprite_Pause_Offset[0] -= g_Con.vecSprite_Pause_Offset_Adj[0];
                if (g_Con.iIntro_Count < g_Con.iPause_Move_List_Intro_Time - 1)
                {
                    g_Con.fPause_Menu_Moves_Font_Slide_Offset -= g_Con.vecSprite_Pause_Offset_Adj[0];
                }
            }

            g_Con.pPart[12].vecCurrent_Pos[1] += g_Con.pPart[12].vecAdjust_Pos[1];
            g_Con.pPart[13].vecCurrent_Pos[1] += g_Con.pPart[13].vecAdjust_Pos[1];
            g_Con.pPart[14].vecCurrent_Pos[1] += g_Con.pPart[14].vecAdjust_Pos[1];
            g_Con.pPart[15].vecCurrent_Pos[1] += g_Con.pPart[15].vecAdjust_Pos[1];

            for (ii = 0; ii < 2; ii++)
            {
                g_Con.vecCurrent_Move_List_Background[ii][1] += g_Con.vecMove_List_Background_Adj[ii][1];
            }
        }

        // Nothing is written in the very first frame
        if (iFrame_f)
        {
            if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_OPTIONS)
            {
                Do_Practice_Options();
            }
            else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_RECORD)
            {
                Do_Practice_Record();
            }
            else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_MAIN)
            {
                Do_Practice_Toggle_Main();
            }
            else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT)
            {
                Do_Practice_Toggle_Character();
            }
            else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA)
            {
                Do_Practice_Toggle_Arena();
            }
            else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM)
            {
                Do_Practice_Toggle_Confirm();
            }
            else
            {
                Do_Moves_List();
            }
        }

        iFrame_f = 1;
        Hide_Unhide_Continue_Parts(CON_UNHIDDEN);
        Update_Continue_Default();
        break;
    }

    case IGM_STATE_SUB_OPEN:
        if (g_Con.iChoice_Confirmed == 2)
        {
            g_Con.iIntro_Count = g_Con.iPause_Move_List_Intro_Time;
            g_Con.iState = IGM_STATE_SUB_SLIDE_OUT;
            g_Con.iChoice_Confirmed = 0;
        }

        if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_OPTIONS)
        {
            Do_Practice_Options();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_RECORD)
        {
            Do_Practice_Record();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_MAIN)
        {
            Do_Practice_Toggle_Main();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT)
        {
            Do_Practice_Toggle_Character();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA)
        {
            Do_Practice_Toggle_Arena();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM)
        {
            Do_Practice_Toggle_Confirm();
        }
        else
        {
            Do_Moves_List();
        }

        Hide_Unhide_Continue_Parts(CON_UNHIDDEN);
        Update_Continue_Default();
        break;

    case IGM_STATE_SUB_SLIDE_OUT:
        g_Con.iIntro_Count--;
        if (g_Con.iIntro_Count < 0)
        {
            for (ii = 0; ii < 17; ii++)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] = 0.0f;
                g_Con.pPart[ii].vecCurrent_Pos[1] = 0.0f;

                g_Con.pPart[ii].vecAdjust_Pos[0] = 0.0f;
            }

            for (ii = 0; ii < 2; ii++)
            {
                g_Con.vecCurrent_Move_List_Background[ii][1] = g_Con.vecStart_Move_List_Background[ii][1];
            }

            g_Con.vecCurrent_Sprite_Pause_Offset[0] = 0.0f;
            g_Con.fPause_Menu_Moves_Font_Slide_Offset = 0.0f;

            g_Con.iState = IGM_STATE_OPEN;

            if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_MOVES
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_OPTIONS
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_MAIN
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_RECORD
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM
                    || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM)
            {
                g_Con.Practice.iMenu_Index = IGM_PRACTICE_MENU_MAIN;
            }
        }
        else
        {
            g_Con.pPart[12].vecCurrent_Pos[1] -= g_Con.pPart[12].vecAdjust_Pos[1];
            g_Con.pPart[13].vecCurrent_Pos[1] -= g_Con.pPart[13].vecAdjust_Pos[1];
            g_Con.pPart[14].vecCurrent_Pos[1] -= g_Con.pPart[14].vecAdjust_Pos[1];
            g_Con.pPart[15].vecCurrent_Pos[1] -= g_Con.pPart[15].vecAdjust_Pos[1];

            for (ii = 0; ii < 2; ii++)
            {
                g_Con.vecCurrent_Move_List_Background[ii][1] -= g_Con.vecMove_List_Background_Adj[ii][1];
            }

            for (ii = 0; ii < 17; ii++)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] -= g_Con.pPart[ii].vecAdjust_Pos[0];
            }

            if (g_sInGameMenuInfo.iActivePad == 0)
            {
                g_Con.vecCurrent_Sprite_Pause_Offset[0] -= g_Con.vecSprite_Pause_Offset_Adj[0];
                if (g_Con.iIntro_Count < g_Con.iPause_Move_List_Intro_Time - 1)
                {
                    g_Con.fPause_Menu_Moves_Font_Slide_Offset -= g_Con.vecSprite_Pause_Offset_Adj[0];
                }
            }
            else
            {
                g_Con.vecCurrent_Sprite_Pause_Offset[0] += g_Con.vecSprite_Pause_Offset_Adj[0];
                if (g_Con.iIntro_Count < g_Con.iPause_Move_List_Intro_Time - 1)
                {
                    g_Con.fPause_Menu_Moves_Font_Slide_Offset += g_Con.vecSprite_Pause_Offset_Adj[0];
                }
            }
        }

        if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_OPTIONS)
        {
            Do_Practice_Options();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_RECORD)
        {
            Do_Practice_Record();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_MAIN)
        {
            Do_Practice_Toggle_Main();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT)
        {
            Do_Practice_Toggle_Character();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA)
        {
            Do_Practice_Toggle_Arena();
        }
        else if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM
                || g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM)
        {
            Do_Practice_Toggle_Confirm();
        }
        else
        {
            Do_Moves_List();
        }

        Hide_Unhide_Continue_Parts(CON_UNHIDDEN);
        Update_Continue_Default();
        break;

    case IGM_STATE_TIME_OVER:
        Update_Continue_Default();

        g_Con.iFinal_Count--;
        if (g_Con.iFinal_Count < 0)
        {
            g_Con.iState = IGM_STATE_CLOSE;
        }
        break;

    case IGM_STATE_CLOSE:
        Update_Continue_Default();

        g_Con.vecNumber_Current_Scale[1] += g_Con.vecNumber_Scale_Adj[1] * 3.0f;
        if (g_Con.vecNumber_Current_Scale[1] >= g_Con.vecNum_Scale[1])
        {
            g_Con.vecNumber_Current_Scale[1] = g_Con.vecNum_Scale[1];
            g_Con.iIntro_Count = g_Con.iIntro_Time;
            g_Con.iState = IGM_STATE_SLIDE_OUT;
        }
        break;

    case IGM_STATE_SLIDE_OUT:
        Update_Continue_Default();

        g_Con.iIntro_Count--;
        if (g_Con.iIntro_Count < 0)
        {
            Hide_Unhide_Continue_Parts(CON_HIDDEN);
            g_Con.iState = IGM_STATE_END;
        }
        else
        {
            for (ii = 0; ii < 17; ii++)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] += g_Con.pPart[ii].vecAdjust_Pos[0];
                g_Con.pPart[ii].vecCurrent_Pos[1] += g_Con.pPart[ii].vecAdjust_Pos[1];
            }

            g_Con.vecBackground_Current_Scale[0] += g_Con.vecBackground_Scale_Adj[0];
            g_Con.vecBackground_Current_Scale[1] += g_Con.vecBackground_Scale_Adj[1];
            g_Con.vecBackground_Current_Scale[2] += g_Con.vecBackground_Scale_Adj[2];
            g_Con.fTop_Panel_Current_Scale += g_Con.fTop_Panel_Scale_Adj;
        }

        g_Con.pGSObject[0]->hidden_f = CON_HIDDEN;
        break;

    case IGM_STATE_END:
        Hide_Unhide_Continue_Parts(CON_HIDDEN);
        g_Con.iState = IGM_STATE_CLOSED;
        break;
    }

    return 1;
}

/*
================
Update_Continue_Default

Puts everything of the menu where the current offsets and sizes want it, scaling its parts vertically in PAL mode. The four parts of the second
page stand on the side of the player who has the menu
================
*/
void Update_Continue_Default()
{
    int ii;
    pxVec4f vecInput;
    pxVec4f vecOutput;
    GS_Object_Type *pGSObject;

    for (ii = 0; ii < 17; ii++)
    {
        pGSObject = g_Con.pPart[ii].pGSObject;

        if (ii >= 12 && ii <= 15)
        {
            if (g_sInGameMenuInfo.iActivePad == 0)
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] = g_Con.vecPause_Offset_Move_List[0];
            }
            else
            {
                g_Con.pPart[ii].vecCurrent_Pos[0] = -g_Con.vecPause_Offset_Move_List[0];
            }
        }

        vecInput[0] = g_Con.vecBase_Pos[0] + g_Con.pPart[ii].vecEnd_Pos[0] + g_Con.pPart[ii].vecCurrent_Pos[0];
        vecInput[1] = g_Con.vecBase_Pos[1] + g_Con.pPart[ii].vecEnd_Pos[1] + g_Con.pPart[ii].vecCurrent_Pos[1] + g_Con.vecCurrent_Pause_Offset[1];
        vecInput[2] = g_Con.vecBase_Pos[2] + g_Con.pPart[ii].vecEnd_Pos[2];
        vecInput[3] = 1.0f;

        tgtMake_Vector_Relative_Camera(vecOutput, vecInput);

        pGSObject->x = vecOutput[0];
        pGSObject->y = vecOutput[1];
        pGSObject->z = vecOutput[2];

        pGSObject->xr = g_Con.pPart[ii].vecRot[0];
        pGSObject->yr = g_Con.pPart[ii].vecRot[1];
        pGSObject->zr = g_Con.pPart[ii].vecRot[2];

        pGSObject->xs = g_Con.pPart[ii].fScale;
        pGSObject->ys = g_Con.pPart[ii].fScale;
        pGSObject->zs = g_Con.pPart[ii].fScale;

        if (G_Pal_Flag)
        {
            pGSObject->ys *= 0.875f;
        }

        pGSObject->red = (short) g_Con.pPart[ii].vecColor[0];
        pGSObject->green = (short) g_Con.pPart[ii].vecColor[1];
        pGSObject->blue = (short) g_Con.pPart[ii].vecColor[2];
        pGSObject->alpha = (short) g_Con.pPart[ii].vecColor[3];
    }

    pGSObject = g_Con.pPart[16].pGSObject;
    pGSObject->xs = g_Con.pPart[16].fScale - g_Con.fTop_Panel_Current_Scale;
    pGSObject->ys = g_Con.pPart[16].fScale - g_Con.fTop_Panel_Current_Scale;
    pGSObject->zs = g_Con.pPart[16].fScale - g_Con.fTop_Panel_Current_Scale;

    if (G_Pal_Flag)
    {
        pGSObject->ys *= 0.875f;
    }

    pGSObject = g_Con.pGSObject[0];
    pGSObject->xs = g_Con.vecNum_Scale[0] - g_Con.vecNumber_Current_Scale[0];
    pGSObject->ys = g_Con.vecNum_Scale[1] - g_Con.vecNumber_Current_Scale[1];
    pGSObject->zs = g_Con.vecNum_Scale[2] - g_Con.vecNumber_Current_Scale[2];

    if (pGSObject->xs <= 0.0f)
    {
        pGSObject->xs = 0.001f;
    }
    if (pGSObject->ys <= 0.0f)
    {
        pGSObject->ys = 0.001f;
    }
    if (pGSObject->zs <= 0.0f)
    {
        pGSObject->zs = 0.001f;
    }

    pGSObject->red = (short) g_Con.vecNum_Color[0];
    pGSObject->green = (short) g_Con.vecNum_Color[1];
    pGSObject->blue = (short) g_Con.vecNum_Color[2];
    pGSObject->alpha = (short) g_Con.vecNum_Color[3];
    pGSObject->x_scn = g_Con.iSprite_Pos[0] + g_Con.vecNum_Pos[0];
    pGSObject->y_scn = g_Con.iSprite_Pos[1] + g_Con.vecNum_Pos[1];

    pGSObject = g_Con.pGSObject[1];
    pGSObject->xs = g_Con.vecBackground_Scale[0] - g_Con.vecBackground_Current_Scale[0];
    pGSObject->ys = g_Con.vecBackground_Scale[1] - g_Con.vecBackground_Current_Scale[1];
    pGSObject->zs = g_Con.vecBackground_Scale[2] - g_Con.vecBackground_Current_Scale[2];
    pGSObject->red = (short) g_Con.vecBackground_Color[0];
    pGSObject->green = (short) g_Con.vecBackground_Color[1];
    pGSObject->blue = (short) g_Con.vecBackground_Color[2];
    pGSObject->alpha = (short) g_Con.vecBackground_Color[3];
    pGSObject->x_scn = g_Con.iSprite_Pos[0] + g_Con.vecBackground_Pos[0] + g_Con.vecCurrent_Sprite_Pause_Offset[0];
    pGSObject->y_scn = g_Con.iSprite_Pos[1] + g_Con.vecBackground_Pos[1] + g_Con.vecCurrent_Sprite_Pause_Offset[1];

    for (ii = 0; ii < 2; ii++)
    {
        pGSObject = g_Con.pGSObject[ii + 2];
        pGSObject->xs = g_Con.vecMove_List_Background_Scale[ii][0];
        pGSObject->ys = g_Con.vecMove_List_Background_Scale[ii][1];
        pGSObject->zs = g_Con.vecMove_List_Background_Scale[ii][2];
        pGSObject->red = (short) g_Con.vecBackground_Color[0];
        pGSObject->green = (short) g_Con.vecBackground_Color[1];
        pGSObject->blue = (short) g_Con.vecBackground_Color[2];
        pGSObject->alpha = (short) g_Con.vecBackground_Color[3];
        pGSObject->x_scn = g_Con.iSprite_Pos[0] + g_Con.vecCurrent_Move_List_Background[ii][0];
        pGSObject->y_scn = g_Con.iSprite_Pos[1] + g_Con.vecCurrent_Move_List_Background[ii][1];
    }
}

/*
================
Hide_Unhide_Continue_Parts

Hides or shows the menu. Even when it is shown, a pause has only some of its parts, and the four parts of the second page and their dark sprite are
there only on the side of the player who has opened it
================
*/
void Hide_Unhide_Continue_Parts(enCON_HIDE iFlag)
{
    int ii;

    for (ii = 0; ii < 17; ii++)
    {
        g_Con.pPart[ii].pGSObject->hidden_f = iFlag;
    }

    g_Con.pGSObject[0]->hidden_f = iFlag;
    g_Con.pGSObject[1]->hidden_f = iFlag;

    if (Story_Continue.iType == IGM_TYPE_PAUSE)
    {
        g_Con.pPart[4].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[5].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[6].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[7].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[8].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[9].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[10].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[11].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pGSObject[0]->hidden_f = CON_HIDDEN;

        if (g_Con.iState >= IGM_STATE_SUB_SLIDE_IN && g_Con.iState <= IGM_STATE_SUB_SLIDE_OUT)
        {
            if (g_sInGameMenuInfo.iActivePad == 0)
            {
                g_Con.pPart[12].pGSObject->hidden_f = CON_HIDDEN;
                g_Con.pPart[14].pGSObject->hidden_f = CON_HIDDEN;
                g_Con.pPart[13].pGSObject->hidden_f = iFlag;
                g_Con.pPart[15].pGSObject->hidden_f = iFlag;
                g_Con.pGSObject[2]->hidden_f = iFlag;
                g_Con.pGSObject[3]->hidden_f = CON_HIDDEN;
            }
            else
            {
                g_Con.pPart[12].pGSObject->hidden_f = iFlag;
                g_Con.pPart[14].pGSObject->hidden_f = iFlag;
                g_Con.pPart[13].pGSObject->hidden_f = CON_HIDDEN;
                g_Con.pPart[15].pGSObject->hidden_f = CON_HIDDEN;
                g_Con.pGSObject[2]->hidden_f = CON_HIDDEN;
                g_Con.pGSObject[3]->hidden_f = iFlag;
            }
        }
        else
        {
            g_Con.pPart[12].pGSObject->hidden_f = CON_HIDDEN;
            g_Con.pPart[13].pGSObject->hidden_f = CON_HIDDEN;
            g_Con.pPart[14].pGSObject->hidden_f = CON_HIDDEN;
            g_Con.pPart[15].pGSObject->hidden_f = CON_HIDDEN;
            g_Con.pGSObject[2]->hidden_f = CON_HIDDEN;
            g_Con.pGSObject[3]->hidden_f = CON_HIDDEN;
        }
    }
    else
    {
        g_Con.pPart[12].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[13].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[14].pGSObject->hidden_f = CON_HIDDEN;
        g_Con.pPart[15].pGSObject->hidden_f = CON_HIDDEN;
    }
}

/*
================
Set_Moves_List

Counts the moves in the list of the player's character: each ends with "~", and the list with "!"
================
*/
void Set_Moves_List()
{
    int ii;
    int iChar_Type;

    iChar_Type = G_Objects[g_sInGameMenuInfo.iActivePad + 1].character_type;

    g_Con.Move_List_Text.iNum_Moves = 0;

    for (ii = 0; ii < 500; ii++)
    {
        if (g_Con.Move_List_Text.pcMove[iChar_Type][ii] == "~")
        {
            g_Con.Move_List_Text.iNum_Moves++;
        }

        if (g_Con.Move_List_Text.pcMove[iChar_Type][ii] == "!")
        {
            break;
        }
    }
}

/*
================
Do_Moves_List

Writes the list of the character's moves on the second page, and scrolls it when the player presses up or down. A move is some lines of text and
"~", and "!" ends the list; when it is too long for the page, it starts again from its beginning. The first line of each move is brighter
================
*/
void Do_Moves_List()
{
    int ii;
    int jj;
    int kk;
    int iColor;
    int iNew_Move_f;
    int iNum_Move_Ends;
    int iMove_Lines;
    int iFull_Page_f;
    int iCount;
    int iNum_Drawn_Lines;
    PAD_CONTROL_DATA *pGPad;
    int iChar_Type;

    iNew_Move_f = 1;
    iFull_Page_f = 0;
    iCount = 0;
    iNum_Drawn_Lines = 0;

    iChar_Type = G_Objects[g_sInGameMenuInfo.iActivePad + 1].character_type;
    pGPad = &joypad_data.pad[g_sInGameMenuInfo.iActivePad];

    if (pGPad->repeat & SCE_PADLup)
    {
        PlayFrontEndSound(0, 16, 0);

        g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad]--;
        if (g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad] < 0)
        {
            g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad] = g_Con.Move_List_Text.iNum_Moves - 1;
        }
    }
    else if (pGPad->repeat & SCE_PADLdown)
    {
        PlayFrontEndSound(0, 16, 0);

        g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad]++;
        if (g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad] >= g_Con.Move_List_Text.iNum_Moves)
        {
            g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad] = 0;
        }
    }

    // Is the list too long for one page?
    for (kk = 0; kk < 500; kk++)
    {
        if (g_Con.Move_List_Text.pcMove[iChar_Type][kk] == "!")
        {
            break;
        }

        if (g_Con.Move_List_Text.pcMove[iChar_Type][kk] == "~")
        {
            iCount--;
        }

        iCount++;
        if (iCount > 8)
        {
            iFull_Page_f = 1;
        }
    }

    // Then it begins with the move that the player has scrolled to
    iNum_Move_Ends = 0;
    for (kk = 0; kk < 500; kk++)
    {
        if (g_Con.Move_List_Text.pcMove[iChar_Type][kk] == "!" || g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad] == 0 || !iFull_Page_f)
        {
            ii = kk;
            break;
        }

        if (g_Con.Move_List_Text.pcMove[iChar_Type][kk] == "~")
        {
            iNum_Move_Ends++;
        }

        if (iNum_Move_Ends >= g_Con.Move_List_Text.iIndex[g_sInGameMenuInfo.iActivePad])
        {
            ii = kk + 1;
            break;
        }
    }

    // The name of the character, twice so that it is brighter
    PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][0]
                + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][0]),
            (int) (g_Con.iSprite_Pos[1] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][1]
                + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][1]),
            Story_Continue.iBright, 1, cpPanel_Char_Names[iChar_Type], 1.3f, 1.3f);
    PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][0]
                + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][0]),
            (int) (g_Con.iSprite_Pos[1] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][1]
                + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][1]),
            Story_Continue.iBright, 1, cpPanel_Char_Names[iChar_Type], 1.3f, 1.3f);

    for (kk = 0; kk < 500; kk++, ii++)
    {
        if (g_Con.Move_List_Text.pcMove[iChar_Type][ii] == "!")
        {
            if (!iFull_Page_f)
            {
                return;
            }

            ii = 0;

            iMove_Lines = 0;
            for (jj = 1; jj < 500; jj++)
            {
                if (g_Con.Move_List_Text.pcMove[iChar_Type][jj] == "~")
                {
                    break;
                }
                iMove_Lines++;
            }

            if (iNum_Drawn_Lines + iMove_Lines >= 10)
            {
                return;
            }

            iNew_Move_f = 1;
        }

        if (g_Con.Move_List_Text.pcMove[iChar_Type][ii] == "~")
        {
            // The next move only if all of it finds room
            if (g_Con.Move_List_Text.pcMove[iChar_Type][ii + 1] != "!")
            {
                iMove_Lines = 0;
                for (jj = ii + 1; jj < 500; jj++)
                {
                    if (g_Con.Move_List_Text.pcMove[iChar_Type][jj] == "~")
                    {
                        break;
                    }
                    iMove_Lines++;
                }

                if (iNum_Drawn_Lines + iMove_Lines > 10)
                {
                    return;
                }
            }

            iNew_Move_f = 1;
            continue;
        }

        if (iNew_Move_f)
        {
            iNew_Move_f = 0;
            iColor = Story_Continue.iBright;
        }
        else
        {
            iColor = 255;
        }

        PrintStringScaled((int) (g_Con.iSprite_Pos[0] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][0]
                    + g_Con.Move_List_Text.vecBase_Pos[0]),
                (int) (g_Con.iSprite_Pos[1] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][1]
                    + g_Con.Move_List_Text.vecBase_Pos[1] + g_Con.Move_List_Text.iLine_Space * iNum_Drawn_Lines),
                iColor, 1, g_Con.Move_List_Text.pcMove[iChar_Type][ii], g_Con.Move_List_Text.fScale, g_Con.Move_List_Text.fScale);

        iNum_Drawn_Lines++;
    }
}

/*
================
Do_Practice_Options

Writes the options of the practice mode on the second page: the chosen one in the middle, bright and with its value between arrows, and the two
before and after it
================
*/
void Do_Practice_Options()
{
    int ii;
    int kk;
    int iMenu_Index;
    int iColor;
    float fScale_x;
    int iPos_x;
    int iPos_y;
    int iLength;                // our name
    IGM_TEXT_MENU *pMenu;
    IGM_TEXT_HOR_ID *pLine;

    pMenu = &g_Con.Practice.Options_Menu;
    pLine = &g_Con.Practice.Options_Menu.pList_Hor_Id[pMenu->iIndex];

    if (g_sInGameMenuInfo.iActivePad == 0)
    {
        if (!g_Con.pGSObject[2])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[2]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[2]->y_scn;
    }
    else
    {
        if (!g_Con.pGSObject[3])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[3]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[3]->y_scn;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    // The chosen option
    iMenu_Index = pMenu->iIndex;
    iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
    iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0]);
    iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1]);
    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[iMenu_Index]], pMenu->vecScale_Lit[0],
            pMenu->vecScale_Lit[1]);

    // Its value; a long text is written smaller
    iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Space[0] + pMenu->vecPos_Lit[0]);
    iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] + pMenu->vecPos_Lit[1]);

    iLength = GetPixelLength(InGame_Text[pLine->pList_Id[pLine->iIndex]]);
    fScale_x = pMenu->vecScale_Lit[0];
    if (iLength > 110)
    {
        fScale_x = 0.85f;
    }
    PrintStringCenteredScaled(iPos_x, iPos_y, 255, 1, InGame_Text[pLine->pList_Id[pLine->iIndex]], fScale_x, 1.0f);

    PrintStringCenteredScaled(iPos_x + 109, iPos_y - 4, iColor, 1, "\007\023", pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);
    PrintStringCenteredScaled(iPos_x - 109, iPos_y - 4, iColor, 1, "\007\022", pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);

    iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);

    // The two before it
    for (ii = 0, kk = 1; ii < 2; ii++, kk += 2)
    {
        iMenu_Index = pMenu->iIndex;
        iMenu_Index += NUM_OPTIONS - 1 - ii;
        iMenu_Index %= NUM_OPTIONS;
        pLine = &g_Con.Practice.Options_Menu.pList_Hor_Id[iMenu_Index];

        iPos_x = (int) (pMenu->vecPos_Current[0] - pMenu->vecPos_Space[0] * (kk + 1));
        iPos_y = (int) (pMenu->vecPos_Current[1] - pMenu->vecPos_Space[1] * (kk + 1) - 10.0f);
        PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[iMenu_Index]], pMenu->vecScale_Dim[0],
                pMenu->vecScale_Dim[1]);

        iPos_x = (int) (pMenu->vecPos_Current[0] - pMenu->vecPos_Space[0] * kk);
        iPos_y = (int) (pMenu->vecPos_Current[1] - pMenu->vecPos_Space[1] * kk - 10.0f);
        PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pLine->pList_Id[pLine->iIndex]], pMenu->vecScale_Dim[0],
                pMenu->vecScale_Dim[1]);
    }

    // The two behind it
    for (ii = 0, kk = 2; ii < 2; ii++, kk += 2)
    {
        iMenu_Index = pMenu->iIndex;
        iMenu_Index += ii + 1;
        iMenu_Index %= NUM_OPTIONS;
        pLine = &g_Con.Practice.Options_Menu.pList_Hor_Id[iMenu_Index];

        iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Space[0] * kk);
        iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * kk + 10.0f);
        PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[iMenu_Index]], pMenu->vecScale_Dim[0],
                pMenu->vecScale_Dim[1]);

        iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Space[0] * (kk + 1));
        iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * (kk + 1) + 10.0f);
        PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pLine->pList_Id[pLine->iIndex]], pMenu->vecScale_Dim[0],
                pMenu->vecScale_Dim[1]);
    }
}

/*
================
Do_Practice_Record

Writes the menu for recording a fighter's moves and playing them, the chosen line brighter. For a while after a choice that isn't possible it says
"record first"
================
*/
void Do_Practice_Record()
{
    int ii;
    int iColor;
    char *pcText;
    int iPos_x;                 // our name
    int iPos_y;                 // our name
    IGM_TEXT_MENU *pMenu;

    pMenu = &g_Con.Practice.Record_Menu;

    if (g_sInGameMenuInfo.iActivePad == 0)
    {
        if (!g_Con.pGSObject[2])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[2]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[2]->y_scn;
    }
    else
    {
        if (!g_Con.pGSObject[3])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[3]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[3]->y_scn;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    for (ii = 0; ii < 4; ii++)
    {
        pcText = InGame_Text[pMenu->pList_Id[ii]];

        if (ii == pMenu->iIndex)
        {
            if (g_Con.iNo_Choice_Count)
            {
                iColor = -0xFF0000;
                pcText = InGame_Text[131];        // "record first"
            }
            else
            {
                iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
            }
            iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0] + pMenu->vecPos_Space[0] * ii);
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, pcText, pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);
        }
        else
        {
            iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);
            iPos_x = (int) pMenu->vecPos_Current[0];
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, pcText, pMenu->vecScale_Dim[0], pMenu->vecScale_Dim[1]);
        }
    }
}

/*
================
Do_Practice_Toggle_Main

Writes the menu that leads to another character, another opponent or another arena, the chosen line brighter
================
*/
void Do_Practice_Toggle_Main()
{
    int ii;
    int iColor;                 // our name
    int iPos_x;                 // our name
    int iPos_y;                 // our name
    IGM_TEXT_MENU *pMenu;

    pMenu = &g_Con.Practice.Toggle_Main_Menu;

    if (g_sInGameMenuInfo.iActivePad == 0)
    {
        if (!g_Con.pGSObject[2])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[2]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[2]->y_scn;
    }
    else
    {
        if (!g_Con.pGSObject[3])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[3]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[3]->y_scn;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    for (ii = 0; ii < 3; ii++)
    {
        if (ii == pMenu->iIndex)
        {
            iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
            iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0] + pMenu->vecPos_Space[0] * ii);
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[ii]], pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);
        }
        else
        {
            iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);
            iPos_x = (int) pMenu->vecPos_Current[0];
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[ii]], pMenu->vecScale_Dim[0], pMenu->vecScale_Dim[1]);
        }
    }
}

/*
================
Do_Practice_Toggle_Character

Writes ten of the 24 characters, from iSub_Index on, the chosen one brighter, and above them for whom the choice is. Lady Deathstrike is drawn
narrower to fit, and characters that aren't open yet are "? locked"
================
*/
void Do_Practice_Toggle_Character()
{
    int ii;
    int iColor;
    int iMenu_Index;
    float fScale_Adj;           // our name
    char *cpText;
    int iPos_x;                 // our name
    int iPos_y;                 // our name
    IGM_TEXT_MENU *pMenu;

    pMenu = &g_Con.Practice.Toggle_Character_Menu;

    if (g_sInGameMenuInfo.iActivePad == 0)
    {
        if (!g_Con.pGSObject[2])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[2]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[2]->y_scn;
    }
    else
    {
        if (!g_Con.pGSObject[3])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[3]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[3]->y_scn;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    for (ii = 0; ii < 10; ii++)
    {
        iMenu_Index = (ii + pMenu->iSub_Index) % 24 + FIRST_CHARACTER_TEXT;

        if (isCharEnable(iMenu_Index - FIRST_CHARACTER_TEXT))
        {
            cpText = InGame_Text[iMenu_Index];
        }
        else
        {
            cpText = InGame_Text[125];        // "? locked"
        }

        if (iMenu_Index - FIRST_CHARACTER_TEXT == 16)
        {
            fScale_Adj = 0.2f;
        }
        else
        {
            fScale_Adj = 0.0f;
        }

        if (iMenu_Index - FIRST_CHARACTER_TEXT == pMenu->iIndex)
        {
            if (g_Con.iNo_Choice_Count)
            {
                iColor = -0xFF0000;
                cpText = InGame_Text[132];        // "not available"
            }
            else
            {
                iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
            }
            iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0] + pMenu->vecPos_Space[0] * ii);
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, pMenu->vecScale_Lit[0] - fScale_Adj, pMenu->vecScale_Lit[1]);
        }
        else
        {
            iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);
            iPos_x = (int) pMenu->vecPos_Current[0];
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, pMenu->vecScale_Dim[0] - fScale_Adj, pMenu->vecScale_Dim[1]);
        }
    }

    if (g_Con.Practice.iMenu_Index == IGM_PRACTICE_MENU_TOGGLE_PLAYER)
    {
        cpText = InGame_Text[126];        // "PLAYER"
    }
    else
    {
        cpText = InGame_Text[127];        // "OPPONENT"
    }

    iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
    iPos_x = (int) pMenu->vecPos_Current[0];
    iPos_y = (int) (pMenu->vecPos_Current[1] - 42.0f);
    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, 0.8f, 1.0f);
}

/*
================
Do_Practice_Toggle_Arena

Writes the eight arenas, the chosen one brighter, with the heading "MAP". Arenas that aren't open yet are "? locked"
================
*/
void Do_Practice_Toggle_Arena()
{
    int ii;
    int iColor;
    char *cpText;
    int iPos_x;                 // our name
    int iPos_y;                 // our name
    IGM_TEXT_MENU *pMenu;

    pMenu = &g_Con.Practice.Toggle_Arena_Menu;

    if (g_sInGameMenuInfo.iActivePad == 0)
    {
        if (!g_Con.pGSObject[2])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[2]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[2]->y_scn;
    }
    else
    {
        if (!g_Con.pGSObject[3])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[3]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[3]->y_scn;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    for (ii = 0; ii < 8; ii++)
    {
        if (!IsArenaLocked(g_FirstArena[ii]))
        {
            cpText = InGame_Text[ii + FIRST_ARENA_TEXT];
        }
        else
        {
            cpText = InGame_Text[125];        // "? locked"
        }

        if (ii == pMenu->iIndex)
        {
            if (g_Con.iNo_Choice_Count)
            {
                iColor = -0xFF0000;
                cpText = InGame_Text[132];        // "not available"
            }
            else
            {
                iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
            }
            iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0] + pMenu->vecPos_Space[0] * ii);
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);
        }
        else
        {
            iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);
            iPos_x = (int) pMenu->vecPos_Current[0];
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, pMenu->vecScale_Dim[0], pMenu->vecScale_Dim[1]);
        }
    }

    cpText = InGame_Text[128];        // "MAP"
    iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
    iPos_x = (int) pMenu->vecPos_Current[0];
    iPos_y = (int) (pMenu->vecPos_Current[1] - 45.0f);
    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, 0.8f, 1.0f);
}

/*
================
Do_Practice_Toggle_Confirm

Asks for a confirmation before the player, the opponent or the arena is changed: "NO" and "YES", the chosen one brighter, and above them what is
changed
================
*/
void Do_Practice_Toggle_Confirm()
{
    int ii;
    int iColor;
    int iMenu_Index;            // our name; never read
    char *cpText;
    int iPos_x;                 // our name
    int iPos_y;                 // our name
    IGM_TEXT_MENU *pMenu;
    static int iOffset_Confirm_y = -50;
    static int iOffset_Heading_y = -155;

    // the original reads a member of g_Con here that nothing uses. Which one isn't certain; this one is a guess
    iMenu_Index = g_Con.Practice.iMenu_Index;
    pMenu = &g_Con.Practice.Toggle_Confirm_Menu;

    if (g_sInGameMenuInfo.iActivePad == 0)
    {
        if (!g_Con.pGSObject[2])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[2]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[2]->y_scn;
    }
    else
    {
        if (!g_Con.pGSObject[3])
        {
            return;
        }
        pMenu->vecPos_Current[0] = g_Con.pGSObject[3]->x_scn;
        pMenu->vecPos_Current[1] = g_Con.pGSObject[3]->y_scn;
    }

    pMenu->vecPos_Current[0] += pMenu->vecPos_Base[0];
    pMenu->vecPos_Current[1] += pMenu->vecPos_Base[1];

    for (ii = 0; ii < 2; ii++)
    {
        if (ii == pMenu->iIndex)
        {
            iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
            iPos_x = (int) (pMenu->vecPos_Current[0] + pMenu->vecPos_Lit[0] + pMenu->vecPos_Space[0] * ii);
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Lit[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[ii]], pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);
        }
        else
        {
            iColor = -(((int) pMenu->vecColor_Dim[0] << 16) + ((int) pMenu->vecColor_Dim[1] << 8) + (int) pMenu->vecColor_Dim[2]);
            iPos_x = (int) pMenu->vecPos_Current[0];
            iPos_y = (int) (pMenu->vecPos_Current[1] + pMenu->vecPos_Space[1] * ii);
            PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[pMenu->pList_Id[ii]], pMenu->vecScale_Dim[0], pMenu->vecScale_Dim[1]);
        }
    }

    iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
    iPos_x = (int) pMenu->vecPos_Current[0];
    iPos_y = (int) (pMenu->vecPos_Current[1] + iOffset_Confirm_y);
    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, InGame_Text[4], pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);

    switch (g_Con.Practice.iMenu_Index)
    {
    case IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM:
        cpText = InGame_Text[126];        // "PLAYER"
        break;

    case IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM:
        cpText = InGame_Text[127];        // "OPPONENT"
        break;

    case IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM:
        cpText = InGame_Text[128];        // "MAP"
        break;
    }

    iPos_x = (int) pMenu->vecPos_Current[0];
    iPos_y = (int) (pMenu->vecPos_Current[1] + iOffset_Heading_y);
    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, 0.8f, 1.0f);
}

/*
================
func_001733B0

Draws the wide arrows above and below a list that can be scrolled: 0 for the menu itself, 1 for the second page beside it
================
*/
void func_001733B0(int iPage)
{
    int iPos_x;                         // our name
    int iPos_y;                         // our name
    int iPos_y1;                        // our name
    int iPos_y2;                        // our name
    static float fScale_x = 2.5f;       // our name
    static float fScale_y = 0.7f;       // our name
    static int iOffset_x = 3;           // our name
    static int iOffset_y1 = 51;         // our name
    static int iOffset_y2 = 177;        // our name

    switch (iPage)
    {
    case 0:
        iPos_x = (int) (Story_Continue.x + g_Con.fPause_Menu_Moves_Font_Slide_Offset) + iOffset_x;
        iPos_y = (int) (Story_Continue.y - Story_Continue.iOff_y1 + g_Con.vecCurrent_Sprite_Pause_Offset[1]);
        iPos_y1 = iPos_y + iOffset_y1;
        iPos_y2 = iPos_y + iOffset_y2;
        break;

    case 1:
        iPos_x = (int) (g_Con.iSprite_Pos[0] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][0]
                + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][0]);
        iPos_y = (int) (g_Con.iSprite_Pos[1] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][1]
                + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][1]);
        iPos_y1 = iPos_y + 26;
        iPos_y2 = iPos_y + 293;
        break;

    default:
        return;
    }

    PrintStringCenteredScaled(iPos_x, iPos_y1, 0xFF000100, 1, InGame_Text[55], fScale_x, fScale_y);
    PrintStringCenteredScaled(iPos_x, iPos_y2, 0xFF000100, 1, InGame_Text[56], fScale_x, fScale_y);
}
