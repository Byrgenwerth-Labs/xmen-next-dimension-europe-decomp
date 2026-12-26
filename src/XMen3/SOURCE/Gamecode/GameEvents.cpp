// GameEvents.cpp -- the events of an arena: a character comes into a region and objects begin to move, to turn, to appear or to vanish
//
// An arena has up to 32 events. Its model file says by the variables of the objects (PMEVar_EventGroup and so on) which events an object belongs to,
// what starts them, and what they do with it. Every object has an entry in g_TestGEGC, and every event a list of entries. SetSubsHiddenFlag hides or
// shows an object: a positive number sets bits of arena_subs_hidden_f, a negative one keeps only the bits that it has

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

#define NUM_SYSTEM_EVENTS 32            // our name; as many as an object has bits for its groups

int g_iGameEventCount = 0;
GameEvent *g_pGameEvents = NULL;
GameEvent *g_pGameEventLast = NULL;
bool g_bGameEvent_FullReset = false;    // resets all events in the next frame
bool g_bGameEvent_Test = false;
_GameEventGameChunk g_TestGEGC[MAX_GAME_EVENT_GAME_CHUNKS];
int gTest_extras_on;                    // starts the events with special objects, see start_peds

/*
================
InitGameEventsSystem

Makes the 32 events, still without objects, and has them updated in every frame
================
*/
void InitGameEventsSystem()
{
    g_iGameEventCount = 0;
    g_pGameEvents = NULL;
    g_pGameEventLast = NULL;

    GameEventsInit_System(NUM_SYSTEM_EVENTS);

    AddGameTask(GameEvents_Update);
}

/*
================
GameEventsInit_System

Makes iSystemEventsCount new events and puts them behind the ones that are there. Their iSystemEventID counts from 0
================
*/
void GameEventsInit_System(int iSystemEventsCount)
{
    GameEvent *pGameEvent;
    int iBufferSize = iSystemEventsCount * sizeof(GameEvent);

    pGameEvent = (GameEvent *) MEMORY_ALLOC(LOW_MEM, iBufferSize, 126);

    memset(pGameEvent, 0, iBufferSize);

    if (!g_pGameEvents)
    {
        g_pGameEvents = pGameEvent;
    }
    else
    {
        g_pGameEventLast->pNext = pGameEvent;
    }

    for (int iObj = 0; iObj < iSystemEventsCount; iObj++)
    {
        pGameEvent->flags.bitActive = 0;
        pGameEvent->eTriggerMethod = GAME_EVENT_TRIGGER_PLAYER_ANY_BOUND;
        pGameEvent->iActiveTimer = 0;
        pGameEvent->iInActiveTimer = 0;
        pGameEvent->iSystemEventID = iObj;
        pGameEvent->pGameChunks = NULL;
        pGameEvent->iTriggerGameChunkID = -1;

        if (iSystemEventsCount - 1 > iObj)
        {
            pGameEvent->pNext = &pGameEvent[1];
        }
        else
        {
            g_pGameEventLast = pGameEvent;
            pGameEvent->pNext = NULL;
        }
        pGameEvent++;
    }
}

/*
================
GameEvents_VariableSetup

Sets up the events of a new arena from the variables of its objects. The groups come first, because all others look for the objects in the events'
lists
================
*/
void GameEvents_VariableSetup()
{
    VarLink *pVL = gpVarLink;

    GameEventsSetup_SystemGroup((VarList_EventGroup *) pVL->m_pVarLists[PMEVAR_EVENTGROUP], pVL->m_iVarCount[PMEVAR_EVENTGROUP]);

    GameEventsSetup_SystemTriggerFlags((VarList_EventTriggerFlags *) pVL->m_pVarLists[PMEVAR_EVENTTRIGGERFLAGS],
            pVL->m_iVarCount[PMEVAR_EVENTTRIGGERFLAGS]);

    GameEventsSetup_SystemObjectFlags((VarList_EventObjectFlags *) pVL->m_pVarLists[PMEVAR_EVENTOBJECTFLAGS],
            pVL->m_iVarCount[PMEVAR_EVENTOBJECTFLAGS]);

    GameEventsSetup_SystemSplineFlags((VarList_EventSplineFlags *) pVL->m_pVarLists[PMEVAR_EVENTSPLINEFLAGS],
            pVL->m_iVarCount[PMEVAR_EVENTSPLINEFLAGS]);

    GameEventsSetup_SystemEffects((VarList_EventEffects *) pVL->m_pVarLists[PMEVAR_EVENTEFFECTS], pVL->m_iVarCount[PMEVAR_EVENTEFFECTS]);

    GameEventsSetup_Visible((VarList_Visible *) pVL->m_pVarLists[PMEVAR_VISIBLE], pVL->m_iVarCount[PMEVAR_VISIBLE]);
}

/*
================
GameEventsSetup_Visible

Hides the objects that the model file marks as hidden
================
*/
void GameEventsSetup_Visible(VarList_Visible *pVisibleList, int iCount)
{
    if (!pVisibleList || iCount == 0)
    {
        return;
    }

    for (int iObj = 0; iObj < iCount; iObj++, pVisibleList++)
    {
        if (gpChunkContainer->IsGameChunkPtrASpline(pVisibleList->iChunkIndex))
        {
            continue;
        }
        else if (pVisibleList->iVisible.bitHidden)
        {
            SetSubsHiddenFlag(pVisibleList->iRenderedObjectIndex, 0x20);
        }
    }
}

