// Obj_Proc.cpp -- what the variables of an arena's model say about its parts: walls, transitions, and when a part is hidden

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"
#include "../../../PS2/Maths/ps2vector.h"

pxVec4f *ceiling_splines[6][2];     // our name; the ceilings of each area
int area_part_count[9];             // our name; how many of object_process_list belong to each area
OBJPROCINFO **area_parts[9];        // our name; and which


TRANS_DEF interaction_parameter_list[161] = {
    { "SHARED_INT1", SHARED_INTERACTION_1 },
    { "SHARED_INT2", SHARED_INTERACTION_2 },
    { "SHARED_INT3", SHARED_INTERACTION_3 },
    { "SHARED_INT4", SHARED_INTERACTION_4 },
    { "SHARED_INT5", SHARED_INTERACTION_5 },
    { "SHARED_INT6", SHARED_INTERACTION_6 },
    { "SHARED_INT7", SHARED_INTERACTION_7 },
    { "SHARED_INT8", SHARED_INTERACTION_8 },
    { "CYCLOPS_INT", CYCLOPS_INTERACTION },
    { "BEAST_INT", BEAST_INTERACTION },
    { "PHOENIX_INT", PHOENIX_INTERACTION },
    { "TOAD_INT", TOAD_INTERACTION },
    { "MAGNETO_INT", MAGNETO_INTERACTION },
    { "FORGE_INT", FORGE_INTERACTION },
    { "HAVOK_INT", HAVOK_INTERACTION },
    { "DARKPHO_INT", DARKPHO_INTERACTION },
    { "MANHATTAN_TR1", MANHATTAN_TRANSITION_START },
    { "MANHATTAN_TR2", MANHATTAN_TRANSITION_2 },
    { "MANHATTAN_TR3", MANHATTAN_TRANSITION_3 },
    { "MANHATTAN_TR4", MANHATTAN_TRANSITION_4 },
    { "MANHATTAN_TR5", MANHATTAN_TRANSITION_5 },
    { "MANHATTAN_TR6", MANHATTAN_TRANSITION_6 },
    { "MANHATTAN_TR7", MANHATTAN_TRANSITION_7 },
    { "MANHATTAN_TR8", MANHATTAN_TRANSITION_8 },
    { "MANHATTAN_TR9", MANHATTAN_TRANSITION_9 },
    { "MANHATTAN_TR10", MANHATTAN_TRANSITION_10 },
    { "MANHATTAN_TR11", MANHATTAN_TRANSITION_11 },
    { "MANHATTAN_TR12", MANHATTAN_TRANSITION_12 },
    { "MANHATTAN_TR13", MANHATTAN_TRANSITION_13 },
    { "MANHATTAN_TR14", MANHATTAN_TRANSITION_14 },
    { "MANHATTAN_TR15", MANHATTAN_TRANSITION_15 },
    { "MANHATTAN_TR16", MANHATTAN_TRANSITION_16 },
    { "SAVAGE_TR1", MANHATTAN_TRANSITION_END },
    { "SAVAGE_TR2", SAVAGE_TRANSITION_2 },
    { "SAVAGE_TR3", SAVAGE_TRANSITION_3 },
    { "SAVAGE_TR4", SAVAGE_TRANSITION_4 },
    { "SAVAGE_TR5", SAVAGE_TRANSITION_5 },
    { "SAVAGE_TR6", SAVAGE_TRANSITION_6 },
    { "SAVAGE_TR7", SAVAGE_TRANSITION_7 },
    { "SAVAGE_TR8", SAVAGE_TRANSITION_8 },
    { "SAVAGE_TR9", SAVAGE_TRANSITION_9 },
    { "SAVAGE_TR10", SAVAGE_TRANSITION_10 },
    { "SAVAGE_TR11", SAVAGE_TRANSITION_11 },
    { "SAVAGE_TR12", SAVAGE_TRANSITION_12 },
    { "SAVAGE_TR13", SAVAGE_TRANSITION_13 },
    { "SAVAGE_TR14", SAVAGE_TRANSITION_14 },
    { "SAVAGE_TR15", SAVAGE_TRANSITION_15 },
    { "SAVAGE_TR16", SAVAGE_TRANSITION_16 },
    { "MANSION_TR1", SAVAGE_TRANSITION_END },
    { "MANSION_TR2", XMANSION_TRANSITION_2 },
    { "MANSION_TR3", XMANSION_TRANSITION_3 },
    { "MANSION_TR4", XMANSION_TRANSITION_4 },
    { "MANSION_TR5", XMANSION_TRANSITION_5 },
    { "MANSION_TR6", XMANSION_TRANSITION_6 },
    { "MANSION_TR7", XMANSION_TRANSITION_7 },
    { "MANSION_TR8", XMANSION_TRANSITION_8 },
    { "MANSION_TR9", XMANSION_TRANSITION_9 },
    { "MANSION_TR10", XMANSION_TRANSITION_10 },
    { "MANSION_TR11", XMANSION_TRANSITION_11 },
    { "MANSION_TR12", XMANSION_TRANSITION_12 },
    { "MANSION_TR13", XMANSION_TRANSITION_13 },
    { "MANSION_TR14", XMANSION_TRANSITION_14 },
    { "MANSION_TR15", XMANSION_TRANSITION_15 },
    { "MANSION_TR16", XMANSION_TRANSITION_16 },
    { "DANGER_TR1", XMANSION_TRANSITION_END },
    { "DANGER_TR2", DANGER_TRANSITION_2 },
    { "DANGER_TR3", DANGER_TRANSITION_3 },
    { "DANGER_TR4", DANGER_TRANSITION_4 },
    { "DANGER_TR5", DANGER_TRANSITION_5 },
    { "DANGER_TR6", DANGER_TRANSITION_6 },
    { "DANGER_TR7", DANGER_TRANSITION_7 },
    { "DANGER_TR8", DANGER_TRANSITION_8 },
    { "DANGER_TR9", DANGER_TRANSITION_9 },
    { "DANGER_TR10", DANGER_TRANSITION_10 },
    { "DANGER_TR11", DANGER_TRANSITION_11 },
    { "DANGER_TR12", DANGER_TRANSITION_12 },
    { "DANGER_TR13", DANGER_TRANSITION_13 },
    { "DANGER_TR14", DANGER_TRANSITION_14 },
    { "DANGER_TR15", DANGER_TRANSITION_15 },
    { "DANGER_TR16", DANGER_TRANSITION_16 },
    { "SPACE_TR1", DANGER_TRANSITION_END },
    { "SPACE_TR2", SPACE_TRANSITION_2 },
    { "SPACE_TR3", SPACE_TRANSITION_3 },
    { "SPACE_TR4", SPACE_TRANSITION_4 },
    { "SPACE_TR5", SPACE_TRANSITION_5 },
    { "SPACE_TR6", SPACE_TRANSITION_6 },
    { "SPACE_TR7", SPACE_TRANSITION_7 },
    { "SPACE_TR8", SPACE_TRANSITION_8 },
    { "SPACE_TR9", SPACE_TRANSITION_9 },
    { "SPACE_TR10", SPACE_TRANSITION_10 },
    { "SPACE_TR11", SPACE_TRANSITION_11 },
    { "SPACE_TR12", SPACE_TRANSITION_12 },
    { "SPACE_TR13", SPACE_TRANSITION_13 },
    { "SPACE_TR14", SPACE_TRANSITION_14 },
    { "SPACE_TR15", SPACE_TRANSITION_15 },
    { "SPACE_TR16", SPACE_TRANSITION_16 },
    { "MORLOCK_TR1", SPACE_TRANSITION_END },
    { "MORLOCK_TR2", MORLOCK_TRANSITION_2 },
    { "MORLOCK_TR3", MORLOCK_TRANSITION_3 },
    { "MORLOCK_TR4", MORLOCK_TRANSITION_4 },
    { "MORLOCK_TR5", MORLOCK_TRANSITION_5 },
    { "MORLOCK_TR6", MORLOCK_TRANSITION_6 },
    { "MORLOCK_TR7", MORLOCK_TRANSITION_7 },
    { "MORLOCK_TR8", MORLOCK_TRANSITION_8 },
    { "MORLOCK_TR9", MORLOCK_TRANSITION_9 },
    { "MORLOCK_TR10", MORLOCK_TRANSITION_10 },
    { "MORLOCK_TR11", MORLOCK_TRANSITION_11 },
    { "MORLOCK_TR12", MORLOCK_TRANSITION_12 },
    { "MORLOCK_TR13", MORLOCK_TRANSITION_13 },
    { "MORLOCK_TR14", MORLOCK_TRANSITION_14 },
    { "MORLOCK_TR15", MORLOCK_TRANSITION_15 },
    { "MORLOCK_TR16", MORLOCK_TRANSITION_16 },
    { "CITADEL_TR1", MORLOCK_TRANSITION_END },
    { "CITADEL_TR2", CITADEL_TRANSITION_2 },
    { "CITADEL_TR3", CITADEL_TRANSITION_3 },
    { "CITADEL_TR4", CITADEL_TRANSITION_4 },
    { "CITADEL_TR5", CITADEL_TRANSITION_5 },
    { "CITADEL_TR6", CITADEL_TRANSITION_6 },
    { "CITADEL_TR7", CITADEL_TRANSITION_7 },
    { "CITADEL_TR8", CITADEL_TRANSITION_8 },
    { "CITADEL_TR9", CITADEL_TRANSITION_9 },
    { "CITADEL_TR10", CITADEL_TRANSITION_10 },
    { "CITADEL_TR11", CITADEL_TRANSITION_11 },
    { "CITADEL_TR12", CITADEL_TRANSITION_12 },
    { "CITADEL_TR13", CITADEL_TRANSITION_13 },
    { "CITADEL_TR14", CITADEL_TRANSITION_14 },
    { "CITADEL_TR15", CITADEL_TRANSITION_15 },
    { "CITADEL_TR16", CITADEL_TRANSITION_16 },
    { "EGYPT_TR1", CITADEL_TRANSITION_END },
    { "EGYPT_TR2", EGYPT_TRANSITION_2 },
    { "EGYPT_TR3", EGYPT_TRANSITION_3 },
    { "EGYPT_TR4", EGYPT_TRANSITION_4 },
    { "EGYPT_TR5", EGYPT_TRANSITION_5 },
    { "EGYPT_TR6", EGYPT_TRANSITION_6 },
    { "EGYPT_TR7", EGYPT_TRANSITION_7 },
    { "EGYPT_TR8", EGYPT_TRANSITION_8 },
    { "EGYPT_TR9", EGYPT_TRANSITION_9 },
    { "EGYPT_TR10", EGYPT_TRANSITION_10 },
    { "EGYPT_TR11", EGYPT_TRANSITION_11 },
    { "EGYPT_TR12", EGYPT_TRANSITION_12 },
    { "EGYPT_TR13", EGYPT_TRANSITION_13 },
    { "EGYPT_TR14", EGYPT_TRANSITION_14 },
    { "EGYPT_TR15", EGYPT_TRANSITION_15 },
    { "EGYPT_TR16", EGYPT_TRANSITION_16 },
    { "BAR_TR1", EGYPT_TRANSITION_END },
    { "BAR_TR2", BAR_TRANSITION_2 },
    { "BAR_TR3", BAR_TRANSITION_3 },
    { "BAR_TR4", BAR_TRANSITION_4 },
    { "BAR_TR5", BAR_TRANSITION_5 },
    { "BAR_TR6", BAR_TRANSITION_6 },
    { "BAR_TR7", BAR_TRANSITION_7 },
    { "BAR_TR8", BAR_TRANSITION_8 },
    { "BAR_TR9", BAR_TRANSITION_9 },
    { "BAR_TR10", BAR_TRANSITION_10 },
    { "BAR_TR11", BAR_TRANSITION_11 },
    { "BAR_TR12", BAR_TRANSITION_12 },
    { "BAR_TR13", BAR_TRANSITION_13 },
    { "BAR_TR14", BAR_TRANSITION_14 },
    { "BAR_TR15", BAR_TRANSITION_15 },
    { "BAR_TR16", BAR_TRANSITION_16 }
};
TRANS_SPLINE_DEF spline_parameter_list[37] = {
    { "MANHATTAN_SP1", TRANSITION_SPLINE_1 },
    { "MANHATTAN_SP2", TRANSITION_SPLINE_2 },
    { "MANHATTAN_SP3", TRANSITION_SPLINE_3 },
    { "MANHATTAN_SP4", TRANSITION_SPLINE_4 },
    { "SAVAGE_SP1", TRANSITION_SPLINE_1 },
    { "SAVAGE_SP2", TRANSITION_SPLINE_2 },
    { "SAVAGE_SP3", TRANSITION_SPLINE_3 },
    { "SAVAGE_SP4", TRANSITION_SPLINE_4 },
    { "MANSION_SP1", TRANSITION_SPLINE_1 },
    { "MANSION_SP2", TRANSITION_SPLINE_2 },
    { "MANSION_SP3", TRANSITION_SPLINE_3 },
    { "MANSION_SP4", TRANSITION_SPLINE_4 },
    { "DANGER_SP1", TRANSITION_SPLINE_1 },
    { "DANGER_SP2", TRANSITION_SPLINE_2 },
    { "DANGER_SP3", TRANSITION_SPLINE_3 },
    { "DANGER_SP4", TRANSITION_SPLINE_4 },
    { "SPACE_SP1", TRANSITION_SPLINE_1 },
    { "SPACE_SP2", TRANSITION_SPLINE_2 },
    { "SPACE_SP3", TRANSITION_SPLINE_3 },
    { "SPACE_SP4", TRANSITION_SPLINE_4 },
    { "MORLOCK_SP1", TRANSITION_SPLINE_1 },
    { "MORLOCK_SP2", TRANSITION_SPLINE_2 },
    { "MORLOCK_SP3", TRANSITION_SPLINE_3 },
    { "MORLOCK_SP4", TRANSITION_SPLINE_4 },
    { "CITADEL_SP1", TRANSITION_SPLINE_1 },
    { "CITADEL_SP2", TRANSITION_SPLINE_2 },
    { "CITADEL_SP3", TRANSITION_SPLINE_3 },
    { "CITADEL_SP4", TRANSITION_SPLINE_4 },
    { "EGYPT_SP1", TRANSITION_SPLINE_1 },
    { "EGYPT_SP2", TRANSITION_SPLINE_2 },
    { "EGYPT_SP3", TRANSITION_SPLINE_3 },
    { "EGYPT_SP4", TRANSITION_SPLINE_4 },
    { "BAR_SP1", TRANSITION_SPLINE_1 },
    { "BAR_SP2", TRANSITION_SPLINE_2 },
    { "BAR_SP3", TRANSITION_SPLINE_3 },
    { "BAR_SP4", TRANSITION_SPLINE_4 }
};
OBJPROCDEF object_process_list;

