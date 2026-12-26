// Array_Manager.cpp -- arrays whose members are taken and given back all the time: one chain of the free ones and one of those in use

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "PxDebug.h"

signed char array_memory_type[15] = { -1, -1, 0, 1, 25, 6, 7, 8, 9, 10, 11, 12, 16, 17, 18 };
int array_count;
int protected_array_count;
void *array_list[32];

/*
================
Array_SystemInitialise

Forgets all arrays
================
*/
void Array_SystemInitialise()
{
    protected_array_count = 0;
    array_count = 0;
}

/*
================
Array_Initialise

Makes an array of count members with size bytes. array_ptr points to its header, behind which the pointer to the members stands; each member begins
with a MEMBER_HEADER. flag says where the memory comes from: 0 the caller has set the pointer, 1 the same for an array that stays when the others
are reset, 4 low memory for such an array, everything else a block of array_memory_type. destructor is for members that have none of their own
================
*/
void Array_Initialise(void *array_ptr, int count, int size, int flag, void (*destructor)(void *))
{
    int i;
    ARRAY_HEADER *header_ptr = (ARRAY_HEADER *) array_ptr;    // our name; Array_GetFirstUsedElement has it
    MEMBER_HEADER **temp_ptr;
    MEMBER_HEADER *member_ptr;

    for (i = protected_array_count; i < 32; i++)
    {
        if (!array_list[i])
        {
            break;
        }
    }

    if (i == 32)
    {
        if (G_Message_Level > 1)
        {
            printf("Error - Too many arrays registered.\n");
        }
    }
    else
    {
        array_list[i] = array_ptr;
    }

    temp_ptr = (MEMBER_HEADER **) (header_ptr + 1);

    switch (flag)
    {
    case 0:
        array_count++;
        header_ptr->flags = 0;
        break;
    case 1:
        if (array_count == 0)
        {
            protected_array_count++;
        }
        else
        {
            PX_ASSERT(1==0, 190);
        }
        header_ptr->flags = 1;
        break;
    case 4:
        if (array_count == 0)
        {
            *temp_ptr = (MEMBER_HEADER *) MEMORY_ALLOC(PROTECTED_LOW_MEM, count * size, 205);
            protected_array_count++;
        }
        else
        {
            PX_ASSERT(1==0, 211);
        }
        header_ptr->flags = 1;
        break;
    default:
        *temp_ptr = (MEMBER_HEADER *) MEMORY_ALLOC(array_memory_type[flag], count * size, 224);
        array_count++;
        header_ptr->flags = 0;
        break;
    }

    member_ptr = *temp_ptr;

    header_ptr->mem_ptr = member_ptr;
    header_ptr->total_size = size * count;
    header_ptr->free = member_ptr;
    header_ptr->used = NULL;
    header_ptr->current = NULL;
    header_ptr->size = size;
    header_ptr->free_count = count;
    header_ptr->used_count = 0;
    header_ptr->destructor = destructor;

    // BUG: the last two arguments have changed places, so nothing is cleared
    for (i = 0; i < count - 1; i++)
    {
        memset(member_ptr, size, 0);
        member_ptr->next = (char *) member_ptr + size;
        member_ptr = (MEMBER_HEADER *) member_ptr->next;
    }

    memset(member_ptr, size, 0);
    member_ptr->next = NULL;
}

/*
================
Array_UnInitialise

Forgets an array. Its memory stays
================
*/
void Array_UnInitialise(void *array_ptr)
{
    int i;

    for (i = protected_array_count; i < 32; i++)
    {
        if (array_list[i] == array_ptr)
        {
            break;
        }
    }

    if (i == 32)
    {
        if (G_Message_Level > 1)
        {
            printf("Warning - Could not find specified array in Initialization list\n");
        }
    }
    else
    {
        ((ARRAY_HEADER *) array_ptr)->mem_ptr = NULL;
        array_list[i] = NULL;
        array_count--;
    }
}

/*
================
Array_PartialSystemReset

Forgets all arrays but the protected ones
================
*/
void Array_PartialSystemReset()
{
    int i;

    for (i = protected_array_count; i < 32; i++)
    {
        if (array_list[i])
        {
            Array_UnInitialise(array_list[i]);
        }
    }
}