/*
================
GameEventsSetup_SystemGroup

Makes an entry for each object that belongs to an event, with its place and rotation at the start, and puts it into the list of every event whose bit
is set. An entry has only one pNext: when an object belongs to two events, whatever comes behind it in one list is in the other one, too
================
*/
void GameEventsSetup_SystemGroup(VarList_EventGroup *pEventGroupList, int iCount)
{
    GameEvent *pGameEvent;
    int iObj;
    int iGroup;
    int iChunkIndex;
    int iGroupBits;
    GameEventGameChunk *pGEGameChunk;
    GameEventGameChunk *pGEThisGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;
    GameEventGameChunk *pPreAllocatedGEGC;

    if (!pEventGroupList || iCount == 0)
    {
        return;
    }

    printf(" NUMBER OF EVENT GROUPED OBJECTS : %d\n", iCount);
    pPreAllocatedGEGC = g_TestGEGC;
    ASSERT_M(!(iCount>MAX_GAME_EVENT_GAME_CHUNKS), 250);

    for (iObj = 0; iObj < iCount; iObj++, pPreAllocatedGEGC++)
    {
        iChunkIndex = pEventGroupList->iChunkIndex;

        iGroupBits = *(int *) &pEventGroupList->iGroup;

        pGameChunk = &gpChunkContainer->m_pChunkContainer[iChunkIndex];

        pGEThisGameChunk = pPreAllocatedGEGC;

        pGEThisGameChunk->pNext = NULL;
        pGEThisGameChunk->pGameChunk = pGameChunk;
        pGEThisGameChunk->pGameChunkParent = gpChunkContainer->GetParentGameChunkPtr(pGameChunk->iChunkID);

        if (!gpChunkContainer->IsGameChunkPtrASpline(pGameChunk->iChunkID))
        {
            GS_Object_Type tempGS;

            tgtGet_Sub_Object_Position(G_Objects, &tempGS, pGameChunk->iChunkID, 0, 0, 0);

            pGEThisGameChunk->vecInitialPosition[0] = tempGS.x;
            pGEThisGameChunk->vecInitialPosition[1] = tempGS.y;
            pGEThisGameChunk->vecInitialPosition[2] = tempGS.z;

            Get_Sub_Object_AnglesR((tgt_Object_Type *) G_Objects, pGameChunk->iChunkID, pGEThisGameChunk->vecInitialRotation);
        }

        for (iGroup = 0; iGroup < NUM_SYSTEM_EVENTS; iGroup++)
        {
            // bit 0 isn't a group
            if (((iGroupBits >> (iGroup + 1)) & 1) == 0)
            {
                continue;
            }

            pGameEvent = g_pGameEvents;

            while (pGameEvent)
            {
                if (pGameEvent->iSystemEventID == iGroup)
                {
                    if (!pGameEvent->pGameChunks)
                    {
                        pGameEvent->pGameChunks = pGEThisGameChunk;
                    }
                    else
                    {
                        pGEGameChunk = pGameEvent->pGameChunks;

                        while (pGEGameChunk->pNext)
                        {
                            pGEGameChunk = pGEGameChunk->pNext;
                        }

                        pGEGameChunk->pNext = pGEThisGameChunk;
                    }

                    break;
                }

                pGameEvent = pGameEvent->pNext;
            }
        }

        pEventGroupList++;
    }
}

/*
================
GameEventsSetup_SystemSplineFlags

Takes over what the splines do in their events. A spline with bitReActive lets its event start again whenever it is over
================
*/
void GameEventsSetup_SystemSplineFlags(VarList_EventSplineFlags *pEventSplineFlagsList, int iCount)
{
    GameEvent *pGameEvent;
    int iObj;
    int iChunkIndex;
    GameEventGameChunk *pGEGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;

    if (!pEventSplineFlagsList || iCount == 0)
    {
        return;
    }

    for (iObj = 0; iObj < iCount; iObj++)
    {
        iChunkIndex = pEventSplineFlagsList->iChunkIndex;

        pGameChunk = &gpChunkContainer->m_pChunkContainer[iChunkIndex];

        pGameEvent = g_pGameEvents;

        while (pGameEvent)
        {
            pGEGameChunk = pGameEvent->pGameChunks;

            while (pGEGameChunk)
            {
                if (pGEGameChunk->pGameChunk == pGameChunk)
                {
                    unsigned int iBits;
                    PMEVar_EventSplineFlags esflags;        // set, but never used

                    iBits = *(unsigned int *) &pEventSplineFlagsList->iSplineFlags;
                    *(unsigned int *) &pGEGameChunk->iSplineFlags = iBits;

                    esflags = pGEGameChunk->iSplineFlags;

                    if (pEventSplineFlagsList->iSplineFlags.bitReActive)
                    {
                        pGameEvent->flags.bitReActivate = 1;
                    }
                }

                pGEGameChunk = pGEGameChunk->pNext;
            }

            pGameEvent = pGameEvent->pNext;
        }

        pEventSplineFlagsList++;
    }
}

/*
================
GameEventsSetup_SystemObjectFlags

Takes over what the events do with their objects. An object that an event shows is hidden until then, and the other way round
================
*/
void GameEventsSetup_SystemObjectFlags(VarList_EventObjectFlags *pEOFList, int iCount)
{
    GameEvent *pGameEvent;
    int iObj;
    int iChunkIndex;
    GameEventGameChunk *pGEGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;

    if (!pEOFList || iCount == 0)
    {
        return;
    }

    for (iObj = 0; iObj < iCount; iObj++)
    {
        iChunkIndex = pEOFList->iChunkIndex;

        pGameChunk = &gpChunkContainer->m_pChunkContainer[iChunkIndex];

        pGameEvent = g_pGameEvents;

        while (pGameEvent)
        {
            pGEGameChunk = pGameEvent->pGameChunks;

            while (pGEGameChunk)
            {
                if (pGEGameChunk->pGameChunk == pGameChunk)
                {
                    pGEGameChunk->iObjectFlags = pEOFList->iObjectFlags;

                    if (!gpChunkContainer->IsGameChunkPtrASpline(pGameChunk->iChunkID))
                    {
                        if (pEOFList->iObjectFlags.bitShow)
                        {
                            SetSubsHiddenFlag(pGameChunk->iChunkID, 0x10);
                        }
                        else if (pEOFList->iObjectFlags.bitHide)
                        {
                            SetSubsHiddenFlag(pGameChunk->iChunkID, ~0x18);
                        }
                    }
                }

                pGEGameChunk = pGEGameChunk->pNext;
            }

            pGameEvent = pGameEvent->pNext;
        }

        pEOFList++;
    }
}