/*
================
CopyCollisionSpline

Makes count - 1 walls out of the points of a spline, one from each point to the next
================
*/
void CopyCollisionSpline(GAME_CHUNK_SPLINE *pSplineChunk, NEW_BOUNDARY_DEF *bound_ptr, NEW_WALLSECTION_DEF *wall_ptr, unsigned int flags, int count)
{
    int w1;
    int w2;     // our name

    for (w1 = 0; w1 < count - 1; w1++, wall_ptr++)
    {
        w2 = (w1 + 1) % pSplineChunk->iPointCount;

        if (flags & 0x100000)    // bitCollisionVisible
        {
            wall_ptr->flags = 1;
        }
        else
        {
            wall_ptr->flags = 0;
        }

        wall_ptr->point1[0] = pSplineChunk->pPoints[w1].x;
        wall_ptr->point1[1] = 0.0f;
        wall_ptr->point1[2] = pSplineChunk->pPoints[w1].z;
        wall_ptr->point1[3] = 1.0f;
        wall_ptr->point2[0] = pSplineChunk->pPoints[w2].x;
        wall_ptr->point2[1] = 0.0f;
        wall_ptr->point2[2] = pSplineChunk->pPoints[w2].z;
        wall_ptr->point2[3] = 1.0f;
    }
}

