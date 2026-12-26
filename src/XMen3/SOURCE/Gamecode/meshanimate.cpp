// meshanimate.cpp -- the animations of objects that aren't fighters: the mesh is turned and scaled as a whole, from key to key

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

ANIM_ARRAY_DEF_t g_AnimArray;
int g_nLastTick;
float g_fFrameTime;
float g_fLerp;

/*
================
simplify_xryrzr

Changes the three angles between two rotations to the smallest ones
================
*/
static inline void simplify_xryrzr(int *xr, int *yr, int *zr)
{
    int tx;
    int ty;
    int tz;

    if (*xr >= 2048)
    {
        *xr -= 4096;
    }
    if (*yr >= 2048)
    {
        *yr -= 4096;
    }
    if (*zr >= 2048)
    {
        *zr -= 4096;
    }
    if (*xr <= -2048)
    {
        *xr += 4096;
    }
    if (*yr <= -2048)
    {
        *yr += 4096;
    }
    if (*zr <= -2048)
    {
        *zr += 4096;
    }

    // All three with half a circle more or less, when that is smaller
    if (*xr < 0)
    {
        tx = *xr + 2048;
        ty = *yr + 2048;
        tz = *zr + 2048;
    }
    else
    {
        tx = *xr - 2048;
        ty = *yr - 2048;
        tz = *zr - 2048;
    }

    if (tx >= 2048)
    {
        tx -= 4096;
    }
    if (ty >= 2048)
    {
        ty -= 4096;
    }
    if (tz >= 2048)
    {
        tz -= 4096;
    }
    if (tx <= -2048)
    {
        tx += 4096;
    }
    if (ty <= -2048)
    {
        ty += 4096;
    }
    if (tz <= -2048)
    {
        tz += 4096;
    }

    if (ABS(tx) + ABS(ty) + ABS(tz) < ABS(*xr) + ABS(*yr) + ABS(*zr))
    {
        *xr = tx;
        *yr = ty;
        *zr = tz;
    }
}

/*
================
simplify_xryrzr_twice

Changes the angles of two rotations so that the way from one to the other is as short as possible. The rotations stay the same
================
*/
static inline void simplify_xryrzr_twice(int *xr, int *yr, int *zr, int *px, int *py, int *pz)
{
    int tx;
    int ty;
    int tz;
    int tpx;
    int tpy;
    int tpz;

    // No more than half a circle apart
    if (*px - *xr >= 2048)
    {
        *xr += 4096;
    }
    if (*py - *yr >= 2048)
    {
        *yr += 4096;
    }
    if (*pz - *zr >= 2048)
    {
        *zr += 4096;
    }
    if (*px - *xr <= -2048)
    {
        *xr -= 4096;
    }
    if (*py - *yr <= -2048)
    {
        *yr -= 4096;
    }
    if (*pz - *zr <= -2048)
    {
        *zr -= 4096;
    }

    // The other three angles that give the same rotation
    tx = *xr + 2048;
    ty = 2048 - *yr;
    tz = *zr + 2048;

    tpx = *px + 2048;
    tpy = 2048 - *py;
    tpz = *pz + 2048;

    if (*px - tx >= 2048)
    {
        tx += 4096;
    }
    if (*py - ty >= 2048)
    {
        ty += 4096;
    }
    if (*pz - tz >= 2048)
    {
        tz += 4096;
    }
    if (*px - tx <= -2048)
    {
        tx -= 4096;
    }
    if (*py - ty <= -2048)
    {
        ty -= 4096;
    }
    if (*pz - tz <= -2048)
    {
        tz -= 4096;
    }

    if (ABS(*px - tx) + ABS(*py - ty) + ABS(*pz - tz) < ABS(*px - *xr) + ABS(*py - *yr) + ABS(*pz - *zr))
    {
        *xr = tx;
        *yr = ty;
        *zr = tz;
    }

    if (tpx - *xr >= 2048)
    {
        tpx -= 4096;
    }
    if (tpy - *yr >= 2048)
    {
        tpy -= 4096;
    }
    if (tpz - *zr >= 2048)
    {
        tpz -= 4096;
    }
    if (tpx - *xr <= -2048)
    {
        tpx += 4096;
    }
    if (tpy - *yr <= -2048)
    {
        tpy += 4096;
    }
    if (tpz - *zr <= -2048)
    {
        tpz += 4096;
    }

    if (ABS(tpx - *xr) + ABS(tpy - *yr) + ABS(tpz - *zr) < ABS(*px - *xr) + ABS(*py - *yr) + ABS(*pz - *zr))
    {
        *px = tpx;
        *py = tpy;
        *pz = tpz;
    }
}

/*
================
MeshAnim_Initialize
================
*/
void MeshAnim_Initialize()
{
    g_nLastTick = loop;
    g_fFrameTime = 0.0f;
}

/*
================
MeshAnim_ArrayInit

Makes room for 64 animations
================
*/
void MeshAnim_ArrayInit()
{
    Array_Initialise(&g_AnimArray.header, 64, 40, 4, NULL);
}