/*
================
GameEventsSetup_SystemTriggerFlags

Takes over what starts the events. An enabled object is the region that starts its event. When it belongs to another object, that one has to come into
the region, otherwise any player
================
*/
void GameEventsSetup_SystemTriggerFlags(VarList_EventTriggerFlags *pETFList, int iCount)
{
    GameEvent *pGameEvent;
    int iObj;
    int iChunkIndex;
    GameEventGameChunk *pGEGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;

    if (!pETFList || iCount == 0)
    {
        return;
    }

    for (iObj = 0; iObj < iCount; iObj++)
    {
        iChunkIndex = pETFList->iChunkIndex;

        pGameChunk = &gpChunkContainer->m_pChunkContainer[iChunkIndex];

        pGameEvent = g_pGameEvents;

        while (pGameEvent)
        {
            pGEGameChunk = pGameEvent->pGameChunks;

            while (pGEGameChunk)
            {
                if (pGEGameChunk->pGameChunk == pGameChunk)
                {
                    pGEGameChunk->iTriggerFlags = pETFList->iTriggerFlags;

                    if (pETFList->iTriggerFlags.bitEnabled)
                    {
                        if (pETFList->iTriggerFlags.bitStartsOn)
                        {
                            pGameEvent->flags.bitActive = 1;
                        }

                        pGameEvent->iTriggerGameChunkID = iChunkIndex;

                        if (pGEGameChunk->pGameChunkParent)
                        {
                            pGameEvent->eTriggerMethod = GAME_EVENT_TRIGGER_PARENT_OBJECT;
                            pGameEvent->iTriggererGameChunkID = pGEGameChunk->pGameChunkParent->iChunkID;
                        }
                    }
                }

                pGEGameChunk = pGEGameChunk->pNext;
            }

            pGameEvent = pGameEvent->pNext;
        }

        pETFList++;
    }
}

/*
================
GameEventsSetup_SystemEffects

Takes over the effects. The mesh of an object with an effect is hidden
================
*/
void GameEventsSetup_SystemEffects(VarList_EventEffects *pEEList, int iCount)
{
    GameEvent *pGameEvent;
    int iObj;
    int iChunkIndex;
    GameEventGameChunk *pGEGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;

    if (!pEEList || iCount == 0)
    {
        return;
    }

    for (iObj = 0; iObj < iCount; iObj++)
    {
        iChunkIndex = pEEList->iChunkIndex;

        pGameChunk = &gpChunkContainer->m_pChunkContainer[iChunkIndex];

        pGameEvent = g_pGameEvents;

        while (pGameEvent)
        {
            pGEGameChunk = pGameEvent->pGameChunks;

            while (pGEGameChunk)
            {
                if (pGEGameChunk->pGameChunk == pGameChunk)
                {
                    unsigned int iBits;

                    iBits = *(unsigned int *) &pEEList->iEffects;
                    pGEGameChunk->iEffects = pEEList->iEffects;

                    if (iBits)
                    {
                        if (pGameChunk->eChunkType == ME_CHUNK_TRI_MESH || pGameChunk->eChunkType == ME_CHUNK_INSTANCE)
                        {
                            SetSubsHiddenFlag(pGameChunk->iChunkID, 0x20);
                        }
                    }
                }

                pGEGameChunk = pGEGameChunk->pNext;
            }

            pGameEvent = pGameEvent->pNext;
        }

        pEEList++;
    }
}

/*
================
GameEvent_Reset

Puts an event back to the start: its objects to their first places, shown or hidden as at the beginning. Without pGameEvent it takes the event at
place iGameEventID of the list; false when there is none
================
*/
bool GameEvent_Reset(GameEvent *pGameEvent, int iGameEventID)
{
    GameEventGameChunk *pGEGameChunk;
    int iSubObjectID;
    GS_Object_Type tempObj;

    if (!pGameEvent)
    {
        pGameEvent = g_pGameEvents;

        while (iGameEventID-- && pGameEvent)
        {
            pGameEvent = pGameEvent->pNext;
        }

        if (!pGameEvent)
        {
            return false;
        }
    }

    pGEGameChunk = pGameEvent->pGameChunks;

    pGameEvent->flags.bitActive = 0;
    pGameEvent->flags.bitFinished = 0;
    pGameEvent->flags.bitPaused = 0;
    pGameEvent->iActiveTimer = 0;

    for (int i = 0; i < 32; i++)
    {
        pGameEvent->iData[i] = 0;
    }

    while (pGEGameChunk)
    {
        pGEGameChunk->bChunkActive = false;
        pGEGameChunk->iActiveTimer = 0;

        if (pGEGameChunk->iTriggerFlags.bitStartsOn)
        {
            pGameEvent->flags.bitActive = 1;
        }

        iSubObjectID = pGEGameChunk->pGameChunk->iChunkID;

        if (!gpChunkContainer->IsGameChunkPtrASpline(iSubObjectID))
        {
            tempObj.x = pGEGameChunk->vecInitialPosition[0];
            tempObj.y = pGEGameChunk->vecInitialPosition[1];
            tempObj.z = pGEGameChunk->vecInitialPosition[2];

            tempObj.xr = pGEGameChunk->vecInitialRotation[0];
            tempObj.yr = pGEGameChunk->vecInitialRotation[1];
            tempObj.zr = pGEGameChunk->vecInitialRotation[2];

            tgtSet_Sub_Object_Position(G_Objects, &tempObj, iSubObjectID);

            if (pGEGameChunk->iObjectFlags.bitShow)
            {
                SetSubsHiddenFlag(iSubObjectID, 0x10);
            }
            else if (pGEGameChunk->iObjectFlags.bitHide)
            {
                SetSubsHiddenFlag(iSubObjectID, ~0x18);
            }
        }
        else
        {
            tempObj.model_number = 0;
        }

        pGEGameChunk = pGEGameChunk->pNext;
    }

    return true;
}