/*
================
WallCollisionSetup

Builds the walls of the arena, G_Arena_Collision, from the splines that are marked as collision. A spline belongs to one of six areas, and several
splines of an area with the same merge number become one boundary. The first round counts, the second one copies
================
*/
void WallCollisionSetup(VarList_Visible *pVisibleVarList, int iElements)
{
    int b;
    int i;
    int area;
    int merge;
    int merge_line_list[6][6];
    int point_count_list[6][4];
    unsigned int *temp_ptr;
    VarList_Visible *copy_ptr;
    GAME_CHUNK_SPLINE *pSplineChunk;
    NEW_BOUNDARY_DEF *bound_ptr;
    NEW_WALLSECTION_DEF *wall_ptr;      // our name

    if (!pVisibleVarList)
    {
        return;
    }

    for (i = 0; i < 6; i++)
    {
        for (b = 0; b < 6; b++)
        {
            merge_line_list[i][b] = -1;
        }
    }
    for (i = 0; i < 6; i++)
    {
        for (b = 0; b < 4; b++)
        {
            point_count_list[i][b] = 0;
        }
    }
    for (i = 0; i < 6; i++)
    {
        G_Arena_Collision[i].count = 0;
    }

    copy_ptr = pVisibleVarList;
    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        temp_ptr = (unsigned int *) &copy_ptr->iVisible;

        if (*temp_ptr & 0x180000)    // bitCollision, bitCollisionVisible
        {
            if (gpChunkContainer->IsGameChunkPtrASpline(copy_ptr->iChunkIndex))
            {
                pSplineChunk = (GAME_CHUNK_SPLINE *) gpChunkContainer->GetGameChunkPtrFromChunkID(copy_ptr->iChunkIndex)->pData;

                for (area = 0; area < 6; area++)    // bitArea1 to bitArea6
                {
                    if ((*temp_ptr >> area) & 1)
                    {
                        break;
                    }
                }

                if (*temp_ptr & 0x7E00000)    // bitCollisionMerge1 to bitCollisionMerge6
                {
                    for (merge = 0; merge < 6; merge++)
                    {
                        if (*temp_ptr & (0x200000 << merge))
                        {
                            break;
                        }
                    }
                }
                else
                {
                    merge = -1;
                }

                if (merge >= 0)
                {
                    if (merge_line_list[area][merge] < 0)
                    {
                        merge_line_list[area][merge] = G_Arena_Collision[area].count;
                        point_count_list[area][G_Arena_Collision[area].count] = pSplineChunk->iPointCount - 1;
                        G_Arena_Collision[area].count++;
                    }
                    else
                    {
                        point_count_list[area][merge_line_list[area][merge]] += pSplineChunk->iPointCount - 1;
                    }
                }
                else
                {
                    point_count_list[area][G_Arena_Collision[area].count] = pSplineChunk->iPointCount;
                    G_Arena_Collision[area].count++;
                }
            }
        }
    }

    for (i = 0; i < 6; i++)
    {
        if (G_Arena_Collision[i].count)
        {
            G_Arena_Collision[i].data = (NEW_BOUNDARY_DEF *) MEMORY_ALLOC(gCurrentAllocType,
                    G_Arena_Collision[i].count * sizeof(NEW_BOUNDARY_DEF), 650);
            bound_ptr = G_Arena_Collision[i].data;

            for (b = 0; b < G_Arena_Collision[i].count; b++, bound_ptr++)
            {
                bound_ptr->count = point_count_list[i][b];
                bound_ptr->flags = 0;
                bound_ptr->walls = (NEW_WALLSECTION_DEF *) MEMORY_ALLOC(gCurrentAllocType, bound_ptr->count * sizeof(NEW_WALLSECTION_DEF), 673);
            }
        }
    }

    for (i = 0; i < 6; i++)
    {
        for (b = 0; b < 6; b++)
        {
            merge_line_list[i][b] = -1;
        }
    }
    for (i = 0; i < 6; i++)
    {
        for (b = 0; b < 4; b++)
        {
            point_count_list[i][b] = 0;
        }
    }
    for (i = 0; i < 6; i++)
    {
        G_Arena_Collision[i].count = 0;
    }

    copy_ptr = pVisibleVarList;
    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        temp_ptr = (unsigned int *) &copy_ptr->iVisible;

        if (*temp_ptr & 0x180000)
        {
            if (gpChunkContainer->IsGameChunkPtrASpline(copy_ptr->iChunkIndex))
            {
                pSplineChunk = (GAME_CHUNK_SPLINE *) gpChunkContainer->GetGameChunkPtrFromChunkID(copy_ptr->iChunkIndex)->pData;

                for (area = 0; area < 6; area++)
                {
                    if ((*temp_ptr >> area) & 1)
                    {
                        break;
                    }
                }

                if (*temp_ptr & 0x7E00000)
                {
                    for (merge = 0; merge < 6; merge++)
                    {
                        if (*temp_ptr & (0x200000 << merge))
                        {
                            break;
                        }
                    }
                }
                else
                {
                    merge = -1;
                }

                if (merge >= 0)
                {
                    if (merge_line_list[area][merge] < 0)
                    {
                        merge_line_list[area][merge] = G_Arena_Collision[area].count;

                        bound_ptr = G_Arena_Collision[area].data;
                        bound_ptr += G_Arena_Collision[area].count;
                        wall_ptr = bound_ptr->walls + point_count_list[area][G_Arena_Collision[area].count];
                        CopyCollisionSpline(pSplineChunk, bound_ptr, wall_ptr, *temp_ptr, pSplineChunk->iPointCount);

                        point_count_list[area][merge_line_list[area][merge]] = pSplineChunk->iPointCount - 1;
                        G_Arena_Collision[area].count++;
                    }
                    else
                    {
                        bound_ptr = G_Arena_Collision[area].data;
                        bound_ptr += merge_line_list[area][merge];
                        wall_ptr = bound_ptr->walls + point_count_list[area][merge_line_list[area][merge]];
                        CopyCollisionSpline(pSplineChunk, bound_ptr, wall_ptr, *temp_ptr, pSplineChunk->iPointCount);

                        point_count_list[area][merge_line_list[area][merge]] += pSplineChunk->iPointCount - 1;
                    }
                }
                else
                {
                    // BUG: merge is -1 here, so this takes the number in front of the area's list for that of the boundary,
                    // which is G_Arena_Collision[area].count
                    bound_ptr = G_Arena_Collision[area].data;
                    bound_ptr += merge_line_list[area][merge];
                    wall_ptr = bound_ptr->walls + point_count_list[area][merge_line_list[area][0]];
                    CopyCollisionSpline(pSplineChunk, bound_ptr, wall_ptr, *temp_ptr, pSplineChunk->iPointCount);

                    point_count_list[area][G_Arena_Collision[area].count] = pSplineChunk->iPointCount;
                    G_Arena_Collision[area].count++;
                }
            }
        }
    }
}

