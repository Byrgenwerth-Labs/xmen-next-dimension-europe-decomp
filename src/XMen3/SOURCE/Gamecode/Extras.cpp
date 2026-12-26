// Extras.cpp -- the figures in the background of the arenas: the helicopter, the pterosaurs, the schoolgirls, the rats and so on

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "graphlib.h"

char *g_cpApoc_Animation_Order[25] = {
    "pelvis", "chest", "l_thigh", "l_calf", "l_foot", "r_thigh", "r_calf", "r_foot", "r_toe", "r_clavicle",
    "r_shoulder", "r_forearm", "r_hand", "l_toe", "r_hand_end", "l_clavicle", "l_shoulder", "l_forearm", "l_hand",
    "l_hand_end", "neck", "head_end", "jaw", "SarcLeftHalf01", "SarcLeftHalf02"
};
char *g_cpRat_Animation_Order[6] = { "Bone01", "Bone02", "Bone03", "Bone04", "Bone05", "Bone06" };
char *g_cpPtera_Animation_Order[18] = {
    "head", "head_end", "l_bicep", "l_calf", "l_forearm", "l_shoulder", "l_wing", "l_wing_end", "neck01", "neck02",
    "r_bicep", "r_forearm", "r_shoulder", "r_wing", "r_wing_end", "Root", "tail", "tail_end"
};
char *g_cpSchoolgirlA_Animation_Order[22] = {
    "chest", "head_end", "l_calf", "l_clavicle", "l_foot", "l_forearm", "l_hand", "l_hand_end", "l_shoulder",
    "l_thigh", "l_toe", "neck", "pelvis", "r_calf", "r_clavicle", "r_foot", "r_forearm", "r_hand", "r_hand_end",
    "r_shoulder", "r_thigh", "r_toe"
};
char *g_cpSchoolgirlB_Animation_Order[22] = {
    "chest", "head_end", "l_calf", "l_clavicle", "l_foot", "l_forearm", "l_hand", "l_hand_end", "l_shoulder",
    "l_thigh", "l_toe", "neck", "pelvis", "r_calf", "r_clavicle", "r_foot", "r_forearm", "r_hand", "r_hand_end",
    "r_shoulder", "r_thigh", "r_toe"
};
char *g_cpChariot_Animation_Order[62] = {
    "pelvis", "chest", "l_clavicle", "l_shoulder", "l_forearm", "l_hand", "l_hand_end", "neck", "head_end",
    "r_clavicle", "r_shoulder", "r_forearm", "r_hand", "r_hand_end", "l_thigh", "l_calf", "l_foot", "l_toe",
    "r_thigh", "r_calf", "r_foot", "r_toe", "pelvis_h", "abdomen_h", "chest_h", "l_clavicle_h", "l_shoulder_h",
    "l_front_bicep", "l_front_bicep01", "l_front_toe", "neck01_h", "neck02_h", "head_h", "r_clavicle_h",
    "r_shoulder_h", "r_front_bicep", "r_front_bicep01", "r_front_toe", "l_hip", "l_rear_thigh", "l_rear_thigh01",
    "l_rear_ankle", "l_rear_toe", "r_hip", "r_rear_thigh", "r_rear_thigh01", "r_rear_ankle", "r_rear_toe",
    "tail01", "tail02", "tail03", "c_basket", "c_leftchain", "c_leftchain01", "c_leftpole", "c_leftwheel",
    "c_rightchain", "c_rightchain01", "c_rightpole", "c_rightwheel", "c_tbar", "gladius"
};
char *g_cpMorlock_Animation_Order[20] = {
    "abdomen", "head", "head_end", "l_calf", "l_foot", "l_forearm", "l_hand", "l_hand_end", "l_shoulder",
    "l_thigh", "l_toe", "pelvis", "r_calf", "r_foot", "r_forearm", "r_hand", "r_hand_end", "r_shoulder", "r_thigh",
    "r_toe"
};
char *g_cpBot1_Animation_Order[14] = {
    "body", "body02", "lbshoulder01", "leg01", "leg02", "leg03", "leg04", "lfshoulder01", "rbshoulder01",
    "rfshoulder1", "upperleg01", "upperleg02", "upperleg03", "upperleg04"
};
char *g_cpBot2_Animation_Order[3] = { "base", "base01", "turret" };
char *g_cpBot3_Animation_Order[10] = {
    "core", "Drill01", "Drill02", "Drill03", "Hammer01", "Hammer02", "Hammer03", "Scissors01", "Scissors02",
    "Scissors03"
};
char *g_cpHelicopter_Animation_Order[5] = { "Base", "rear_prop", "rear_prop01", "prop", "prop01" };
EXTRAS g_Extras = {
    {
        {   // Manhattan
            { BACKGROUND1_MODEL, FILE_ARENAS_MANHATTAN_EXTRAS_HELICOPTER_HELICOPTER_N_PS2_BIN, FILE_ARENAS_MANHATTAN_EXTRAS_HELICOPTER_TEXTURES_WAD,
              g_cpHelicopter_Animation_Order, sizeof(g_cpHelicopter_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Savage land
            { BACKGROUND1_MODEL, FILE_ARENAS_SAVAGE_EXTRAS_PTERA_PTERA_N_PS2_BIN, FILE_ARENAS_SAVAGE_EXTRAS_PTERA_TEXTURES_WAD,
              g_cpPtera_Animation_Order, sizeof(g_cpPtera_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Mansion
            { BACKGROUND1_MODEL, FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLA_SCHOOLGIRLA_N_PS2_BIN, FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLA_TEXTURES_WAD,
              g_cpSchoolgirlA_Animation_Order, sizeof(g_cpSchoolgirlA_Animation_Order) },
            { BACKGROUND2_MODEL, FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLB_SCHOOLGIRLB_N_PS2_BIN, FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLB_TEXTURES_WAD,
              g_cpSchoolgirlB_Animation_Order, sizeof(g_cpSchoolgirlB_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Danger room
            { BACKGROUND1_MODEL, FILE_ARENAS_DANGER_EXTRAS_ROMANCHARIOT_CHARIOT_N_PS2_BIN, FILE_ARENAS_DANGER_EXTRAS_ROMANCHARIOT_TEXTURES_WAD,
              g_cpChariot_Animation_Order, sizeof(g_cpChariot_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Asteroid
            { BACKGROUND1_MODEL, FILE_ARENAS_SPACE_EXTRAS_BOT1_BOT1_N_PS2_BIN, FILE_ARENAS_SPACE_EXTRAS_BOT1_TEXTURES_WAD,
              g_cpBot1_Animation_Order, sizeof(g_cpBot1_Animation_Order) },
            { BACKGROUND2_MODEL, FILE_ARENAS_SPACE_EXTRAS_BOT2_BOT2_N_PS2_BIN, FILE_ARENAS_SPACE_EXTRAS_BOT2_TEXTURES_WAD,
              g_cpBot2_Animation_Order, sizeof(g_cpBot2_Animation_Order) },
            { BACKGROUND3_MODEL, FILE_ARENAS_SPACE_EXTRAS_BOT3_BOT3_N_PS2_BIN, FILE_ARENAS_SPACE_EXTRAS_BOT3_TEXTURES_WAD,
              g_cpBot3_Animation_Order, sizeof(g_cpBot3_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Morlock tunnels
            { BACKGROUND1_MODEL, FILE_ARENAS_MORLOCK_EXTRAS_RAT_RAT_N_PS2_BIN, FILE_ARENAS_MORLOCK_EXTRAS_RAT_TEXTURES_WAD,
              g_cpRat_Animation_Order, sizeof(g_cpRat_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1,
              NULL, 0 },
            { UNASSIGNED_HANDLE, 0, 0 }
        },
        {   // Citadel
            { BACKGROUND1_MODEL, FILE_ARENAS_SAVAGE_EXTRAS_PTERA_PTERA_N_PS2_BIN, FILE_ARENAS_SAVAGE_EXTRAS_PTERA_TEXTURES_WAD,
              g_cpPtera_Animation_Order, sizeof(g_cpPtera_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Egypt
            { BACKGROUND1_MODEL, FILE_ARENAS_EGYPT_EXTRAS_APOC_APOC_N_PS2_BIN, FILE_ARENAS_EGYPT_EXTRAS_APOC_TEXTURES_WAD,
              g_cpApoc_Animation_Order, sizeof(g_cpApoc_Animation_Order) },
            { (MASTER_ENUM) -1, -1, -1 }
        },
        {   // Bar
            { (MASTER_ENUM) -1, -1, -1 }
        }
    },
    {
        {   // Manhattan
            { BACKGROUND1_MODEL, 0, 8.0f, 2048.0f, 120, EX_SPLINE, 1, PYRO_FX_ANIM_START, Update_Extra_Helicopter, 1604, 0.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Savage land
            { BACKGROUND1_MODEL, 0, 5.0f, 2048.0f, 90, EX_SPLINE, 1, MANHATTAN_ANIM_END, Update_Extra_Ptera, 663, 0.0f },
            { BACKGROUND1_MODEL, 0, 5.0f, 2048.0f, 90, EX_SPLINE, 2, MANHATTAN_ANIM_END, Update_Extra_Ptera, 664, 0.0f },
            { BACKGROUND1_MODEL, 0, 5.0f, 2048.0f, 90, EX_SPLINE, 3, MANHATTAN_ANIM_END, Update_Extra_Ptera, 665, 0.0f },
            { BACKGROUND1_MODEL, 0, 5.0f, 2048.0f, 90, EX_SPLINE, 4, MANHATTAN_ANIM_END, Update_Extra_Ptera, 666, 0.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Mansion
            { BACKGROUND1_MODEL, 2, 1.5f, 2048.0f, 0, EX_MAP_OBJECT, 1192, SAVAGE_ANIM_END, Update_Extra_SchoolgirlA, -1, 0.0f },
            { BACKGROUND1_MODEL, 2, 1.5f, 0.0f, 0, EX_MAP_OBJECT, 1193, SAVAGE_ANIM_END, Update_Extra_SchoolgirlA, -1, 0.0f },
            { BACKGROUND2_MODEL, 2, 1.0f, 2048.0f, 0, EX_MAP_OBJECT, 1194, XMANSION_SGRLB_01_ANIM, Update_Extra_SchoolgirlB, -1, 0.0f },
            { (MASTER_ENUM) -1, 0, 0.0f, 0.0f, 0, EX_SPLINE, 0, GAME_ANIMS_START, NULL, 0, 0.0f },
            { UNASSIGNED_HANDLE }
        },
        {   // Danger room
            { BACKGROUND1_MODEL, 1, 1.0f, 2048.0f, 65, EX_SPLINE, 1, XMANSION_ANIM_END, Update_Extra_Chariot, 1152, -1.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Asteroid
            { BACKGROUND3_MODEL, 0, 3.0f, 2048.0f, 45, EX_SPLINE, 1, SPACE_BOT03_00_ANIM, Update_Bot1_Space, 1121, 0.0f },
            { BACKGROUND3_MODEL, 2, 3.0f, 2048.0f, 40, EX_SPLINE, 2, SPACE_BOT03_00_ANIM, Update_Bot1_Space, 1122, 0.0f },
            { BACKGROUND3_MODEL, 2, 3.0f, 2048.0f, 35, EX_SPLINE, 3, SPACE_BOT03_00_ANIM, Update_Bot1_Space, 1123, 0.0f },
            { BACKGROUND3_MODEL, 0, 3.0f, 2048.0f, 45, EX_SPLINE, 4, SPACE_BOT03_00_ANIM, Update_Bot1_Space, 1124, 0.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Morlock tunnels
            { BACKGROUND1_MODEL, 2, 3.0f, 2048.0f, 10, EX_SPLINE, 1, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1172, 0.0f },
            { BACKGROUND1_MODEL, 2, 3.0f, 2048.0f, 10, EX_SPLINE, 2, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1173, 0.0f },
            { BACKGROUND1_MODEL, 2, 3.0f, 2048.0f, 10, EX_SPLINE, 3, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1174, 0.0f },
            { BACKGROUND1_MODEL, 2, 3.0f, 2048.0f, 10, EX_SPLINE, 4, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1175, 0.0f },
            { BACKGROUND1_MODEL, 2, 3.0f, 2048.0f, 10, EX_SPLINE, 5, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1176, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.0f, 2048.0f, 10, EX_SPLINE, 6, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1177, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.0f, 2048.0f, 15, EX_SPLINE, 7, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1178, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.0f, 2048.0f, 10, EX_SPLINE, 8, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1179, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.0f, 2048.0f, 10, EX_SPLINE, 9, MORLOCK_RAT_00_ANIM, Update_Extra_Rat, 1159, 0.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Citadel
            { BACKGROUND1_MODEL, 0, 9.0f, 2048.0f, 90, EX_SPLINE, 1, MORLOCK_ANIM_END, Update_Extra_Ptera, 489, 0.0f },
            { BACKGROUND1_MODEL, 0, 11.0f, 2048.0f, 110, EX_SPLINE, 2, MORLOCK_ANIM_END, Update_Extra_Ptera, 490, 0.0f },
            { BACKGROUND1_MODEL, 0, 12.0f, 2048.0f, 150, EX_SPLINE, 3, MORLOCK_ANIM_END, Update_Extra_Ptera, 491, 0.0f },
            { BACKGROUND1_MODEL, 0, 9.0f, 2048.0f, 80, EX_SPLINE, 4, MORLOCK_ANIM_END, Update_Extra_Ptera, 492, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.5f, 2048.0f, 50, EX_SPLINE, 5, MORLOCK_ANIM_END, Update_Extra_Ptera, 493, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.5f, 2048.0f, 50, EX_SPLINE, 6, MORLOCK_ANIM_END, Update_Extra_Ptera, 494, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.7f, 2048.0f, 40, EX_SPLINE, 7, MORLOCK_ANIM_END, Update_Extra_Ptera, 495, 0.0f },
            { BACKGROUND1_MODEL, 1, 3.9f, 2048.0f, 40, EX_SPLINE, 8, MORLOCK_ANIM_END, Update_Extra_Ptera, 496, 0.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Egypt
            { BACKGROUND1_MODEL, 2, 1.7f, 0.0f, 0, EX_MAP_OBJECT, 849, CITADEL_ANIM_END, Update_Extra_Apoc, -1, 0.0f },
            { (MASTER_ENUM) -1 }
        },
        {   // Bar
            { (MASTER_ENUM) -1 }
        }
    }
};

/*
================
Load_Background_Extras

Puts the textures and models of this arena's figures on the list of the files to load. Returns 1 if the arena has any
================
*/
int Load_Background_Extras()
{
    int iFlag;
    int index;
    int ii;                     // our name

    index = Background_Number - FIRST_ARENA;
    iFlag = 0;
    ii = 0;

    while (g_Extras.pModel[index][ii].iModel != -1)
    {
        iFlag = 1;
        LoadObjectTextureWad(g_Extras.pModel[index][ii].iTexture_File, -1, g_Extras.pModel[index][ii].iModel, USER1_MEM, VRAM5_MEM, (ASYNC_FLAGS) 0);
        LoadObjectModel(g_Extras.pModel[index][ii].iModel_File, g_Extras.pModel[index][ii].iModel, -1, USER1_MEM, VRAM5_MEM, 0);
        ii++;
    }

    return iFlag;
}

/*
================
Create_Dupe_Extra_Characters

Makes an object for each entry of the arena's list in g_Extras. The object's identifier has the index of the entry in its upper byte, and in the
lower one how many entries before it have the same model
================
*/
void Create_Dupe_Extra_Characters()
{
    int ii;
    int jj;
    int index;
    int iSub_Instance;
    GS_Object_Type *sobject_p;

    index = Background_Number - FIRST_ARENA;
    ii = 0;

    while (1)
    {
        if (g_Extras.pInstance[index][ii].iModel == -1)
        {
            g_Extras.pInstance[index][ii].pGSObject = NULL;
            break;
        }

        sobject_p = GetAvailableObject();
        g_Extras.pInstance[index][ii].pGSObject = sobject_p;
        tgtAssociateObjectModel(NULL, sobject_p->object_number, g_Extras.pInstance[index][ii].iModel);

        if (g_Extras.pInstance[index][ii].UpdateRoutine)
        {
            sobject_p->UpdateRoutine = g_Extras.pInstance[index][ii].UpdateRoutine;
        }

        iSub_Instance = 0;
        jj = 0;

        while (jj < ii)
        {
            if (g_Extras.pInstance[index][ii].iModel == g_Extras.pInstance[index][jj].iModel)
            {
                iSub_Instance++;
            }
            if (g_Extras.pInstance[index][jj].iModel == -1)
            {
                break;
            }
            jj++;
        }

        sobject_p->identifier = (ii << 8) | iSub_Instance;
        sobject_p->xs = 4096.0f;
        sobject_p->ys = 4096.0f;
        sobject_p->zs = 4096.0f;
        sobject_p->yr = g_Extras.pInstance[index][ii].fYRot;
        sobject_p->hidden_f = 1;
        ii++;
    }
}

/*
================
func_0012DA08

Says whether a place is on the same side of the line through the two fighters as the camera: something there would stand between the camera and them.
Heights don't count. Returns 1 or 0
================
*/
int func_0012DA08(float x, float z)
{
    int same_side_f;            // our name
    float camera_side;          // our name
    float side;                 // our name
    pxVec4f point;              // our name
    pxVec4f line_start;         // our name
    pxVec4f line_end;           // our name

    same_side_f = 0;

    pxMath_SetFVector(point, G_Camera.x, 0.0f, G_Camera.z, 1.0f);
    pxMath_SetFVector(line_start, G_Objects[1].x, 0.0f, G_Objects[1].z, 1.0f);
    pxMath_SetFVector(line_end, G_Objects[2].x, 0.0f, G_Objects[2].z, 1.0f);
    camera_side = tgtSideOfLine2D(point, line_start, line_end);

    pxMath_SetFVector(point, x, 0.0f, z, 1.0f);
    side = tgtSideOfLine2D(point, line_start, line_end);

    if (side == camera_side)
    {
        same_side_f = 1;
    }

    return same_side_f;
}

/*
================
Update_Extra_Apoc

Apocalypse in his tomb. He keeps to an object of the arena, and stands still until chance starts his animation, whose sounds are played here. He is
hidden once arena_subs_transparency has a value for object 579
================
*/
void Update_Extra_Apoc(GS_Object_Type *pGSObject)
{
    int iNum_Frames;
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iRandom;                // our name

    if (Hide_Unhide_Extras_Objects(pGSObject) == 1)
    {
        return;
    }

    if (arena_subs_transparency[579])
    {
        pGSObject->hidden_f = 1;
        return;
    }

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    SetSubsHiddenFlag(pInstance->iPosition_Reff, 4);

    tgtGet_Sub_Object_Position(G_Objects, &tsobject, pInstance->iPosition_Reff, 0, 0, 0);
    pGSObject->x = tsobject.x;
    pGSObject->y = tsobject.y;
    pGSObject->z = tsobject.z;

    pGSObject->animation_info.current_animation = pInstance->iBase_Anim;
    pGSObject->animation_info.animate_f = 1;
    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);

    if (pGSObject->animation_info.frame == 0)
    {
        iRandom = rand_pete() % 1200;
        if (iRandom == 0)
        {
            pGSObject->animation_info.frame++;
        }
    }
    else
    {
        pGSObject->animation_info.frame++;
    }

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;
    }

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;
    tgtAnimate_Object((tgt_Object_Type *) pGSObject);

    if (Background_Number == 11 && Background_Sub_Number == 2)
    {
        int sound;
        int volume;
        int pitch;
        pxVec4f pos;

        sound = 0;

        switch (pGSObject->animation_info.frame)
        {
        case 1:
            sound = EGYPT_TMB_SP01_SOUND;
            volume = 100;
            pitch = 35;
            break;

        case 195:
            sound = EGYPT_TMB_SP01_SOUND;
            volume = 60;
            pitch = 20;
            break;

        case 602:
            sound = EGYPT_APO_LF00_SOUND;
            volume = 60;
            pitch = 32;
            break;

        case 740:
            sound = EGYPT_TMB_BF01_SOUND;
            volume = 40;
            pitch = 20;
            break;

        case 794:
            sound = EGYPT_TMB_SP01_SOUND;
            volume = 60;
            pitch = 40;
            break;
        }

        if (sound)
        {
            pxMath_SetFVector(pos, tsobject.x, tsobject.y, tsobject.z, 0.0f);
            PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
        }
    }
}

/*
================
Update_Extra_Ptera

A pterosaur. The first of its model is animated twice as fast as the others. It cries now and then, and moves an object of the arena along if its
entry has one
================
*/
void Update_Extra_Ptera(GS_Object_Type *pGSObject)
{
    int iNum_Frames;
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iSub_Instance;

    iInstance = pGSObject->identifier >> 8;
    iSub_Instance = pGSObject->identifier & 0xFF;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    pGSObject->animation_info.current_animation = pInstance->iBase_Anim;
    pGSObject->animation_info.animate_f = 1;
    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);

    if (iSub_Instance == 0)
    {
        pGSObject->animation_info.frame++;
        pGSObject->animation_info.frame++;
    }
    else
    {
        pGSObject->animation_info.frame++;
    }

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;
    }
    tgtAnimate_Object((tgt_Object_Type *) pGSObject);

    {
        int sound;
        int volume;
        int pitch;
        pxVec4f pos;
        static int repeat[8] = { 0, 4, 8, 12, 16, 20, 24, 28 };

        sound = 0;

        switch (pGSObject->animation_info.frame)
        {
        case 54:
            // repeat counts the rounds of the animation until the next cry
            if (repeat[iSub_Instance] == 0)
            {
                if (Background_Number == 5)
                {
                    sound = SAVAGE_SAV_PT01_SOUND;
                }
                else
                {
                    sound = CITADEL_CIT_PT01_SOUND;
                }
                repeat[iSub_Instance] = rand_pete() % 10 + 5;
            }
            else
            {
                repeat[iSub_Instance]--;
            }
            volume = 100;
            pitch = 60;
            break;

        case 50:
            sound = GENERAL_GEN_WS03_SOUND;
            volume = 25;
            pitch = 60;
            break;
        }

        if (sound)
        {
            pxMath_SetFVector(pos, pGSObject->x, pGSObject->y, pGSObject->z, 0.0f);
            PlayPositionalSound(sound, volume, pitch, 2000, 20000, pos);
        }
    }

    if (pInstance->iArenaObj != -1)
    {
        tsobject.x = pGSObject->x;
        tsobject.y = pGSObject->y;
        tsobject.z = pGSObject->z;
        tgtSet_Sub_Object_Position(G_Objects, &tsobject, pInstance->iArenaObj);

        tsobject.yr = pGSObject->yr;
        tgtSet_Sub_Object_Rotation(G_Objects, &tsobject, pInstance->iArenaObj);

        SetSubsHiddenFlag(pInstance->iArenaObj, 4);
    }
}

/*
================
Update_Extra_SchoolgirlA

A schoolgirl who sits or stands on an object of the arena. The first and the third of her four animations are repeated until chance lets the next
one follow
================
*/
void Update_Extra_SchoolgirlA(GS_Object_Type *pGSObject)
{
    int iRand;
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iNum_Frames;            // our name

    if (Hide_Unhide_Extras_Objects(pGSObject) == 1)
    {
        return;
    }

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    tgtGet_Sub_Object_Position(G_Objects, &tsobject, pInstance->iPosition_Reff, 0, 0, 0);
    pGSObject->x = tsobject.x;
    pGSObject->y = tsobject.y;
    pGSObject->z = tsobject.z;

    pGSObject->yr = pInstance->fYRot;

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    if (pGSObject->animation_info.current_animation == 0)
    {
        pGSObject->animation_info.current_animation = XMANSION_SGRLA_01_ANIM;
    }

    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);
    pGSObject->animation_info.frame++;

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;

        switch (pGSObject->animation_info.current_animation)
        {
        case XMANSION_SGRLA_01_ANIM:
            iRand = rand_pete() % 2;
            if (iRand == 0)
            {
                pGSObject->animation_info.current_animation = XMANSION_SGRLA_02_ANIM;
            }
            break;

        case XMANSION_SGRLA_02_ANIM:
            pGSObject->animation_info.current_animation = XMANSION_SGRLA_03_ANIM;
            break;

        case XMANSION_SGRLA_03_ANIM:
            iRand = rand_pete() % 2;
            if (iRand == 0)
            {
                pGSObject->animation_info.current_animation = XMANSION_SGRLA_04_ANIM;
            }
            break;

        case XMANSION_SGRLA_04_ANIM:
            pGSObject->animation_info.current_animation = XMANSION_SGRLA_01_ANIM;
            break;
        }
    }

    pGSObject->animation_info.animate_f = 1;
    tgtAnimate_Object((tgt_Object_Type *) pGSObject);
}

/*
================
Update_Extra_SchoolgirlB

The other schoolgirl. Each time her first animation is over there is one chance in three that the second one follows
================
*/
void Update_Extra_SchoolgirlB(GS_Object_Type *pGSObject)
{
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iNum_Frames;            // our name
    int iRandom;                // our name

    if (Hide_Unhide_Extras_Objects(pGSObject) == 1)
    {
        return;
    }

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    tgtGet_Sub_Object_Position(G_Objects, &tsobject, pInstance->iPosition_Reff, 0, 0, 0);
    pGSObject->x = tsobject.x;
    pGSObject->y = tsobject.y;
    pGSObject->z = tsobject.z;

    pGSObject->yr = pInstance->fYRot;

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    if (pGSObject->animation_info.current_animation == 0)
    {
        pGSObject->animation_info.current_animation = XMANSION_SGRLB_01_ANIM;
    }

    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);
    pGSObject->animation_info.frame++;

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;

        switch (pGSObject->animation_info.current_animation)
        {
        case XMANSION_SGRLB_01_ANIM:
            iRandom = rand_pete() % 3;
            if (iRandom == 0)
            {
                pGSObject->animation_info.current_animation = XMANSION_SGRLB_02_ANIM;
            }
            break;

        case XMANSION_SGRLB_02_ANIM:
            pGSObject->animation_info.current_animation = XMANSION_SGRLB_01_ANIM;
            break;
        }
    }

    pGSObject->animation_info.animate_f = 1;
    tgtAnimate_Object((tgt_Object_Type *) pGSObject);
}

/*
================
Update_Extra_Chariot

The Roman chariot of the danger room: gives it its size, plays its animation round and round, and moves an object of the arena along with it
================
*/
void Update_Extra_Chariot(GS_Object_Type *pGSObject)
{
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iNum_Frames;            // our name

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    pGSObject->animation_info.current_animation = pInstance->iBase_Anim;
    pGSObject->animation_info.animate_f = 1;
    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);
    pGSObject->animation_info.frame++;

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;
    }

    tgtAnimate_Object((tgt_Object_Type *) pGSObject);

    tsobject.x = pGSObject->x;
    tsobject.y = pGSObject->y;
    tsobject.z = pGSObject->z;
    tgtSet_Sub_Object_Position(G_Objects, &tsobject, pInstance->iArenaObj);

    tsobject.yr = pGSObject->yr;
    tgtSet_Sub_Object_Rotation(G_Objects, &tsobject, pInstance->iArenaObj);

    SetSubsHiddenFlag(pInstance->iArenaObj, 4);
}

/*
================
Update_Extra_Rat

A rat: gives it its size and plays its animation round and round
================
*/
void Update_Extra_Rat(GS_Object_Type *pGSObject)
{
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iNum_Frames;            // our name

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    pGSObject->animation_info.current_animation = pInstance->iBase_Anim;
    pGSObject->animation_info.animate_f = 1;
    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);
    pGSObject->animation_info.frame++;

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;
    }

    tgtAnimate_Object((tgt_Object_Type *) pGSObject);
}

/*
================
Update_Bot1_Space

A robot of the asteroid: gives it its size and plays its animation round and round
================
*/
void Update_Bot1_Space(GS_Object_Type *pGSObject)
{
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iNum_Frames;            // our name

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    pGSObject->animation_info.current_animation = pInstance->iBase_Anim;
    pGSObject->animation_info.animate_f = 1;
    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);
    pGSObject->animation_info.frame++;

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;
    }

    tgtAnimate_Object((tgt_Object_Type *) pGSObject);
}

/*
================
Update_Extra_Helicopter

The helicopter: gives it its size and plays its animation round and round. An object of the arena goes along with it if its entry has one
================
*/
void Update_Extra_Helicopter(GS_Object_Type *pGSObject)
{
    EXTRAS_INSTANCES *pInstance;
    int iInstance;
    int iNum_Frames;            // our name

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    pGSObject->xs = pInstance->fScale * 4096.0f;
    pGSObject->ys = pInstance->fScale * 4096.0f;
    pGSObject->zs = pInstance->fScale * 4096.0f;

    pGSObject->animation_info.current_animation = pInstance->iBase_Anim;
    pGSObject->animation_info.animate_f = 1;
    iNum_Frames = Get_Number_Of_Frames(pGSObject->animation_info.current_animation);
    pGSObject->animation_info.frame++;

    if (pGSObject->animation_info.frame >= iNum_Frames)
    {
        pGSObject->animation_info.frame = 0;
    }

    tgtAnimate_Object((tgt_Object_Type *) pGSObject);

    if (pInstance->iArenaObj != -1)
    {
        tsobject.x = pGSObject->x;
        tsobject.y = pGSObject->y;
        tsobject.z = pGSObject->z;
        tgtSet_Sub_Object_Position(G_Objects, &tsobject, pInstance->iArenaObj);

        tsobject.yr = pGSObject->yr;
        tgtSet_Sub_Object_Rotation(G_Objects, &tsobject, pInstance->iArenaObj);

        SetSubsHiddenFlag(pInstance->iArenaObj, 4);
    }
}

/*
================
Hide_Unhide_Extras_Objects

Hides a figure unless the match is in the part of the arena that it belongs to. In the Savage land (arena 5) the figures of part 0 are shown in the
parts 0 to 2, and no others. Also hidden are all figures while the arena is, and those that func_0012DA08 finds on the camera's side of the two
fighters. Returns 1 if it is hidden now
================
*/
int Hide_Unhide_Extras_Objects(GS_Object_Type *pGSObject)
{
    int iInstance;
    EXTRAS_INSTANCES *pInstance;

    iInstance = pGSObject->identifier >> 8;
    pInstance = &g_Extras.pInstance[Background_Number - FIRST_ARENA][iInstance];

    if (G_Objects[0].hidden_f)
    {
        pGSObject->hidden_f = 1;
        return 1;
    }

    if (pInstance->iSub_Arena != Background_Sub_Number)
    {
        pGSObject->hidden_f = 1;
    }
    else
    {
        pGSObject->hidden_f = 0;
    }

    if (Background_Number == 5)
    {
        if (pInstance->iSub_Arena == 0 && (Background_Sub_Number == 0 || Background_Sub_Number == 1 || Background_Sub_Number == 2))
        {
            pGSObject->hidden_f = 0;
        }
        else
        {
            pGSObject->hidden_f = 1;
        }
    }

    if (!pGSObject->hidden_f)
    {
        if (func_0012DA08(pGSObject->x, pGSObject->z))
        {
            pGSObject->hidden_f = 1;
        }
    }

    return pGSObject->hidden_f;
}
