// ingame_text.cpp -- the texts shown during a match

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

char *ingame_text[52] = {
    "PAUSED", "resume", "exit lesson", "exit demo", "exit match", "exit academy", "^#-Select *-Accept )-Cancel",
    "^#-Select *-Accept", "Game Over", "Retry", "Rematch", "Exit", "Exiting...", "good", "fantastic",
    "outstanding", "sensational", "spectacular", "amazing", "Xcellent!", "Xtreme!", "Xtraordinary!", "uncanny!",
    "handsome!", "Xrated!", "COUNTER!", "WINS", "CONFIRM EXIT", "Yes", "No", "No Controllers", "Connected",
    "Controller 1", "Controller 2", "Disconnected", "PRACTICE", "full supers", "action", "block", "display", "on",
    "off", "stand", "crouch", "jump", "auto", "exit practice", "Hits", "Damage", "Total", "Loading...",
    "Controller Disconnected"
};
char *InGame_Text[168] = {
    "", "PAUSED", "CONTINUE", "MOVE LIST", "CONFIRM", "GAME OVER", "choice character", "resume", "move list",
    "controller config", "exit", "quit", "yes", "no", "game over", "retry", "rematch",
    "^#-Select *-Accept )-Cancel", "^#-Select *-Accept", "^#-page *-return", "CONTROLLER CONFIG", "current set",
    "edit", "vibration", "GAME TEST", "game testing", "player win", "player draw", "player loss", "DEMO", "X-MEN|",
    "NEXT DIMENSION", "RESUME", "MOVES", "EXIT", "REMATCH", "PAUSE", "^ #", "<>", "ACCEPT", "SELECT", "BACK",
    "CYCLE", ")", "*", "PRESS START", "^ # CYCLE   <> SELECT   * CONFIRM   ) BACK",
    "^ # CYCLE   * CONFIRM   ) BACK", "^ # CYCLE   ) BACK", "<> CYCLE   * CONFIRM", "PRESS SELECT TO BEGIN",
    "PRESS SELECT TO COMPLETE", "PRESS SELECT TO STOP", "&", "(", "^", "#", "<", ">", "\203", "\204", "\205",
    "\206", "\\", "]", "PRACTICE", "full supers", "action", "block", "display", "on", "off", "stand", "crouch",
    "jump", "auto", "exit practice", "all", "text only", "super_only", "none", "TOGGLE", "OPTIONS", "dummy",
    "controller", "level one", "level two", "level three", "level four", "level five", "level six", "level seven",
    "level eight", "level nine", "level ten", "dummy action", "counter basic", "counter punch", "counter kick",
    "counter low", "throw", "tech front", "tech back", "tech up", "tech down", "tech attack", "all", "high",
    "supers", "infinite", "max", "panel display", "text only", "bars only", "key display", "sequences", "RECORD",
    "record opponent", "record player", "play normal", "play repeat", "toggle player", "toggle opponent",
    "toggle arena", "low", "? locked", "PLAYER", "OPPONENT", "ARENA", "YES", "NO", "record first", "not available",
    "sentinel invasion", "savage lands", "xavier mansion", "danger room", "asteroid m.", "morlock tunnels",
    "magneto's citadel", "apocalypse's tomb", "city bar", "place holder", "cyclops", "wolverine", "gambit",
    "storm", "beast", "phoenix", "toad", "mystique", "sabretooth", "magneto", "nightcrawler", "rogue", "forge",
    "juggernaut", "psylocke", "havok", "lady death", "psylock b", "bishop", "dark phoenix", "sentinel a",
    "sentinel b", "bastion", "blob", "pyro"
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