/*
================
CeilingSplineSetup

Fills ceiling_splines from the splines that are marked as a ceiling. A spline belongs to one of six areas; four of its points are used
================
*/
void CeilingSplineSetup(VarList_Visible *pVisibleVarList, int iElements)
{
    int i;
    int area;
    int p;
    int count_list[6];
    unsigned int *temp_ptr;
    VarList_Visible *copy_ptr;
    GAME_CHUNK_SPLINE *pSplineChunk;
    pxVec4f *points;

    if (!pVisibleVarList)
    {
        return;
    }

    for (area = 0; area < 6; area++)
    {
        for (i = 0; i < 2; i++)
        {
            ceiling_splines[area][i] = NULL;
        }
        count_list[area] = 0;
    }

    copy_ptr = pVisibleVarList;
    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        temp_ptr = (unsigned int *) &copy_ptr->iVisible;

        if (*temp_ptr & 0x8000000)    // bitceiling
        {
            if (gpChunkContainer->IsGameChunkPtrASpline(copy_ptr->iChunkIndex))
            {
                pSplineChunk = (GAME_CHUNK_SPLINE *) gpChunkContainer->GetGameChunkPtrFromChunkID(copy_ptr->iChunkIndex)->pData;

                for (area = 0; area < 6; area++)    // bitArea1 to bitArea6
                {
                    if ((*temp_ptr >> area) & 1)
                    {
                        break;
                    }
                }

                points = (pxVec4f *) MEMORY_ALLOC(gCurrentAllocType, 4 * sizeof(pxVec4f), 967);
                for (p = 0; p < 4; p++)
                {
                    *(VU_VECTOR *) points[p] = VU_SetVector(pSplineChunk->pPoints[p].x, pSplineChunk->pPoints[p].y, pSplineChunk->pPoints[p].z, 1.0f);
                }

                ceiling_splines[area][count_list[area]] = points;
                count_list[area]++;
            }
        }
    }
}

