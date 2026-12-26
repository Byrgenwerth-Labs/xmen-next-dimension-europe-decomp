// wall.cpp -- the walls of the arenas: lines on the ground that keep fighters and objects inside

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int gNoWalls_f = 0;       // our name; no wall stops anything. Nothing sets it
int g_egypt_hole_f = 0;
int g_xmansion_court_f = 0;
int g_door_wall_f = 1;    // our name; 1 while the wall that is tested is one that SetArenaCollision switches, and outside of a test

// where a sphere is and was, as a number for the switch in CheckPointsToLine
#define NEAR_SIDE 1            // our name; on the near side of the wall
#define WAS_NEAR_SIDE 2        // our name
#define BEYOND_END 4           // our name; beyond an end of the wall, not beside it
#define WAS_BEYOND_END 8       // our name
#define DOOR_WALL 16           // our name; g_door_wall_f. It makes no difference

float WallIntersectionX;
float WallIntersectionZ;
NEW_COLLISION_DEF G_Arena_Collision[6];

/*
================
Intersect_Lines

Finds the point where two endless lines on the ground, through start and end, cross, and leaves it in WallIntersectionX and WallIntersectionZ. Returns
0 for parallel lines
================
*/
int Intersect_Lines(float *line1_start, float *line1_end, float *line2_start, float *line2_end)
{
    float c1;
    float c2;
    float dev_inv;
    float m1;
    float m2;

    if (line1_end[0] - line1_start[0] != 0.0f)
    {
        m1 = (line1_end[2] - line1_start[2]) / (line1_end[0] - line1_start[0]);
    }
    else
    {
        m1 = 1e+10f;    // parallel to the z axis
    }

    if (line2_end[0] - line2_start[0] != 0.0f)
    {
        m2 = (line2_end[2] - line2_start[2]) / (line2_end[0] - line2_start[0]);
    }
    else
    {
        m2 = 1e+10f;
    }

    if (m1 == m2)
    {
        return 0;
    }

    c1 = line1_start[2] - m1 * line1_start[0];
    c2 = line2_start[2] - m2 * line2_start[0];

    // Cramer's rule for m * x - z + c = 0
    dev_inv = 1.0f / (m1 * -1.0f - m2 * -1.0f);
    WallIntersectionX = (-1.0f * c2 - -1.0f * c1) * dev_inv;
    WallIntersectionZ = (m2 * c1 - m1 * c2) * dev_inv;
    return 1;
}

