// camera.cpp -- the camera of a match: follows both fighters, and plays the recorded camera moves of special moves and transitions

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

int G_Bens_Hack_f = 0;
pxVec4f g_vecRealdown = { 0.0f, 1.0f };
GAME_CAM_DEF camera_info = {
    -1800.0f, -4500.0f, 0.6f, 64.0f, 260.0f, 300.0f, 12.0f, 0.0f, -340.0f, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f },
    { 0.0f }, { 0.0f }
};
int furthest_obj = 0;
float lastcentx = 0.0f;
float lastcentz = 0.0f;
float focusx = 0.0f;
float focusy = 0.0f;
float focusz = 0.0f;
int campos_init = 1;
float game_camera_height = -768.0f;
float x_base = 10000000000.0f;
int G_Free_Camera = 0;
int world_coords = 0;
char *debug_trans_text[160] = {
    "SHARED_INTERACTION_1", "SHARED_INTERACTION_2", "SHARED_INTERACTION_3", "SHARED_INTERACTION_4",
    "SHARED_INTERACTION_5", "SHARED_INTERACTION_6", "SHARED_INTERACTION_7", "SHARED_INTERACTION_8", "CYCLOPS_INT",
    "BEAST_INT", "PHOENIX_INT", "TOAD_INT", "MAGNETO_INT", "FORGE_INT", "HAVOK_INT", "DARKPHO_INT",
    "MANHATTAN_TR1", "MANHATTAN_TR2", "MANHATTAN_TR3", "MANHATTAN_TR4", "MANHATTAN_TR5", "MANHATTAN_TR6",
    "MANHATTAN_TR7", "MANHATTAN_TR8", "MANHATTAN_TR9", "MANHATTAN_TR10", "MANHATTAN_TR11", "MANHATTAN_TR12",
    "MANHATTAN_TR13", "MANHATTAN_TR14", "MANHATTAN_TR15", "MANHATTAN_TR16", "SAVAGE_TR1", "SAVAGE_TR2",
    "SAVAGE_TR3", "SAVAGE_TR4", "SAVAGE_TR5", "SAVAGE_TR6", "SAVAGE_TR7", "SAVAGE_TR8", "SAVAGE_TR9",
    "SAVAGE_TR10", "SAVAGE_TR11", "SAVAGE_TR12", "SAVAGE_TR13", "SAVAGE_TR14", "SAVAGE_TR15", "SAVAGE_TR16",
    "XMANSION_TR1", "XMANSION_TR2", "XMANSION_TR3", "XMANSION_TR4", "XMANSION_TR5", "XMANSION_TR6", "XMANSION_TR7",
    "XMANSION_TR8", "XMANSION_TR9", "XMANSION_TR10", "XMANSION_TR11", "XMANSION_TR12", "XMANSION_TR13",
    "XMANSION_TR14", "XMANSION_TR15", "XMANSION_TR16", "DANGER_TR1", "DANGER_TR2", "DANGER_TR3", "DANGER_TR4",
    "DANGER_TR5", "DANGER_TR6", "DANGER_TR7", "DANGER_TR8", "DANGER_TR9", "DANGER_TR10", "DANGER_TR11",
    "DANGER_TR12", "DANGER_TR13", "DANGER_TR14", "DANGER_TR15", "DANGER_TR16", "SPACE_TR1", "SPACE_TR2",
    "SPACE_TR3", "SPACE_TR4", "SPACE_TR5", "SPACE_TR6", "SPACE_TR7", "SPACE_TR8", "SPACE_TR9", "SPACE_TR10",
    "SPACE_TR11", "SPACE_TR12", "SPACE_TR13", "SPACE_TR14", "SPACE_TR15", "SPACE_TR16", "MORLOCK_TR1",
    "MORLOCK_TR2", "MORLOCK_TR3", "MORLOCK_TR4", "MORLOCK_TR5", "MORLOCK_TR6", "MORLOCK_TR7", "MORLOCK_TR8",
    "MORLOCK_TR9", "MORLOCK_TR10", "MORLOCK_TR11", "MORLOCK_TR12", "MORLOCK_TR13", "MORLOCK_TR14", "MORLOCK_TR15",
    "MORLOCK_TR16", "CITADEL_TR1", "CITADEL_TR2", "CITADEL_TR3", "CITADEL_TR4", "CITADEL_TR5", "CITADEL_TR6",
    "CITADEL_TR7", "CITADEL_TR8", "CITADEL_TR9", "CITADEL_TR10", "CITADEL_TR11", "CITADEL_TR12", "CITADEL_TR13",
    "CITADEL_TR14", "CITADEL_TR15", "CITADEL_TR16", "EGYPT_TR1", "EGYPT_TR2", "EGYPT_TR3", "EGYPT_TR4",
    "EGYPT_TR5", "EGYPT_TR6", "EGYPT_TR7", "EGYPT_TR8", "EGYPT_TR9", "EGYPT_TR10", "EGYPT_TR11", "EGYPT_TR12",
    "EGYPT_TR13", "EGYPT_TR14", "EGYPT_TR15", "EGYPT_TR16", "BAR_TR1", "BAR_TR2", "BAR_TR3", "BAR_TR4", "BAR_TR5",
    "BAR_TR6", "BAR_TR7", "BAR_TR8", "BAR_TR9", "BAR_TR10", "BAR_TR11", "BAR_TR12", "BAR_TR13", "BAR_TR14",
    "BAR_TR15", "BAR_TR16"
};
tgt_Object_Type G_Camera;
int camera_target_yy;
int G_No_Canned_Camera_f;
int within_limits;
CAMERA_INTERACTION_DEF interaction_info;
float target_angle;
char *CCC_p;
int furthest_opp;
int focus_count;
char excluded[2];
float target_xpos;
float target_ypos;
float target_zpos;
float target_yrot;
float target_dist;
GS_OBJECT_STRUCT sub_pelvis[3];
int camera_effect_adjust_y;
CAMINFO camera_target;
float absolute_angle;
int cam;
int cam_frame;
float y_base;
float z_base;
int dir_base;
int G_Canned_Camera_Animation;
G_Object_Type *G_Canned_Follow;
int last_cam_frame;

