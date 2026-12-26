// Backgrnd.cpp -- the arenas: their lights, what happens in each of them, and which of their objects are hidden

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

char gArenaNoClip_f = 0;
int viewing_arc;
int numOfArenaSubs;
static struct_light players_light[4];

/*
================
SetSubsHiddenFlag

Sets bits in the flags of one of the arena's objects, which is hidden while it has any. A negative flag takes away the bits that it doesn't have: ~3
for 1 and 2
================
*/
void SetSubsHiddenFlag(int obj, int flag)
{
    px_assert((obj >= 0) && (obj < numOfArenaSubs) && (obj < sizeof(arena_subs_hidden_f) / sizeof(arena_subs_hidden_f[0])),
            "((obj >= 0) && (obj < numOfArenaSubs) && (obj < ARRAYCOUNT( arena_subs_hidden_f )) )", "Invalid object to be hidden",
            __FILE__, __FUNCTION__, 93);

    if (bPxAssertion)
    {
        if (flag < 0)
        {
            arena_subs_hidden_f[obj] &= flag;
        }
        else
        {
            arena_subs_hidden_f[obj] |= flag;
        }
    }
}

/*
================
CheckSubsHiddenFlag

Returns the flags of one of the arena's objects, or -1 when there can't be such an object
================
*/
int CheckSubsHiddenFlag(int obj)
{
    px_assert(obj < sizeof(arena_subs_hidden_f) / sizeof(arena_subs_hidden_f[0]),
            "(obj < ARRAYCOUNT( arena_subs_hidden_f ) )", "Overflow arena_subs_hidden_f[]",
            __FILE__, __FUNCTION__, 121);
    if (!bPxAssertion)
    {
        return -1;
    }

    px_assert((obj >= 0) && (obj < numOfArenaSubs), "(obj >= 0) && (obj < numOfArenaSubs)", "Bad object to check hidden",
            __FILE__, __FUNCTION__, 126);
    return arena_subs_hidden_f[obj];
}

/*
================
InitArenaSound

Does nothing in this build
================
*/
void InitArenaSound()
{
}

struct_light G_Lights_XMansion[5] = {
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -900, 1000, -600, 1000, 0, 1000, 150, 1000, 150, 1000, 150, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -390, 1000, -500, 1000, 1000, 1000, 100, 1000, 100, 1000, 100, 1000,
        0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 60, 256, 60, 256, 60, 1000, 400, 1000, -370, 1000, 500, 1000, 100, 1000, 100, 1000, 40, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, 0, 1000, 40, 1000, 0, 1000, 60, 1000, 30, 1000, 20, 1000, 0, 1000,
        0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 0, 256, 50, 256, 50, 256, 60, 1000, 0, 1000, 1000, 1000, 0, 1000, 110, 1000, 110, 1000, 110, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};

struct_light G_Lights_Eygpt[5] = {
    {
        3, 1, 256, 50, 256, 50, 256, 70, 1000, -900, 1000, -600, 1000, 0, 1000, 52, 1000, 52, 1000, 30, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 65, 256, 50, 1000, -390, 1000, -500, 1000, 1000, 1000, 43, 1000, 43, 1000, 32, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 65, 256, 65, 1000, 400, 1000, -370, 1000, 500, 1000, 40, 1000, 40, 1000, 35, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, 0, 1000, 40, 1000, 0, 1000, 60, 1000, 30, 1000, 20, 1000, 0, 1000,
        0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 0, 256, 50, 256, 50, 256, 70, 1000, 0, 1000, 1000, 1000, 0, 1000, 110, 1000, 110, 1000, 110, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};

struct_light G_Lights_Morlock[5] = {
    {
        3, 1, 256, 50, 256, 64, 256, 61, 1000, -900, 1000, -600, 1000, 0, 1000, 33, 1000, 35, 1000, 30, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 44, 256, 48, 256, 44, 1000, -390, 1000, -500, 1000, 1000, 1000, 40, 1000, 43, 1000, 40, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 43, 256, 47, 256, 43, 1000, 400, 1000, -370, 1000, 500, 1000, 60, 1000, 70, 1000, 60, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, 0, 1000, 40, 1000, 0, 1000, 60, 1000, 30, 1000, 20, 1000, 0, 1000,
        0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 0, 256, 50, 256, 50, 256, 60, 1000, 0, 1000, 1000, 1000, 0, 1000, 110, 1000, 110, 1000, 110, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};

struct_light G_Lights_Default[5] = {
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -600, 1000, -900, 1000, 0, 1000, 150, 1000, 150, 1000, 150, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -600, 1000, -900, 1000, 0, 1000, 150, 1000, 150, 1000, 150, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -600, 1000, -900, 1000, 0, 1000, 150, 1000, 150, 1000, 150, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -600, 1000, -900, 1000, 0, 1000, 150, 1000, 150, 1000, 150, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        3, 1, 256, 50, 256, 50, 256, 50, 1000, -600, 1000, -900, 1000, 0, 1000, 150, 1000, 150, 1000, 150, 1000, 0,
        1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 1000, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};

/*
================
Initialise_Background

Takes over the lights of the arena, and those for the players
================
*/
void Initialise_Background()
{
    int i;

    switch (Background_Number)
    {
    case 4:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    case 5:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    case 6:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_XMansion[i];
        }
        break;
    case 7:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    case 8:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    case 9:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Morlock[i];
        }
        break;
    case 10:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    case 11:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Eygpt[i];
        }
        break;
    case 12:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    default:
        for (i = 0; i < 5; i++)
        {
            G_Lights[i] = G_Lights_Default[i];
        }
        break;
    }

    for (i = 0; i < 4; i++)
    {
        players_light[i] = G_Lights[i + 1];
    }
}