/*
================
CheckPointsToLine

Tests a sphere that moves from prev_point to point against the wall between two points. With flag 1 it moves point: back to the wall's near side, or
away from the wall's second point (the first one belongs to the wall before). RETEST_COLLISION means that the new place needs another test. Without
the flag it only says whether point is behind the wall
================
*/
SPLINE_COLLISION_RESULT CheckPointsToLine(float *point, float *prev_point, float *spline_point1, float *spline_point2, float radius, int flag)
{
    int side;
    int prev_side;
    int range_flag;     // -1 beyond the wall's first point, 0 beside the wall, 1 beyond its second point
    int prev_range_flag;
    int state;          // our name
    float dist;
    float temp;
    float squared_radius;
    pxVec4f temp_vec;
    pxVec4f intersection;
    SPLINE_COLLISION_RESULT ret;

    ret = NO_COLLISION;
    squared_radius = radius * radius;
    dist = tgtPoint2LineLimitedSquared(point, spline_point1, spline_point2, intersection, 3, &range_flag);
    side = tgtSideOfLine2D(point, spline_point1, spline_point2);

    if (flag == 1)
    {
        prev_side = tgtSideOfLine2D(prev_point, spline_point1, spline_point2);
        tgtPoint2LineLimitedSquared(prev_point, spline_point1, spline_point2, intersection, 3, &prev_range_flag);

        if (range_flag >= 0 && (dist < squared_radius || (range_flag == 0 && side != prev_side)
                    || (range_flag > 0 && side != prev_side && range_flag != prev_range_flag)))
        {
            state = 0;
            if (side > 0)
            {
                state |= NEAR_SIDE;
            }
            if (prev_side > 0)
            {
                state |= WAS_NEAR_SIDE;
            }
            if (range_flag)
            {
                state |= BEYOND_END;
            }
            if (prev_range_flag)
            {
                state |= WAS_BEYOND_END;
            }
            if (g_door_wall_f)
            {
                state |= DOOR_WALL;
            }

            switch (state)
            {
            case 0:
            case NEAR_SIDE:
            case WAS_NEAR_SIDE:
            case NEAR_SIDE | WAS_NEAR_SIDE:
            case WAS_BEYOND_END:
            case NEAR_SIDE | WAS_BEYOND_END:
            case WAS_NEAR_SIDE | WAS_BEYOND_END:
            case NEAR_SIDE | WAS_NEAR_SIDE | WAS_BEYOND_END:
            case DOOR_WALL:
            case NEAR_SIDE | DOOR_WALL:
            case WAS_NEAR_SIDE | DOOR_WALL:
            case NEAR_SIDE | WAS_NEAR_SIDE | DOOR_WALL:
            case WAS_BEYOND_END | DOOR_WALL:
            case NEAR_SIDE | WAS_BEYOND_END | DOOR_WALL:
            case WAS_NEAR_SIDE | WAS_BEYOND_END | DOOR_WALL:
            case NEAR_SIDE | WAS_NEAR_SIDE | WAS_BEYOND_END | DOOR_WALL:
                // beside the wall: back to its near side
                dist = SquareRoot0((int) dist);
                if (side > 0)
                {
                    dist = radius - dist;
                }
                else
                {
                    dist = dist + radius;
                }

                pxMath_SubVector(temp_vec, spline_point2, spline_point1);
                temp = temp_vec[0];
                temp_vec[0] = temp_vec[2];
                temp_vec[2] = -temp;
                pxMath_Normalize(temp_vec, temp_vec);
                pxMath_ScaleVector(temp_vec, temp_vec, dist);
                pxMath_AddVector(point, temp_vec, point);
                ret = COLLISION_FOUND;
                break;

            case NEAR_SIDE | BEYOND_END:
            case WAS_NEAR_SIDE | BEYOND_END:
            case NEAR_SIDE | BEYOND_END | DOOR_WALL:
            case WAS_NEAR_SIDE | BEYOND_END | DOOR_WALL:
                // it has gone round the end
                pxMath_SubVector(temp_vec, point, spline_point2);
                pxMath_Normalize(temp_vec, temp_vec);
                temp_vec[0] = -temp_vec[0];
                temp_vec[2] = -temp_vec[2];
                pxMath_ScaleVector(temp_vec, temp_vec, radius);
                pxMath_AddVector(point, temp_vec, spline_point2);
                ret = RETEST_COLLISION;
                break;

            case BEYOND_END:
            case NEAR_SIDE | WAS_NEAR_SIDE | BEYOND_END:
            case BEYOND_END | WAS_BEYOND_END:
            case NEAR_SIDE | BEYOND_END | WAS_BEYOND_END:
            case WAS_NEAR_SIDE | BEYOND_END | WAS_BEYOND_END:
            case NEAR_SIDE | WAS_NEAR_SIDE | BEYOND_END | WAS_BEYOND_END:
            case BEYOND_END | DOOR_WALL:
            case NEAR_SIDE | WAS_NEAR_SIDE | BEYOND_END | DOOR_WALL:
            case BEYOND_END | WAS_BEYOND_END | DOOR_WALL:
            case NEAR_SIDE | BEYOND_END | WAS_BEYOND_END | DOOR_WALL:
            case WAS_NEAR_SIDE | BEYOND_END | WAS_BEYOND_END | DOOR_WALL:
            case NEAR_SIDE | WAS_NEAR_SIDE | BEYOND_END | WAS_BEYOND_END | DOOR_WALL:
                // too near to the end
                pxMath_SubVector(temp_vec, point, spline_point2);
                pxMath_Normalize(temp_vec, temp_vec);
                pxMath_ScaleVector(temp_vec, temp_vec, radius);
                pxMath_AddVector(point, temp_vec, spline_point2);
                ret = COLLISION_FOUND;
                break;
            }
        }
    }
    else
    {
        if (range_flag >= 0 && side < 0)
        {
            ret = COLLISION_FOUND;
        }
    }
    return ret;
}