/*
================
ShowCameraFocus

For the camera that is moved by hand: draws a square that sinks to the floor again and again at the point the camera looks at, and writes the place
and the values of the current transition
================
*/
void ShowCameraFocus()
{
    char tempstr[64];
    static float yval = -32.0f;
    float lines[4][4];
    int rgba[4][4];
    pxVec4f focus_vec;
    TRANSITION_ITEM *transition_ptr;

    transition_ptr = transition_list.transition;

    yval += 2.0f;
    if (yval >= 0.0f)
    {
        yval = -32.0f;
    }

    pxMath_SetFVector(focus_vec, 0.0f, 0.0f, -1024.0f, 0.0f);
    OldRotate2DCoords(G_Camera.yr, focus_vec, focus_vec);

    lines[0][0] = G_Camera.x + focus_vec[0] + 32.0f;
    lines[0][1] = G_Camera.floor_height + yval;
    lines[0][2] = G_Camera.z + focus_vec[0] - 32.0f;        // BUG: focus_vec[2] was meant, as in the other corners
    lines[0][3] = 1.0f;

    rgba[0][0] = 192;
    rgba[0][1] = 192;
    rgba[0][2] = 192;
    rgba[0][3] = 0;

    lines[1][0] = G_Camera.x + focus_vec[0] - 32.0f;
    lines[1][1] = G_Camera.floor_height + yval;
    lines[1][2] = G_Camera.z + focus_vec[2] - 32.0f;
    lines[1][3] = 1.0f;

    rgba[1][0] = 192;
    rgba[1][1] = 192;
    rgba[1][2] = 192;
    rgba[1][3] = 0;

    lines[2][0] = G_Camera.x + focus_vec[0] - 32.0f;
    lines[2][1] = G_Camera.floor_height + yval;
    lines[2][2] = G_Camera.z + focus_vec[2] + 32.0f;
    lines[2][3] = 1.0f;

    rgba[2][0] = 192;
    rgba[2][1] = 192;
    rgba[2][2] = 192;
    rgba[2][3] = 0;

    lines[3][0] = G_Camera.x + focus_vec[0] + 32.0f;
    lines[3][1] = G_Camera.floor_height + yval;
    lines[3][2] = G_Camera.z + focus_vec[2] + 32.0f;
    lines[3][3] = 1.0f;

    rgba[3][0] = 192;
    rgba[3][1] = 192;
    rgba[3][2] = 192;
    rgba[3][3] = 0;

    DrawLinesRGBA(lines[0], rgba[0], 4);

    sprintf(tempstr, "XPOS = %.0f YPOS = %.0f ZPOS = %.0f", G_Camera.x + focus_vec[0], G_Camera.floor_height, G_Camera.z + focus_vec[2]);
    PrintString(16, 70, 100, 1, tempstr);

    sprintf(tempstr, "State = %s =%d=", debug_trans_text[transition_list.view], transition_list.interaction_view);
    PrintString(16, 100, 100, 1, tempstr);

    sprintf(tempstr, "Xpos = %.0f Ypos = %.0f Zpos = %.0f", transition_ptr[transition_list.view].x, transition_ptr[transition_list.view].y,
            transition_ptr[transition_list.view].z);
    PrintString(16, 120, 100, 1, tempstr);

    sprintf(tempstr, "Min = %.0f Max = %.0f", transition_ptr[transition_list.view].min_dist, transition_ptr[transition_list.view].max_dist);
    PrintString(16, 140, 100, 1, tempstr);

    sprintf(tempstr, "Targ Direc = %.4f", transition_ptr[transition_list.view].target_direction);
    PrintString(16, 160, 100, 1, tempstr);

    sprintf(tempstr, "Targ Ang = %.4f", transition_ptr[transition_list.view].target_angle);
    PrintString(16, 180, 100, 1, tempstr);

    sprintf(tempstr, "Opp Ang = %.4f", transition_ptr[transition_list.view].opponent_angle);
    PrintString(16, 200, 100, 1, tempstr);

    sprintf(tempstr, "Opp Offset = %.0f", transition_ptr[transition_list.view].offset);
    PrintString(16, 220, 100, 1, tempstr);
}

/*
================
FindFocusObjects

Says which fighters the camera follows: always both
================
*/
void FindFocusObjects()
{
    excluded[0] = 0;
    excluded[1] = 0;
    focus_count = 2;
}

/*
================
ObjectMoving

Returns 1 if the camera has to follow the fighter's body and not the place of the object, because a move is under way
================
*/
int ObjectMoving(G_Object_Type *object_p)
{
    int flag;

    flag = 1;
    if (object_p->current_move == IDLE_MOVE && !(object_p->state & STATE_ALTERNATE) && !(object_p->break_out_f & 0x4) && !campos_init)
    {
        flag = 0;
    }

    return flag;
}