/*
================
func_0015CF58

Finds the ceiling over a point: whether there is one, and its height in pHeight
================
*/
int func_0015CF58(float *pPoint, float *pHeight)
{
    int i;
    int ret = 0;
    pxVec4f *spline_ptr;
    pxVec4f corner;

    for (i = 0; i < 2; i++)
    {
        spline_ptr = ceiling_splines[Background_Sub_Number][i];
        if (!spline_ptr)
        {
            continue;
        }

        // BUG: the address of the pointer, not the point
        if (WithinSplineCheck((float *) &pPoint, 4, spline_ptr))
        {
            *(VU_VECTOR *) corner = *(VU_VECTOR *) spline_ptr[0];
            *pHeight = corner[1];
            ret = 1;
            break;
        }
    }
    return ret;
}

/*
================
ObjectVisibiltySetup

Makes the list of the arena's parts that hide when they stand between the camera and the fighters, with the radius of each. A spline that is marked as
a wall belongs to the part that is its parent and gives its outline
================
*/
void ObjectVisibiltySetup(VarList_Visible *pVisibleVarList, int iElements)
{
    int c;
    int i;
    int p;
    int id;
    int area;               // our name
    float val;
    float dist;
    float bounds[8][4];
    VarList_Visible *copy_ptr;
    OBJPROCINFO *proc_ptr;
    GAME_CHUNK_SPLINE *pSplineChunk;

    if (!pVisibleVarList)
    {
        return;
    }

    object_process_list.count = 0;
    copy_ptr = pVisibleVarList;
    for (area = 0; area < 9; area++)
    {
        area_part_count[area] = 0;
    }

    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        if (copy_ptr->iVisible.bitSeeThru || copy_ptr->iVisible.bitSeeInvis)
        {
            int flags;      // our name

            object_process_list.count++;
            flags = *(int *) &copy_ptr->iVisible;
            for (area = 0; area < 9; area++)
            {
                if ((flags >> area) & 1)    // bitArea1 to bitArea9
                {
                    area_part_count[area]++;
                }
            }
        }
    }

    proc_ptr = (OBJPROCINFO *) MEMORY_ALLOC(gCurrentAllocType, object_process_list.count * sizeof(OBJPROCINFO), 1175);
    for (area = 0; area < 9; area++)
    {
        if (area_part_count[area])
        {
            area_parts[area] = (OBJPROCINFO **) MEMORY_ALLOC(gCurrentAllocType, area_part_count[area] * sizeof(OBJPROCINFO *), 1186);
            area_part_count[area] = 0;
        }
    }
    object_process_list.info = proc_ptr;

    copy_ptr = pVisibleVarList;
    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        if (copy_ptr->iVisible.bitSeeThru || copy_ptr->iVisible.bitSeeInvis)
        {
            proc_ptr->object = copy_ptr->iRenderedObjectIndex;
            proc_ptr->flags = *(unsigned int *) &copy_ptr->iVisible;

            PxAnim_Get_Sub_Object_Local_Bound((tgt_Object_Type *) &G_Objects[0], bounds[0], proc_ptr->object);

            // The corner that is farthest away from the middle
            dist = 0.0f;
            for (p = 0; p < 4; p++)
            {
                val = NewDistance_2D(0.0f, 0.0f, bounds[p][0], bounds[p][2]);
                if (val > dist)
                {
                    dist = val;
                }
            }

            proc_ptr->radius = (int) dist;
            proc_ptr->group_radius = 0;
            proc_ptr->prev = NULL;
            proc_ptr->next = NULL;
            proc_ptr->spline_parent = 0;
            proc_ptr->spline_count = 0;
            for (c = 0; c < 16; c++)
            {
                proc_ptr->points[c][0] = 0.0f;
                proc_ptr->points[c][1] = 0.0f;
            }

            for (area = 0; area < 9; area++)
            {
                if (proc_ptr->flags & (1 << area))
                {
                    area_parts[area][area_part_count[area]] = proc_ptr;
                    area_part_count[area]++;
                }
            }
            proc_ptr++;
        }
    }

    copy_ptr = pVisibleVarList;
    for (i = 0; i < iElements; i++, copy_ptr++)
    {
        if (copy_ptr->iVisible.bitWall || copy_ptr->iVisible.bitVisible)
        {
            if (gpChunkContainer->IsGameChunkPtrASpline(copy_ptr->iChunkIndex))
            {
                pSplineChunk = (GAME_CHUNK_SPLINE *) gpChunkContainer->GetGameChunkPtrFromChunkID(copy_ptr->iChunkIndex)->pData;
                id = pSplineChunk->iParentChunkID;

                proc_ptr = object_process_list.info;
                for (p = 0; p < object_process_list.count; p++, proc_ptr++)
                {
                    if (proc_ptr->object == id)
                    {
                        proc_ptr->spline_parent = 1;

                        proc_ptr->spline_count = pSplineChunk->iPointCount;
                        for (c = 0; c < pSplineChunk->iPointCount; c++)
                        {
                            val = pSplineChunk->pPoints[c].x;
                            proc_ptr->points[c][0] = val;
                            val = pSplineChunk->pPoints[c].z;
                            proc_ptr->points[c][1] = val;
                        }
                        proc_ptr->spline_flags = *(unsigned int *) &copy_ptr->iVisible;
                        break;
                    }
                }
            }
        }
    }
}

