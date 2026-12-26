// Backgrnd.cpp -- the arenas: their lights, what happens in each of them, and which of their objects are hidden

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

// the objects of the X-Mansion that turn, and their directions
TURNING_SUB turning_subs[58] = {    // our name
    { 516, -1 }, { 517, -1 }, { 518, -1 }, { 519, -1 }, { 520, -1 }, { 521, -1 }, { 522, -1 }, { 523, -1 },
    { 524, -1 }, { 525, -1 }, { 1647, -1 }, { 1648, -1 }, { 1649, -1 }, { 1650, -1 }, { 1651, -1 }, { 1656, -1 },
    { 1657, -1 }, { 1652, -1 }, { 532, -1 }, { 533, -1 }, { 534, -1 }, { 535, -1 }, { 536, -1 }, { 537, -1 },
    { 538, -1 }, { 545, -1 }, { 546, -1 }, { 548, -1 }, { 547, -1 }, { 580, -1 }, { 581, -1 }, { 582, -1 },
    { 583, -1 }, { 584, -1 }, { 585, -1 }, { 586, -1 }, { 587, -1 }, { 588, -1 }, { 589, -1 }, { 590, -1 },
    { 591, -1 }, { 592, -1 }, { 593, -1 }, { 594, -1 }, { 595, -1 }, { 596, -1 }, { 597, -1 }, { 598, -1 },
    { 599, -1 }, { 600, -1 }, { 601, -1 }, { 602, -1 }, { 603, -1 }, { 604, -1 }, { 605, -1 }, { 606, -1 },
    { 607, -1 }, { 608, -1 }
};
int turning_subs_set_f = 0;    // our name; they have their first directions
int numOfArenaSubs;
static struct_light players_light[4];

/*
================
func_001146E0

Moves everything that is sorted by its distance: how far. The arenas set it for their parts
================
*/
void func_001146E0(float sort_adjust)
{
    G_Flags.sort_adjust = sort_adjust;
}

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
            __FILE__, 115, __FUNCTION__);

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
            __FILE__, 143, __FUNCTION__);
    if (!bPxAssertion)
    {
        return -1;
    }

    px_assert((obj >= 0) && (obj < numOfArenaSubs), "(obj >= 0) && (obj < numOfArenaSubs)", "Bad object to check hidden",
            __FILE__, 148, __FUNCTION__);
    return arena_subs_hidden_f[obj];
}

/*
================
InitArenaSound

Does nothing in this release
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
    if (Background_Sub_Number == 0)
    {
        func_001146E0(0.0f);
    }

    tgtSet_Mip_Values(189, 100000, 0, 0);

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
    if (Background_Sub_Number == 3)
    {
        func_001146E0(0.0f);
    }
}

/*
================
UpdateXMansionArena

In the last two parts of the X-Mansion the objects of turning_subs turn round all the time, each from a direction of its own
================
*/
void UpdateXMansionArena()
{
    int i;
    TURNING_SUB *sub_p;    // our name

    switch (Background_Sub_Number)
    {
    case 0:
        tgtSet_Mip_Values(180, 100000, 0, 0);
        break;
    case 3:
        tgtSet_Mip_Values(175, 100000, 0, 0);
        break;
    case 4:
        func_001146E0(1000000.0f);
        break;
    }

    sub_p = turning_subs;
    if (sub_p->sub_num >= 0 && (Background_Sub_Number == 3 || Background_Sub_Number == 4))
    {
        for (i = 0; i < 58; i++, sub_p++)
        {
            tgtGet_Sub_Object_Rotation((tgt_Object_Type *) &G_Objects[0], (tgt_Object_Type *) &tsobject, sub_p->sub_num);

            if (!turning_subs_set_f)
            {
                sub_p->angle = tsobject.yr + (rand_pete() & 63) * 64;

                do
                {
                    if (sub_p->angle > 2048)
                    {
                        sub_p->angle -= 4096;
                    }
                    if (sub_p->angle < -2048)
                    {
                        sub_p->angle += 4096;
                    }
                } while (sub_p->angle < -4096 || sub_p->angle > 4096);
            }

            sub_p->angle += 64;
            if (sub_p->angle > 2048)
            {
                sub_p->angle -= 4096;
            }

            tsobject.yr = sub_p->angle;
            tgtSet_Sub_Object_Rotation((tgt_Object_Type *) &G_Objects[0], (tgt_Object_Type *) &tsobject, sub_p->sub_num);
        }

        turning_subs_set_f = 1;
    }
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
    if (Background_Sub_Number == 0)
    {
        func_001146E0(70000000.0f);
    }
}

/*
================
func_00115548

Nothing calls it
================
*/
void func_00115548()
{
}

/*
================
UpdateMorlockArena

Two objects of the tunnels are hidden all the time
================
*/
void UpdateMorlockArena()
{
    if (Background_Sub_Number == 2 || Background_Sub_Number == 0)
    {
        func_001146E0(0.0f);
    }

    if (Background_Sub_Number == 0)
    {
        tgtSet_Mip_Values(204, 100000, 0, 0);
    }

    SetSubsHiddenFlag(1355, 4);
    SetSubsHiddenFlag(1356, 4);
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
    switch (Background_Sub_Number)
    {
    case 0:
        tgtSet_Mip_Values(185, 100000, 0, 0);
        break;
    case 1:
        tgtSet_Mip_Values(195, 100000, 0, 0);
        break;
    case 2:
        tgtSet_Mip_Values(350, 100000, 0, 1);
        break;
    }

    G_Flags.inc_mip_log_k = 175;
    G_Flags.inc_mip_l = 0;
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

Sets the distances for smaller textures and what is added to those that things are sorted by, and lets the arena do what is special
about it. The parameter is the arena's number, the global of this name
================
*/
void Update_Background(int Background_Number)
{
    tgtSet_Mip_Values(400, 100000, 100000, 0);
    func_001146E0(30000000.0f);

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
func_00115798

Switches the reflections in the floor on in the parts of the arenas that have some, while the arena can be seen
================
*/
void func_00115798()
{
    int reflection_f = 0;

    if (G_Objects[0].hidden_f)
    {
        func_001A3840(0);
        return;
    }

    switch (Background_Number)
    {
    case 4:
        break;
    case 5:
        reflection_f = Background_Sub_Number == 3;
        break;
    case 6:
        if (Background_Sub_Number == 4 || Background_Sub_Number == 0)
        {
            reflection_f = 1;
        }
        break;
    case 7:
        reflection_f = Background_Sub_Number == 0;
        break;
    case 8:
        reflection_f = Background_Sub_Number == 1;
        break;
    case 9:
        reflection_f = Background_Sub_Number == 2;
        break;
    case 10:
        break;
    case 11:
        break;
    case 12:
        break;
    }

    func_001A3840(reflection_f);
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
    ASSERT_M(numOfArenaSubs != 0, 1534);
    bPxAssertion = numOfArenaSubs < MAX_NUMBER_ARENA_SUB_OBJECTS;
    ASSERT_M(numOfArenaSubs<MAX_NUMBER_ARENA_SUB_OBJECTS, 1535);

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