/*
================
CalculateTargetPosition

Works out where the camera looks: centx, centy and centz get a point between the two fighters, which follows them slowly. Beside it target_dist gets
the distance that shows both, target_angle the turn by which the camera comes to stand at right angles to the line between them, and absolute_angle
that direction itself
================
*/
void CalculateTargetPosition(float *centx, float *centy, float *centz)
{
    int i;
    float tempx;
    float tempy;
    float tempz;
    float dist;
    float ang;
    int latest_obj;
    int latest_opp;
    float latest_dist;
    float targang1;
    float targang2;
    int count;
    float val;
    float val2;

    tempx = 0.0f;
    tempy = 0.0f;
    tempz = 0.0f;
    latest_obj = 0;
    latest_opp = 0;
    count = 0;

    for (i = 1; i < 3; i++)
    {
        if (!excluded[i - 1])
        {
            if (!ObjectMoving(&G_Objects[i]))
            {
                sub_pelvis[i].x = G_Objects[i].x;
                sub_pelvis[i].y = G_Objects[i].y;
                sub_pelvis[i].z = G_Objects[i].z;
            }
            else
            {
                tgtGet_Sub_Object_Position(&G_Objects[i], &sub_pelvis[i], body_part[i - 1][0], 0, 0, 0);
            }
            tempx += sub_pelvis[i].x;
            tempy += sub_pelvis[i].y;
            tempz += sub_pelvis[i].z;
            count++;
        }
    }

    // With both of them, each point is moved along the line between the fighters, by a distance that depends on the character
    if (count == 2)
    {
        float fAngle;
        float fSin;
        float fCos;             // our name
        pxVec4f vecTemp;

        tempz = 0.0f;
        tempx = 0.0f;
        fAngle = ratan2(G_Objects[1].x - G_Objects[2].x, G_Objects[1].z - G_Objects[2].z);
        fAngle = fAngle * 6.2831855f / 4096.0f;

        for (i = 0; i < 2; i++)
        {
            if (i == 1)
            {
                fAngle += 3.1415927f;
                if (fAngle > 3.1415927f)
                {
                    fAngle -= 6.2831855f;
                }
                if (fAngle < -3.1415927f)
                {
                    fAngle += 6.2831855f;
                }
            }
            fSin = sinf(fAngle);
            fCos = cosf(fAngle);
            vecTemp[0] = fSin * ((float) g_Camera_Offsets[G_Objects[i + 1].character_type][0] + (float) G_Objects[i + 1].iCamera_Offset);
            vecTemp[2] = fCos * ((float) g_Camera_Offsets[G_Objects[i + 1].character_type][0] + (float) G_Objects[i + 1].iCamera_Offset);

            sub_pelvis[i + 1].x += vecTemp[0];
            sub_pelvis[i + 1].z += vecTemp[2];
            tempx += sub_pelvis[i + 1].x;
            tempz += sub_pelvis[i + 1].z;
        }
    }

    if (G_Message_Level >= 3)
    {
        if (focus_count == 0)
        {
            printf("Err - Whoops, no objects to focus on !!\n");
        }
    }

    tempx = tempx / count;
    tempz = tempz / count;

    if (campos_init < 0)
    {
        *centx = focusx = tempx;
        *centz = focusz = tempz;
    }
    else
    {
        *centx = focusx = (focusx * 15.0f + tempx) / 16.0f;
        *centz = focusz = (focusz * 15.0f + tempz) / 16.0f;
    }

    if (camera_effect_adjust_y)
    {
        tempy += camera_effect_adjust_y;
        count++;
        camera_effect_adjust_y = 0;
    }

    tempy = tempy / count;
    val = tempy - focusy;
    if (val < 0.0f)
    {
        val = -val;
    }
    if (val > 256.0f)
    {
        *centy = focusy = tempy;
    }

    if (focus_count >= 2)
    {
        // The fighter who is furthest from the middle, and the one who is furthest from him
        latest_dist = 0.0f;
        for (i = 1; i < 3; i++)
        {
            if (!excluded[i - 1])
            {
                dist = Distance_2D(*centx, *centz, sub_pelvis[i].x, sub_pelvis[i].z);
                if (dist > latest_dist)
                {
                    latest_dist = dist;
                    latest_obj = i;
                }
            }
        }

        latest_dist = 0.0f;
        for (i = 1; i < 3; i++)
        {
            if (!excluded[i - 1] && i != latest_obj)
            {
                dist = Distance_2D(sub_pelvis[latest_obj].x, sub_pelvis[latest_obj].z, sub_pelvis[i].x, sub_pelvis[i].z);
                if (dist > latest_dist)
                {
                    latest_dist = dist;
                    latest_opp = i;
                }
            }
        }

        if (furthest_obj)
        {
            dist = Distance_2D(sub_pelvis[furthest_obj].x, sub_pelvis[furthest_obj].z, sub_pelvis[furthest_opp].x, sub_pelvis[furthest_opp].z);
            val = latest_dist - dist;
            if (val < 0.0f)
            {
                val = -val;
            }
            if (val > 128.0f)
            {
                furthest_obj = latest_obj;
                furthest_opp = latest_opp;
            }
            *centx = (sub_pelvis[furthest_obj].x + sub_pelvis[furthest_opp].x) / 2.0f;
            *centz = (sub_pelvis[furthest_obj].z + sub_pelvis[furthest_opp].z) / 2.0f;
        }
        else
        {
            furthest_obj = latest_obj;
            furthest_opp = latest_opp;
        }

        if (campos_init < 0)
        {
            lastcentx = *centx;
            lastcentz = *centz;
        }

        if (NewDistance_2D(*centx, *centz, lastcentx, lastcentz) > camera_info.move_limit)
        {
            *centx = (lastcentx * 3.0f + *centx) / 4.0f;
            *centz = (lastcentz * 3.0f + *centz) / 4.0f;
            lastcentx = *centx;
            lastcentz = *centz;
        }
        else
        {
            *centx = lastcentx;
            *centz = lastcentz;
        }

        tempx = -(sub_pelvis[furthest_opp].x - sub_pelvis[furthest_obj].x);
        if (tempx == 0.0f)
        {
            tempx = 1.0f;
        }
        tempz = sub_pelvis[furthest_opp].z - sub_pelvis[furthest_obj].z;
        if (tempz == 0.0f)
        {
            tempz = 1.0f;
        }

        ang = ratan2(tempz, tempx) + 1024.0f;
        dist = SquareRoot0((int) (tempx * tempx + tempz * tempz));
        dist *= 2.2f;

        if (campos_init)
        {
            target_dist = dist;
        }
        else
        {
            val = dist - target_dist;
            if (val < 0.0f)
            {
                val = -val;
            }
            if (val > 256.0f)
            {
                target_dist = (target_dist * 6.0f + dist * 2.0f) / 8.0f;
            }
        }

        // The camera can stand on either side of the fighters; it takes the one that is nearer to its present direction
        targang1 = angle_diff(ang + 1024.0f, G_Camera.yr);
        targang2 = angle_diff(ang - 1024.0f, G_Camera.yr);

        val = targang1;
        if (val < 0.0f)
        {
            val = -val;
        }
        val2 = targang2;
        if (val2 < 0.0f)
        {
            val2 = -val2;
        }

        if (val < val2)
        {
            target_angle = targang1;
            absolute_angle = ang + 1024.0f;
        }
        else
        {
            target_angle = targang2;
            absolute_angle = ang - 1024.0f;
        }
    }
    else
    {
        lastcentx = tempx;
        lastcentz = tempz;
        target_angle = G_Camera.yr;
    }
}

