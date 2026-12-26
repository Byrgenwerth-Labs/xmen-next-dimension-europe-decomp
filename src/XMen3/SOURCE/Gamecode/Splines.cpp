// Splines.cpp -- objects of an arena that move along a spline, and tests whether something is inside a closed one

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "graphlib.h"

int g_iCurrentPedVert = 0;
int g_iSplineTempData;
int gTest_spline_avoid_corners;

/*
================
Spline_GetSplineForChunkID

Returns the spline data for an arena chunk number, or NULL if the number is out of range, is not a spline, or has no data
================
*/
GAME_CHUNK_SPLINE *Spline_GetSplineForChunkID(int iGameChunkID)
{
    GAME_CHUNK_CONTAINER *pSplineChunk;

    if (iGameChunkID < 0 || iGameChunkID >= gpChunkContainer->m_iChunkCount)
    {
        return NULL;
    }

    pSplineChunk = &gpChunkContainer->m_pChunkContainer[iGameChunkID];

    if (pSplineChunk->eChunkType != ME_CHUNK_SPLINE || !pSplineChunk->pData)
    {
        return NULL;
    }

    return (GAME_CHUNK_SPLINE *) pSplineChunk->pData;
}

/*
================
Spline_GetSpecialObj

Finds the spline-driven extra object in the current arena whose position reference matches iSpecialObjType. Returns NULL when none matches
================
*/
GS_Object_Type *Spline_GetSpecialObj(int iSpecialObjType)
{
    int ii;
    int iIndex;

    if (iSpecialObjType < 0 || iSpecialObjType >= 16)
    {
        return NULL;
    }

    iIndex = Background_Number - 4;

    for (ii = 0; ii < 15; ii++)
    {
        if (g_Extras.pInstance[iIndex][ii].iPosition_Type != EX_SPLINE)
        {
            continue;
        }

        if (g_Extras.pInstance[iIndex][ii].iPosition_Reff == iSpecialObjType)
        {
            return g_Extras.pInstance[iIndex][ii].pGSObject;
        }
    }

    return NULL;
}

/*
================
Spline_LeftOfCheck

Tests in the XZ plane whether vpos lies to the left of the directed segment from vpnt1 to vpnt2
================
*/
bool Spline_LeftOfCheck(float *vpos, float *vpnt1, float *vpnt2)
{
    float p1xd;
    float p1zd;
    float p2xd;
    float p2zd;
    float fSide;

    p1xd = vpnt1[0] - vpos[0];
    p1zd = vpnt1[2] - vpos[2];
    p2xd = vpnt2[0] - vpos[0];
    p2zd = vpnt2[2] - vpos[2];
    fSide = p1xd * p2zd - p2xd * p1zd;

    return fSide < 0.0f;
}

