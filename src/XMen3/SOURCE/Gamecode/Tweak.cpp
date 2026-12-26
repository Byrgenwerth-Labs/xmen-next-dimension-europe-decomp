// Tweak.cpp -- takes the files of a fighter and of the arena apart: animations, their events, the nodes of the moves, and the values for the
// computer's play

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int reload_data_f = 0;
button_node_tag *node_array_store;
event_type *event_start_pointers[36];
event_type *event_end_pointers[36];
char *shared_data_ptr;
char *arena_data_ptr;
char *charac_data_ptr[];
char *last_loaded_event_ptr;
TWEAK_INFO_DEF tweak_info_list[2];

/*
================
load_naturals

The natural values of a fighter stand behind the first four bytes
================
*/
void load_naturals(int chr, char *ptr1)
{
    ptr1 += 4;
    G_Objects[chr + 1].natural_p = (struct_natural *) ptr1;
}

/*
================
init_event_data
================
*/
void init_event_data()
{
    memset(event_start_pointers, 0, sizeof(event_start_pointers));
    memset(event_end_pointers, 0, sizeof(event_end_pointers));
    node_array_store = NULL;
}

/*
================
load_events

Copies the events of all animations of a type into the memory block mem. ptr2 has the number of the first event for each animation. Behind the last
list there is room for more
================
*/
void load_events(int charac, int type, char *ptr1, int ptr1_len, char *ptr2, int mem)
{
    int start_anim;
    int last_anim;
    int i;
    event_type *start_event_p;
    event_type *last_event_p;
    int *t_p;

    start_anim = absolute_anim_ranges_start[type];
    last_anim = absolute_anim_ranges_end[type] - 1;

    start_event_p = (event_type *) Memory_CurrentBlock(mem);
    event_start_pointers[type] = start_event_p;

    t_p = (int *) ptr2;
    for (i = start_anim; i <= last_anim; i++)
    {
        event_pointers[i] = &start_event_p[*t_p++];
    }

    last_event_p = event_pointers[last_anim];

    memcpy(start_event_p, ptr1, (last_event_p - start_event_p + EXTRA_EVENTS) * sizeof(event_type));

    i = 0;
    while (last_event_p->event)
    {
        last_event_p++;
        i++;
        PX_ASSERT(i < (EXTRA_EVENTS-1), 294);
    }

    last_event_p->event = 0;

    event_end_pointers[type] = last_event_p + 1;

    MEMORY_ALLOC(mem, (int) event_end_pointers[type] - (int) event_start_pointers[type], 311);
}

/*
================
unload_events
================
*/
void unload_events(int type)
{
    if (event_start_pointers[type])
    {
        event_start_pointers[type] = NULL;
        event_end_pointers[type] = NULL;
    }
}

/*
================
load_nodes

Copies the nodes of the moves into the memory block mem, and finds the first of each kind
================
*/
button_node_tag *load_nodes(int type, char *ptr, int len, int mem)
{
    character_node_base_p = (button_node_tag *) MEMORY_ALLOC(mem, len, 352);
    memcpy(character_node_base_p, ptr, len);

    return find_main_nodes(type, character_node_base_p);
}

/*
================
unload_nodes
================
*/
void unload_nodes()
{
    node_array_p = node_array_store;
}

/*
================
Get_Section_Length

How long a section of a file is
================
*/
int Get_Section_Length(int sec, int *file_offsets)
{
    return file_offsets[sec + 1] - file_offsets[sec];
}

/*
================
SetKeepData

The file with what stays in memory for a fighter: animations, natural values, and values for the computer's play. It begins with the number of its
sections and their places
================
*/
void SetKeepData(int i)
{
    int a;
    int count;
    int start;
    int end;
    anim_info_struct *ptr;
    char *dataptr;
    int *file_count;
    int *file_offsets;

    file_count = (int *) loading_file->ptr;
    file_offsets = file_count + 1;

    PX_ASSERT(*file_count == 2 || *file_count == 3, 395);

    dataptr = (char *) &file_offsets[*file_count + 1];

    start = absolute_anim_ranges_start[G_Objects[i + 1].character_type];
    end = absolute_anim_ranges_end[G_Objects[i + 1].character_type];
    count = end - start;
    ptr = (anim_info_struct *) (dataptr + file_offsets[0]);

    for (a = 0; a < count; a++)
    {
        anim_p_info[start + a] = ptr++;
    }

    load_naturals(i, dataptr + file_offsets[1]);
    Load_AI_Data(i, dataptr + file_offsets[2]);
}

/*
================
NewSetAnimationTriggers

The animations of the arena or of the shared file. That they are loaded again doesn't change where they are
================
*/
void NewSetAnimationTriggers(int type)
{
    int a;
    int count;
    int start;
    int end;
    anim_info_struct *ptr;
    char *mem_ptr;

    start = absolute_anim_ranges_start[type];
    end = absolute_anim_ranges_end[type];
    count = end - start;

    mem_ptr = async_info.file->ptr;

    if (!reload_data_f)
    {
        if (type == 26)
        {
            shared_data_ptr = mem_ptr;
        }
        else
        {
            arena_data_ptr = mem_ptr;
        }
    }

    ptr = (anim_info_struct *) mem_ptr;

    for (a = 0; a < count; a++)
    {
        anim_p_info[start + a] = ptr++;
    }
}