/*
================
UpdateManhattanArena

No shadows are drawn during two of the transitions between Manhattan's parts
================
*/
void UpdateManhattanArena()
{
    if (G_Objects[1].animation_info.current_animation == MANHATTAN_SJ10_TNZ_ANIM
            || G_Objects[1].animation_info.current_animation == MANHATTAN_SJ11_TNZ_ANIM
            || G_Objects[2].animation_info.current_animation == MANHATTAN_SJ10_TNZ_ANIM
            || G_Objects[2].animation_info.current_animation == MANHATTAN_SJ11_TNZ_ANIM)
    {
        gNoShadows = 1;
    }
    else
    {
        gNoShadows = 0;
    }
}

/*
================
UpdateSavageArena
================
*/
void UpdateSavageArena()
{
}

/*
================
UpdateXMansionArena
================
*/
void UpdateXMansionArena()
{
}

/*
================
UpdateDangerArena
================
*/
void UpdateDangerArena()
{
}

/*
================
UpdateSpaceArena
================
*/
void UpdateSpaceArena()
{
}

/*
================
UpdateMorlockArena
================
*/
void UpdateMorlockArena()
{
    if (Background_Sub_Number == 0)
    {
        tgtSet_Mip_Values(204, 100000, 0);
    }
}

/*
================
UpdateCitadelArena
================
*/
void UpdateCitadelArena()
{
}

/*
================
UpdateEgyptArena
================
*/
void UpdateEgyptArena()
{
}

/*
================
UpdateBarArena
================
*/
void UpdateBarArena()
{
}

/*
================
Update_Background

Sets the distances for smaller textures, and lets the arena do what is special about it. The parameter is the arena's number, the global of this name
================
*/
void Update_Background(int Background_Number)
{
    tgtSet_Mip_Values(300, 100000, 100000);

    if (G_Objects[0].hidden_f)
    {
        return;
    }

    switch (Background_Number)
    {
    case 4:
        UpdateManhattanArena();
        break;
    case 5:
        UpdateSavageArena();
        break;
    case 6:
        UpdateXMansionArena();
        break;
    case 7:
        UpdateDangerArena();
        break;
    case 8:
        UpdateSpaceArena();
        break;
    case 9:
        UpdateMorlockArena();
        break;
    case 10:
        UpdateCitadelArena();
        break;
    case 11:
        UpdateEgyptArena();
        break;
    case 12:
        UpdateBarArena();
        break;
    }
}

/*
================
show_arena_objects

Shows the objects of the arena again that no other flag hides than 1 and 8
================
*/
void show_arena_objects()
{
    int i;

    for (i = 0; i < numOfArenaSubs; i++)
    {
        if ((CheckSubsHiddenFlag(i) & ~9) == 0)
        {
            SetSubsHiddenFlag(i, ~27);
            arena_subs_transparency[i] = 0;
        }
    }
}

/*
================
set_arena_general_info

Takes over the number of objects of the arena that was loaded, and sets its scale to 1
================
*/
void set_arena_general_info()
{
    numOfArenaSubs = gpChunkContainer->m_iRenderChunkCount;

    bPxAssertion = numOfArenaSubs != 0;
    ASSERT_M(numOfArenaSubs != 0, 1259);
    bPxAssertion = numOfArenaSubs < MAX_NUMBER_ARENA_SUB_OBJECTS;
    ASSERT_M(numOfArenaSubs<MAX_NUMBER_ARENA_SUB_OBJECTS, 1260);

    G_Objects[0].xs = 4096.0f;
    G_Objects[0].ys = 4096.0f;
    G_Objects[0].zs = 4096.0f;
}

/*
================
AllocateArenaSubsMemory

Shows every object of the arena, and none of them transparent
================
*/
void AllocateArenaSubsMemory()
{
    memset(arena_subs_hidden_f, 0, sizeof(arena_subs_hidden_f));
    memset(arena_subs_transparency, 0, sizeof(arena_subs_transparency));
}