/*
================
CalculateCameraPosition

Moves the camera towards the place that shows the point of CalculateTargetPosition from the right side, and turns it to that point. When campos_init
is set it is there at once
================
*/
void CalculateCameraPosition()
{
    float dx;
    float dy;
    float dz;
    float val;
    float temp;

    if (campos_init)
    {
        if (campos_init < 0)
        {
            target_yrot = absolute_angle;
        }
        else
        {
            target_yrot = target_angle;
        }
    }
    else
    {
        // Begin to turn once the angle is too large, and then go on by a part of what is left in each frame
        temp = target_angle;
        if (temp < 0.0f)
        {
            temp = -temp;
        }
        if (temp - camera_info.yr_limit > 0.5f)
        {
            camera_info.yr_movement = target_angle;
        }

        if (camera_info.yr_movement != 0.0f)
        {
            temp = camera_info.yr_movement;
            if (temp < 0.0f)
            {
                temp = -temp;
            }
            if (temp - camera_info.yr_step * 0.5f < -0.5f)
            {
                val = camera_info.yr_movement;
            }
            else
            {
                val = camera_info.yr_movement / camera_info.yr_step;
            }
            camera_info.yr_movement -= val;
        }
        else
        {
            val = 0.0f;
        }

        target_yrot = fmodf(G_Camera.yr + val, 4096.0f);
        if (target_yrot > 2048.0f)
        {
            target_yrot -= 4096.0f;
        }
        else if (target_yrot < -2048.0f)
        {
            target_yrot += 4096.0f;
        }
    }

    dx = rsin(target_yrot) * camera_info.dist / 4096.0f;
    dz = rcos(target_yrot) * camera_info.dist / 4096.0f;

    camera_target.vx = target_xpos + dx;
    camera_target.vy = camera_info.height;
    camera_target.vz = target_zpos + dz;

    camera_target.tx = target_xpos;
    camera_target.ty = camera_info.focus_height;
    camera_target.tz = target_zpos;

    if (campos_init)
    {
        G_Camera.x = camera_target.vx;
        G_Camera.y = camera_target.vy;
        G_Camera.z = camera_target.vz;

        G_Camera.vx = camera_target.tx;
        G_Camera.vy = camera_target.ty;
        G_Camera.vz = camera_target.tz;
    }
    else
    {
        G_Camera.x = (G_Camera.x * 10.0f + camera_target.vx * 6.0f) / 16.0f;
        G_Camera.y = (G_Camera.y * 10.0f + camera_target.vy * 6.0f) / 16.0f;
        G_Camera.z = (G_Camera.z * 10.0f + camera_target.vz * 6.0f) / 16.0f;

        G_Camera.vx = (G_Camera.vx * 6.0f + camera_target.tx * 10.0f) / 16.0f;
        G_Camera.vy = (G_Camera.vy * 6.0f + camera_target.ty * 10.0f) / 16.0f;
        G_Camera.vz = (G_Camera.vz * 6.0f + camera_target.tz * 10.0f) / 16.0f;
    }

    dx = G_Camera.vx - G_Camera.x;
    dy = G_Camera.vy - G_Camera.y;
    dz = G_Camera.vz - G_Camera.z;

    G_Camera.yr = ratan2(dx, dz);
    temp = -ratan2(dy, SquareRoot0((int) (dx * dx + dz * dz)));

    // Small changes up and down are left out while both fighters stand still
    if (!ObjectMoving(&G_Objects[1]) && !ObjectMoving(&G_Objects[2]))
    {
        if (fabsf(G_Camera.xr - temp) > 2.0f)
        {
            G_Camera.xr = temp;
        }
    }
    else
    {
        G_Camera.xr = temp;
    }
}

int shake_frame_delay = 2;

/*
================
AddCameraShake

Moves the camera by the shake that is under way, and lets it swing back with three quarters of it. Not in frames whose number has the bit of
shake_frame_delay
================
*/
void AddCameraShake()
{
    if (!(g_game_frame_count & shake_frame_delay))
    {
        G_Camera.y += Camera_Shake;
        G_Camera.x += Camera_Shake_x;
        G_Camera.z += Camera_Shake_z;

        Camera_Shake = -((Camera_Shake * 3) >> 2);
        Camera_Shake_x = -((Camera_Shake_x * 3) >> 2);
        Camera_Shake_z = -((Camera_Shake_z * 3) >> 2);
    }
}

