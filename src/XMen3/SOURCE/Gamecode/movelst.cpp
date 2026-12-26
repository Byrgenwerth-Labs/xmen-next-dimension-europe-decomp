// movelst.cpp -- the list of moves of each character, all with placeholders for the names

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "sixty.h"

char *CyclopsMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *WolverineMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *GambitMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *StormMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *BeastMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *PhoenixMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *ToadMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *MystiquMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *SabretoMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *MagnetoMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *NightcrMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *RogueMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *ForgeMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *JuggernMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *PsylockMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *HavokMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *LadyDeaMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *BPsylocMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *BishopMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *DarkphoMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *SentinaMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *SentinbMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *BastionMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *BlobMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
char *PyroMoveLst[31] = {
    "move 1", "move 2", "move 3", "move 4", "move 5", "move 6", "move 7", "move 8", "move 9", "move 10", "move 11",
    "move 12", "move 13", "move 14", "move 15", "move 16", "move 17", "move 18", "move 19", "move 20", "move 21",
    "move 22", "move 23", "move 24", "move 25", "move 26", "move 27", "move 28", "move 29", "move 30", "move 31"
};
StMoveLstInfo g_sMoveLstInfo[NUM_CHARACTERS] = {
    { CyclopsMoveLst, 25, 5 },
    { WolverineMoveLst, 25, 5 },
    { GambitMoveLst, 25, 5 },
    { StormMoveLst, 25, 5 },
    { BeastMoveLst, 25, 5 },
    { PhoenixMoveLst, 25, 5 },
    { ToadMoveLst, 25, 5 },
    { MystiquMoveLst, 25, 5 },
    { SabretoMoveLst, 25, 5 },
    { MagnetoMoveLst, 25, 5 },
    { NightcrMoveLst, 25, 5 },
    { RogueMoveLst, 25, 5 },
    { ForgeMoveLst, 25, 5 },
    { JuggernMoveLst, 25, 5 },
    { PsylockMoveLst, 25, 5 },
    { HavokMoveLst, 25, 5 },
    { LadyDeaMoveLst, 25, 5 },
    { BPsylocMoveLst, 25, 5 },
    { BishopMoveLst, 25, 5 },
    { DarkphoMoveLst, 25, 5 },
    { SentinaMoveLst, 25, 5 },
    { SentinbMoveLst, 25, 5 },
    { BastionMoveLst, 25, 5 },
    { BlobMoveLst, 25, 5 },
    { PyroMoveLst, 25, 5 }
};
