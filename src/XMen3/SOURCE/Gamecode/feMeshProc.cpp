// feMeshProc.cpp -- the meshes behind the menus: they fly in when a menu opens and out again when it closes

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"
#include "header_inline.h"

int g_LastGsObjNum = 0;

// The meshes. iFlags: 1 comes in, 2 goes out, 4 isn't drawn
// iType: 1 is half transparent, and nobody waits until it has come in or gone out; 8 gets the object flag 0x200, with which RenderMesh gives all its
// vertices the same depth. Nothing reads the 2 and the 4
_FE_MESH_INFO g_FeMeshInfo[10] = {
    {
        FILE_FRONT_EFFECTS_SHELL_LINE03_LINE03_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE03_ZZLIN000_P2N,
        SHELL_TL_01_MESH, NULL, false, 4, 4, -20, -30, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE04_LINE04_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE04_ZZLIN000_P2N,
        SHELL_BR_MESH, NULL, false, 4, 2, 0, 32, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE11_LINE11_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE11_ZZLIN000_P2N,
        SHELL_TL_02_MESH, NULL, false, 4, 2, -20, -30, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE14_LINE14_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE14_ZZLIN000_P2N,
        SHELL_LINE14, NULL, false, 4, 2, 15, -28, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE36_LINE36_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE36_ZZLIN000_P2N,
        SHELL_LINE36, NULL, false, 4, 4, -20, -28, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE37_LINE37_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE37_ZZLIN000_P2N,
        SHELL_LINE37, NULL, false, 4, 4, 9, 20, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE81_LINE81_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE81_ZZLIN000_P2N,
        SHELL_LINE81, NULL, false, 4, 4, -9, 20, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE82_LINE82_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE82_ZZLIN000_P2N,
        SHELL_LINE82, NULL, false, 4, 4, -9, 36, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_LINE83_LINE83_N_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_LINE83_ZZLIN000_P2N,
        SHELL_LINE83, NULL, false, 4, 4, 9, 36, 0
    },
    {
        FILE_FRONT_EFFECTS_SHELL_XCIRCLE_XCIRCLE_P_PS2_BIN, FILE_FRONT_EFFECTS_SHELL_XCIRCLE_ZZXCI000_P2N,
        SHELL_XCIRCLE, NULL, false, 4, 9, 0, 0, 700
    }
};

// The meshes of each menu, numbers of g_FeMeshInfo, in the order of menu_id
_FE_MENU_MESHES g_FeMenuMeshes[20] = {
    { 0, { -1 } },                      // title_menu
    { 3, { 0, 1, 2 } },                 // main_menu
    { 0, { 0 } },                       // stor_menu
    { 6, { 3, 4, 5, 6, 7, 8 } },        // arcade_menu
    { 6, { 3, 4, 5, 6, 7, 8 } },        // vers_menu
    { 6, { 3, 4, 5, 6, 7, 8 } },        // surv_menu
    { 6, { 3, 4, 5, 6, 7, 8 } },        // acad_menu
    { 0, { 0 } },                       // opt_menu
    { 0, { 0 } },                       // audio_menu
    { 0, { 0 } },                       // scr_adj_menu
    { 0, { 0 } },                       // ccfg_menu
    { 0, { 0 } },                       // records_menu
    { 0, { 0 } },                       // surv_result_menu
    { 0, { 0 } },                       // mc_menu
    { 0, { 0 } },                       // game_option_menu
    { 0, { 0 } },                       // acad_mode_menu
    { 6, { 3, 4, 5, 6, 7, 8 } },        // arena_menu
    { 0, { 0 } },                       // mc_util_menu
    { 0, { 0 } },                       // arcade_option_menu
    { 0, { 0 } }                        // sub_arena_menu
};

int MAX_FE_MESHS = 10;
int MAX_FRAME = 40;                 // how long a mesh takes to come in or go out

/*
================
feMeshInit
================
*/
void feMeshInit()
{
    MeshAnim_Initialize();
}

/*
================
feInitLoadMesh

Queues the models and textures of all meshes, gives each mesh an object, and starts the loading. feProcLoadMesh does the rest
================
*/
void feInitLoadMesh()
{
    int i;

    Async_InitList();
    InitFileInfoCounters();
    tgtInitTextureLoad(VRAM7_MEM);

    for (i = 0; i < MAX_FE_MESHS; i++)
    {
        LoadObjectTexture(g_FeMeshInfo[i].iMeshTexId, P2N_FILE, LOW_MEM, VRAM7_MEM, ASYNC_RESIDENT_FLAG);
        LoadObjectModel(g_FeMeshInfo[i].iMeshModelId, g_FeMeshInfo[i].eModel, -1, LOW_MEM, VRAM7_MEM, 0);
        g_FeMeshInfo[i].pGsObj = GetAvailableObject();
    }

    g_LastGsObjNum = g_FeMeshInfo[i - 1].pGsObj->object_number;

    Async_InitLoad();
}