/*
================
GameEvents_Reset

Puts all events back to the start
================
*/
void GameEvents_Reset()
{
    GameEvent *pGameEvent = g_pGameEvents;

    while (pGameEvent)
    {
        GameEvent_Reset(pGameEvent, 0);
        pGameEvent = pGameEvent->pNext;
    }
}

/*
================
start_peds

guess: a test. When gTest_extras_on is set, it starts all events whose splines move a special object, for example a pedestrian
================
*/
void start_peds()
{
    GameEvent *pGameEvent;

    if (gTest_extras_on == 0)
    {
        return;
    }
    gTest_extras_on = 0;

    pGameEvent = g_pGameEvents;

    while (pGameEvent)
    {
        GameEventGameChunk *pGEGameChunk;
        int iESFlags;                       // the three flags as numbers: set, but never used
        int iEOFlags;
        int iETFlags;
        PMEVar_EventSplineFlags eESFlags;
        PMEVar_EventObjectFlags eEOFlags;
        PMEVar_EventTriggerFlags eETFlags;
        int iActiveSplineCount = 0;         // never used

        pGEGameChunk = pGameEvent->pGameChunks;

        while (pGEGameChunk)
        {
            eETFlags = pGEGameChunk->iTriggerFlags;
            iETFlags = *(int *) &eETFlags;

            eEOFlags = pGEGameChunk->iObjectFlags;
            iEOFlags = *(int *) &eEOFlags;

            eESFlags = pGEGameChunk->iSplineFlags;
            iESFlags = *(int *) &eESFlags;

            if (eESFlags.bitSpcObj1 || eESFlags.bitSpcObj2 || eESFlags.bitSpcObj3 || eESFlags.bitSpcObj4
                    || eESFlags.bitSpcObj5 || eESFlags.bitSpcObj6)
            {
                pGameEvent->iActiveTimer = 0;
                pGameEvent->iInActiveTimer = 0;
                pGameEvent->flags.bitActive = 1;
                pGameEvent->flags.bitPaused = 0;
            }

            pGEGameChunk = pGEGameChunk->pNext;
        }

        pGameEvent = pGameEvent->pNext;
    }
}

/*
================
GameEvents_Update

Runs once a frame as a game task: updates the events that are active and looks whether the others start. An event that is finished stays so
================
*/
void GameEvents_Update(GameTask *pGameTask)
{
    GameEvent *pGameEvent;

    if (intro_f)
    {
        return;
    }

    if (g_bGameEvent_FullReset == true)
    {
        g_bGameEvent_FullReset = false;
        GameEvents_Reset();
    }

    start_peds();

    pGameEvent = g_pGameEvents;

    while (pGameEvent)
    {
        if (pGameEvent->flags.bitFinished)
        {
            // nothing under this test in the release
        }
        else if (pGameEvent->flags.bitActive)
        {
            GameEventUpdate_System(pGameEvent);
        }
        else
        {
            GameEventCheck_System(pGameEvent);
        }

        pGameEvent = pGameEvent->pNext;
    }
}