/*
================
Spline_ControllerUpdate

Moves an object of the arena along a spline and turns it, for one frame. iActiveTime counts the frames since the start; the way takes 1200. Returns 0
on the way, 3 when it begins again (g_iSplineTempData has the frames that are left over), 4 at the end and -1 when there is no such object or spline
================
*/
int Spline_ControllerUpdate(int iGameChunkID, int iSplineChunkID, PMEVar_EventSplineFlags iFlags, int iActiveTime)
{
    int iRet = 0;
    GAME_CHUNK_CONTAINER *pGameChunk;
    GAME_CHUNK_SPLINE *pSpline;
    GAME_CHUNK_MESH *pMesh;
    int iTotalTime;
    float fPercent_Travel;
    GS_Object_Type objGS;
    static float fMod_Rot = 6.0f;

    pSpline = Spline_GetSplineForChunkID(iSplineChunkID);
    if (!pSpline)
    {
        return -1;
    }
    pGameChunk = gpChunkContainer->GetGameChunkPtrFromChunkID(iGameChunkID);
    if (!pGameChunk)
    {
        return -1;
    }
    pMesh = (GAME_CHUNK_MESH *) pGameChunk->pData;
    if (!pMesh)
    {
        return -1;
    }

    iTotalTime = 1200;
    if (iActiveTime >= iTotalTime)
    {
        iActiveTime = iTotalTime - 1;
    }

    // BUG: the time was limited just before, so the end is never reached
    if (iActiveTime >= iTotalTime)
    {
        if (iFlags.bitEndHide)
        {
            SetSubsHiddenFlag(iGameChunkID, 16);
            return 4;
        }
        else if (iFlags.bitLoop)
        {
            iActiveTime -= iTotalTime;
            iRet = 3;
            g_iSplineTempData = iActiveTime;
        }
        else
        {
            return 4;
        }
    }

    fPercent_Travel = 0.0f;
    memset(&objGS, 0, sizeof(objGS));
    tgtGet_Sub_Object_Position(&G_Objects[0], &objGS, iGameChunkID, 0, 0, 0);

    if (iFlags.bitTrans)
    {
        fPercent_Travel = Spline_TimeTranslateGS(iActiveTime, iTotalTime, pSpline, &objGS, 0, iFlags);
    }

    if (iFlags.bitROTY)
    {
        float fSpeed;

        // It turns by itself. The lowest bit for the time that is set gives the speed
        fSpeed = 30.0f;
        if (iFlags.bitTime1)
        {
            fSpeed = 50.0f;
        }
        else if (iFlags.bitTime2)
        {
            fSpeed = 100.0f;
        }
        else if (iFlags.bitTime3)
        {
            fSpeed = 150.0f;
        }
        else if (iFlags.bitTime4)
        {
            fSpeed = 200.0f;
        }
        else if (iFlags.bitTime5)
        {
            fSpeed = 250.0f;
        }
        else if (iFlags.bitTime6)
        {
            fSpeed = 300.0f;
        }
        else if (iFlags.bitTime7)
        {
            fSpeed = 350.0f;
        }
        else if (iFlags.bitTime8)
        {
            fSpeed = 400.0f;
        }
        else if (iFlags.bitTime9)
        {
            fSpeed = 450.0f;
        }
        else if (iFlags.bitTime10)
        {
            fSpeed = 500.0f;
        }

        pSpline->vecRot[2] += fSpeed / fMod_Rot;
        if (pSpline->vecRot[2] > 2048.0f)
        {
            pSpline->vecRot[2] -= 4096.0f;
        }
        else if (pSpline->vecRot[2] < -2048.0f)
        {
            pSpline->vecRot[2] += 4096.0f;
        }

        objGS.zr = pSpline->vecRot[2];
        tgtSet_Sub_Object_Rotation(&G_Objects[0], &objGS, iGameChunkID);
    }
    else if (iFlags.bitLookAt)
    {
        if (iFlags.bitTrans)
        {
            iActiveTime += 10;      // looks a little ahead
            iActiveTime %= iTotalTime;
        }
        g_iCurrentPedVert = Spline_TimeRotateGS(iActiveTime, iTotalTime, pSpline, &objGS, fPercent_Travel);
        tgtSet_Sub_Object_Rotation(&G_Objects[0], &objGS, iGameChunkID);
    }

    tgtSet_Sub_Object_Position(&G_Objects[0], &objGS, iGameChunkID);
    return iRet;
}

/*
================
Spline_PlayerInsideCheck

Tests whether a fighter's pelvis position in the XZ plane lies inside the spline chunk iGameChunkID
================
*/
bool Spline_PlayerInsideCheck(int iPlayerID, int iGameChunkID)
{
    float vPos[3];
    G_Object_Type *pCharacter;

    pCharacter = &G_Objects[iPlayerID + 1];
    vPos[0] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][0];
    vPos[1] = 0.0f;
    vPos[2] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][2];

    return Spline_PosInsideCheck(vPos, iGameChunkID);
}