/*
================
CheckPointToSpline

CheckPointsToLine for each side of a closed line of spline_oount points. Returns 1 when a side was hit; without flag 1 the first one ends the search
================
*/
int CheckPointToSpline(float *point, float *prev_point, int spline_oount, pxVec4f *spline_ptr, float radius, int flag)
{
    int vec1;
    int vec2;   // our name
    int ret;
    pxVec4f vec1_ptr;
    pxVec4f vec2_ptr;
    SPLINE_COLLISION_RESULT result;

    ret = 0;

    if (gNoWalls_f)
    {
        return 0;
    }

    for (vec1 = 0; vec1 < spline_oount; vec1++)
    {
        vec2 = (vec1 + 1) % spline_oount;
        pxMath_CopyVector(vec1_ptr, spline_ptr[vec1]);
        pxMath_CopyVector(vec2_ptr, spline_ptr[vec2]);

        result = CheckPointsToLine(point, prev_point, vec1_ptr, vec2_ptr, radius, flag);
        if (result == COLLISION_FOUND)
        {
            if (flag == 1)
            {
                ret = 1;
            }
            else
            {
                return 1;
            }
        }
        else if (result == RETEST_COLLISION)
        {
            vec1 = -1;    // from the first side again
        }
    }
    return ret;
}

/*
================
CheckPointToWalls

CheckPointsToLine for a list of walls. Returns 1 when one was hit, and its flags in wall_flags; without flag 1 the first one ends the search
================
*/
int CheckPointToWalls(float *point, float *prev_point, int wall_oount, NEW_WALLSECTION_DEF *wall_ptr, float radius, int flag,
        unsigned int *wall_flags)
{
    int w;
    int ret;
    SPLINE_COLLISION_RESULT result;
    NEW_WALLSECTION_DEF *first_wall_ptr = wall_ptr;    // our name

    ret = 0;

    if (gNoWalls_f)
    {
        return 0;
    }

    for (w = 0; w < wall_oount; w++)
    {
        result = CheckPointsToLine(point, prev_point, wall_ptr->point1, wall_ptr->point2, radius, flag);
        if (result == COLLISION_FOUND)
        {
            *wall_flags = wall_ptr->flags;
            if (flag == 1)
            {
                ret = 1;
            }
            else
            {
                return 1;
            }
        }
        else if (result == RETEST_COLLISION)
        {
            w = -1;    // from the first wall again
            wall_ptr = first_wall_ptr;
            continue;
        }
        wall_ptr++;
    }
    return ret;
}

/*
================
CheckPointToWallProximity

CheckPointToWalls for all boundaries of the arena's current part that aren't switched off, up to the first one that is hit
================
*/
int CheckPointToWallProximity(float *point, float *prev_point, float radius, int flag, unsigned int *wall_flags)
{
    int b;
    int ret;
    NEW_COLLISION_DEF *arena_ptr;
    NEW_BOUNDARY_DEF *boundary_ptr;

    ret = 0;
    arena_ptr = &G_Arena_Collision[Background_Sub_Number];

    for (b = 0; b < arena_ptr->count; b++)
    {
        boundary_ptr = &arena_ptr->data[b];
        if (boundary_ptr->flags & 1)
        {
            continue;
        }

        if (((Background_Number == 6 && Background_Sub_Number == 2) || (Background_Number == 11 && Background_Sub_Number == 1)) && b == 1)
        {
            g_door_wall_f = 1;
        }
        else
        {
            g_door_wall_f = 0;
        }

        ret = CheckPointToWalls(point, prev_point, boundary_ptr->count, boundary_ptr->walls, radius, flag, wall_flags);
        if (ret)
        {
            break;
        }
    }

    g_door_wall_f = 1;
    return ret;
}

