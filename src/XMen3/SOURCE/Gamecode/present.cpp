// present.cpp -- the words that slide through the picture ("Ready", "Wins"), and the menu that stops a match: pause, rematch, options of the practice

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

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
    { LADYDE01_PRES_MESH, 0.7f },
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
    { 0.0f, 0.0f, 600.0f }, { 0.0f, 15.0f }, { 136.0f, 500.0f }, { 160.0f, 17.0f }, 20, 15, 12, 30, 9, 60,
    { 320, 240 }, 0.85f, 1.0f, -3.0f, { 80.0f, 63.0f, 60.0f }, { 1.0f, 9.0f }, { 10.0f, 10.0f, 10.0f, 105.0f },
    { 2.5f, 2.5f, 2.5f }, { 5.0f, 7.0f }, { 128.0f, 128.0f, 128.0f, 128.0f }, { 0.0f, 0.075f },
    {
        { -109.0f, 500.0f },
        { 109.0f, 500.0f }
    },
    {
        { -109.0f, 26.0f },
        { 109.0f, 25.0f }
    },
    {
        { 120.0f, 142.0f, 1.0f },
        { 118.0f, 139.0f, 1.0f }
    }, { 0.0f, -28.0f },
    {
        {
            { 0.0f, -300.0f }, { 0.0f, -92.0f, -23.0f }, { 0.0f }, { 64.0f, 64.0f, 32.0f, 128.0f }, 1.32f,
            CONTINUEOBJ8_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 0.0f, -300.0f }, { 0.0f, -92.0f, -22.0f }, { 0.0f }, { 128.0f, 128.0f, 128.0f, 85.0f }, 1.32f,
            CONTINUEOBJ9_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 0.0f, -300.0f }, { 0.0f, -94.0f, -21.0f }, { 0.0f }, { 64.0f, 64.0f, 100.0f, 64.0f }, 1.32f,
            CONTINUEOBJ5_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 0.0f, -300.0f }, { 0.0f, -92.0f, -20.0f }, { 0.0f }, { 48.0f, 48.0f, 48.0f, 180.0f }, 1.32f,
            CONTINUEOBJ3_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { -300.0f, -300.0f }, { -70.0f, -25.0f }, { 0.0f }, { 48.0f, 48.0f, 48.0f, 180.0f }, 1.0f,
            CONTINUEOBJ1_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 300.0f, -300.0f }, { 78.0f, -26.0f, -10.0f }, { 0.0f }, { 48.0f, 48.0f, 48.0f, 180.0f }, 1.0f,
            CONTINUEOBJ2_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { -300.0f, 300.0f }, { -89.0f, 42.0f, -10.0f }, { 0.0f, 0.0f, 3.14f }, { 48.0f, 48.0f, 48.0f, 180.0f },
            1.0f, CONTINUEOBJ2_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 300.0f, 300.0f }, { 84.0f, 42.0f, -3.0f }, { 0.0f, 0.0f, 3.14f }, { 48.0f, 48.0f, 48.0f, 180.0f },
            1.0f, CONTINUEOBJ1_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { -300.0f, -300.0f }, { -70.0f, -25.0f }, { 0.0f }, { 64.0f, 64.0f, 64.0f, 180.0f }, 1.0f,
            CONTINUEOBJ6_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 300.0f, -300.0f }, { 70.0f, -25.0f }, { 0.0f }, { 64.0f, 64.0f, 64.0f, 180.0f }, 1.0f,
            CONTINUEOBJ7_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { -300.0f, 300.0f }, { -81.0f, 41.0f }, { 0.0f, 0.0f, 3.14f }, { 64.0f, 64.0f, 64.0f, 180.0f }, 1.0f,
            CONTINUEOBJ7_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 300.0f, 300.0f }, { 82.0f, 42.0f }, { 0.0f, 0.0f, 3.14f }, { 64.0f, 64.0f, 64.0f, 180.0f }, 1.0f,
            CONTINUEOBJ6_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 300.0f, 8.0f, 50.0f }, { 240.5f, 9.0f, 43.0f }, { 0.0f, 3.14f }, { 48.0f, 48.0f, 48.0f, 180.0f },
            1.095f, CONTROLBOX02_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { -300.0f, 8.0f, 50.0f }, { -240.5f, 9.0f, 31.0f }, { 0.0f }, { 48.0f, 48.0f, 48.0f, 180.0f }, 1.095f,
            CONTROLBOX02_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 300.0f, 8.0f, 50.0f }, { 290.0f, 10.5f, 39.0f }, { 0.0f, 3.14f }, { 64.0f, 64.0f, 64.0f, 180.0f },
            1.1f, CONTROLBOX01_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { -300.0f, 8.0f, 50.0f }, { -290.0f, 10.5f, 39.0f }, { 0.0f }, { 64.0f, 64.0f, 64.0f, 180.0f }, 1.1f,
            CONTROLBOX01_PRES_MESH, { 0.0f }, { 0.0f }, NULL
        },
        {
            { 0.0f }, { 0.0f, 8.0f }, { 0.0f }, { 48.0f, 48.0f, 48.0f, 180.0f }, 1.1f, CONTINUEOBJ4_PRES_MESH,
            { 0.0f }, { 0.0f }, NULL
        }
    },
    {
        { "RESUME", { 0.0f, -28.0f } },
        { "MOVES", { 0.0f } },
        { "EXIT", { 0.0f, 30.0f } }
    },
    {
        { "NO", { 2.0f, 2.0f } },
        { "YES", { 0.0f, 30.0f } }
    },
    {
        25, 0.75f, { -110.0f, -123.0f }, {
            { 1.0f, -165.0f },
            { 1.0f, -162.0f }
        },
        {
            { "!" },
            {
                "UPPER CLAWS", "<+)", "~", "ROLLING STAB", "\\+)", "~", "CLAW CATAPULT", ">+(", "~", "ADAMANTIUM",
                "AUGER", ">>+)", "~", "LEAP SHORT", "\\+*", "~", "LEAP LONG", "\\+&", "~", "CLAW SLICE",
                "DURING LEAP", "(", "~", "CLAW DIVE", "DURING LEAP", ")", "~", "SWIVEL KICK", "DURING LEAP",
                "* OR &", "~", "SLASH FRENZY", "UPPER", "]+(", "~", "SLASH FRENZY", "KNOCKDOWN", "]+)", "~",
                "SLICING TUMBLE", ">>+(", "~", "FRENZY SLASHES", "WHILE JUMPING", "]+( OR )", "~", "LOGAN RUSH",
                "STRING COMBO", ">+),&,*,(,*", "~", "SLICE AND DICE", "STRING COMBO", ">+*,&,),(,),&", "~",
                "ANIMAL INSTINCT", "<+(+)   LEVEL 1", "~", "PRECISE CUT", "(+)   LEVEL 2", "~", "SPIRAL SLICE",
                "WHILE JUMPING", "(+)   LEVEL 2", "~", "REGENERATION", "*+&   LEVEL 3", "~", "BERSERKER FURY",
                ">(+)   LEVEL 4", "~", "COME, GET IT", ")+*", "~", "SWIFT KICK", "\205", "~", "TRIPLE STAB",
                ">+\205", "~", "STAB TOSS", "WHILE JUMPING", "\205", "~", "!"
            },
            { "!" },
            { "!" },
            {
                "HAND STAND", "*+&", "~", "BEAST STAND", "#+*+&", "~", "BEAST ROLL", ">>+(", "~", "AIR BEAST ROLL",
                "WHILE JUMPING", "]+&", "~", "FLIP KICK", "<+*", "~", "FLOP KICK", "<+*,*", "~", "FLYING SLAPS",
                ">>+)", "~", "DOUBLE SLAPS", ">>+),)", "~", "CARTWHEEL", ">>+*", "~", "SPRING KICK 1", "\211+(",
                "~", "SPRING KICK 2", "\211+)", "~", "STUMBLED UP", "<+&", "~", "SLING SHOT LEFT", "<<+*", "~",
                "SLING SHOT RIGHT", "<<+&", "~", "PAW POUNCE 1", "<+(", "~", "PAW POUNCE 2", "<+)", "~",
                "CYCLONE HAMMER", "]+(", "~", "CYCLONE LOFT", "]+)", "~", "HANK SPECIAL", "STRING COMBO",
                ">+(,(,&,),*,&", "~", "BLUE BASHER", "STRING COMBO", ">+*,*,&,&,*,&,&", "~", "HAND PLANT HELL",
                "(+)   LEVEL 1", "~", "FLAT OUT", "#+(+)   LEVEL 2", "~", "BALLISTIC BEAST", "WHILE JUMPING",
                "(+)   LEVEL 2", "~", "SEISMIC SLAM", ">+(+)   LEVEL 3", "~", "FURRY FLURRY", "<+(+)   LEVEL 4",
                "~", "FASCINATING", ")+*", "~", "SLAP DOWN", "\205", "~", "FRANKENSTEINER", "<+\205", "~",
                "TREE SWINGER", "WHILE JUMPING", "\205", "~", "!"
            },
            {
                "FLYING", "WHILE JUMPING", "\204", "~", "PSY FORCE", ">+)", "~", "PSY BOLTS", ">+),)", "~",
                "EARTH EMBER", "<+&", "~", "MENTAL BLAST", "<<+*", "~", "FIREBIRD", "\200+(", "~", "TWIN FIREBIRD",
                "\200+)", "~", "SOLAR FLARE", "<<+&", "~", "FIREBIRD", "WHILE JUMPING", "\\+(", "~", "FIREBIRD",
                "WHILE JUMPING", "\\+)", "~", "BLAZING ARROW", "WHILE JUMPING", "]+*", "~", "BLAZING ARROW",
                "WHILE JUMPING", "]+&", "~", "CONFUSION", "<+(   LEVEL 1", "~", "SEARING ARROW", "WHILE JUMPING",
                "*+&   LEVEL 1", "~", "SEARING FLIGHT", "(+)   LEVEL 2", "FOLLOW UP WITH", "(,(,),(+)", "~",
                "SEARING FLIGHT", "WHILE JUMPING", "(+)   LEVEL 2", "~", "EMPATHY SHELL", "*+&   LEVEL 3", "~",
                "SPIRAL INFERNO", "<<+)   LEVEL 4", "~", "FEEL THE BURN", ")+*", "~", "MIGRAINE", "\205", "~",
                "PSYCHIC TOSS", "<+\205", "~", "PSYCHIC TOSS UP", "<+(+)", "~", "BURNING DESIRE", "WHILE JUMPING",
                "\205", "~", "!"
            },
            {
                "FROG STANCE", "*+&", "~", "SALIVA SLAP", "<<+(", "~", "AMPHIBIOUS SPIN", ">>+&", "~",
                "VENOMOUS SPEW", "\200+(", "~", "ACID STUN", "\200+)", "~", "BACK FLOP", "<<+*", "~", "FRONT FLOP",
                ">>+*", "~", "POND SKIPPER L", "\200+*", "~", "POND SKIPPER R", "\211+*", "~", "FLY TRAP",
                "\200+&", "~", "TONGUE LASH", "#,)", "~", "FROGLEG DRILL", "WHILE JUMPING", "]+*", "~",
                "HOPPING MAD", ">+),),(,(", "~", "TOAD FLING", ">+(,(,),*,(,*,),&,&", "~", "FLYING TOAD",
                "WHILE JUMPING", "*+&   LEVEL 1", "~", "BULLFROG BOOT", "(+)   LEVEL 1", "~", "CRAZY LEGS",
                ">+(+)   LEVEL 2", "~", "SWAMP STOMP", "#+(+)   LEVEL 3", "~", "PADDLE TONGUE", "<+(+)   LEVEL 4",
                "~", "TOAD BORED", ")+*", "~", "CIRCUS FEAT", "\205", "~", "LEAPFROG", "<+\205", "~", "CHEST FLIP",
                "#+\205", "~", "!"
            },
            { "!" },
            { "!" },
            { "!" },
            {
                "VAULT KICK", "#,&", "~", "BLURRING STEEL", ">,>+)", "~", "SLIDE AND SLASH", "\200+*", "~",
                "ROLLING RAPIER", "\200+(", "~", "GROUND BAMF", "\211+*", "THEN ANY DIRECTION", "~", "AIR BAMF",
                "\211+&", "THEN ANY DIRECTION", "~", "GROUND BAMF", "WHILE JUMPING", "\211+*",
                "THEN ANY DIRECTION", "~", "AIR BAMF", "WHILE JUMPING", "\211+&", "THEN ANY DIRECTION", "~",
                "TELE-SLASH", "\200+)", "THEN ANY DIRECTION", "~", "REVERSE TRAJECTORY", "<,>+&", "~",
                "ACROBATIC ASSAULT", "<,<+*", "~", "ACROBATIC ASSAULT 2", "<,<+&", "~", "SWORD TRICKERY",
                ">+*,(,(", "~", "TAILWORK", ">+),(,(,(", "~", "VAULT SPECIAL", "&,&,&", "~", "VAGUE DESTINATION",
                "(+)   LEVEL 1", "~", "CHAOTIC COMBO", "*+&   LEVEL 2", "~", "HIGH IN THE SKY", "<+(+)   LEVEL 3",
                "~", "DIMENSIONAL RAGE", ">+(+)   LEVEL 4", "~", "TAIL TAUNT", ")+*", "~", "HIDE N' SEEK", "\205",
                "~", "ACROBATIC TAIL", "<+\205", "~", "SWASHBUCKLER", "#+\205", "~", "BACKSLASH", "WHILE JUMPING",
                "\205", "~", "!"
            },
            { "!" },
            { "!" },
            {
                "HAMMER HEAD", "#,)", "~", "UPPER BURST", "<,>+*", "~", "OVERHEAD SLAM", "<,>+&", "~",
                "RUSH PUNCH", "<,>+)", "~", "DOUBLE SMASH", "<,>+(", "~", "CYTTORAK GRIP", "\200+&", "~",
                "RAMMING SPEED", "\200+*", "~", "GET DOWN HERE", "<+)", "~", "HAMMER FISTS", "WHILE JUMPING",
                "#+>+(", "~", "HEAD TRAUMA", ">+*,*,*", "~", "HAMMER DOWN", ">+(,),),(,(", "~", "BRASS KNUCKLES",
                "*,*,*,),)", "~", "STEAMROLLER", "*+&   LEVEL 1", "~", "JACKHAMMERS", "(+)   LEVEL 2", "~",
                "ANNIHILATION", "<+(+)   LEVEL 3", "~", "INSANITY", ">+(+)   LEVEL 4", "~", "AIR RAMPAGE",
                "WHILE JUMPING", "(+)   LEVEL 1", "~", "COME-ON", ")+*", "~", "TWIRL AND HURL", "\205", "~",
                "STAMPEDE", "<+\205", "~", "TRIPLE SMASH", "#+\205", "~", "BRAIN INJURY", "WHILE JUMPING", "\205",
                "~", "!"
            },
            { "!" },
            {
                "HAVOK RUSH", "<>+(", "~", "RUSHING CHAOS", "BLOW", ">>+(", "~", "TWIN CHAOS RUSH", ">>+)", "~",
                "CHAOS COMBO", "BLOWS", "<<+(", "~", "SWINGING", "UPPERCUT", "<<+)", "~", "CHAOS UPPERCUT",
                "<<+),)", "~", "SPEAR KICK", ">>+&", "~", "LATERAL BLOWS", "<+)", "~", "HAVOK HAMMER", "<+),)",
                "~", "PLASMA BLAST", "HIGH", "\200+(", "~", "PLASMA BLAST", "LOW", "\200+)", "~", "PLASMA BLAST",
                "FORWARD", "WHILE JUMPING", "]+( OR )", "~", "PLASMA BLAST", "DOWNWARD", "WHILE JUMPING",
                "\\+( OR )", "~", "PLASMA SPLITTER", "<>+)", "~", "SENSATIONAL", "KICKS", "\211+&", "~",
                "PLASMA RUSH", "STRING COMBO", "(,(,),)", "~", "BARE KNUCKLES", "STRING COMBO", ">+(,(,),)", "~",
                "CHAOS CHAIN", "STRING COMBO", "(,),),*,&", "~", "UNIVERSAL", "MELTDOWN", ">+(+)   LEVEL 1", "~",
                "COSMIC BURST", "(+)   LEVEL 2", "~", "AIR COSMIC BURST", "WHILE JUMPING", "(+)   LEVEL 2", "~",
                "OMNI BLAST", "*+&   LEVEL 3", "~", "PLASMA BOMB", "<+*+&   LEVEL 4", "~", "PLASMA", "KNUCKLES",
                ")+*", "~", "MILITANT", "MANHANDLE", "\205", "~", "UP AND OVER", "<+\205", "~", "PLASMA PULSE",
                "<>+&", "~", "SHOULDER TOSS", "WHILE JUMPING", "\205", "~", "!"
            },
            { "!" },
            { "!" },
            { "!" },
            { "!" },
            { "!" },
            { "!" },
            { "!" },
            {
                "TWO SCOOPS", "#,)", "~", "BLUNDER RUN", ">>+&", "~", "BELLY BUMP", ">>+)", "~", "SIT DOWN SLAM",
                "<+(", "~", "AFTERSHOCK", "<,>+*", "~", "TREMOR", "<,>+&", "~", "CRANIUM CRUSH", "<,>+)", "~",
                "TEMPER TANTRUM", "())&&", "~", "FAT SETUP", "*&(", "~", "BELLY FLOP", "(+)   LEVEL 1", "~",
                "G-FORCE", ">+(+)   LEVEL 2", "~", "SEISMIC STOMPS", "*+&   LEVEL 3", "~", "BOTTOMS UP",
                "#+*+&   LEVEL 4", "~", "BELLY ADJUST", ")+*", "~", "BEAR HUG", "\205", "~", "CHOKE SLAM",
                "<+\205", "~", "TEETER-TOTTER", "#+\205", "~", "!"
            },
            { "!" }
        },
        { 0 }, 0
    },
    {
        // The main menu. The numbers of the lines are those of InGame_Text, here and in the others
        {
            { 0.0f, -10.0f }, { 0.0f, 32.0f }, { 0.0f, -3.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 0.85f, 0.85f }, { 1.0f, 1.0f }, { 32, 33, 82, 81, 116, 34 }, { { 0 } }, 0, 0, { 0.0f }, { { 0 } }
        },
        // The options, and the values that each can have
        {
            { 0.0f, -20.0f }, { 0.0f, 23.0f }, { 0.0f, -2.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 0.85f, 0.85f }, { 1.1f, 1.2f }, { 108, 111, 114, 83, 67, 68, 115 },
            {
                { 3, { 71, 109, 110 }, 0 },
                { 4, { 71, 106, 112, 113 }, 0 },
                { 2, { 71, 70 }, 0 },
                { 12, { 71, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94 }, 0 },
                { 13, { 71, 73, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105 }, 0 },
                { 5, { 71, 106, 107, 124, 75 }, 0 },
                { 2, { 71, 70 }, 0 }
            },
            0, 0, { 0.0f }, { { 0 } }
        },
        // Record
        {
            { 0.0f, -65.0f }, { 0.0f, 35.0f }, { 0.0f, -4.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 0.86f, 1.2f }, { 0.9f, 1.6f }, { 118, 117, 119, 120 }, { { 0 } }, 0, 0, { 0.0f }, { { 0 } }
        },
        // What to change: player, opponent or arena
        {
            { 0.0f, -50.0f }, { 0.0f, 35.0f }, { 0.0f, -4.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 0.86f, 1.2f }, { 0.9f, 1.6f }, { 121, 122, 123 }, { { 0 } }, 0, 0, { 0.0f }, { { 0 } }
        },
        // The characters
        {
            { 0.0f, -123.0f }, { 0.0f, 25.0f }, { 0.0f, -2.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 1.0f, 1.2f }, { 1.1f, 1.4f }, { 0 }, { { 0 } }, 0, 0, { 0.0f }, { { 0 } }
        },
        // The arenas
        {
            { 0.0f, -130.0f }, { 0.0f, 30.0f }, { 0.0f, -2.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 0.8f, 1.2f }, { 0.85f, 1.4f }, { 0 }, { { 0 } }, 0, 0, { 0.0f }, { { 0 } }
        },
        // The question whether to do it
        {
            { 0.0f, -10.0f }, { 0.0f, 32.0f }, { 0.0f, -2.0f }, { 64.0f, 64.0f, 64.0f }, { 255.0f, 255.0f },
            { 1.0f, 1.1f }, { 1.0f, 1.3f }, { 130, 129 }, { { 0 } }, 0, 0, { 0.0f }, { { 0 } }
        },
        IGM_PRACTICE_MENU_MAIN, 0, 0, 0, 0, 0, IGM_LAST_PL_REC_NULL
    },
    0, 0, 0, 0, 0, 0, 0, 0, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { 0.0f }, { { 0.0f } },
    { { 0.0f } }, 0.0f, 0.0f, 0.0f, IGM_EXIT_ASAP_NULL, 0, { NULL }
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
list of moves
================
*/
void Init_Continue()
{
    int ii;
    GS_Object_Type *pGSObject;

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

Puts everything of the menu where the current offsets and sizes want it. The four parts of the second page stand on the side of the player who has
the menu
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

        pGSObject->red = (short) g_Con.pPart[ii].vecColor[0];
        pGSObject->green = (short) g_Con.pPart[ii].vecColor[1];
        pGSObject->blue = (short) g_Con.pPart[ii].vecColor[2];
        pGSObject->alpha = (short) g_Con.pPart[ii].vecColor[3];
    }

    pGSObject = g_Con.pPart[16].pGSObject;
    pGSObject->xs = g_Con.pPart[16].fScale - g_Con.fTop_Panel_Current_Scale;
    pGSObject->ys = g_Con.pPart[16].fScale - g_Con.fTop_Panel_Current_Scale;
    pGSObject->zs = g_Con.pPart[16].fScale - g_Con.fTop_Panel_Current_Scale;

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

        PrintStringCenteredScaled((int) (g_Con.iSprite_Pos[0] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][0]
                    + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][0]),
                (int) (g_Con.iSprite_Pos[1] + g_Con.vecCurrent_Move_List_Background[g_sInGameMenuInfo.iActivePad][1]
                    + g_Con.Move_List_Text.vecBase_Name_Pos[g_sInGameMenuInfo.iActivePad][1]),
                Story_Continue.iBright, 1, cpPanel_Char_Names[iChar_Type], 1.3f, 1.3f);
    }
}