/*
================
Spline_PosInsideCheck

Tests in the XZ plane whether pfPos lies to the left of every segment of the spline chunk iGameChunkID.
Returns false if the chunk is not a valid spline
================
*/
bool Spline_PosInsideCheck(float *pfPos, int iGameChunkID)
{
    int iLeftOfLineCount = 0;
    int iLineTest = 0;
    MESplinePnt *pPnt1;
    MESplinePnt *pPnt2;
    GAME_CHUNK_SPLINE *pSpline;

    pSpline = Spline_GetSplineForChunkID(iGameChunkID);
    if (!pSpline)
    {
        return false;
    }

    pPnt1 = pSpline->pPoints;
    for (int iPnts = 0; iPnts < pSpline->iPointCount; iPnts++, pPnt1++)
    {
        if (iPnts == pSpline->iPointCount - 1)
        {
            if (!pPnt1->bitFlgs.closed)
            {
                continue;
            }
            pPnt2 = pSpline->pPoints;
        }
        else
        {
            pPnt2 = pPnt1 + 1;
        }

        iLineTest++;
        if (Spline_LeftOfCheck(pfPos, &pPnt1->x, &pPnt2->x))
        {
            iLeftOfLineCount++;
        }
    }

    return iLineTest == iLeftOfLineCount;
}

/*
================
Box_PlayerInsideCheck

Tests whether a fighter's pelvis position lies inside the bounding box of chunk iGameChunkID
================
*/
bool Box_PlayerInsideCheck(int iPlayerID, int iGameChunkID)
{
    float vPos[3];
    G_Object_Type *pCharacter;

    pCharacter = &G_Objects[iPlayerID + 1];
    vPos[0] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][0];
    vPos[1] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][1];
    vPos[2] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][2];

    return Box_PosInsideCheck(vPos, iGameChunkID);
}

/*
================
Box_SubObjPosInsideCheck

Tests whether an object of the arena lies inside the bounding box of another, iGameChunkID
================
*/
bool Box_SubObjPosInsideCheck(int iPosGameChunkID, int iGameChunkID)
{
    float vPos[3];
    GS_Object_Type objGS;

    tgtGet_Sub_Object_Position(&G_Objects[0], &objGS, iPosGameChunkID, 0, 0, 0);
    vPos[0] = objGS.x;
    vPos[1] = objGS.y;
    vPos[2] = objGS.z;
    return Box_PosInsideCheck(vPos, iGameChunkID);
}

/*
================
Box_PosInsideCheck

Tests whether a position lies inside the bounding box of an object of the arena. pfPos is changed: afterwards it counts from the object's own position
================
*/
bool Box_PosInsideCheck(float *pfPos, int iGameChunkID)
{
    GAME_CHUNK_CONTAINER *pChunk;
    GAME_CHUNK_MESH *pMesh;
    GS_Object_Type tempGS;

    pChunk = gpChunkContainer->GetGameChunkPtrFromChunkID(iGameChunkID);
    if (!pChunk)
    {
        return false;
    }

    tgtGet_Sub_Object_Position(&G_Objects[0], &tempGS, iGameChunkID, 0, 0, 0);
    pMesh = (GAME_CHUNK_MESH *) pChunk->pData;

    pfPos[0] -= tempGS.x;
    pfPos[1] -= tempGS.y;
    pfPos[2] -= tempGS.z;

    if (pfPos[1] >= pMesh->fMin[1] && pfPos[1] <= pMesh->fMax[1])
    {
        if (pfPos[0] >= pMesh->fMin[0] && pfPos[0] <= pMesh->fMax[0])
        {
            if (pfPos[2] >= pMesh->fMin[2] && pfPos[2] <= pMesh->fMax[2])
            {
                return true;
            }
        }
    }

    return false;
}

