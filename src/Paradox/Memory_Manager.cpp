// Memory_Manager.cpp -- the game's memory: blocks that are used like stacks, low memory from its start upwards and high memory from its end downwards

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "PxDebug.h"

int block_granularity[19] = { 128, 128, 64, 16, 16, 16, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 128, 128, 128 };
int gCurrentAllocType = -1;
int gMemoryErrorIgnore_f = 0;
static ALLOC_DEF alloc_blocks[32];
static char alloc_block_f[32];

/*
================
Memory_Initialise

Gives low and high memory the space from start to end, which they share. The other blocks have none until Memory_SetBlock
================
*/
void Memory_Initialise(char *start, char *end)
{
    int i;
    ALLOC_DEF *alloc_ptr;

    i = LOW_MEM;
    alloc_ptr = alloc_blocks;

    if ((int) start & (block_granularity[i] - 1))
    {
        start += block_granularity[i] - ((int) start & (block_granularity[i] - 1));
    }

    alloc_ptr->start = start;
    alloc_ptr->len = 0;
    alloc_ptr->ptr = start;
    alloc_ptr->left = 0;
    alloc_ptr->dir = 1;
    alloc_ptr->granularity = block_granularity[i];
    alloc_ptr->protect = 1;
    alloc_ptr->lock = 0;
    alloc_ptr->temp_ptr = (char *) -1;

    alloc_block_f[i] = 1;

    // high memory
    i++;
    alloc_ptr++;

    if ((int) end & (block_granularity[i] - 1))
    {
        end -= (int) end & (block_granularity[i] - 1);
    }

    alloc_ptr->start = end;
    alloc_ptr->len = 0;
    alloc_ptr->ptr = end;
    alloc_ptr->left = 0;
    alloc_ptr->dir = -1;
    alloc_ptr->granularity = block_granularity[i];
    alloc_ptr->protect = 0;
    alloc_ptr->lock = 0;
    alloc_ptr->temp_ptr = (char *) -1;

    alloc_block_f[i] = 1;

    // and the others
    i++;
    alloc_ptr++;

    for (; i < NUM_MEM_BLOCKS; i++, alloc_ptr++)
    {
        alloc_ptr->start = (char *) -1;
        alloc_ptr->len = 0;
        alloc_ptr->ptr = (char *) -1;
        alloc_ptr->left = 0;
        alloc_ptr->dir = 0;
        alloc_ptr->granularity = block_granularity[i];
        alloc_ptr->protect = 0;
        alloc_ptr->lock = 0;
        alloc_ptr->temp_ptr = (char *) -1;

        alloc_block_f[i] = 1;
    }
}

/*
================
Memory_AssignBlock

Takes a block that nobody uses and returns its number. MAX_MEM_BLOCKS without any
================
*/
int Memory_AssignBlock()
{
    int i;

    for (i = 0; i < MAX_MEM_BLOCKS; i++)
    {
        if (!alloc_block_f[i])
        {
            alloc_block_f[i] = 1;
            break;
        }
    }

    return i;
}

/*
================
Memory_UnAssignBlock

Gives it back
================
*/
void Memory_UnAssignBlock(int id)
{
    alloc_block_f[id] = 0;
}

/*
================
Memory_SetBlock

Gives a block its memory, length bytes from ptr on, which it hands out from the start (dir 1) or from the end (dir -1). With type -1 it takes a
block of its own. With reset, Memory_ResetBlock leaves the block alone. The three user blocks are cleared. Returns the number of the block
================
*/
int Memory_SetBlock(int type, char *ptr, int length, int dir, int reset)
{
    ALLOC_DEF *alloc_ptr;

    if (type == -1)
    {
        type = Memory_AssignBlock();
    }

    alloc_ptr = &alloc_blocks[type];

    switch (dir)
    {
    case 1:
        alloc_ptr->start = ptr;
        break;
    case -1:
        alloc_ptr->start = ptr + length;
        break;
    }

    alloc_ptr->ptr = alloc_ptr->start;
    alloc_ptr->len = length;
    alloc_ptr->left = length;
    alloc_ptr->dir = dir;
    alloc_ptr->reset = reset;

    // BUG: a block that is handed out from its end has ptr there, so the memory behind the block is cleared
    if (type >= USER1_MEM && type <= USER3_MEM)
    {
        memset(alloc_ptr->ptr, 0, length);
    }

    return type;
}

/*
================
Memory_ResetBlock

Frees all that was taken from a block, unless it was set up to stay, and clears the three user blocks. Returns where its free memory begins
================
*/
char *Memory_ResetBlock(int type)
{
    ALLOC_DEF *alloc_ptr;

    alloc_ptr = &alloc_blocks[type];

    if (alloc_ptr->start != (char *) -1 && !alloc_ptr->reset)
    {
        alloc_ptr->ptr = alloc_ptr->start;
        alloc_ptr->left = alloc_ptr->len;

        if (type >= USER1_MEM && type <= USER3_MEM)
        {
            memset(alloc_ptr->ptr, 0, alloc_ptr->len);
        }
    }

    return alloc_ptr->ptr;
}

/*
================
func_0018C840

Returns where the memory of a block begins, and its size in *length
================
*/
char *func_0018C840(int type, int *length)
{
    ALLOC_DEF *alloc_ptr;

    alloc_ptr = &alloc_blocks[type];

    *length = alloc_ptr->len;

    return alloc_ptr->start;
}