/*
================
NewSetEventData

The events come in two files. This one has the events, the next one where each animation's begin
================
*/
void NewSetEventData(int type)
{
    last_loaded_event_ptr = async_info.file->ptr;
}

/*
================
NewSetEventPointers
================
*/
void NewSetEventPointers(int type)
{
    int start_anim;
    int last_anim;
    int i;
    event_type *start_event_p;
    event_type *last_event_p;
    int *t_p;

    start_anim = absolute_anim_ranges_start[type];
    last_anim = absolute_anim_ranges_end[type] - 1;

    PX_ASSERT(last_anim != -1, 686);

    start_event_p = (event_type *) last_loaded_event_ptr;
    event_start_pointers[type] = start_event_p;

    t_p = (int *) async_info.file->ptr;
    for (i = start_anim; i <= last_anim; i++)
    {
        event_pointers[i] = &start_event_p[*t_p++];
    }

    last_event_p = event_pointers[last_anim];
    while (last_event_p->event)
    {
        last_event_p++;
    }

    event_end_pointers[type] = last_event_p + 1;
}

/*
================
NewSetThrowAwayData

The file with what is copied out of it, so that its own memory is free again: the events and the nodes of a fighter
================
*/
void NewSetThrowAwayData(int charac, int mem)
{
    char *dataptr;
    int *file_count;
    int *file_offsets;

    file_count = (int *) async_info.file->ptr;
    file_offsets = file_count + 1;

    PX_ASSERT(*file_count == 3, 732);

    dataptr = (char *) &file_offsets[*file_count + 1];

    load_events(charac, G_Objects[charac + 1].character_type, dataptr + file_offsets[0], Get_Section_Length(0, file_offsets),
            dataptr + file_offsets[1], mem);

    tweak_info_list[charac].node_p =
        load_nodes(G_Objects[charac + 1].character_type, dataptr + file_offsets[2], Get_Section_Length(2, file_offsets), mem);

    if (G_Message_Level > 2)
    {
        printf("Character: %s\n", character_text[G_Objects[charac + 1].character_type]);
    }
}

/*
================
NewSetKeepData

SetKeepData for a file that was loaded in the background
================
*/
void NewSetKeepData(int charac)
{
    int a;
    int count;
    int start;
    int end;
    anim_info_struct *ptr;
    char *dataptr;
    int *file_count;
    int *file_offsets;

    file_count = (int *) async_info.file->ptr;
    file_offsets = file_count + 1;

    PX_ASSERT(*file_count == 2 || *file_count == 3, 783);

    dataptr = (char *) &file_offsets[*file_count + 1];

    start = absolute_anim_ranges_start[G_Objects[charac + 1].character_type];
    end = absolute_anim_ranges_end[G_Objects[charac + 1].character_type];
    count = end - start;
    ptr = (anim_info_struct *) (dataptr + file_offsets[0]);

    tweak_info_list[charac].anim_sets_p = ptr;

    for (a = 0; a < count; a++)
    {
        anim_p_info[start + a] = ptr++;
    }

    load_naturals(charac, dataptr + file_offsets[1]);
    Load_AI_Data(charac, dataptr + file_offsets[2]);
}

/*
================
NewClearAnimationEventData

A player's fighter is going to be unloaded. If the other player has the same one, the shared tables are moved over to that player's copy
================
*/
void NewClearAnimationEventData(int player)
{
    int i;
    int start;
    int end;
    int diff;
    int type;

    type = G_Objects[player + 1].character_type;

    start = absolute_anim_ranges_start[type];
    end = absolute_anim_ranges_end[type];

    if (type == G_Objects[(player ^ 1) + 1].character_type)
    {
        diff = (int) tweak_info_list[player ^ 1].anim_sets_p - (int) anim_p_info[start];

        for (i = start; i < end; i++)
        {
            anim_p_info[i] = (anim_info_struct *) ((int) anim_p_info[i] + diff);
            event_pointers[i] = (event_type *) ((int) event_pointers[i] + diff);
        }

        diff = (int) tweak_info_list[player ^ 1].node_p - (int) Node_Types[type][0];

        for (i = 0; i < 7; i++)
        {
            if (Node_Types[type][i])
            {
                Node_Types[type][i] = (button_node_tag *) ((int) Node_Types[type][i] + diff);
            }
        }
    }
    else
    {
        for (i = start; i < end; i++)
        {
            anim_p_info[i] = NULL;
            event_pointers[i] = NULL;
        }

        for (i = 0; i < 7; i++)
        {
            Node_Types[type][i] = NULL;
        }
    }

    G_Objects[player + 1].current_button_node_p = NULL;
    G_Objects[(player ^ 1) + 1].current_button_node_p = NULL;
}

/*
================
setup_per_ch_loads
================
*/
void setup_per_ch_loads()
{
    joy_block = 0;
    joy_jump = 0x1000;
    joy_crouch = 0x4000;
    joy_toggle = 1;

    setup_events();
}
