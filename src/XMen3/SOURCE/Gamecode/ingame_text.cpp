// ingame_text.cpp -- the texts shown during a match

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

char *ingame_text[64] = {
    "PAUSED", "resume", "exit lesson", "exit demo", "exit match", "exit academy", "^#-Select *-Accept )-Cancel", "^#-Select *-Accept", "Game Over",
    "Retry", "Rematch", "Exit", "Exiting...", "good", "fantastic", "outstanding", "sensational", "spectacular", "amazing", "wonderful!",
    "stellar!", "phenomenal!", "uncanny!", "marvelous!", "superb!", "magnificent!", "destructive!", "miraculous!", "breathtaking!", "remarkable!",
    "Xcellent!", "Xtreme!", "Xciting!", "Xceptional!", "Xemplary!", "Xtraordinary!", "Xrated!", "COUNTER!", "WINS", "CONFIRM EXIT", "Yes", "No",
    "No Controllers", "Connected", "Controller 1", "Controller 2", "Disconnected", "PRACTICE", "full supers", "action", "block", "display", "on",
    "off", "stand", "crouch", "jump", "auto", "exit practice", "Hits", "Damage", "Total", "Loading...", "Controller Disconnected"
};
char *InGame_Text[188] = {
    "", "PAUSED", "CONTINUE", "MOVE LIST", "CONFIRM", "GAME OVER", "choice character", "resume", "move list", "controller config", "exit", "quit",
    "yes", "no", "game over", "retry", "rematch", "\007\020\007\021-Select \007\001-Accept \007\004-Cancel",
    "\007\020\007\021-Select \007\001-Accept", "\007\020\007\021-page \007\004-return", "CONTROLLER CONFIG", "current set", "edit", "vibration",
    "GAME TEST", "game testing", "player win", "player draw", "player loss", "DEMO", "X-MEN|", "NEXT DIMENSION", "RESUME", "MOVES", "EXIT",
    "REMATCH", "PAUSE", "\007\020 \007\021", "\007\022 \007\023", "ACCEPT", "SELECT", "BACK", "CYCLE", "\007\004", "\007\001", "PRESS START",
    "\007\020\007\021-CYCLE  \007\022\007\023-SELECT  \007\001-Confirm  \007\004-Back", "\007\020\007\021-CYCLE  \007\001-Confirm  \007\004-Back",
    "\007\020\007\021-CYCLE  \007\004-Back", "\007\022\007\023-CYCLE  \007\001-Confirm", "PRESS SELECT TO BEGIN", "PRESS SELECT TO COMPLETE",
    "PRESS SELECT TO STOP", "\007\002", "\007\003", "\007\020", "\007\021", "\007\022", "\007\023", "\007\005", "\007\006", "\007\007", "\007\010",
    "\007\026", "\007\027", "PRACTICE", "full supers", "action", "block", "display", "on", "off", "stand", "crouch", "jump", "auto",
    "exit practice", "all", "text only", "super_only", "none", "CHANGE", "OPTIONS", "dummy", "controller", "level one", "level two", "level three",
    "level four", "level five", "level six", "level seven", "level eight", "level nine", "level ten", "dummy action", "counter basic",
    "counter punch", "counter kick", "counter low", "throw", "tech front", "tech back", "tech up", "tech down", "tech attack", "all", "high",
    "supers", "infinite", "max", "panel display", "text only", "bars only", "button display", "transitions", "RECORD", "record opponent",
    "record player", "play normal", "play repeat", "change player", "change opponent", "change map", "low", "? locked", "PLAYER", "OPPONENT",
    "MAP", "YES", "NO", "record first", "not available", "counter attack", "throw break", "air seek", "stunned", "projectile shield",
    "damage reflect", "confused", "damage power up", "health drain", "healing", "super disabled", "energy absorb", "trap shot loaded",
    "launch orb loaded", "beam shot loaded", "plasma flame loaded", "missiles loaded", "gas grenade loaded", "spread shot loaded",
    "doublehelix shot loaded", "sentinel invasion", "savage lands", "xavier mansion", "danger room", "asteroid m.", "morlock tunnels",
    "magneto's citadel", "apocalypse's tomb", "city bar", "place holder", "cyclops", "wolverine", "gambit", "storm", "beast", "phoenix", "toad",
    "mystique", "sabretooth", "magneto", "nightcrawler", "rogue", "forge", "juggernaut", "psylocke", "havok", "lady deathstrike", "betsy",
    "bishop", "dark phoenix", "sentinel a", "sentinel b", "bastion", "blob", "pyro"
};
char *cpNo_Controller_Msg[3] = {
    "no controllers have been connected", "to Playstation 2. please reinsert the",
    "controller to continue with the game."
};
char *cpMiss_Controller0_Msg[3] = {
    "The controller in controller port 1", "has been removed. Please reinsert the",
    "controller to continue with the game."
};
char *cpMiss_Controller1_Msg[3] = {
    "The controller in controller port 2", "has been removed. Please reinsert the",
    "controller to continue with the game."
};
char *cpPanel_Char_Names[25] = {
    "cyclops", "wolverine", "gambit", "storm", "beast", "phoenix", "toad", "mystique", "sabretooth", "magneto",
    "nightcrawler", "rogue", "forge", "juggernaut", "psylocke", "havok", "lady deathstrike", "betsy", "bishop",
    "dark phoenix", "sentinel a", "sentinel b", "bastion", "blob", "pyro"
};