/*
================
Do_Practice_Options

Writes the options of the practice mode on the second page: the chosen one in the middle, bright and with its value between "<" and ">", and the two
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

    PrintStringCenteredScaled(iPos_x + 109, iPos_y - 4, iColor, 1, ">", pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);
    PrintStringCenteredScaled(iPos_x - 109, iPos_y - 4, iColor, 1, "<", pMenu->vecScale_Lit[0], pMenu->vecScale_Lit[1]);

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

Writes ten of the characters, from iSub_Index on, the chosen one brighter, and above them for whom the choice is. Characters that aren't open yet
are "? locked"
================
*/
void Do_Practice_Toggle_Character()
{
    int ii;
    int iColor;
    int iMenu_Index;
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
        iMenu_Index = (ii + pMenu->iSub_Index) % NUM_CHARACTERS + FIRST_CHARACTER_TEXT;

        if (isCharEnable(iMenu_Index - FIRST_CHARACTER_TEXT))
        {
            cpText = InGame_Text[iMenu_Index];
        }
        else
        {
            cpText = InGame_Text[125];        // "? locked"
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

Writes the arenas, the chosen one brighter, with the heading "ARENA". Arenas that aren't open yet are "? locked"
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

    for (ii = 0; ii < NUM_ARENAS; ii++)
    {
        if (isArenaEnable(ii))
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

    cpText = InGame_Text[128];        // "ARENA"
    iColor = -(((int) pMenu->vecColor_Lit[0] << 16) + ((int) pMenu->vecColor_Lit[1] << 8) + (int) pMenu->vecColor_Lit[2]);
    iPos_x = (int) pMenu->vecPos_Current[0];
    iPos_y = (int) (pMenu->vecPos_Current[1] - 35.0f);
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
        cpText = InGame_Text[128];        // "ARENA"
        break;
    }

    iPos_x = (int) pMenu->vecPos_Current[0];
    iPos_y = (int) (pMenu->vecPos_Current[1] + iOffset_Heading_y);
    PrintStringCenteredScaled(iPos_x, iPos_y, iColor, 1, cpText, 0.8f, 1.0f);
}