/*
================
feProcLoadMesh

Goes on with the loading that feInitLoadMesh has started. Returns false when everything is there
================
*/
bool feProcLoadMesh()
{
    if (async_info.flag)
    {
        Async_DataLoad();
        return true;
    }

    return false;
}

/*
================
fePostProcMesh

Gives the objects their models, textures, places and colours, once everything is loaded. All meshes begin hidden
================
*/
void fePostProcMesh()
{
    GS_Object_Type *object_p;

    for (int i = 0; i < MAX_FE_MESHS; i++)
    {
        object_p = g_FeMeshInfo[i].pGsObj;

        tgtAssociateObjectModel((tgt_Object_Type *) object_p, object_p->object_number, g_FeMeshInfo[i].eModel);
        object_p->nTex = tgtGetTextureHandle(g_FeMeshInfo[i].iMeshTexId);

        object_p->x = g_FeMeshInfo[i].offset_x;
        object_p->y = g_FeMeshInfo[i].offset_y;
        object_p->z = g_FeMeshInfo[i].offset_z;

        object_p->xs = 1.0f;
        object_p->ys = 1.0f;
        object_p->zs = 1.0f;

        if (g_FeMeshInfo[i].iType & 1)
        {
            object_p->alpha = 64;
            object_p->red = 128;
            object_p->green = 128;
            object_p->blue = 128;
        }
        else
        {
            object_p->alpha = 128;
            object_p->red = 64;
            object_p->green = 64;
            object_p->blue = 64;
        }

        if (g_FeMeshInfo[i].iType & 8)
        {
            object_p->flags |= 0x200;
        }

        object_p->animation_info.frame = 0;
    }

    HideAllMesh();
}

/*
================
HideAllMesh

Hides all meshes and stops their animations
================
*/
void HideAllMesh()
{
    GS_Object_Type *object_p;

    for (int i = 0; i < MAX_FE_MESHS; i++)
    {
        g_FeMeshInfo[i].iFlags = 0;
        g_FeMeshInfo[i].iFlags |= 4;

        object_p = g_FeMeshInfo[i].pGsObj;
        object_p->hidden_f = 1;
    }
}

// Where the meshes 5 to 8 lie in the arena menu
float gMeshPos[4][3] = {
    { 0.0f, -155.0f, 0.0f },
    { -2.0f, -155.0f, 0.0f },
    { -2.0f, 6.0f, 0.0f },
    { 2.0f, 6.0f, 0.0f }
};

/*
================
InitFeMeshesPosInArena
================
*/
void InitFeMeshesPosInArena()
{
    int mesh_id[4] = { 5, 6, 7, 8 };
    FE_MESH_INFO *pMeshInfo;
    GS_Object_Type *object_p;

    for (int i = 0; i < 4; i++)
    {
        pMeshInfo = &g_FeMeshInfo[mesh_id[i]];
        object_p = pMeshInfo->pGsObj;

        object_p->x = gMeshPos[i][0];
        object_p->y = gMeshPos[i][1];
        object_p->z = gMeshPos[i][2];
    }
}

/*
================
SetFeMenuMeshAnim

Lets the meshes of a menu come in, and hides all others
================
*/
void SetFeMenuMeshAnim(int iMenuId)
{
    GS_Object_Type *object_p;
    FE_MENU_MESHES *pMenuMeshes = &g_FeMenuMeshes[iMenuId];

    HideAllMesh();

    for (int i = 0; i < pMenuMeshes->iTotalMeshes; i++)
    {
        int iMeshId = pMenuMeshes->eMeshId[i];

        // BUG: MAX_FE_MESHS itself gets through, and the table ends before it. No menu has that number. The next three functions have the same test
        if (iMeshId > MAX_FE_MESHS)
        {
            continue;
        }

        g_FeMeshInfo[iMeshId].bAnim = true;
        g_FeMeshInfo[iMeshId].iFlags |= 1;

        if ((g_FeMeshInfo[iMeshId].iFlags & 1) && (g_FeMeshInfo[iMeshId].iFlags & 2))
        {
            printf("weird!!!\n");
        }

        g_FeMeshInfo[iMeshId].iFlags &= ~4u;

        object_p = g_FeMeshInfo[iMeshId].pGsObj;
        object_p->animation_info.frame = 0;
        object_p->hidden_f = 0;

        object_p->x = g_FeMeshInfo[iMeshId].offset_x;
        object_p->y = g_FeMeshInfo[iMeshId].offset_y;
        object_p->z = g_FeMeshInfo[iMeshId].offset_z;
    }

    if (iMenuId == 16)    // arena_menu
    {
        InitFeMeshesPosInArena();
    }
}