/*
================
Array_GetNewMember

Takes a free member, clears what follows its header and puts it into the chain of those in use. With none left, it ends one that is marked as free
or, if there is none, one with a lower priority than this. Bit 0 of flags: only a free one. Returns NULL without any. destructor can be NULL
================
*/
void *Array_GetNewMember(void *array_ptr, int priority, void (*destructor)(void *), int flags)
{
    int i;
    ARRAY_HEADER *header_ptr = (ARRAY_HEADER *) array_ptr;    // our name; Array_GetFirstUsedElement has it
    MEMBER_HEADER *member_ptr;
    MEMBER_HEADER *low_priority_ptr;

    member_ptr = (MEMBER_HEADER *) header_ptr->free;
    low_priority_ptr = NULL;

    if (member_ptr)
    {
        header_ptr->free = member_ptr->next;
        member_ptr->next = header_ptr->used;
        header_ptr->used = member_ptr;
        header_ptr->free_count--;
        header_ptr->used_count++;
    }
    else if ((flags & 1) == 0)
    {
        member_ptr = (MEMBER_HEADER *) header_ptr->used;

        for (i = 0; i < header_ptr->used_count; i++)
        {
            if (member_ptr->free)
            {
                if (member_ptr->destructor)
                {
                    (*member_ptr->destructor)(member_ptr);
                }
                member_ptr->free = 0;
                break;
            }

            if (member_ptr->priority < priority)
            {
                if (!low_priority_ptr)
                {
                    low_priority_ptr = member_ptr;
                }
            }

            member_ptr = (MEMBER_HEADER *) member_ptr->next;
        }

        if (i == header_ptr->used_count)
        {
            if (low_priority_ptr)
            {
                member_ptr = low_priority_ptr;

                if (member_ptr->destructor)
                {
                    (*member_ptr->destructor)(member_ptr);
                }
            }
            else
            {
                member_ptr = NULL;

                if (G_Message_Level > 1)
                {
                    printf("No space in array for new member.\n");
                }
            }
        }
    }

    if (member_ptr)
    {
        MEMBER_HEADER *data_ptr = member_ptr + 1;    // our name

        memset(data_ptr, 0, header_ptr->size - sizeof(MEMBER_HEADER));
        member_ptr->priority = priority;

        if (destructor)
        {
            member_ptr->destructor = destructor;
        }
        else
        {
            member_ptr->destructor = header_ptr->destructor;
        }

        member_ptr->time = g_game_frame_count;
        member_ptr->free = 0;
    }

    return member_ptr;
}

/*
================
Array_ScanMembers

Gives the members back that are marked as free, or all of them if bit 0 of flags is set. A negative time counts up to 0, which marks its member as
free. Returns how many are free
================
*/
int Array_ScanMembers(void *array_ptr, int flags)
{
    ARRAY_HEADER *header_ptr = (ARRAY_HEADER *) array_ptr;    // our name; Array_GetFirstUsedElement has it
    MEMBER_HEADER *member_ptr;
    MEMBER_HEADER *previous_ptr;

    member_ptr = (MEMBER_HEADER *) header_ptr->used;

    while (member_ptr)
    {
        if (member_ptr == header_ptr->used)
        {
            if (member_ptr->time < 0)
            {
                member_ptr->time++;
                if (member_ptr->time == 0)
                {
                    member_ptr->free = 1;
                }
            }

            if (member_ptr->free || flags & 1)
            {
                if (member_ptr->destructor)
                {
                    (*member_ptr->destructor)(member_ptr);
                }

                header_ptr->used = member_ptr->next;
                member_ptr->next = header_ptr->free;
                header_ptr->free = member_ptr;
                header_ptr->free_count++;
                header_ptr->used_count--;
                member_ptr->free = 0;
                member_ptr = (MEMBER_HEADER *) header_ptr->used;
            }
            else
            {
                previous_ptr = member_ptr;
                member_ptr = (MEMBER_HEADER *) member_ptr->next;
            }
        }
        else
        {
            if (member_ptr->free || flags & 1)
            {
                if (member_ptr->destructor)
                {
                    (*member_ptr->destructor)(member_ptr);
                }

                previous_ptr->next = member_ptr->next;
                member_ptr->next = header_ptr->free;
                header_ptr->free = member_ptr;
                header_ptr->free_count++;
                header_ptr->used_count--;
                member_ptr->free = 0;
                member_ptr = (MEMBER_HEADER *) previous_ptr->next;
            }
            else
            {
                previous_ptr = member_ptr;
                member_ptr = (MEMBER_HEADER *) member_ptr->next;
            }
        }
    }

    return header_ptr->free_count;
}

/*
================
Array_ProcessArrays

Gives the members of all arrays back that are marked as free
================
*/
void Array_ProcessArrays()
{
    int i;

    for (i = 0; i < 32; i++)
    {
        if (array_list[i])
        {
            Array_ScanMembers(array_list[i], 0);
        }
    }
}

/*
================
Array_FreeArrays

Gives all members of all arrays back
================
*/
void Array_FreeArrays()
{
    int i;

    for (i = 0; i < 32; i++)
    {
        if (array_list[i])
        {
            Array_ScanMembers(array_list[i], 1);
        }
    }
}

/*
================
Array_GetFirstUsedElement

The first member in use, and Array_GetNextUsedElement goes on from there. NULL without any
================
*/
MEMBER_HEADER *Array_GetFirstUsedElement(void *array_ptr)
{
    ARRAY_HEADER *header_ptr = (ARRAY_HEADER *) array_ptr;
    MEMBER_HEADER *member_ptr = (MEMBER_HEADER *) header_ptr->used;

    while (member_ptr && member_ptr->free)
    {
        member_ptr = (MEMBER_HEADER *) member_ptr->next;
    }

    header_ptr->current = member_ptr;

    return member_ptr;
}

/*
================
Array_GetNextUsedElement

The next one, or NULL
================
*/
MEMBER_HEADER *Array_GetNextUsedElement(void *array_ptr)
{
    ARRAY_HEADER *header_ptr = (ARRAY_HEADER *) array_ptr;
    MEMBER_HEADER *member_ptr = (MEMBER_HEADER *) header_ptr->current;

    member_ptr = (MEMBER_HEADER *) member_ptr->next;
    while (member_ptr && member_ptr->free)
    {
        member_ptr = (MEMBER_HEADER *) member_ptr->next;
    }

    header_ptr->current = member_ptr;

    return member_ptr;
}