/*
================
check_for_canned_camera

Returns the recorded camera move for this animation, if the fighter is allowed to use it. NULL if not. suggested_cam isn't used
================
*/
char *check_for_canned_camera(G_Object_Type *object_p, int suggested_cam, int cam_anim)
{
    char *cam1_p;

    cam1_p = (char *) Get_Canned_Camera(cam_anim, 0);
    Get_Canned_Camera(cam_anim, 1);
    Get_Canned_Camera(cam_anim, 2);

    if (object_p->camera_control & 0x2)
    {
        return cam1_p;
    }

    return NULL;
}

/*
================
Get_Camera_Length

The number of frames of a recorded camera move. sc_address is the file's memory
================
*/
int Get_Camera_Length(char *sc_address)
{
    return ((Yong_Camera_Header_tag *) sc_address)->number_of_frames;
}

/*
================
Get_Num_Camera_Frames
================
*/
int Get_Num_Camera_Frames(char *sc_address)
{
    return Get_Camera_Length(sc_address);
}

/*
================
get_canned_anim

The animation by which to look for a recorded camera move: the current one, or in a throw the one that the fighter is just changing to
================
*/
int get_canned_anim(G_Object_Type *object_p)
{
    int cam_anim;

    cam_anim = object_p->animation_info.current_animation;

    if (object_p->current_move == THROW_MOVE)
    {
        if (object_p->animation_info.tween_to_animation && object_p->animation_info.tween_f)
        {
            cam_anim = object_p->animation_info.tween_to_animation;
        }
    }

    return cam_anim;
}

/*
================
NewSetCameraFrameRelative3D

Sets the camera to a frame of a recorded move, turned by yr and moved to x, y, z. ver 1 is the format with larger numbers. dir 0 is for the mirrored
move
================
*/
void NewSetCameraFrameRelative3D(int ver, int frame, CAMERA_FRAME_DEF *cam_frame, float x, float y, float z, float yr, int dir)
{
    pxVec4f pos_vec;
    pxVec4f rel_vec;
    pxVec4f dist_vec;
    CAMERA_FRAME_DEF_LARGE *large_cam_frame;
    int length;                 // our name

    if (ver == 1)
    {
        large_cam_frame = (CAMERA_FRAME_DEF_LARGE *) cam_frame;
        large_cam_frame += frame;

        if (dir)
        {
            pxMath_SetFVector(pos_vec, large_cam_frame->px, -large_cam_frame->py, -large_cam_frame->pz, 0.0f);
            pxMath_SetFVector(rel_vec, large_cam_frame->rx, -large_cam_frame->ry, -large_cam_frame->rz, 0.0f);
        }
        else
        {
            pxMath_SetFVector(pos_vec, large_cam_frame->px, -large_cam_frame->py, large_cam_frame->pz, 0.0f);
            pxMath_SetFVector(rel_vec, large_cam_frame->rx, -large_cam_frame->ry, large_cam_frame->rz, 0.0f);
        }
    }
    else
    {
        cam_frame += frame;

        if (dir)
        {
            pxMath_SetFVector(pos_vec, cam_frame->px, -cam_frame->py, -cam_frame->pz, 0.0f);
            pxMath_SetFVector(rel_vec, cam_frame->rx, -cam_frame->ry, -cam_frame->rz, 0.0f);
        }
        else
        {
            pxMath_SetFVector(pos_vec, cam_frame->px, -cam_frame->py, cam_frame->pz, 0.0f);
            pxMath_SetFVector(rel_vec, cam_frame->rx, -cam_frame->ry, cam_frame->rz, 0.0f);
        }
    }

    OldRotate2DCoords(yr, pos_vec, pos_vec);
    OldRotate2DCoords(yr, rel_vec, rel_vec);

    G_Camera.x = pos_vec[0] + x;
    G_Camera.y = pos_vec[1] + y;
    G_Camera.z = pos_vec[2] + z;

    G_Camera.vx = rel_vec[0] + x;
    G_Camera.vy = rel_vec[1] + y;
    G_Camera.vz = rel_vec[2] + z;

    pxMath_SubVector(dist_vec, pos_vec, rel_vec);

    length = SquareRoot0((int) (dist_vec[0] * dist_vec[0] + dist_vec[2] * dist_vec[2]));
    G_Camera.xr = ratan2(dist_vec[1], length);
    if (G_Camera.xr > 2048.0f)
    {
        G_Camera.xr -= 4096.0f;
    }
    else if (G_Camera.xr < -2048.0f)
    {
        G_Camera.xr += -4096.0f;                // BUG: 4096.0f was meant, as for yr below
    }

    G_Camera.yr = ratan2(dist_vec[0], dist_vec[2]) + -2048.0f;
    if (G_Camera.yr > 2048.0f)
    {
        G_Camera.yr -= 4096.0f;
    }
    else if (G_Camera.yr < -2048.0f)
    {
        G_Camera.yr += 4096.0f;
    }
}

/*
================
New_Update_Camera_Sequence_Relative

Sets the camera to a frame of a recorded move. The move is relative to the point x, y, z and to the direction yr
================
*/
void New_Update_Camera_Sequence_Relative(int frame, float x, float y, float z, float yr, int dir, char *sc_address)
{
    int version;

    version = ((Yong_Camera_Header_tag *) sc_address)->ver == 0x300;

    if (strcmp(sc_address, ".CAM") == 0 || strcmp(sc_address, ".CML") == 0)
    {
        NewSetCameraFrameRelative3D(version, frame, (CAMERA_FRAME_DEF *) (sc_address + sizeof(Yong_Camera_Header_tag)), x, y, z, yr, dir);
    }
    else
    {
        printf("Error - Unrecognized camera file format.\n");
        ASSERT_M(1==0, 1800);
    }
}