/*
================
Spline_SpecialControllerUpdate

Spline_ControllerUpdate for one of the figures that are no part of the arena's model (g_Extras). iSpecialObjType is its iPosition_Reff
================
*/
int Spline_SpecialControllerUpdate(int iSpecialObjType, int iSplineChunkID, PMEVar_EventSplineFlags iFlags, int iActiveTime)
{
    int iRet = 0;
    GAME_CHUNK_SPLINE *pSpline;
    GS_Object_Type *pGSObject;
    int iTotalTime;
    float fPercent_Travel;

    pSpline = Spline_GetSplineForChunkID(iSplineChunkID);
    if (!pSpline)
    {
        return -1;
    }
    pGSObject = Spline_GetSpecialObj(iSpecialObjType);
    if (!pGSObject)
    {
        return -1;
    }

    iTotalTime = 1200;
    if (iActiveTime >= iTotalTime)
    {
        iActiveTime = iTotalTime - 1;
    }

    // BUG: as in Spline_ControllerUpdate, the end is never reached
    if (iActiveTime >= iTotalTime)
    {
        if (iFlags.bitEndHide)
        {
            pGSObject->hidden_f = 1;
            return 4;
        }
        else if (iFlags.bitLoop)
        {
            iActiveTime -= iTotalTime;
            iRet = 3;
            g_iSplineTempData = iActiveTime;
        }
        else
        {
            return 4;
        }
    }

    fPercent_Travel = 0.0f;
    if (iFlags.bitTrans)
    {
        fPercent_Travel = Spline_TimeTranslateGS(iActiveTime, iTotalTime, pSpline, pGSObject, 1, iFlags);
    }

    if (iFlags.bitLookAt)
    {
        int iMap_Index;
        int iInstance;
        float fYr;

        if (iFlags.bitTrans)
        {
            iActiveTime += 10;      // looks a little ahead
            iActiveTime %= iTotalTime;
        }
        g_iCurrentPedVert = Spline_TimeRotateGS(iActiveTime, iTotalTime, pSpline, pGSObject, fPercent_Travel);

        iMap_Index = Background_Number - 4;
        iInstance = pGSObject->identifier >> 8;
        g_Extras.pInstance[iMap_Index][iInstance].pGSObject->yr += g_Extras.pInstance[iMap_Index][iInstance].fYRot;

        fYr = g_Extras.pInstance[iMap_Index][iInstance].pGSObject->yr;
        if (fYr > 2048.0f)
        {
            fYr -= 4096.0f;
        }
        else if (fYr < -2048.0f)
        {
            fYr += 4096.0f;
        }
        g_Extras.pInstance[iMap_Index][iInstance].pGSObject->yr = fYr;
    }
    return iRet;
}

/*
================
GetSplineVertexWrap

Copies the spline point at index into point, wrapping index by one period when it is negative or past the end
================
*/
void GetSplineVertexWrap(float *point, GAME_CHUNK_SPLINE *pSpline, int index)
{
    if (index < 0)
    {
        index += pSpline->iPointCount;
    }
    if (index >= pSpline->iPointCount)
    {
        index -= pSpline->iPointCount;
    }

    point[0] = pSpline->pPoints[index].x;
    point[1] = pSpline->pPoints[index].y;
    point[2] = pSpline->pPoints[index].z;
}