/*
================
CreateVisibilitySphere

Gives all parts of a group, from proc_ptr on along prev, one middle and one radius that hold them all
================
*/
void CreateVisibilitySphere(OBJPROCINFO *proc_ptr)
{
    int p;
    float xpos;
    float zpos;
    float minx;
    float minz;
    float maxx;
    float maxz;
    float radius;
    float bounds[8][4];
    OBJPROCINFO *copy_ptr;

    if (!proc_ptr->prev)
    {
        return;
    }

    copy_ptr = proc_ptr;

    tgtGet_Sub_Object_Position(&G_Objects[0], &tsobject, proc_ptr->object, 0, 0, 0);
    minx = tsobject.x;
    minz = tsobject.z;
    maxx = tsobject.x;
    maxz = tsobject.z;

    while (proc_ptr)
    {
        tgtGet_Sub_Object_Position(&G_Objects[0], &tsobject, proc_ptr->object, 0, 0, 0);
        PxAnim_Get_Sub_Object_Local_Bound((tgt_Object_Type *) &G_Objects[0], bounds[0], proc_ptr->object);

        for (p = 0; p < 4; p++)
        {
            bounds[p][0] += tsobject.x;
            bounds[p][2] += tsobject.z;
            if (bounds[p][0] < minx)
            {
                minx = bounds[p][0];
            }
            if (bounds[p][0] > maxx)
            {
                maxx = bounds[p][0];
            }
            if (bounds[p][2] < minz)
            {
                minz = bounds[p][2];
            }
            if (bounds[p][2] > maxz)
            {
                maxz = bounds[p][2];
            }
        }
        proc_ptr = proc_ptr->prev;
    }

    radius = VU_VectorLength(VU_SetVector(maxx - minx, 0.0f, maxz - minz, 0.0f)) * 0.5f;
    xpos = (minx + maxx) * 0.5f;
    zpos = (minz + maxz) * 0.5f;

    proc_ptr = copy_ptr;
    while (proc_ptr)
    {
        proc_ptr->group_pos[0] = xpos;
        proc_ptr->group_pos[1] = 0.0f;
        proc_ptr->group_pos[2] = zpos;
        proc_ptr->group_pos[3] = 0.0f;
        proc_ptr->group_radius = (int) radius;
        proc_ptr = proc_ptr->prev;
    }
}

/*
================
ObjectVisibiltyGroupSetup

Puts the parts that hide together into groups: links them by prev and next, and gives each group a common sphere. When one of them has an outline of
its own, the others are marked with a spline_parent of -1
================
*/
void ObjectVisibiltyGroupSetup(VarList_SeeThruGroup *pSeeThruGroupVarList, int iElements)
{
    int i;
    int o;
    int bit;
    int spline;
    int bit_mask;
    OBJPROCINFO *proc_ptr;
    OBJPROCINFO *last_proc_ptr;
    VarList_SeeThruGroup *copy_ptr;

    for (bit = 0; bit < 32; bit++)
    {
        bit_mask = 1 << bit;
        copy_ptr = pSeeThruGroupVarList;
        last_proc_ptr = NULL;
        spline = 0;

        for (i = 0; i < iElements; i++, copy_ptr++)
        {
            if (*(int *) &copy_ptr->iSeeThruGroup & bit_mask)
            {
                proc_ptr = object_process_list.info;
                for (o = 0; o < object_process_list.count; o++, proc_ptr++)
                {
                    if (copy_ptr->iRenderedObjectIndex != -1 && proc_ptr->object == copy_ptr->iRenderedObjectIndex)
                    {
                        if (last_proc_ptr)
                        {
                            last_proc_ptr->next = proc_ptr;
                        }
                        proc_ptr->prev = last_proc_ptr;
                        proc_ptr->wall_group = bit + 1;
                        last_proc_ptr = proc_ptr;
                        if (last_proc_ptr->spline_parent > 0)
                        {
                            spline = 1;
                        }
                        break;
                    }
                }
            }
        }

        if (last_proc_ptr)
        {
            CreateVisibilitySphere(last_proc_ptr);

            while (last_proc_ptr)
            {
                if (last_proc_ptr->spline_parent <= 0)
                {
                    if (spline)
                    {
                        last_proc_ptr->spline_parent = -1;
                    }
                }
                last_proc_ptr = last_proc_ptr->prev;
            }
        }
    }
}

/*
================
GetInteractionInformation

Reads what the variables in the arena's model say about its transitions and interactions: which parts belong to one, how it is turned, what breaks
with it, and the splines that limit it. A variable's name is looked up in interaction_parameter_list and spline_parameter_list
================
*/
void GetInteractionInformation(VarList_Visible *pVisibleVarList, int iElements)
{
    int i1;
    int i2;                             // our name
    int val;
    int flag;
    int object;
    char *pStr;
    MEChunkDummyData *pCopy;
    TRANS_DEF *trans_ptr;
    TRANS_SPLINE_DEF *trans_spline_ptr;
    NEW_WALLSECTION_DEF *spline_ptr;
    TRANSITION_ITEM *transition_ptr;

    object = 0;
    pCopy = (MEChunkDummyData *) dummy.ChunkSearchFirst(ME_CHUNK_ERR, NULL);

    while (pCopy)
    {
        MEChunkSpline *pSpline;     // our name

        flag = 0;

        pStr = dummy.GetUserDataFromChunk("TRANSITION_TYPE", pCopy);
        if (pStr)
        {
            trans_ptr = interaction_parameter_list;
            while (trans_ptr->name)
            {
                if (strcmp(pStr, trans_ptr->name) == 0)
                {
                    int i;
                    VarList_Visible *copy_ptr;

                    transition_ptr = transition_list.transition;
                    transition_ptr += trans_ptr->type;

                    transition_ptr->instances[transition_ptr->instance_count].object = object;

                    copy_ptr = pVisibleVarList;
                    for (i = 0; i < iElements; i++, copy_ptr++)
                    {
                        if (copy_ptr->iRenderedObjectIndex == object)
                        {
                            transition_ptr->instances[transition_ptr->instance_count].bitflags = *(unsigned int *) &copy_ptr->iVisible;
                            break;
                        }
                    }
                    flag = 1;
                    break;
                }
                trans_ptr++;
            }
        }

        // The rest goes by the name that TRANSITION_TYPE gave
        pStr = dummy.GetUserDataFromChunk("TRANS_OBJECT", pCopy);
        if (pStr)
        {
            val = atoi(pStr);
            transition_ptr = transition_list.transition;
            transition_ptr += trans_ptr->type;
            transition_ptr->instances[transition_ptr->instance_count].break_group = val;
            flag = 1;
        }

        pStr = dummy.GetUserDataFromChunk("BREAK_THIS", pCopy);
        if (pStr)
        {
            val = atoi(pStr);
            transition_ptr = transition_list.transition;
            transition_ptr += trans_ptr->type;
            transition_ptr->instances[transition_ptr->instance_count].only_break = val;
            flag = 1;
        }

        pStr = dummy.GetUserDataFromChunk("TRANSITION_ROT", pCopy);
        if (pStr)
        {
            val = atoi(pStr);
            val = (val << 12) / 360;        // degrees to 4096 for a circle
            if (val > 2048)
            {
                val -= 4096;
            }

            transition_ptr = transition_list.transition;
            transition_ptr += trans_ptr->type;
            transition_ptr->instances[transition_ptr->instance_count].angle = val;
            flag = 1;
        }

        pStr = dummy.GetUserDataFromChunk("TRANS_SPLINE", pCopy);
        if (pStr)
        {
            trans_spline_ptr = spline_parameter_list;
            while (trans_spline_ptr->name)
            {
                if (strcmp(pStr, trans_spline_ptr->name) == 0)
                {
                    val = trans_spline_ptr->type;
                    break;
                }
                trans_spline_ptr++;
            }
            if (!trans_spline_ptr->name)
            {
                val = atoi(pStr);
            }

            pSpline = (MEChunkSpline *) pCopy;
            transition_spline_list[val].count = pSpline->iVertexCount;
            spline_ptr = (NEW_WALLSECTION_DEF *) MEMORY_ALLOC(gCurrentAllocType, pSpline->iVertexCount * sizeof(NEW_WALLSECTION_DEF), 2078);
            transition_spline_list[val].ptr = spline_ptr;

            for (i1 = 0; i1 < pSpline->iVertexCount; i1++, spline_ptr++)
            {
                i2 = (i1 + 1) % pSpline->iVertexCount;

                spline_ptr->point1[0] = pSpline->pPoints[i1].x;
                spline_ptr->point1[1] = pSpline->pPoints[i1].y;
                spline_ptr->point1[2] = pSpline->pPoints[i1].z;
                spline_ptr->point2[0] = pSpline->pPoints[i2].x;
                spline_ptr->point2[1] = pSpline->pPoints[i2].y;
                spline_ptr->point2[2] = pSpline->pPoints[i2].z;
            }
        }

        if (flag)
        {
            transition_ptr->instance_count++;
        }

        pCopy = (MEChunkDummyData *) pCopy->pNext;
        object++;
    }
}

