// Async_Manager.cpp -- loads a list of files from the disc while the game runs: one step in each frame

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

ASYNC_DEF async_info;

/*
================
Async_InitList

Begins a new list of files
================
*/
void Async_InitList()
{
    async_info.file = async_info.list;
    async_info.count = 0;
}

/*
================
Async_AddToLoadList

Adds a file to the list. ptr is the place for it, or NULL to take it from the memory block mem. func is called with the entry when the file is
there, and again in each frame until it returns something else than 0
================
*/
void Async_AddToLoadList(int file, char *ptr, int mem, void *data, int (*func)(ASYNC_FILE_DEF_tag *), ASYNC_FLAGS flags)
{
    async_info.file->file = file;
    async_info.file->ptr = ptr;
    async_info.file->mem = mem;
    async_info.file->data = data;
    async_info.file->func = func;
    async_info.file->flags = flags;

    async_info.file++;
    async_info.count++;

    if (async_info.count >= 200)
    {
        printf("Async File Buffer Overflow !!!!\n");
    }
    else
    {
        async_info.file->file = -1;
    }
}

/*
================
Async_InitLoad

Starts to load the list from its first file
================
*/
void Async_InitLoad()
{
    async_info.flag = 1;
    async_info.file = async_info.list;
    async_info.state = 0;
}

/*
================
Async_DataLoad

The next step for the file whose turn it is. async_info.state: 0 starts to load it, 1 waits for it, 3 hands it to its function, 4 goes on to the
next one. async_info.flag is 0 when the list is done
================
*/
void Async_DataLoad()
{
    static int org_size = 0;    // nothing reads it
    int val;

    if (async_info.flag)
    {
        switch (async_info.state)
        {
        case 0:
            async_info.file->length = GetAsyncFileSize(async_info.file->file);
            org_size = async_info.file->length;

            if (async_info.file->mem == HIGH_MEM)
            {
                // whole sectors
                async_info.file->length = ((async_info.file->length + 2047) >> 11) << 11;
            }

            if (!async_info.file->ptr)
            {
                async_info.file->ptr = MEMORY_ALLOC(async_info.file->mem, async_info.file->length, 230);
            }

            StartAsyncLoadFile(async_info.file->ptr);
            async_info.state++;
            break;
        case 1:
            val = AsyncLoadStatus();
            if (val == 0)
            {
                async_info.state++;
            }
            else if (val == -1)
            {
                // an error: once more
                async_info.state--;
            }
            break;
        case 2:
            async_info.state++;
            break;
        case 3:
            if (async_info.file->func)
            {
                if (!(*async_info.file->func)(async_info.file))
                {
                    break;
                }
            }
            async_info.state++;
            break;
        case 4:
            async_info.file++;
            if (async_info.file->file != -1)
            {
                async_info.state = 0;
            }
            else
            {
                async_info.flag = 0;
            }
            break;
        }
    }
}

/*
================
Async_BlockDataLoad

Loads the rest of the list at once
================
*/
void Async_BlockDataLoad()
{
    do
    {
        Async_DataLoad();
        WaitForAFrame();
    }
    while (async_info.flag);
}
