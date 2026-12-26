// Fade.cpp -- the black sprite over the whole screen that the picture fades with

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int fade_brightness = 0;
int fade_active_f = 0;
GS_Object_Type *fade_object_p = NULL;

/*
================
UpdateFadeValue

The black sprite's routine for each frame: shows it with fade_brightness as its alpha while a fade is under way
================
*/
void UpdateFadeValue(GS_Object_Type *sobject_p)
{
    if (fade_active_f)
    {
        sobject_p->alpha = fade_brightness;
        sobject_p->hidden_f = 0;
    }
    else
    {
        sobject_p->hidden_f = 1;
    }
}

/*
================
func_0012E838

Updates the black sprite at once: Check_Story_Char_Select draws a picture without the objects' own routines being called
================
*/
void func_0012E838()
{
    UpdateFadeValue(fade_object_p);
}

/*
================
InitFadeObject

Makes the black sprite, larger than the screen and hidden, unless there is one already
================
*/
void InitFadeObject()
{
    spriteinfo_t *ptr;

    if (fade_object_p == NULL)
    {
        fade_object_p = GetAvailableObject();
        AssignPanelSprite(fade_object_p, 0, 40, BLACK_SPRITE);

        ptr = fade_object_p->spr_info;
        ptr->width = 1024;
        ptr->height = 1024;

        fade_object_p->x_scn = 320.0f;
        fade_object_p->y_scn = 256.0f;
        fade_object_p->flags = 0x830;
        fade_object_p->alpha_type = 0;
        fade_object_p->alpha = 0;
        fade_object_p->sort_adjust = 7;
        fade_object_p->UpdateRoutine = UpdateFadeValue;
        fade_object_p->hidden_f = 1;
    }
}

/*
================
ReleaseFadeObject

Gives the black sprite back
================
*/
void ReleaseFadeObject()
{
    if (fade_object_p == NULL)
    {
        return;
    }

    fade_object_p->header.free = 1;
    fade_object_p = NULL;
}