/*
================
GameEventUpdate_System

Goes on with an active event by one frame. First come the splines, which move their parent or a special object along; then the meshes, which turn,
follow their parent, or are one picture of an animation that is shown by hiding and showing meshes in turn. The event ends when neither a spline nor
such an animation goes on
================
*/
void GameEventUpdate_System(GameEvent *pGameEvent)
{
    GameEventGameChunk *pGEGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;
    int iESFlags;                           // the flags as numbers; only the bits of iESFlags are asked for
    int iEOFlags;    // never read
    int iETFlags;    // never read
    PMEVar_EventSplineFlags eESFlags;
    PMEVar_EventObjectFlags eEOFlags;
    PMEVar_EventTriggerFlags eETFlags;
    int iActiveSplineCount;
    int iChunkActiveTime;
    bool bChunkActive;                      // set, but never used
    bool bAlive;
    int iDataRegCount;

    if (pGameEvent->flags.bitPaused)
    {
        return;
    }

    iActiveSplineCount = 0;

    pGEGameChunk = pGameEvent->pGameChunks;

    if (pGameEvent->iActiveTimer == 0)
    {
        GameEvents_StartEvent(pGameEvent);
    }

    bAlive = false;
    iDataRegCount = 0;

    while (pGEGameChunk)
    {
        pGameChunk = pGEGameChunk->pGameChunk;
        bChunkActive = pGEGameChunk->bChunkActive;
        iChunkActiveTime = pGEGameChunk->iActiveTimer;

        eETFlags = pGEGameChunk->iTriggerFlags;
        iETFlags = *(int *) &eETFlags;

        eEOFlags = pGEGameChunk->iObjectFlags;
        iEOFlags = *(int *) &eEOFlags;

        eESFlags = pGEGameChunk->iSplineFlags;
        iESFlags = *(int *) &eESFlags;

        switch (pGameChunk->eChunkType)
        {
        case ME_CHUNK_SPLINE:
            {
                GAME_CHUNK_SPLINE *pSpline;

                if ((pSpline = (GAME_CHUNK_SPLINE *) pGameChunk->pData) != NULL)
                {
                    int iSplineState;
                    int iSplineChunk;

                    iSplineState = SPLINE_ACTIVE;
                    iSplineChunk = pGameChunk->iChunkID;

                    if (iESFlags & 0x3F000)    // bitSpcObj1 to bitSpcObj6
                    {
                        int iSpecialObjType;
                        GS_Object_Type *pGSPed;

                        iSpecialObjType = 0;

                        pGEGameChunk->iSplineFlags.bitLoop = 1;

                        if (eESFlags.bitSpcObj1)
                        {
                            iSpecialObjType |= 1;
                        }
                        if (eESFlags.bitSpcObj2)
                        {
                            iSpecialObjType |= 2;
                        }
                        if (eESFlags.bitSpcObj3)
                        {
                            iSpecialObjType |= 4;
                        }
                        if (eESFlags.bitSpcObj4)
                        {
                            iSpecialObjType |= 8;
                        }
                        if (eESFlags.bitSpcObj5)
                        {
                            iSpecialObjType |= 0x10;
                        }
                        if (eESFlags.bitSpcObj6)
                        {
                            iSpecialObjType |= 0x20;
                        }

                        pGSPed = Spline_GetSpecialObj(iSpecialObjType);

                        if (pGSPed)
                        {
                            pGSPed->x = pGEGameChunk->fStore[0];
                            pGSPed->y = pGEGameChunk->fStore[1];
                            pGSPed->z = pGEGameChunk->fStore[2];

                            iSplineState = Spline_SpecialControllerUpdate(iSpecialObjType, iSplineChunk, pGEGameChunk->iSplineFlags,
                                    iChunkActiveTime);

                            pGEGameChunk->fStore[0] = pGSPed->x;
                            pGEGameChunk->fStore[1] = pGSPed->y;
                            pGEGameChunk->fStore[2] = pGSPed->z;

                            if (g_iCurrentPedVert != pGEGameChunk->iStore[0])
                            {
                                pGEGameChunk->iStore[0] = g_iCurrentPedVert;
                                if (g_iCurrentPedVert == 0 || g_iCurrentPedVert >= pSpline->iPointCount)
                                {
                                    iSplineState = SPLINE_RESTARTED;
                                    g_iSplineTempData = 0;
                                    pGEGameChunk->iStore[0] = 0;
                                    pGEGameChunk->fStore[0] = pSpline->pPoints->x;
                                    pGEGameChunk->fStore[1] = pSpline->pPoints->y;
                                    pGEGameChunk->fStore[2] = pSpline->pPoints->z;
                                }
                                Spline_SetInitialYR(pSpline, pGSPed, g_iCurrentPedVert, g_iCurrentPedVert + 1);
                            }
                        }
                    }
                    else if (pSpline->iParentChunkID != -1)
                    {
                        int iParentChunk;

                        iParentChunk = pSpline->iParentChunkID;
                        iSplineState = Spline_ControllerUpdate(iParentChunk, iSplineChunk, pGEGameChunk->iSplineFlags, iChunkActiveTime);
                    }

                    switch (iSplineState)
                    {
                    case SPLINE_ACTIVE:
                        iActiveSplineCount++;
                        break;
                    case SPLINE_RESTARTED:
                        iChunkActiveTime = g_iSplineTempData;
                        bAlive = true;
                        break;
                    default:
                        break;
                    }
                }
            }
            break;
        default:
            break;
        }

        pGEGameChunk->iActiveTimer = iChunkActiveTime;

        pGEGameChunk = pGEGameChunk->pNext;
    }

    pGEGameChunk = pGameEvent->pGameChunks;

    while (pGEGameChunk)
    {
        pGameChunk = pGEGameChunk->pGameChunk;
        iChunkActiveTime = pGEGameChunk->iActiveTimer;

        eEOFlags = pGEGameChunk->iObjectFlags;
        iEOFlags = *(int *) &eEOFlags;
        eESFlags = pGEGameChunk->iSplineFlags;
        iESFlags = *(int *) &eESFlags;

        switch (pGameChunk->eChunkType)
        {
        case ME_CHUNK_TRI_MESH:
            {
                GAME_CHUNK_MESH *pMesh;
                GAME_CHUNK_CONTAINER *pParent;

                if ((pMesh = (GAME_CHUNK_MESH *) pGameChunk->pData) != NULL)
                {
                    float fRotSpeed = 0.0f;

                    if (eEOFlags.bitVel1)
                    {
                        fRotSpeed = 0.03125f;
                    }
                    else if (eEOFlags.bitVel2)
                    {
                        fRotSpeed = 0.0625f;
                    }
                    else if (eEOFlags.bitVel3)
                    {
                        fRotSpeed = 0.125f;
                    }
                    else if (eEOFlags.bitVel4)
                    {
                        fRotSpeed = 0.25f;
                    }

                    if (pGEGameChunk->iObjectFlags.bitAnimSwch)
                    {
                        if (iDataRegCount < 32)
                        {
                            if (arena_subs_hidden_f[pGameChunk->iChunkID] == 0)
                            {
                                int iParentChunkID;
                                int iTotalTime = GameEvent_GetTime(pGEGameChunk->iSplineFlags, 5);

                                bAlive = true;

                                if (++pGameEvent->iData[iDataRegCount] >= iTotalTime)
                                {
                                    SetSubsHiddenFlag(pGameChunk->iChunkID, 0x20);

                                    pGameEvent->iData[iDataRegCount] = 0;

                                    if ((iParentChunkID = pMesh->iParentChunkID) != -1)
                                    {
                                        SetSubsHiddenFlag(iParentChunkID, ~0x18);
                                    }
                                    else
                                    {
                                        GAME_CHUNK_CONTAINER *pGameChunkYoungest;

                                        pGameChunkYoungest = GameEvent_FindYoungestChild(pGameEvent, pGameChunk);

                                        if (pGameChunkYoungest)
                                        {
                                            int iBaseChunkID;

                                            if ((iBaseChunkID = pGameChunkYoungest->iChunkID) != -1)
                                            {
                                                SetSubsHiddenFlag(iBaseChunkID, ~0x18);
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        iDataRegCount++;
                    }
                    else if (pMesh->iParentChunkID != -1)
                    {
                        pParent = gpChunkContainer->GetGameChunkPtrFromChunkID(pMesh->iParentChunkID);

                        if (pParent->eChunkType == ME_CHUNK_TRI_MESH)
                        {
                            pxMatrix44 parent_matrix;

                            if (fRotSpeed != 0.0f)
                            {
                                tgtGet_Sub_Object_Matrix(G_Objects, &parent_matrix, pParent->iChunkID);

                                fRotSpeed *= pGameEvent->iActiveTimer;
                                GameEvents_SetGSRotation(parent_matrix, pGameChunk->iChunkID, fRotSpeed, eEOFlags);
                            }
                            else
                            {
                                GameEvents_CopyGSMatrix(pGameChunk->iChunkID, pParent->iChunkID);
                            }
                        }
                    }
                    else if (fRotSpeed != 0.0f)
                    {
                        pxMatrix44 matrix;

                        tgtGet_Sub_Object_Matrix(G_Objects, &matrix, pGameChunk->iChunkID);
                        GameEvents_SetGSRotation(matrix, pGameChunk->iChunkID, fRotSpeed, eEOFlags);
                    }
                }
            }
            break;
        default:
            break;
        }

        pGEGameChunk->iActiveTimer++;

        pGEGameChunk = pGEGameChunk->pNext;
    }

    if (!bAlive && iActiveSplineCount == 0)
    {
        GameEvents_EndEvent(pGameEvent);
        return;
    }

    pGameEvent->iActiveTimer++;
}

/*
================
GameEventCheck_System

Starts an event when somebody is in its region, which is a spline or the box of a mesh: one of the players, both, or an object. Never in the first
frame
================
*/
void GameEventCheck_System(GameEvent *pGameEvent)
{
    bool bStartEvent = false;
    GAME_CHUNK_CONTAINER *pGameChunk;

    if (pGameEvent->iInActiveTimer++ <= 0 || pGameEvent->iTriggerGameChunkID == -1)
    {
        return;
    }

    pGameChunk = &gpChunkContainer->m_pChunkContainer[pGameEvent->iTriggerGameChunkID];

    switch (pGameEvent->eTriggerMethod)
    {
    case GAME_EVENT_TRIGGER_PARENT_OBJECT:
        if (pGameChunk->eChunkType == ME_CHUNK_SPLINE)
        {
            // nothing under this test in the release
        }
        else if (pGameChunk->eChunkType == ME_CHUNK_TRI_MESH)
        {
            if (Box_SubObjPosInsideCheck(pGameEvent->iTriggererGameChunkID, pGameEvent->iTriggerGameChunkID))
            {
                bStartEvent = true;
            }
        }

        break;
    case GAME_EVENT_TRIGGER_PLAYER_ANY_BOUND:
        if (pGameChunk->eChunkType == ME_CHUNK_SPLINE)
        {
            if (Spline_PlayerInsideCheck(0, pGameEvent->iTriggerGameChunkID) == true)
            {
                bStartEvent = true;
            }
            else if (Spline_PlayerInsideCheck(1, pGameEvent->iTriggerGameChunkID) == true)
            {
                bStartEvent = true;
            }
        }
        else if (pGameChunk->eChunkType == ME_CHUNK_TRI_MESH)
        {
            if (Box_PlayerInsideCheck(0, pGameEvent->iTriggerGameChunkID) == true)
            {
                bStartEvent = true;
            }
            else if (Box_PlayerInsideCheck(1, pGameEvent->iTriggerGameChunkID) == true)
            {
                bStartEvent = true;
            }
        }
        break;
    case GAME_EVENT_TRIGGER_PLAYER_BOTH_BOUND:
        if (pGameChunk->eChunkType == ME_CHUNK_SPLINE)
        {
            if (Spline_PlayerInsideCheck(0, pGameEvent->iTriggerGameChunkID) == true)
            {
                if (Spline_PlayerInsideCheck(1, pGameEvent->iTriggerGameChunkID) == true)
                {
                    bStartEvent = true;
                }
            }
        }
        else if (pGameChunk->eChunkType == ME_CHUNK_TRI_MESH)
        {
            if (Box_PlayerInsideCheck(0, pGameEvent->iTriggerGameChunkID) == true)
            {
                if (Box_PlayerInsideCheck(1, pGameEvent->iTriggerGameChunkID) == true)
                {
                    bStartEvent = true;
                }
            }
        }
        break;
    default:
        break;
    }

    if (bStartEvent == true)
    {
        pGameEvent->iActiveTimer = 0;
        pGameEvent->iInActiveTimer = 0;
        pGameEvent->flags.bitActive = 1;
        pGameEvent->flags.bitPaused = 0;
    }
}

/*
================
GameEvents_SetGSRotation

Gives an object the matrix in_matrix, turned by fRotSpeed around the axes that eEOFlags names, but without its translation. in_matrix is changed
meanwhile and has its translation again at the end
================
*/
void GameEvents_SetGSRotation(float (*in_matrix)[4], int iSubObjectID, float fRotSpeed, PMEVar_EventObjectFlags eEOFlags)
{
    GS_Object_Type objGS;
    pxMatrix44 matrix;
    pxMatrix44 rot_matrix;
    pxMatrix44 unit_matrix;
    pxVec4f pfTrans;
    pxVec4f zero_trans = { 0.0f };
    pxVec4f pfvRot2;

    if (eEOFlags.bitRotX)
    {
        pfvRot2[0] = fRotSpeed;
    }
    else
    {
        pfvRot2[0] = 0.0f;
    }
    if (eEOFlags.bitRotY)
    {
        pfvRot2[1] = fRotSpeed;
    }
    else
    {
        pfvRot2[1] = 0.0f;
    }
    if (eEOFlags.bitRotZ)
    {
        pfvRot2[2] = fRotSpeed;
    }
    else
    {
        pfvRot2[2] = 0.0f;
    }
    pfvRot2[3] = 1.0f;

    pxMath_UnitMatrix(unit_matrix);
    pxMath_RotMatrix(rot_matrix, unit_matrix, pfvRot2);

    pxMath_GetTranslation(pfTrans, in_matrix);

    pxMath_SetTranslation(in_matrix, zero_trans);

    pxMath_MulMatrix(matrix, in_matrix, rot_matrix);

    pxMath_SetTranslation(in_matrix, pfTrans);

    tgtSet_Sub_Object_Matrix(G_Objects, &matrix, iSubObjectID);

    tgtGet_Sub_Object_Position(G_Objects, &objGS, iSubObjectID, 0, 0, 0);
}

/*
================
GameEvents_CopyGSMatrix

Gives an object the matrix of another one, but keeps the distance that the two have now
================
*/
void GameEvents_CopyGSMatrix(int iSubDestObjectID, int iSubSourceObjectID)
{
    pxMatrix44 matrix;
    GS_Object_Type objGS;
    GS_Object_Type objGS2;
    pxVec4f fTrans;
    pxVec4f vTrans2;

    tgtGet_Sub_Object_Position(G_Objects, &objGS, iSubDestObjectID, 0, 0, 0);
    tgtGet_Sub_Object_Position(G_Objects, &objGS2, iSubSourceObjectID, 0, 0, 0);

    fTrans[0] = objGS.x - objGS2.x;
    fTrans[1] = objGS.y - objGS2.y;
    fTrans[2] = objGS.z - objGS2.z;

    tgtGet_Sub_Object_Matrix(G_Objects, &matrix, iSubSourceObjectID);

    pxMath_GetTranslation(vTrans2, matrix);

    pxMath_AddVector(vTrans2, vTrans2, fTrans);
    pxMath_SetTranslation(matrix, vTrans2);

    tgtSet_Sub_Object_Matrix(G_Objects, &matrix, iSubDestObjectID);
    tgtGet_Sub_Object_Position(G_Objects, &objGS, iSubDestObjectID, 0, 0, 0);
}

/*
================
GameEvents_StartEventViaID

Starts an event by its number. false when there is none, or when it runs or is over
================
*/
bool GameEvents_StartEventViaID(int iEventID)
{
    GameEvent *pGameEvent = g_pGameEvents;

    while (pGameEvent)
    {
        if (pGameEvent->iSystemEventID == iEventID)
        {
            if (pGameEvent->flags.bitActive || pGameEvent->flags.bitFinished)
            {
                return false;
            }
            else
            {
                pGameEvent->iActiveTimer = 0;
                pGameEvent->iInActiveTimer = 0;
                pGameEvent->flags.bitActive = 1;
                pGameEvent->flags.bitPaused = 0;

                return true;
            }
        }

        pGameEvent = pGameEvent->pNext;
    }

    return false;
}

/*
================
GameEvents_StartEvent

Runs in the first frame of an event: puts special objects to the beginning of their splines, and shows or hides objects. The first two events of
Manhattan have a sound
================
*/
void GameEvents_StartEvent(GameEvent *pGameEvent)
{
    int iESFlags;                           // the flags as numbers; only the bits of iESFlags are asked for
    int iEOFlags;    // never read
    PMEVar_EventSplineFlags eESFlags;
    PMEVar_EventObjectFlags eEOFlags;
    GameEventGameChunk *pGEGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;
    int iGameChunk;
    pxVec4f pos;

    if (Background_Number == 4)    // Manhattan
    {
        switch (pGameEvent->iSystemEventID)
        {
        case 0:
            pos[0] = G_Objects[2].x;
            pos[1] = G_Objects[2].y;
            pos[2] = G_Objects[2].z;

            PlayPositionalSound(MANHATTAN_STR_BG01_SOUND, 49, 35, 0, 0, pos);

            break;
        case 1:
            pxMath_SetFVector(pos, G_Objects[2].x, G_Objects[2].y, G_Objects[2].z, 0.0f);

            pos[0] = G_Objects[2].x;
            pos[1] = G_Objects[2].y;
            pos[2] = G_Objects[2].z;

            PlayPositionalSound(MANHATTAN_STR_BG02_SOUND, 49, 35, 0, 0, pos);

            break;
        default:
            break;
        }
    }

    pGEGameChunk = pGameEvent->pGameChunks;

    while (pGEGameChunk)
    {
        pGameChunk = pGEGameChunk->pGameChunk;

        pGEGameChunk->iActiveTimer = 0;

        iGameChunk = pGameChunk->iChunkID;

        eEOFlags = pGEGameChunk->iObjectFlags;
        iEOFlags = *(int *) &eEOFlags;
        eESFlags = pGEGameChunk->iSplineFlags;
        iESFlags = *(int *) &eESFlags;

        if (iESFlags & 0x3F000)    // bitSpcObj1 to bitSpcObj6
        {
            int iSpecialObjType;
            GS_Object_Type *pGSPed;

            eESFlags.bitReActive = 0;
            eESFlags.bitLoop = 1;

            iSpecialObjType = 0;

            if (eESFlags.bitSpcObj1)
            {
                iSpecialObjType |= 1;
            }
            if (eESFlags.bitSpcObj2)
            {
                iSpecialObjType |= 2;
            }
            if (eESFlags.bitSpcObj3)
            {
                iSpecialObjType |= 4;
            }
            if (eESFlags.bitSpcObj4)
            {
                iSpecialObjType |= 8;
            }
            if (eESFlags.bitSpcObj5)
            {
                iSpecialObjType |= 0x10;
            }
            if (eESFlags.bitSpcObj6)
            {
                iSpecialObjType |= 0x20;
            }

            pGSPed = Spline_GetSpecialObj(iSpecialObjType);

            if (pGSPed && pGEGameChunk->pGameChunk->eChunkType == ME_CHUNK_SPLINE)
            {
                GAME_CHUNK_SPLINE *pSpline;

                pSpline = (GAME_CHUNK_SPLINE *) pGEGameChunk->pGameChunk->pData;
                if (pSpline)
                {
                    pGEGameChunk->fStore[0] = pSpline->pPoints->x;
                    pGEGameChunk->fStore[1] = pSpline->pPoints->y;
                    pGEGameChunk->fStore[2] = pSpline->pPoints->z;
                    Spline_SetInitialYR(pSpline, pGSPed, 0, 1);
                }
            }
        }

        if (pGameChunk->eChunkType != ME_CHUNK_SPLINE)
        {
            if (eEOFlags.bitHide)
            {
                SetSubsHiddenFlag(iGameChunk, 0x20);
            }

            if (eEOFlags.bitShow)
            {
                SetSubsHiddenFlag(iGameChunk, ~0x18);
            }
        }

        pGEGameChunk = pGEGameChunk->pNext;
    }
}

/*
================
GameEvents_EndEvent

Ends an event and stops the particles on its splines. Only an event with bitReActivate can start once more
================
*/
void GameEvents_EndEvent(GameEvent *pGameEvent)
{
    int iGameChunk;
    GAME_CHUNK_CONTAINER *pGameChunk;
    GameEventGameChunk *pGEGameChunk;

    pGameEvent->iActiveTimer = 0;

    pGameEvent->flags.bitActive = 0;

    if (pGameEvent->flags.bitReActivate)
    {
        // nothing under this test in the release
    }
    else
    {
        pGameEvent->flags.bitFinished = 1;
    }

    pGEGameChunk = pGameEvent->pGameChunks;

    while (pGEGameChunk)
    {
        pGameChunk = pGEGameChunk->pGameChunk;
        iGameChunk = pGameChunk->iChunkID;

        if (pGameChunk->eChunkType == ME_CHUNK_SPLINE)
        {
            CParticleGenerator *pPGen;

            pPGen = Particle_Find_Generator(iGameChunk, NULL);
            if (pPGen)
            {
                pPGen->SetPause(true);
            }
        }

        pGEGameChunk = pGEGameChunk->pNext;
    }
}

/*
================
GameEvent_GetTime

Returns the number in the bits bitTime1 to bitTime10 as a time in frames, iFrameInterval for each unit
================
*/
int GameEvent_GetTime(PMEVar_EventSplineFlags iFlags, int iFrameInterval)
{
    int iTotalTime = *(int *) &iFlags;

    iTotalTime &= 0xFFC0000;                // bitTime1 to bitTime10
    iTotalTime >>= 18;
    iTotalTime *= iFrameInterval;

    return iTotalTime;
}

/*
================
GameEvent_FindChildGCC

Returns the first object of the event that belongs to pParentGCC, or NULL
================
*/
GAME_CHUNK_CONTAINER *GameEvent_FindChildGCC(GameEvent *pGameEvent, GAME_CHUNK_CONTAINER *pParentGCC)
{
    GameEventGameChunk *pGEGameChunk = pGameEvent->pGameChunks;

    while (pGEGameChunk)
    {
        if (pGEGameChunk->pGameChunkParent == pParentGCC)
        {
            return pGEGameChunk->pGameChunk;
        }

        pGEGameChunk = pGEGameChunk->pNext;
    }

    return NULL;
}

/*
================
GameEvent_FindYoungestChild

Goes from pParentGCC to its child, the child's child and so on, and returns the last one. NULL when it has no child in this event
================
*/
GAME_CHUNK_CONTAINER *GameEvent_FindYoungestChild(GameEvent *pGameEvent, GAME_CHUNK_CONTAINER *pParentGCC)
{
    GAME_CHUNK_CONTAINER *pGCC_Current = NULL;
    GAME_CHUNK_CONTAINER *pGCC_Next = GameEvent_FindChildGCC(pGameEvent, pParentGCC);

    while (pGCC_Next)
    {
        pGCC_Current = pGCC_Next;

        pGCC_Next = GameEvent_FindChildGCC(pGameEvent, pGCC_Current);
    }

    return pGCC_Current;
}