/*
================
Memory_ResetAllBlocks

The same for all blocks that have a name
================
*/
void Memory_ResetAllBlocks()
{
    int i;

    for (i = 0; i < NUM_MEM_BLOCKS; i++)
    {
        Memory_ResetBlock(i);
    }
}

/*
================
Memory_Available

How many bytes are free. For low and high memory that is what lies between them
================
*/
int Memory_Available(int type)
{
    int value;
    ALLOC_DEF *alloc_ptr;

    alloc_ptr = &alloc_blocks[type];

    switch (type)
    {
    case LOW_MEM:
        value = alloc_blocks[HIGH_MEM].ptr - alloc_ptr->ptr;
        break;
    case HIGH_MEM:
        value = alloc_ptr->ptr - alloc_blocks[LOW_MEM].ptr;
        break;
    default:
        value = alloc_ptr->left;
        break;
    }

    return value;
}

/*
================
Memory_Used

How many bytes are taken
================
*/
int Memory_Used(int type)
{
    int value;
    ALLOC_DEF *alloc_ptr;

    alloc_ptr = &alloc_blocks[type];

    switch (type)
    {
    case LOW_MEM:
        value = alloc_ptr->ptr - alloc_blocks[LOW_MEM].start;
        break;
    case HIGH_MEM:
        value = alloc_blocks[HIGH_MEM].start - alloc_ptr->ptr;
        break;
    default:
        value = alloc_ptr->len - alloc_ptr->left;
        break;
    }

    return value;
}

/*
================
Memory_AllocBlock

Takes length bytes, rounded up to the granularity of the block, and returns their address. file, function and line say who asks; nothing reads them.
Bit 5 of type marks temporary memory. PROTECTED_LOW_MEM is low memory that has to be taken before any other. Without room it returns NULL, or -1
when gMemoryErrorIgnore_f is set
================
*/
char *Memory_AllocBlock(int type, int length, char *file, char *function, int line)
{
    char *ptr;
    int orig_type;
    int flags;
    int alloc_flag;
    ALLOC_DEF *alloc_ptr;
    int available;

    alloc_flag = 0;

    flags = type;
    type &= 0x1F;
    orig_type = type;

    if (type == PROTECTED_LOW_MEM)
    {
        type = LOW_MEM;
    }

    alloc_ptr = &alloc_blocks[type];

    ptr = NULL;

    if (length & (alloc_ptr->granularity - 1))
    {
        length += alloc_ptr->granularity - (length & (alloc_ptr->granularity - 1));
    }

    available = Memory_Available(type);
    if (available >= length)
    {
        if (flags & 0x20 && alloc_ptr->temp_ptr == (char *) -1)
        {
            alloc_ptr->temp_ptr = alloc_ptr->ptr;
        }

        switch (alloc_ptr->dir)
        {
        case 1:
            ptr = alloc_ptr->ptr;
            alloc_ptr->ptr += length;
            alloc_flag = 1;
            break;
        case -1:
            alloc_ptr->ptr -= length;
            ptr = alloc_ptr->ptr;
            alloc_flag = 1;
            break;
        }

        switch (orig_type)
        {
        case LOW_MEM:
            alloc_ptr->protect = 0;
            break;
        case PROTECTED_LOW_MEM:
            // with other low memory taken already it isn't protected
            if (alloc_ptr->protect)
            {
                alloc_ptr->start = alloc_ptr->ptr;
            }
            break;
        }

        if (alloc_ptr->len && alloc_flag)
        {
            alloc_ptr->left -= length;
        }
    }

    if (!alloc_flag)
    {
        if (gMemoryErrorIgnore_f)
        {
            ptr = (char *) -1;
        }
    }

    return ptr;
}

/*
================
Memory_CurrentBlock

The address that the next piece of a block begins at or, in high memory, ends at
================
*/
char *Memory_CurrentBlock(int type)
{
    ALLOC_DEF *alloc_ptr;

    if (type == PROTECTED_LOW_MEM)
    {
        type = LOW_MEM;
    }

    alloc_ptr = &alloc_blocks[type];

    return alloc_ptr->ptr;
}

/*
================
Memory_FreeBlock

Gives the last length bytes back that were taken from a block. The pieces have to be freed in the opposite order. Returns where its free memory begins
================
*/
char *Memory_FreeBlock(int type, int length, char *file, char *function, int line)
{
    int flags;
    ALLOC_DEF *alloc_ptr;

    flags = type;
    type &= 0x1F;

    alloc_ptr = &alloc_blocks[type];

    if (length & (alloc_ptr->granularity - 1))
    {
        length += alloc_ptr->granularity - (length & (alloc_ptr->granularity - 1));
    }

    switch (alloc_ptr->dir)
    {
    case 1:
        alloc_ptr->ptr -= length;
        break;
    case -1:
        alloc_ptr->ptr += length;
        break;
    }

    if (alloc_ptr->len)
    {
        alloc_ptr->left += length;
    }

    if (flags & 0x20 && alloc_ptr->temp_ptr == alloc_ptr->ptr)
    {
        alloc_ptr->temp_ptr = (char *) -1;
    }

    return alloc_ptr->ptr;
}