/*
================
UpdateVisibiltyGroup

Gives all parts of a group the same transparency, the smallest that one of them has when it isn't bigger than val. Parts that can only be there or not
are hidden or shown
================
*/
void UpdateVisibiltyGroup(OBJPROCINFO *proc_ptr, int val)
{
    OBJPROCINFO *copy_ptr;
    OBJPROCINFO *temp_ptr;

    // To the first one
    copy_ptr = proc_ptr;
    while (copy_ptr->prev)
    {
        copy_ptr = copy_ptr->prev;
    }

    temp_ptr = copy_ptr;
    if (!(temp_ptr->flags & 0x20000))    // bitSeeInvis
    {
        while (temp_ptr)
        {
            if (arena_subs_transparency[temp_ptr->object] && arena_subs_transparency[temp_ptr->object] < val)
            {
                val = arena_subs_transparency[temp_ptr->object];
            }
            temp_ptr = temp_ptr->next;
        }
    }

    temp_ptr = copy_ptr;
    while (temp_ptr)
    {
        if (temp_ptr->flags & 0x20000)
        {
            if (temp_ptr->object >= 0)
            {
                if (!val)
                {
                    SetSubsHiddenFlag(temp_ptr->object, ~3);
                }
                else
                {
                    SetSubsHiddenFlag(temp_ptr->object, 2);
                }
            }
        }
        else
        {
            arena_subs_transparency[temp_ptr->object] = val;
        }
        temp_ptr->processed = 1;
        temp_ptr = temp_ptr->next;
    }
}

/*
================
func_0015DD50

Hides all parts of a group
================
*/
void func_0015DD50(OBJPROCINFO *proc_ptr)
{
    OBJPROCINFO *temp_ptr;

    // To the first one
    while (proc_ptr->prev)
    {
        proc_ptr = proc_ptr->prev;
    }

    temp_ptr = proc_ptr;
    while (temp_ptr)
    {
        SetSubsHiddenFlag(temp_ptr->object, 1);
        temp_ptr->processed = 1;
        temp_ptr = temp_ptr->next;
    }
}

/*
================
SetObjectsGroupVisibility

UpdateVisibiltyGroup for the group of the part with the number id
================
*/
void SetObjectsGroupVisibility(int id, int val)
{
    int i;
    OBJPROCINFO *proc_ptr;

    for (i = 0; i < area_part_count[Background_Sub_Number]; i++)
    {
        proc_ptr = area_parts[Background_Sub_Number][i];
        if (proc_ptr->object == id)
        {
            UpdateVisibiltyGroup(proc_ptr, val);
        }
    }
}

int gTestLineOfSight = 1;