/*
================
Reset_Canned_Camera

Ends the recorded camera move
================
*/
void Reset_Canned_Camera()
{
    CCC_p = NULL;
    cam_frame = 0;
}

/*
================
CannedCameraControl

Plays the recorded camera moves that belong to animations. Looks for one that a fighter's animation has, goes on with it as long as the fighter's
camera_control allows it, and changes over when the other fighter's animation brings one of its own. Returns 1 while such a move has the camera.
x_base 1e+10 stands for "the place isn't known yet"
================
*/
int CannedCameraControl()
{
    int i;
    float yr;
    int anim;
    int t_anim;
    char *temp_ptr;
    G_Object_Type *object_p;
    G_Object_Type *t_object_p;
    int length;                 // our name

    object_p = NULL;

    if (intro_f)
    {
        return 0;
    }

    if (CCC_p == NULL && !G_No_Canned_Camera_f)
    {
        object_p = &G_Objects[1];

        for (i = 0; i < 2; i++, object_p++)
        {
            anim = get_canned_anim(object_p);
            CCC_p = check_for_canned_camera(object_p, cam, anim);
            if (CCC_p)
            {
                G_Objects[1].sPause_Controller_f = 1;
                G_Objects[2].sPause_Controller_f = 1;
                break;
            }
        }
    }

    if ((CCC_p && G_Canned_Follow && !G_Canned_Follow->camera_control) || (object_p && !object_p->camera_control))
    {
        CCC_p = NULL;
    }

    if (CCC_p)
    {
        t_object_p = &G_Objects[1];

        for (i = 0; i < 2; i++, t_object_p++)
        {
            t_anim = get_canned_anim(t_object_p);
            temp_ptr = check_for_canned_camera(t_object_p, cam, t_anim);
            if (temp_ptr)
            {
                if (CCC_p != temp_ptr)
                {
                    CCC_p = temp_ptr;
                    anim = t_anim;
                    object_p = t_object_p;
                    x_base = 1e+10f;
                    break;
                }
            }
        }

        if (x_base == 1e+10f)
        {
            G_Canned_Camera_Animation = anim;
            G_Canned_Follow = object_p;

            if (world_coords)
            {
                x_base = interaction_info.x;
                y_base = interaction_info.y;
                z_base = interaction_info.z;
            }
            else
            {
                x_base = object_p->x;
                y_base = object_p->y;
                z_base = object_p->z;
            }

            if (world_coords || !G_Canned_Follow->flipped_f)
            {
                dir_base = 1;
            }
            else
            {
                dir_base = 0;
            }
        }

        if (world_coords)
        {
            yr = fmodf(interaction_info.yr + 3072.0f, 4096.0f);
        }
        else
        {
            yr = fmodf(G_Canned_Follow->yr + 3072.0f, 4096.0f);
        }

        if (yr > 2048.0f)
        {
            yr -= 4096.0f;
        }
        else if (yr < -2048.0f)
        {
            yr += 4096.0f;
        }

        if (last_cam_frame)
        {
            cam_frame = last_cam_frame;
        }
        else
        {
            cam_frame = G_Canned_Follow->animation_info.frame;
        }

        if (!world_coords)
        {
            x_base = G_Canned_Follow->x;
            y_base = G_Canned_Follow->y;
            z_base = G_Canned_Follow->z;
        }

        New_Update_Camera_Sequence_Relative(cam_frame, x_base, y_base, z_base, yr, dir_base, CCC_p);

        if (!G_Transition_f || G_Canned_Follow->line_of_sight_f)
        {
            ProcessCameraLineOfSight();
        }

        length = Get_Camera_Length(CCC_p);
        if (cam_frame + 1 >= length)
        {
            x_base = 1e+10f;
            CCC_p = NULL;
            campos_init = -1;
            target_angle = 0.0f;
            world_coords = 0;
            return 0;
        }

        AddCameraShake();
        return 1;
    }

    x_base = 1e+10f;
    CCC_p = NULL;
    return 0;
}

/*
================
ProcessCameraLineOfSight

Hands the places and radii of both fighters to CheckObjectLineOfSight, which looks for what stands between them and the camera. While a fighter
moves, the first of the spheres around the body says where that is
================
*/
void ProcessCameraLineOfSight()
{
    float x1;
    float z1;
    float x2;
    float z2;

    if (!ObjectMoving(&G_Objects[1]))
    {
        x1 = G_Objects[1].x;
        z1 = G_Objects[1].z;
    }
    else
    {
        x1 = Spheres[0][0].x;
        z1 = Spheres[0][0].z;
    }

    if (!ObjectMoving(&G_Objects[2]))
    {
        x2 = G_Objects[2].x;
        z2 = G_Objects[2].z;
    }
    else
    {
        x2 = Spheres[1][0].x;
        z2 = Spheres[1][0].z;
    }

    CheckObjectLineOfSight(x1, z1, character_radius[G_Objects[1].character_type], x2, z2, character_radius[G_Objects[2].character_type]);
}