/*
================
SetArenaCollision

Switches the walls off (1) or on that change during a match: around the hole in the Egyptian tomb and at the doors to the court of the X-mansion
================
*/
void SetArenaCollision(int flags)
{
    NEW_COLLISION_DEF *arena_ptr;
    NEW_BOUNDARY_DEF *boundary_ptr;

    switch (Background_Number)
    {
    case 11:
        arena_ptr = &G_Arena_Collision[1];
        boundary_ptr = &arena_ptr->data[1];
        boundary_ptr->flags = flags;
        if (flags == 1)
        {
            g_egypt_hole_f = 0;
        }
        else
        {
            g_egypt_hole_f = 1;
        }
        break;

    case 6:
        arena_ptr = &G_Arena_Collision[2];
        boundary_ptr = &arena_ptr->data[1];
        boundary_ptr->flags = flags;
        if (flags == 1)
        {
            g_xmansion_court_f = 0;
            if (params2.game_mode != GAME_MODE_STORY)
            {
                GameEvents_Reset();
            }
            func_0017E058();
        }
        else
        {
            g_xmansion_court_f = 1;
        }
        break;
    }
}

/*
================
IntersectingWallLeft_F

Returns 1 when the endless line through two points crosses the point's z at a smaller x than the point's
================
*/
int IntersectingWallLeft_F(float *point, float *spline_point1, float *spline_point2)
{
    pxVec4f point2;

    pxMath_CopyVector(point2, point);
    point2[0] += 1.0f;

    Intersect_Lines(spline_point1, spline_point2, point, point2);
    if (WallIntersectionX < point[0])
    {
        return 1;
    }
    return 0;
}

/*
================
InsideArenaWallCheck

Returns 1 when a line from the point towards smaller x crosses the wall between two points. An end at the point's z counts only when it is the one
with the greater z, so that two walls that meet there count once
================
*/
int InsideArenaWallCheck(float *point, float *spline_point1, float *spline_point2)
{
    if (spline_point1[2] == spline_point2[2])
    {
        return 0;
    }
    if ((spline_point1[2] - point[2]) * (spline_point2[2] - point[2]) > 0.0f)
    {
        return 0;   // both ends on the same side
    }
    if (point[2] == LesserOf2Floats(spline_point1[2], spline_point2[2]))
    {
        return 0;
    }
    return IntersectingWallLeft_F(point, spline_point1, spline_point2);
}

/*
================
WithinWallCheck

Returns 1 when a point is inside a closed line of walls: then an odd number of them lies to one side of it
================
*/
int WithinWallCheck(float *point, int spline_oount, NEW_WALLSECTION_DEF *spline_ptr)
{
    int s;
    int WallsLeftOfPlayer;

    WallsLeftOfPlayer = 0;
    for (s = 0; s < spline_oount; s++)
    {
        WallsLeftOfPlayer += InsideArenaWallCheck(point, spline_ptr->point1, spline_ptr->point2);
        spline_ptr++;
    }
    return WallsLeftOfPlayer & 1;
}

/*
================
WithinSplineCheck

The same for a closed line of spline_oount points
================
*/
int WithinSplineCheck(float *point, int spline_oount, pxVec4f *spline_ptr)
{
    int s;
    int WallsLeftOfPlayer;

    WallsLeftOfPlayer = 0;
    for (s = 0; s < spline_oount; s++)
    {
        WallsLeftOfPlayer += InsideArenaWallCheck(point, spline_ptr[s], spline_ptr[(s + 1) % spline_oount]);
    }
    return WallsLeftOfPlayer & 1;
}