/*
================
SetFeMenuReverseMeshAnim

Lets the meshes of a menu go out, and hides all others
================
*/
void SetFeMenuReverseMeshAnim(int iMenuId)
{
    GS_Object_Type *object_p;
    FE_MENU_MESHES *pMenuMeshes = &g_FeMenuMeshes[iMenuId];

    HideAllMesh();

    for (int i = 0; i < pMenuMeshes->iTotalMeshes; i++)
    {
        int iMeshId = pMenuMeshes->eMeshId[i];

        if (iMeshId > MAX_FE_MESHS)
        {
            continue;
        }

        g_FeMeshInfo[iMeshId].bAnim = true;
        g_FeMeshInfo[iMeshId].iFlags |= 2;
        g_FeMeshInfo[iMeshId].iFlags &= ~4u;

        if ((g_FeMeshInfo[iMeshId].iFlags & 1) && (g_FeMeshInfo[iMeshId].iFlags & 2))
        {
            printf("weird!!!\n");
        }

        object_p = g_FeMeshInfo[iMeshId].pGsObj;
        object_p->animation_info.frame = MAX_FRAME;
        object_p->hidden_f = 0;
    }
}

/*
================
IsFeMeshAnim

Are meshes of this menu still coming in?
================
*/
bool IsFeMeshAnim(int iMenuId)
{
    FE_MENU_MESHES *pMenuMeshes = &g_FeMenuMeshes[iMenuId];
    FE_MESH_INFO *pMeshInfo;

    for (int i = 0; i < pMenuMeshes->iTotalMeshes; i++)
    {
        int iMeshId = pMenuMeshes->eMeshId[i];

        if (iMeshId > MAX_FE_MESHS)
        {
            continue;
        }

        pMeshInfo = &g_FeMeshInfo[iMeshId];

        if (pMeshInfo->iType & 1)
        {
            continue;
        }

        if (pMeshInfo->iFlags & 1)
        {
            if (pMeshInfo->bAnim)
            {
                return true;
            }
        }
    }

    return false;
}

/*
================
IsFeMeshReverseAnim

Are meshes of this menu still going out?
================
*/
bool IsFeMeshReverseAnim(int iMenuId)
{
    FE_MENU_MESHES *pMenuMeshes = &g_FeMenuMeshes[iMenuId];
    FE_MESH_INFO *pMeshInfo;

    for (int i = 0; i < pMenuMeshes->iTotalMeshes; i++)
    {
        int iMeshId = pMenuMeshes->eMeshId[i];

        if (iMeshId > MAX_FE_MESHS)
        {
            continue;
        }

        pMeshInfo = &g_FeMeshInfo[iMeshId];

        if (pMeshInfo->iType & 1)
        {
            continue;
        }

        if (pMeshInfo->iFlags & 2)
        {
            if (pMeshInfo->bAnim)
            {
                return true;
            }
        }
    }

    return false;
}

/*
================
AnimateFeMesh

Moves the animations of all meshes on by one frame. One that has come to its end stops there
================
*/
void AnimateFeMesh()
{
    GS_Object_Type *object_p;

    for (int i = 0; i < MAX_FE_MESHS; i++)
    {
        if (!g_FeMeshInfo[i].bAnim)
        {
            continue;
        }

        object_p = g_FeMeshInfo[i].pGsObj;

        if (g_FeMeshInfo[i].iFlags & 1)
        {
            if (object_p->animation_info.frame >= MAX_FRAME)
            {
                g_FeMeshInfo[i].iFlags &= ~1u;
                g_FeMeshInfo[i].bAnim = false;
                continue;
            }

            object_p->animation_info.frame++;
        }

        if (g_FeMeshInfo[i].iFlags & 2)
        {
            if (object_p->animation_info.frame <= 0)
            {
                g_FeMeshInfo[i].iFlags &= ~2u;
                g_FeMeshInfo[i].bAnim = false;
                // BUG: this only clears bits, so the mesh isn't marked as hidden (4). DrawFeMesh leaves it out all the same, because its frame is 0
                g_FeMeshInfo[i].iFlags &= 4;
                continue;
            }

            object_p->animation_info.frame--;
        }
    }
}

/*
================
DrawFeMesh

Moves the meshes on by one frame and draws them. The parameter isn't used: SetFeMenuMeshAnim has chosen the meshes. One whose frame is below 2
isn't drawn
================
*/
void DrawFeMesh(int iMenuId)
{
    GS_Object_Type *object_p;

    AnimateFeMesh();
    MeshAnim_Update();

    for (int i = 0; i < MAX_FE_MESHS; i++)
    {
        if (g_FeMeshInfo[i].iFlags & 4)
        {
            continue;
        }

        object_p = g_FeMeshInfo[i].pGsObj;

        if (!object_p)
        {
            continue;
        }
        if (object_p->hidden_f)
        {
            continue;
        }
        if (object_p->animation_info.frame < 2)
        {
            continue;
        }

        g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
        g_pTextureManager->BindTexture(object_p->nTex, 0, false);

        tgtDraw_Object((tgt_Object_Type *) object_p);
    }
}

/*
================
FreeFeMeshGsObj

Gives the objects of all meshes back
================
*/
void FreeFeMeshGsObj()
{
    GS_Object_Type *object_p;

    for (int i = 0; i < MAX_FE_MESHS; i++)
    {
        object_p = g_FeMeshInfo[i].pGsObj;

        object_p->header.free = 1;
        object_p->hidden_f = 1;
    }
}