/*
================
Position_Camera

The camera of the match for one frame. Unless a recorded move has it: works out from the height and the distance of both fighters how high and how
far away the camera has to be, and moves it there. Then says on which side of the other each fighter stands in the picture, which decides what
"forward" means on the pad
================
*/
void Position_Camera()
{
    float temp;
    float fDiff_Dist;
    float fDiff_Percent;
    float fDiff_Height;
    float fDiff_Max_Min;

    if (CannedCameraControl())
    {
        return;
    }

    {
        float y;
        float y1;
        float y2;

        FindFocusObjects();
        CalculateTargetPosition(&target_xpos, &target_ypos, &target_zpos);

        tgtGet_Sub_Object_Position(&G_Objects[1], &tsobject, body_part[0][0], 0, 0, 0);
        y1 = tsobject.y - g_Camera_Offsets[G_Objects[1].character_type][1];

        tgtGet_Sub_Object_Position(&G_Objects[2], &tsobject, body_part[1][0], 0, 0, 0);
        y2 = tsobject.y - g_Camera_Offsets[G_Objects[1].character_type][1];             // BUG: the second fighter's was meant

        if (campos_init < 0)
        {
            G_Camera.floor_height = (G_Objects[1].floor_height + G_Objects[1].floor_height) / 2.0f;     // BUG: 1 and 2 was meant
        }

        if (y1 > G_Camera.floor_height - 800.0f)
        {
            y1 = G_Camera.floor_height - 800.0f;
        }
        if (y2 > G_Camera.floor_height - 800.0f)
        {
            y2 = G_Camera.floor_height - 800.0f;
        }

        y = (y1 + y2) / 2.0f;
        if (G_Objects[1].interrupt_jump_f || G_Objects[2].interrupt_jump_f)
        {
            y -= 300.0f;
        }
        camera_info.height = y;

        // The camera looks at a point between the higher head and the lowest foot. The y axis points down
        {
            float head_y;
            float foot_y;

            tgtGet_Sub_Object_Position(&G_Objects[1], &tsobject, body_part[0][14], 0, 0, 0);
            head_y = tsobject.y;
            tgtGet_Sub_Object_Position(&G_Objects[2], &tsobject, body_part[1][14], 0, 0, 0);
            if (head_y - tsobject.y > 0.5f)
            {
                head_y = tsobject.y;
            }

            tgtGet_Sub_Object_Position(&G_Objects[1], &tsobject, body_part[0][6], 0, 0, 0);
            foot_y = tsobject.y;
            tgtGet_Sub_Object_Position(&G_Objects[1], &tsobject, body_part[0][3], 0, 0, 0);
            if (foot_y - tsobject.y < -0.5f)
            {
                foot_y = tsobject.y;
            }
            tgtGet_Sub_Object_Position(&G_Objects[2], &tsobject, body_part[1][6], 0, 0, 0);
            if (foot_y - tsobject.y < -0.5f)
            {
                foot_y = tsobject.y;
            }
            tgtGet_Sub_Object_Position(&G_Objects[2], &tsobject, body_part[1][3], 0, 0, 0);
            if (foot_y - tsobject.y < -0.5f)
            {
                foot_y = tsobject.y;
            }

            camera_info.focus_height = camera_info.height + (head_y - foot_y) / 32.0f;
        }

        if (Background_Number == 11 && Background_Sub_Number == 2)
        {
            camera_info.height += camera_info.height_offset + 200.0f;
        }
        else
        {
            camera_info.height += camera_info.height_offset;
        }
        camera_info.focus_height += camera_info.focus_height_offset;

        // Distances are negative. min_dist is the nearest place, max_dist the furthest
        {
            float val;

            val = -(target_dist * 0.5f / tanf(camera_info.view_angle));
            if (val < camera_info.min_dist)
            {
                if (val < camera_info.max_dist)
                {
                    val = camera_info.max_dist;
                }
            }
            else
            {
                val = camera_info.min_dist;
            }
            camera_info.dist = val;

            temp = (y1 - y2) * 1.3f;
            if (temp > 0.0f)
            {
                temp = -temp;
            }
            camera_info.dist += temp;
        }

        // The further away, the higher
        if (camera_info.dist < camera_info.min_dist)
        {
            if (Background_Number == 11 && Background_Sub_Number == 2)
            {
                fDiff_Height = fabsf(camera_info.height_offset + 200.0f - camera_info.fMax_Height);
            }
            else
            {
                fDiff_Height = fabsf(camera_info.height_offset - camera_info.fMax_Height);
            }

            fDiff_Max_Min = fabsf(camera_info.max_dist - camera_info.min_dist);
            fDiff_Dist = fabsf(camera_info.dist - camera_info.min_dist);
            if (fDiff_Dist < fDiff_Max_Min)
            {
                fDiff_Dist = fabsf(fDiff_Max_Min - fDiff_Dist);
                fDiff_Dist = fabsf(fDiff_Dist - fDiff_Max_Min);
            }
            fDiff_Percent = fDiff_Height * fDiff_Dist / fDiff_Max_Min;
            camera_info.height -= fDiff_Percent;
        }
    }

    CalculateCameraPosition();
    ProcessCameraLineOfSight();
    campos_init = 0;
    AddCameraShake();

    {
        int i;                  // our name
        G_Object_Type *object_p;                // our name
        pxVec4f point;
        pxVec4f line_start;
        pxVec4f line_end;

        tgtGet_Sub_Object_Position(&G_Objects[1], &sub_object, body_part[0][0], 0, 0, 0);
        tgtGet_Sub_Object_Position(&G_Objects[2], &sub_object2, body_part[1][0], 0, 0, 0);

        pxMath_SetFVector(point, G_Camera.x, 0.0f, G_Camera.z, 1.0f);
        pxMath_SetFVector(line_start, sub_object.x, 0.0f, sub_object.z, 1.0f);
        pxMath_SetFVector(line_end, sub_object2.x, 0.0f, sub_object2.z, 1.0f);
        temp = tgtSideOfLine2D(point, line_start, line_end);

        // x_scn takes one of two values, for left and right, and move_direction follows it. Not more often than every tenth frame, except at the end of
        // a move
        for (i = 0; i < 2; i++)
        {
            object_p = &G_Objects[i + 1];
            object_p->sSwitch_Sides_Counter--;
            if (object_p->sSwitch_Sides_Counter < 0)
            {
                object_p->sSwitch_Sides_Counter = 0;
            }

            if (object_p->move_update_f
                    || (object_p->current_move != EVADE_MOVE && !(object_p->state & 0x300000) && !object_p->sSwitch_Sides_Counter))
            {
                if (object_p->sTurn_To_Face_f)
                {
                    object_p->sSwitch_Sides_Counter = 10;

                    if (temp > 0.0f)
                    {
                        if (i == 0)
                        {
                            object_p->x_scn = -256.0f;
                            object_p->move_direction = 2;
                        }
                        else
                        {
                            object_p->x_scn = 256.0f;
                            object_p->move_direction = 1;
                        }
                    }
                    else
                    {
                        if (i == 0)
                        {
                            object_p->x_scn = 256.0f;
                            object_p->move_direction = 1;
                        }
                        else
                        {
                            object_p->x_scn = -256.0f;
                            object_p->move_direction = 2;
                        }
                    }
                    object_p->move_update_f = 0;
                }
            }
        }
    }
}