/*
================
MeshAnim_UpdateFrames

Moves an object on by one frame, if its animation has keys
================
*/
void MeshAnim_UpdateFrames(GS_Object_Type *pObject)
{
    if (!pObject->pAnimTable)
    {
        return;
    }

    if (pObject->pAnimTable->animinfo.pMatrixKeys)
    {
        MatrixAnim_UpdateFrames(pObject);
    }
}

/*
================
MeshAnim_Update

Is called once for each frame and moves all objects on
================
*/
void MeshAnim_Update()
{
    int nDiff;
    GS_Object_Type *pList;

    nDiff = loop - g_nLastTick;
    g_fFrameTime = nDiff / 60.0f;

    pList = (GS_Object_Type *) Array_GetFirstUsedElement(&New_GS_Objects.header);
    while (pList)
    {
        MeshAnim_UpdateFrames(pList);
        pList = (GS_Object_Type *) Array_GetNextUsedElement(&New_GS_Objects.header);
    }

    g_nLastTick = loop;
}

/*
================
MatrixAnim_UpdateFrames

Sets the angles and the size of an object for the current frame of its animation, between the last key and the next one, and counts the frame. After
the last key the object goes back to the first one and stays there
================
*/
void MatrixAnim_UpdateFrames(GS_Object_Type *pObject)
{
    int found_f;
    int frame;
    int key;
    int next_key;
    int prev_key;
    int next_key_frame;
    int prev_key_frame;
    float fLerp;
    meshanimkey_t *pOldKey;
    meshanimkey_t *pNewKey;
    float fBacklerp;

    if (!pObject->pAnimTable)
    {
        return;
    }

    frame = pObject->animation_info.frame;

    // The first key that isn't over yet
    found_f = 0;
    next_key = 0;
    for (key = 0; key < pObject->pAnimTable->animinfo.nNumKeys; key++)
    {
        if (pObject->pAnimTable->animinfo.pMatrixKeys[key].nFrameNum >= frame)
        {
            found_f = 1;
            next_key = key;
            break;
        }
    }

    if (!found_f)
    {
        int last_key;

        last_key = pObject->pAnimTable->animinfo.nNumKeys - 1;
        pObject->animation_info.frame = pObject->pAnimTable->animinfo.pMatrixKeys[last_key].nFrameNum;
        next_key = 0;
    }

    if (next_key == 0)
    {
        fLerp = 0.0f;
        prev_key = 0;
    }
    else
    {
        prev_key = next_key - 1;
        prev_key_frame = pObject->pAnimTable->animinfo.pMatrixKeys[prev_key].nFrameNum;
        next_key_frame = pObject->pAnimTable->animinfo.pMatrixKeys[next_key].nFrameNum;
        fLerp = (float) (frame - prev_key_frame) / (float) (next_key_frame - prev_key_frame);
    }

    pOldKey = &pObject->pAnimTable->animinfo.pMatrixKeys[prev_key];
    pNewKey = &pObject->pAnimTable->animinfo.pMatrixKeys[next_key];
    fBacklerp = 1.0f - fLerp;

    if ((pNewKey->nFlags & 1) || (pOldKey->nFlags & 1))
    {
        int x;
        int y;
        int z;
        int px;
        int py;
        int pz;

        // Whole numbers, 4096 for the full circle
        px = pOldKey->vecRot[0] * 4096.0f / 6.2831853f;
        py = pOldKey->vecRot[1] * 4096.0f / 6.2831853f;
        pz = pOldKey->vecRot[2] * 4096.0f / 6.2831853f;
        x = pNewKey->vecRot[0] * 4096.0f / 6.2831853f;
        y = pNewKey->vecRot[1] * 4096.0f / 6.2831853f;
        z = pNewKey->vecRot[2] * 4096.0f / 6.2831853f;
        simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

        x -= px;
        y -= py;
        z -= pz;
        simplify_xryrzr(&x, &y, &z);

        x = px + x * fLerp;
        y = py + y * fLerp;
        z = pz + z * fLerp;

        if (x > 2048)
        {
            x -= 4096;
        }
        else if (x < -2048)
        {
            x += 4096;
        }
        if (y > 2048)
        {
            y -= 4096;
        }
        else if (y < -2048)
        {
            y += 4096;
        }
        if (z > 2048)
        {
            z -= 4096;
        }
        else if (z < -2048)
        {
            z += 4096;
        }

        pObject->xr = x / 4096.0f * 6.2831853f;
        pObject->yr = y / 4096.0f * 6.2831853f;
        pObject->zr = z / 4096.0f * 6.2831853f;
    }

    if ((pNewKey->nFlags & 2) || (pOldKey->nFlags & 2))
    {
        pObject->xs = pOldKey->vecScale[0] * fBacklerp + pNewKey->vecScale[0] * fLerp;
        pObject->ys = pOldKey->vecScale[1] * fBacklerp + pNewKey->vecScale[1] * fLerp;
        pObject->zs = pOldKey->vecScale[2] * fBacklerp + pNewKey->vecScale[2] * fLerp;
    }

    pObject->animation_info.frame++;
}
