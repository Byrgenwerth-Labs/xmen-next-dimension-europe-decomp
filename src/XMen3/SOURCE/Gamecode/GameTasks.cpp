// GameTasks.cpp -- a list of functions that are called once a frame; events and effects of characters enter theirs

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

#define MAX_GAME_TASKS 25               // our name

static GameTask *g_pGameTaskHeap;       // all tasks, in use or not
static GameTask *g_pGameTaskInActive;   // the list of the free ones
static GameTask *g_pGameTaskActive;     // the list of those in use, the newest first

/*
================
InitGameTaskSystem

Makes the tasks and puts all of them into the list of the free ones
================
*/
void InitGameTaskSystem()
{
    int iAllocatedSize = MAX_GAME_TASKS * sizeof(GameTask);
    GameTask *pGameTask;

    g_pGameTaskHeap = (GameTask *) MEMORY_ALLOC(LOW_MEM, iAllocatedSize, 46);

    memset(g_pGameTaskHeap, 0, iAllocatedSize);

    g_pGameTaskInActive = pGameTask = g_pGameTaskHeap;

    for (int iTask = 0; iTask < MAX_GAME_TASKS; iTask++, pGameTask++)
    {
        memset(pGameTask, 0, sizeof(*pGameTask));

        if (iTask == 0)
        {
            pGameTask->pNext = &pGameTask[1];
            pGameTask->pPrev = NULL;
        }
        else if (iTask == MAX_GAME_TASKS - 1)
        {
            pGameTask->pNext = NULL;
            pGameTask->pPrev = &pGameTask[-1];
        }
        else
        {
            pGameTask->pNext = &pGameTask[1];
            pGameTask->pPrev = &pGameTask[-1];
        }
    }

    g_pGameTaskActive = NULL;
}

/*
================
AddGameTask

Takes a free task that calls pFunction with itself, once in each UpdateGameTasks. The caller can set its pUserData, iTaskID and iKillTime; without
an iKillTime it stays until its bitDestroy is set. Returns NULL when all tasks are in use
================
*/
GameTask *AddGameTask(void (*pFunction)(_GameTask *))
{
    GameTask *pGameTask;

    if ((pGameTask = g_pGameTaskInActive) == NULL)
    {
        return NULL;
    }

    if ((g_pGameTaskInActive = pGameTask->pNext) != NULL)
    {
        g_pGameTaskInActive->pPrev = NULL;
    }
    else
    {
        // nothing under this test in the release
    }

    if (g_pGameTaskActive)
    {
        g_pGameTaskActive->pPrev = pGameTask;
        pGameTask->pNext = g_pGameTaskActive;
    }
    else
    {
        pGameTask->pNext = NULL;
    }

    g_pGameTaskActive = pGameTask;

    pGameTask->pPrev = NULL;

    pGameTask->fnUpdateHandler = pFunction;
    pGameTask->fnDestroyHandler = NULL;
    pGameTask->pUserData = NULL;
    pGameTask->iBitFlgs.bitDestroy = 0;
    pGameTask->iBitFlgs.bitPaused = 0;
    pGameTask->iActiveTime = 0;
    pGameTask->iKillTime = 0;

    return pGameTask;
}

/*
================
RemoveGameTask

Takes a task out of the active list and puts it back to the free ones. pGameTask->pNext is another one afterwards
================
*/
void RemoveGameTask(GameTask *pGameTask)
{
    GameTask *pPrevGameTask = pGameTask->pPrev;
    GameTask *pNextGameTask = pGameTask->pNext;

    if (g_pGameTaskInActive)
    {
        pGameTask->pPrev = NULL;
        pGameTask->pNext = g_pGameTaskInActive;
        g_pGameTaskInActive = pGameTask;
    }
    else
    {
        g_pGameTaskInActive = pGameTask;
        pGameTask->pPrev = NULL;
        pGameTask->pNext = NULL;
    }

    if (pPrevGameTask)
    {
        if (pNextGameTask)
        {
            pPrevGameTask->pNext = pNextGameTask;
            pNextGameTask->pPrev = pPrevGameTask;
        }
        else
        {
            pPrevGameTask->pNext = NULL;
        }
    }
    else
    {
        if (pNextGameTask)
        {
            pNextGameTask->pPrev = NULL;
            g_pGameTaskActive = pNextGameTask;
        }
        else
        {
            g_pGameTaskActive = NULL;
        }
    }
}

/*
================
UpdateGameTasks

Calls every task, or with an iTaskID other than 0 only those with that number, and removes those that are marked to be destroyed. A task whose
iKillTime is over gets a last call of its fnDestroyHandler, and goes at the next update. Returns how many tasks were called.
bitPaused has no effect
================
*/
int UpdateGameTasks(int iTaskID)
{
    int iCalledCount = 0;
    bool bCallGameTask;
    GameTask *pGameTask;
    GameTask *pGameTaskNext;

    pGameTask = g_pGameTaskActive;
    bCallGameTask = false;

    while (pGameTask)
    {
        pGameTaskNext = pGameTask->pNext;

        if (pGameTask->iBitFlgs.bitDestroy)
        {
            RemoveGameTask(pGameTask);
        }
        else if (iTaskID)
        {
            if (iTaskID == pGameTask->iTaskID)
            {
                bCallGameTask = true;
            }
        }
        else
        {
            bCallGameTask = true;
        }

        if (bCallGameTask)
        {
            if (pGameTask->fnUpdateHandler)
            {
                pGameTask->fnUpdateHandler(pGameTask);
            }

            pGameTask->iActiveTime++;

            if (pGameTask->iKillTime && pGameTask->iActiveTime >= pGameTask->iKillTime)
            {
                pGameTask->iBitFlgs.bitDestroy = 1;

                if (pGameTask->fnDestroyHandler)
                {
                    pGameTask->fnDestroyHandler(pGameTask);
                }
            }

            iCalledCount++;

            bCallGameTask = false;
        }

        pGameTask = pGameTaskNext;
    }

    return iCalledCount;
}