/*
================
Spline_TimeTranslateGS

Moves an object along the spline by the way of one frame, from the point that it left last (iCurrentPointIndex). iFlag 1 means one of the figures in
g_Extras, which has a speed of its own; otherwise the flags give it. Returns how far the object is from that point towards the next, 0 to 1. The two
times aren't used
================
*/
float Spline_TimeTranslateGS(int iTime, int iTotalTime, GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject, int iFlag,
        PMEVar_EventSplineFlags iSplineFlags)
{
    int iVertCount;
    int iCurrentVert;
    bool nextvertex_f;
    float dist;     // that the object still goes in this frame
    float percent;
    pxVec4f tvec;
    pxVec4f tvec2;
    pxVec4f player_vec;
    pxVec4f Pnt0;
    pxVec4f Pnt1;
    pxVec4f Pnt2;
    pxVec4f Pnt3;

    tvec[3] = 0.0f;
    tvec2[3] = 0.0f;
    player_vec[3] = 0.0f;
    Pnt0[3] = 0.0f;
    Pnt1[3] = 0.0f;
    Pnt2[3] = 0.0f;
    Pnt3[3] = 0.0f;
    percent = 0.0f;
    nextvertex_f = false;

    iVertCount = pSpline->iPointCount;
    iCurrentVert = pSpline->iCurrentPointIndex;

    ASSERT_M(iVertCount>3, 853);

    player_vec[0] = pGSObject->x;
    player_vec[1] = pGSObject->y;
    player_vec[2] = pGSObject->z;

    if (iFlag == 1)
    {
        int iMap_Index;
        int iInstance;

        iMap_Index = Background_Number - 4;
        iInstance = pGSObject->identifier >> 8;
        dist = g_Extras.pInstance[iMap_Index][iInstance].iSpeed;
    }
    else
    {
        if (iSplineFlags.bitTime1)
        {
            dist = 13.0f;
        }
        else if (iSplineFlags.bitTime2)
        {
            dist = 100.0f;
        }
        else if (iSplineFlags.bitTime3)
        {
            dist = 150.0f;
        }
        else if (iSplineFlags.bitTime4)
        {
            dist = 200.0f;
        }
        else if (iSplineFlags.bitTime5)
        {
            dist = 250.0f;
        }
        else if (iSplineFlags.bitTime6)
        {
            dist = 300.0f;
        }
        else if (iSplineFlags.bitTime7)
        {
            dist = 350.0f;
        }
        else if (iSplineFlags.bitTime8)
        {
            dist = 400.0f;
        }
        else if (iSplineFlags.bitTime9)
        {
            dist = 450.0f;
        }
        else if (iSplineFlags.bitTime10)
        {
            dist = 500.0f;
        }
        else
        {
            dist = 15.0f;
        }
    }

    do
    {
        float fLength;  // our name: from Pnt1 to Pnt2
        float fDist;    // our name: from Pnt1 to the object

        nextvertex_f = false;
        if (iSplineFlags.bitEndHide && iSplineFlags.bitLoop && iCurrentVert >= iVertCount - 2)
        {
            // Hidden at the end, so it can jump back to the first point
            iCurrentVert = 1;
            GetSplineVertexWrap(Pnt0, pSpline, iCurrentVert);
            player_vec[0] = pGSObject->x = Pnt0[0];
            player_vec[1] = pGSObject->y = Pnt0[1];
            player_vec[2] = pGSObject->z = Pnt0[2];
        }
        else if (iSplineFlags.bitDebounce && iCurrentVert >= iVertCount - 3)
        {
            dist = 0.0f;
        }
        else if (iCurrentVert >= iVertCount)
        {
            iCurrentVert = 0;
        }

        GetSplineVertexWrap(Pnt0, pSpline, iCurrentVert - 1);
        GetSplineVertexWrap(Pnt1, pSpline, iCurrentVert);
        GetSplineVertexWrap(Pnt2, pSpline, iCurrentVert + 1);
        GetSplineVertexWrap(Pnt3, pSpline, iCurrentVert + 2);

        fLength = sqrtf(pxMath_DistanceSquared(Pnt2, Pnt1));
        fDist = sqrtf(pxMath_DistanceSquared(player_vec, Pnt1));
        percent = fDist / fLength;

        pxMath_SubVector(tvec, Pnt2, player_vec);
        pxMath_Normalize(tvec, tvec);

        if (gTest_spline_avoid_corners)
        {
            if (percent < 0.33)
            {
                pxMath_SubVector(tvec2, Pnt1, Pnt0);
                pxMath_Normalize(tvec2, tvec2);
                pxMath_ScaleVector(tvec2, tvec2, 0.5f);
                pxMath_AddVector(tvec, tvec, tvec2);
            }
            else if (percent > 0.2)
            {
                pxMath_SubVector(tvec2, Pnt2, Pnt3);
                pxMath_Normalize(tvec2, tvec2);
                pxMath_ScaleVector(tvec2, tvec2, 1.0f - percent);
                pxMath_AddVector(tvec, tvec, tvec2);
            }
        }

        pxMath_Normalize(tvec, tvec);
        pxMath_ScaleVector(tvec, tvec, dist);
        pxMath_AddVector(player_vec, player_vec, tvec);

        fDist = sqrtf(pxMath_DistanceSquared(player_vec, Pnt1));
        if (fDist >= fLength)
        {
            // Went past the next point: go on from there with the rest of the way
            dist = fDist - fLength;
            player_vec[0] = Pnt2[0];
            player_vec[1] = Pnt2[1];
            player_vec[2] = Pnt2[2];
            player_vec[3] = Pnt2[3];
            iCurrentVert++;
            nextvertex_f = true;
        }
    }
    while (nextvertex_f);

    pSpline->iCurrentPointIndex = iCurrentVert;
    pGSObject->x = player_vec[0];
    pGSObject->y = player_vec[1];
    pGSObject->z = player_vec[2];

    if (iFlag == 1)
    {
        Hide_Unhide_Extras_Objects(pGSObject);
    }
    else
    {
        pGSObject->hidden_f = 0;
    }
    return percent;
}

