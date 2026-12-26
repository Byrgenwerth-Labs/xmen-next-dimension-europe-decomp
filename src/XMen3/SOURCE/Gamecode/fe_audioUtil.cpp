// fe_audioUtil.cpp -- the bars that show the volumes in the audio menu

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "sixty.h"
#include "two.h"
#include "header_inline.h"

int vol_sprite_id[2] = { 3, 4 };    // of the sprites of audio_menu: the bars of its first two lines, effect and music
float gVolMeter = 228.0f;           // width of a full bar

/*
================
UpdateVolMeter

Shows the volume of a line of the audio menu, 0 for the effects or 1 for the music, on its bar
================
*/
void UpdateVolMeter(S_Menu *pmm, int curr_sel, int vol)
{
    GS_Object_Type *sobject_p;
    int sobject_id;
    int sprite_id = vol_sprite_id[curr_sel];

    sobject_id = pmm->pMenuSprLst[sprite_id].gs_object_id;
    sobject_p = feSprites[sobject_id];
    sobject_p->hidden_f = 0;
    UpdateVolSprite(sobject_p, vol);
}

/*
================
UpdateVolSprite

Gives the bar the width that belongs to a volume from 0 to MAX_VOLUME, always an even number. At 0 it is hidden instead. A bar that is hidden
already stays as it is, so the caller has to show it first
================
*/
void UpdateVolSprite(GS_Object_Type *sobject_p, int curr_vol)
{
    int w;
    spriteinfo_t *ptr;

    if (sobject_p->hidden_f)
    {
        return;
    }

    PX_ASSERT(curr_vol <= MAX_VOLUME, 61);

    ptr = sobject_p->spr_info;

    w = (int) (curr_vol * gVolMeter / MAX_VOLUME);

    if (w & 1)
    {
        w++;
    }

    if (w == 0)
    {
        sobject_p->hidden_f = 1;
    }
    else
    {
        ptr->width = w;

        sobject_p->hidden_f = 0;
    }
}