/*
================
CheckObjectLineOfSight

Makes the parts of the arena transparent that stand between the camera and one of the fighters, whose places and radii come as x0, z0, radius0 and
x1, z1, radius1. A part with an outline counts by its edges, the others by a circle
================
*/
void CheckObjectLineOfSight(float x0, float z0, float radius0, float x1, float z1, float radius1)
{
    int i;
    float val;
    float radius;
    float camdist;
    float objdist;
    float plyr1dist;
    float plyr2dist;
    OBJPROCINFO *proc_ptr;
    int count;
    int camside_of_line;
    int objside_of_line;
    float obj_to_cam_dist;
    VU_VECTOR object;
    float object_radius;

    if (!gTestLineOfSight)
    {
        return;
    }

    // On which side of the line between the fighters the camera is, and how far away
    {
        VU_VECTOR point = VU_SetVector(G_Camera.x, 0.0f, G_Camera.z, 1.0f);
        VU_VECTOR line_start = VU_SetVector(x0, 0.0f, z0, 1.0f);
        VU_VECTOR line_end = VU_SetVector(x1, 0.0f, z1, 1.0f);

        camdist = VU_Point2LineSquared(point, line_start, line_end);
        camside_of_line = VU_SideOfLine2D(point, line_start, line_end);
    }

    for (i = 0; i < area_part_count[Background_Sub_Number]; i++)
    {
        proc_ptr = area_parts[Background_Sub_Number][i];
        arena_subs_transparency[proc_ptr->object] = 0;
        proc_ptr->processed = 0;
    }

    for (i = 0; i < area_part_count[Background_Sub_Number]; i++)
    {
        proc_ptr = area_parts[Background_Sub_Number][i];

        if (!(proc_ptr->flags & 0x800))    // bitHidden
        {
            tgtGet_Sub_Object_Position(&G_Objects[0], &tsobject, proc_ptr->object, 0, 0, 0);

            if (proc_ptr->group_radius)
            {
                radius = proc_ptr->group_radius;
                tsobject.x = proc_ptr->group_pos[0];
                tsobject.z = proc_ptr->group_pos[2];
            }
            else
            {
                radius = proc_ptr->radius;
            }

            object = VU_SetVector(tsobject.x, 0.0f, tsobject.z, 1.0f);

            // 0x10000: bitWall, 0x40000: bitVisible
            if (((proc_ptr->flags & 0x10000) || (proc_ptr->flags & 0x40000)) && !proc_ptr->processed && proc_ptr->spline_parent > 0)
            {
                int c;
                int check_1;
                int check_2;
                int hit = 0;    // our name; guess

                c = proc_ptr->spline_count;
                if (proc_ptr->spline_flags & (1 << Background_Sub_Number))
                {
                    // The outline of a wall isn't closed
                    if (proc_ptr->flags & 0x10000)
                    {
                        count = c - 1;
                    }
                    else
                    {
                        count = c;
                    }

                    for (c = 0; c < count; c++)
                    {
                        VU_VECTOR line_start1;
                        VU_VECTOR line_end1;
                        VU_VECTOR line_start2;
                        VU_VECTOR line_end2;

                        float tx1 = proc_ptr->points[c][0];
                        float tz1 = proc_ptr->points[c][1];
                        float tx2 = proc_ptr->points[(c + 1) % proc_ptr->spline_count][0];
                        float tz2 = proc_ptr->points[(c + 1) % proc_ptr->spline_count][1];

                        if (!hit)    // guess: always true, because the loop ends as soon as hit is set
                        {
                            // From the camera to the first fighter
                            line_start1 = VU_SetVector(G_Camera.x, 0.0f, G_Camera.z, 1.0f);
                            line_end1 = VU_SetVector(x0, 0.0f, z0, 1.0f);
                            line_start2 = VU_SetVector(tx1, 0.0f, tz1, 1.0f);
                            line_end2 = VU_SetVector(tx2, 0.0f, tz2, 1.0f);
                            check_1 = VU_IntersectLineLineXZ(line_start1, line_end1, line_start2, line_end2);

                            // To the second one
                            line_end1 = VU_SetVector(x1, 0.0f, z1, 1.0f);
                            check_2 = VU_IntersectLineLineXZ(line_start1, line_end1, line_start2, line_end2);

                            if (check_1 || check_2)
                            {
                                hit = 1;
                                UpdateVisibiltyGroup(proc_ptr, 32);
                                break;
                            }
                        }
                    }
                }

                if (c == count)
                {
                    UpdateVisibiltyGroup(proc_ptr, 0);
                }
            }
            else if (!((proc_ptr->flags & 0x10000) || (proc_ptr->flags & 0x40000)) && !proc_ptr->processed && !proc_ptr->spline_parent)
            {
                VU_VECTOR triangle[3];      // our name; the camera and the two fighters
                int inside;                 // our name

                triangle[0] = VU_SetVector(G_Camera.x, 0.0f, G_Camera.z, 1.0f);
                triangle[1] = VU_SetVector(x0, 0.0f, z0, 1.0f);
                triangle[2] = VU_SetVector(x1, 0.0f, z1, 1.0f);
                objdist = VU_Point2LineSquared(object, triangle[1], triangle[2]);
                objside_of_line = VU_SideOfLine2D(object, triangle[1], triangle[2]);
                obj_to_cam_dist = VU_DistanceSquared(object, triangle[0]);
                inside = WithinSplineCheck((float *) &object, 3, (pxVec4f *) triangle);

                if (objside_of_line == camside_of_line && (objdist < camdist || obj_to_cam_dist < radius * radius))
                {
                    float cam_to_obj_dist;
                    float cam_to_p1_dist;
                    float cam_to_p2_dist;

                    if (!inside)
                    {
                        VU_VECTOR point = VU_SetVector(tsobject.x, 0.0f, tsobject.z, 1.0f);
                        VU_VECTOR line_start = VU_SetVector(G_Camera.x, 0.0f, G_Camera.z, 1.0f);
                        VU_VECTOR line_end = VU_SetVector(x0, 0.0f, z0, 1.0f);
                        VU_VECTOR temp_vec;

                        plyr1dist = VU_Point2LineSquared(point, line_start, line_end);
                        temp_vec = VU_SubVector(point, line_start);
                        cam_to_obj_dist = VU_VectorLength(temp_vec);
                        temp_vec = VU_SubVector(line_end, line_start);
                        cam_to_p1_dist = VU_VectorLength(temp_vec);

                        line_end = VU_SetVector(x1, 0.0f, z1, 1.0f);
                        plyr2dist = VU_Point2LineSquared(point, line_start, line_end);
                        temp_vec = VU_SubVector(line_end, line_start);
                        cam_to_p2_dist = VU_VectorLength(temp_vec);

                        object_radius = radius0;
                        val = plyr1dist + radius0 * radius0;
                        if (plyr2dist + radius1 * radius1 < val)
                        {
                            object_radius = radius1;
                            val = plyr2dist + radius1 * radius1;
                        }
                    }

                    if (inside || (cam_to_obj_dist < cam_to_p1_dist && cam_to_obj_dist < cam_to_p2_dist
                            && val < (radius + object_radius) * (radius + object_radius)))
                    {
                        UpdateVisibiltyGroup(proc_ptr, 32);
                    }
                    else if (proc_ptr->object != -1)
                    {
                        UpdateVisibiltyGroup(proc_ptr, 0);
                    }
                }
            }
        }
    }
}

/*
================
func_0015EC50

Makes a group of parts transparent while the camera is nearer than 2500 to a point. Nothing calls it
================
*/
void func_0015EC50(OBJPROCINFO *proc_ptr, VU_VECTOR vecPoint)
{
    float range = 2500.0f;      // our name

    if (VU_VectorLength(VU_SubVector(VU_SetVector(G_Camera.x, 0.0f, G_Camera.z, 0.0f), vecPoint)) < range)
    {
        UpdateVisibiltyGroup(proc_ptr, 32);
    }
    else
    {
        UpdateVisibiltyGroup(proc_ptr, 0);
    }
}