/*
================
Spline_TimeRotateGS

Turns an object into the direction of the spline. fPercent is what Spline_TimeTranslateGS returned: around a point the direction goes over from that
of the line before to that of the line behind it. The two times aren't used. Returns 0
================
*/
int Spline_TimeRotateGS(int iTime, int iTotalTime, GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject, float fPercent)
{
    int iVertCount;
    int iCurrentVert;
    pxVec4f tvec;
    pxVec4f Pnt0;
    pxVec4f Pnt1;
    pxVec4f Pnt2;
    pxVec4f Pnt3;
    float fAngle1;
    float fAngle2;
    float fAngle3;
    float fResult_Angle;

    iVertCount = pSpline->iPointCount;
    iCurrentVert = pSpline->iCurrentPointIndex;

    ASSERT_M(iVertCount>3, 1022);

    if (iCurrentVert >= iVertCount)
    {
        iCurrentVert = 0;
    }

    GetSplineVertexWrap(Pnt0, pSpline, iCurrentVert - 1);
    GetSplineVertexWrap(Pnt1, pSpline, iCurrentVert);
    GetSplineVertexWrap(Pnt2, pSpline, iCurrentVert + 1);
    GetSplineVertexWrap(Pnt3, pSpline, iCurrentVert + 2);

    pxMath_SubVector(tvec, Pnt1, Pnt0);
    fAngle1 = ratan2(tvec[0], tvec[2]);
    pxMath_SubVector(tvec, Pnt2, Pnt1);
    fAngle2 = ratan2(tvec[0], tvec[2]);
    pxMath_SubVector(tvec, Pnt3, Pnt2);
    fAngle3 = ratan2(tvec[0], tvec[2]);

    fResult_Angle = fAngle2;

    if (fPercent < 0.5f)
    {
        float fPer_Adj;
        float fAng_Adj;

        fPer_Adj = fPercent + 0.5f;
        fAng_Adj = fPer_Adj * angle_diff(fAngle2, fAngle1);
        fResult_Angle = fAngle1 + fAng_Adj;

        if (fResult_Angle > 2048.0f)
        {
            fResult_Angle -= 4096.0f;
        }
        else if (fResult_Angle < -2048.0f)
        {
            fResult_Angle += 4096.0f;
        }
    }
    else if (fPercent > 0.5f)
    {
        float fPer_Adj;
        float fAng_Adj;

        fPer_Adj = fPercent - 0.5f;
        fAng_Adj = fPer_Adj * angle_diff(fAngle3, fAngle2);
        fResult_Angle = fAngle2 + fAng_Adj;

        if (fResult_Angle > 2048.0f)
        {
            fResult_Angle -= 4096.0f;
        }
        else if (fResult_Angle < -2048.0f)
        {
            fResult_Angle += 4096.0f;
        }
    }

    pGSObject->yr = fResult_Angle;
    return 0;
}

/*
================
Spline_SetInitialYR

Sets pGSObject's yaw angle to face from spline point iFrom toward point iTo, wrapping both indices by the point count
================
*/
void Spline_SetInitialYR(GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject, int iFrom, int iTo)
{
    MESplinePnt *pPnt1;
    MESplinePnt *pPnt2;
    pxVec4f vLookat;

    iFrom %= pSpline->iPointCount;
    iTo %= pSpline->iPointCount;

    pPnt1 = &pSpline->pPoints[iFrom];
    pPnt2 = &pSpline->pPoints[iTo];

    vLookat[0] = pPnt2->x - pPnt1->x;
    vLookat[2] = pPnt2->z - pPnt1->z;

    pGSObject->yr = ratan2(vLookat[0], vLookat[2]) + 2048.0f;
}