/*
================
Second_Canned_Camera2

Lets a recorded camera move go on, unless a menu, the display of animations, the intro, the end of a round or the camera that is moved by hand has
the screen
================
*/
void Second_Canned_Camera2()
{
    if (!Menu_Flag && !G_Flags2.show_animations && !intro_f && !gRoundEnd.step)
    {
        if (!G_Free_Camera)
        {
            CannedCameraControl();
        }
    }
}

/*
================
Position_Camera2

The camera for one frame: Position_Camera, or with G_Free_Camera the first pad moves it. In that case ShowCameraFocus can show the transitions of
the arena, and the pad leafs through them: back and forth, in tens, and through the places of one transition
================
*/
void Position_Camera2()
{
    if (Menu_Flag || G_Flags2.show_animations)
    {
        return;
    }

    switch (G_Free_Camera)
    {
    case 0:
        Position_Camera();
        break;

    case 1:
        Move_Camera(joypad_data.pad[0].raw);

        if (G_Flags2.transition)
        {
            int step;
            TRANSITION_ITEM *transition_ptr;

            transition_ptr = transition_list.transition;
            step = 1;

            if (joypad_data.pad[0].raw & SCE_PADL1)
            {
                if (joypad_data.pad[0].raw & SCE_PADL2)
                {
                    step = 10;
                }

                if (joypad_data.pad[0].debounced & SCE_PADLright)
                {
                    transition_list.view += step;
                }
                else if (joypad_data.pad[0].debounced & SCE_PADLleft)
                {
                    transition_list.view -= step;
                }

                if (transition_list.view < 0)
                {
                    transition_list.view += transition_list.count;
                }
                if (transition_list.view >= transition_list.count)
                {
                    transition_list.view -= transition_list.count;
                }
                transition_list.interaction_view = 0;
            }
            else
            {
                if ((joypad_data.pad[0].debounced & SCE_PADR1) && transition_ptr[transition_list.view].instance_count)
                {
                    transition_list.interaction_view++;
                    if (transition_list.interaction_view >= transition_ptr[transition_list.view].instance_count)
                    {
                        transition_list.interaction_view -= transition_ptr[transition_list.view].instance_count;
                    }
                }
            }

            ShowCameraFocus();
        }

        ProcessCameraLineOfSight();
        break;

    case 2:
        break;
    }
}

/*
================
Get_Cam_Forward

Sets vec to the direction in which the camera looks, with length 1
================
*/
void Get_Cam_Forward(float *vec)
{
    float rotx[4][4];
    float roty[4][4];
    float rotz[4][4];
    float work[4][4];
    pxVec4f tmp;

    pxMath_SetFVector(tmp, 0.0f, 0.0f, 1.0f, 1.0f);

    pxMath_UnitMatrix(rotx);
    pxMath_UnitMatrix(roty);
    pxMath_UnitMatrix(rotz);

    // The game's angles have 4096 to the full turn
    pxMath_RotMatrixX(rotx, rotx, G_Camera.xr * 2.0f * 3.1415927f / 4096.0f);
    pxMath_RotMatrixY(roty, roty, G_Camera.yr * 2.0f * 3.1415927f / 4096.0f);
    pxMath_RotMatrixZ(rotz, rotz, G_Camera.zr * 2.0f * 3.1415927f / 4096.0f);

    pxMath_MulMatrix(work, roty, rotx);
    pxMath_ApplyMatrix(vec, work, tmp);
    pxMath_Normalize(vec, vec);
}

/*
================
Get_Cam_Down

Sets vec to the direction that is down in the picture, with length 1: straight down without the part of it that goes along camera_info.vecFwd
================
*/
void Get_Cam_Down(float *vec)
{
    pxVec4f work;
    pxVec4f res;
    float along;                // our name

    along = pxMath_InnerProduct(g_vecRealdown, camera_info.vecFwd);
    pxMath_ScaleVector(work, camera_info.vecFwd, along);
    pxMath_SubVector(res, g_vecRealdown, work);
    pxMath_Normalize(vec, res);
}

/*
================
Get_Cam_Right

Sets vec to the direction that is right in the picture, with length 1. Needs camera_info.vecFwd and vecDown
================
*/
void Get_Cam_Right(float *vec)
{
    pxVec4f tmp;

    pxMath_OuterProduct(tmp, camera_info.vecFwd, camera_info.vecDown);
    pxMath_Normalize(vec, tmp);
}

/*
================
Update_Cam_Vectors

Works out the three directions of the camera in camera_info
================
*/
void Update_Cam_Vectors()
{
    Get_Cam_Forward(camera_info.vecFwd);
    Get_Cam_Down(camera_info.vecDown);
    Get_Cam_Right(camera_info.vecRight);
}
