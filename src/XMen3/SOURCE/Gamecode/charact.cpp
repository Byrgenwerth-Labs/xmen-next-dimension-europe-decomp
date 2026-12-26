// charact.cpp -- the two fighters: what differs from one to the other, putting them at the start of a round, and how a hit finds its reaction

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "graphlib.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

unsigned char black_smoke_f = 0;
MOVE_ENUM block_stand_high_list[4] =
        { BLOCK_STAND_HIGHF_MOVE, BLOCK_STAND_HIGHB_MOVE, BLOCK_STAND_HIGHL_MOVE, BLOCK_STAND_HIGHR_MOVE };
MOVE_ENUM block_stand_mid_list[4] =
        { BLOCK_STAND_MIDF_MOVE, BLOCK_STAND_MIDB_MOVE, BLOCK_STAND_MIDL_MOVE, BLOCK_STAND_MIDR_MOVE };
MOVE_ENUM block_crouch_mid_list[4] =
        { BLOCK_CROUCH_MIDF_MOVE, BLOCK_CROUCH_MIDB_MOVE, BLOCK_CROUCH_MIDL_MOVE, BLOCK_CROUCH_MIDR_MOVE };
MOVE_ENUM block_crouch_low_list[4] =
        { BLOCK_CROUCH_LOWF_MOVE, BLOCK_CROUCH_LOWB_MOVE, BLOCK_CROUCH_LOWL_MOVE, BLOCK_CROUCH_LOWR_MOVE };
MOVE_ENUM block_air_list[4] = { BLOCK_JUMPF_MOVE, BLOCK_JUMPB_MOVE, BLOCK_JUMPL_MOVE, BLOCK_JUMPR_MOVE };
int g_snap_to_face_flag = 0;
int Char_Type_To_Size[25] =
        { 11, 22, 18, 9, 21, 6, 23, 13, 3, 5, 20, 8, 19, 1, 16, 12, 24, 17, 4, 7, 2, 10, 14, 0, 15 };
float character_radius[25] = {
    256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f,
    256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f, 256.0f
};
int pelvis_offsets[36];
int body_part[2][23];
char Hidden_Pieces[5][200];

/*
================
InitCharacter

Puts a fighter at the start of a round: place, speed, energy, everything a fight leaves behind. i is 0 or 1
================
*/
void InitCharacter(G_Object_Type *object_p, int i)
{
    object_p->object_number = i + 1;
    object_p->x = 0.0f;
    object_p->y = object_p->floor_height;
    object_p->z = 0.0f;
    object_p->xr = 0.0f;
    object_p->yr = 0.0f;
    object_p->zr = 0.0f;
    object_p->vx = 0.0f;
    object_p->vy = 0.0f;
    object_p->vz = 0.0f;
    object_p->xs = 4096.0f;
    object_p->ys = 4096.0f;
    object_p->zs = 4096.0f;
    object_p->sort_adjust = 0;
    object_p->iPelvis_Height_Offset = 0;
    object_p->hidden_f = 0;

    g_Nig4.iState = 0;

    // the fog of the danger room as it was before a transition that isn't over yet
    if (g_Dan_Tran.iState && Background_Number == 7)
    {
        *gFog_p = g_Dan_Tran.Fog_Backup;
        g_Dan_Tran.iState = 0;
    }

    g_Bamf[0].sStage = 0;
    g_Bamf[1].sStage = 0;
    G_Objects[0].hidden_f = 0;
    G_Flags.Shadows.on = 1;
    story_lost_f = 0;

    AI[object_p->object_number - 1].iHas_Hit_f = 0;
    AI[object_p->object_number - 1].iCounter_Anim = 0;
    AI[object_p->object_number - 1].Learn.iFar_Attack_f = 0;
    AI[object_p->object_number - 1].Learn.iBlock_Count = 0;
    AI[object_p->object_number - 1].Learn.iThrow_Value = 0;
    AI[object_p->object_number - 1].Learn.iThrow_Broken_f = 0;
    AI[object_p->object_number - 1].Learn.iCounter_Count = 0;

    g_Bis_Charge.iCharge[object_p->object_number - 1] = 0;
    g_Bis_Charge.iLevel[object_p->object_number - 1] = 0;

    // Between two matches of survival the player recovers a part of the energy, less and less as the matches go on
    if (params2.game_mode == GAME_MODE_SURVIVAL && object_p->human_f)
    {
        if (G_Match_Number <= 10)
        {
            object_p->energy_meter += 7500;
        }
        else if (G_Match_Number <= 15)
        {
            object_p->energy_meter += 6000;
        }
        else if (G_Match_Number <= 20)
        {
            object_p->energy_meter += 4500;
        }
        else
        {
            object_p->energy_meter += 3000;
        }

        if (object_p->energy_meter > MAX_ENERGY)
        {
            object_p->energy_meter = MAX_ENERGY;
        }

        object_p->recoverable_meter = object_p->energy_meter;
    }

    // The supers are kept, too
    if (params2.game_mode != GAME_MODE_SURVIVAL || !second_game_f || !object_p->human_f)
    {
        object_p->super1 = 0;
        object_p->super2 = 0;
        object_p->super3 = 0;
    }

    object_p->bRogue_Steal_f = false;

    object_p->animation_info.animate_f = 1;
    object_p->animation_info.newanim_f = 0;
    object_p->animation_info.current_animation = 0;
    object_p->tween_lock_part = -1;
    object_p->floating = 0;
    object_p->vy = 0.0f;
    object_p->fall_gravity = 0;
    object_p->fall_grav_bodge = 0;
    object_p->nolight_f = 0;
    object_p->respawning_f = 0;
    object_p->dying_f = 0;

    if (object_p->object_number == 1)
    {
        object_p->last_nearest_player = 1;
    }
    else if (object_p->object_number == 2)
    {
        object_p->last_nearest_player = 0;
    }
    else
    {
        object_p->last_nearest_player = -1;
    }

    object_p->hide_chain_f = 0;
    object_p->flyback_f = 0;
    object_p->padd = 0;
    object_p->wins = 0;

    object_p->warp_f = 0;
    object_p->cont_anim_f = -1;
    object_p->combo_anim_f = -1;
    object_p->sound_mask = 0;

    object_p->hit_sprite_object = -1;
    object_p->hit_sprite_group = -1;
    object_p->hit_sprite_type = -1;
    object_p->thrower = -1;
    object_p->throwee = -1;
    object_p->throw_hld_hitee = -1;
    object_p->throw_hld_hitter = -1;
    object_p->skin_fade = -1;
    object_p->uninteruptable_f = 0;
    object_p->uncollideable_f = 0;
    object_p->trail = 0;
    object_p->interrupt_jump_f = 0;
    object_p->interrupt_jump_step = 0;

    if (i == 0)
    {
        object_p->flipped_f = 0;
    }
    else
    {
        object_p->flipped_f = 1;
    }

    object_p->animation_info.tween_to_flip = 0;
    object_p->chain_toflip_f = 1;
    object_p->chain_flip_f = 1;
    object_p->nolight_f = 0;
    object_p->wall_stick = 0;
    object_p->disable_flaps_f = 0;
    object_p->hit_sound_count = 0;

    object_p->node_hold_f = 0;
    object_p->break_out_f = 0;
    object_p->air_combo_starter_f = 0;
    object_p->current_button_node_p = NULL;
    object_p->state = STATE_STANDING;

    clear_buffered_moves(1 << i);

    object_p->speed = 20;
    object_p->aggression = 0;
    object_p->intelligence = 5;

    object_p->time_of_last_endwalk = 0;
    object_p->time_of_last_walk = 0;
    object_p->time_of_previous_walk = 0;

    // In survival the player goes into the next match with the energy that is left
    if ((params2.game_mode != GAME_MODE_SURVIVAL && !isStory_Timed_Survival(G_Match_Number)) || !second_game_f || !object_p->human_f)
    {
        object_p->energy_meter = MAX_ENERGY;
        object_p->recoverable_meter = MAX_ENERGY;
    }

    object_p->energy_loss_count = 0;
    object_p->hit_shake = 0;
    object_p->block_shake = 0;
    object_p->combo_hits = 0;
    object_p->multi_hits = 0;
    object_p->multi_hit_anims = 0;
    object_p->multi_hit_new_f = 0;
    hit_power[i] = 0;
    hit_total[i] = 0;

    for (int c = 0; c < 5; c++)
    {
        object_p->class_info[c] = 0;
    }

    object_p->override_max_f = 0;
    object_p->idle_timer = rand_pete() % 8 + 4;
    object_p->walk_dir = -1;
    object_p->linear_hit = 0;
    object_p->linear_hit_flag = 0;
    object_p->linear_tween = 0;
    object_p->linear_tween_value = 0;
    object_p->linear_tween_delay = 0;
    object_p->landing_state = -1;

    object_p->alternate_stance = 0;
    object_p->alternate_forward = 0;
    object_p->alternate_backward = 0;
    object_p->alternate_left = 0;
    object_p->alternate_right = 0;

    object_p->invisible_f = 0;
    object_p->gun_anim = FORGE_L60_SPCL_ANIM;
    object_p->empathy_timer = 0;
    object_p->empathy_anim_timer = 0;
    object_p->sPS_Count = 0;
    object_p->sPS_Anim_Count = 0;
    object_p->damage_timer = 0;
    object_p->sSuper_Lock_Timer = 0;
    object_p->sound_voice = -1;
    object_p->transition_f = 0;
    object_p->interaction_f = 0;
    object_p->kill_model = -1;
    object_p->transition_time = 0;

    start_move(i, IDLE_MOVE);
}

/*
================
InitialiseCharacter2

What a fighter needs once its model and animations are loaded
================
*/
void InitialiseCharacter2(int ch)
{
    make_all_abs_to_rel();
    set_body_parts(ch);
    setup_nav_lookup(ch);
}

char Jump_Hands[25][2] = {
    { 2, 2 },
    { 0, 0 },
    { 0, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 0, 2 },
    { 2, 2 },
    { 2, 2 }
};

char Stand_Hands[25][2] = {
    { 0, 2 },
    { 0, 0 },
    { 0, 0 },
    { 2, 2 },
    { 0, 2 },
    { 2, 2 },
    { 2, 2 },
    { 0, 0 },
    { 2, 2 },
    { 0, 2 }
};

char Block_Hands[25][2] = {
    { 2, 2 },
    { 0, 0 },
    { 0, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 0, 2 },
    { 2, 2 },
    { 0, 2 }
};

char Recoil_Hands[25][2] = {
    { 2, 2 },
    { 2, 2 },
    { 0, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 2, 2 },
    { 0, 2 },
    { 2, 2 },
    { 2, 2 }
};

int hit_range[36] = {
    200, 250, 200, 200, 200, 200, 200, 200, 250, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200,
    200, 200, 200
};

int hit_range_recoil[36] = {
    350, 350, 250, 250, 250, 250, 250, 250, 250, 250, 350, 350, 350, 350, 350, 350, 350, 350, 350, 350, 350, 350,
    350, 350, 350
};

int collision_range[36] = {
    420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420,
    420, 420, 420
};

int collision_range_toes[36] = {
    420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420,
    420, 420, 420
};

int collision_range_crouch[36] = {
    420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420, 420,
    420, 420, 420
};

int g_Collision_Range_Offset[36][4] = {
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 320, 0, 150, 320 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 300, 300, 100, 300 }
};

int g_Throw_Range_Offset[36][4] = {
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 200, 200, 200, 200 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 200, 0, 200, 200 },
    { 0 },
    { 0 },
    { 350, 200, 200, 200 }
};

int g_Camera_Offsets[36][2] = {
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0, 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 200 }
};

int g_Sort_Weapon_Part2[36] = { 2, 0, 1, 2, 0, 0, 0, 1, 0, 2, 1, 2, 1, 0, 1, 2, 0, 1, 2, 0, 2, 2, 2, 0, 2 };

/*
================
set_individual_links

Tells how many limbs the model of a fighter has, and hides those that aren't seen at the start. i is 0 or 1
================
*/
void set_individual_links(int i)
{
    G_Objects[i + 1].object_number = i + 1;

    switch (G_Objects[i + 1].character_type)
    {
    case 0:                                 // cyclops
        G_Objects[i + 1].Number_of_Lmbs = 117;
        break;

    case 1:                                 // wolverine
        G_Objects[i + 1].Number_of_Lmbs = 117;
        break;

    case 2:                                 // gambit
        G_Objects[i + 1].Number_of_Lmbs = 116;
        break;

    case 3:                                 // storm
        G_Objects[i + 1].Number_of_Lmbs = 121;
        break;

    case 4:                                 // beast
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 5:                                 // phoenix
        G_Objects[i + 1].Number_of_Lmbs = 120;
        break;

    case 6:                                 // toad
        G_Objects[i + 1].Number_of_Lmbs = 135;
        break;

    case 7:                                 // mystique
        G_Objects[i + 1].Number_of_Lmbs = 121;
        break;

    case 8:                                 // sabretooth
        G_Objects[i + 1].Number_of_Lmbs = 119;
        break;

    case 9:                                 // magneto
        G_Objects[i + 1].Number_of_Lmbs = 119;
        Hide_And_Unhide_Parts(i + 1, -1, true);
        break;

    case 10:                                // nightcrawler
        G_Objects[i + 1].Number_of_Lmbs = 131;
        Hide_And_Unhide_Parts(i + 1, 128, true);

        if (i == 1)
        {
            Hide_And_Unhide_Parts(i + 1, 130, true);
        }
        else
        {
            Hide_And_Unhide_Parts(i + 1, 129, true);
        }
        break;

    case 11:                                // rogue
        G_Objects[i + 1].Number_of_Lmbs = 116;
        break;

    case 12:                                // forge
        G_Objects[i + 1].Number_of_Lmbs = 116;
        break;

    case 13:                                // juggernaut
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 14:                                // psylocke
        G_Objects[i + 1].Number_of_Lmbs = 116;
        Hide_And_Unhide_Parts(i + 1, 115, true);
        break;

    case 15:                                // havok
        G_Objects[i + 1].Number_of_Lmbs = 116;
        break;

    case 16:                                // lady deathstrike
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 17:                                // psylocke in black
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 18:                                // bishop
        G_Objects[i + 1].Number_of_Lmbs = 123;
        Hide_And_Unhide_Parts(i + 1, 119, true);
        Hide_And_Unhide_Parts(i + 1, 118, true);
        Hide_And_Unhide_Parts(i + 1, 122, true);
        break;

    case 19:                                // dark phoenix
        G_Objects[i + 1].Number_of_Lmbs = 120;
        break;

    case 20:                                // sentinel a
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 21:                                // sentinel b
        G_Objects[i + 1].Number_of_Lmbs = 116;
        break;

    case 22:                                // bastion
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 23:                                // blob
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;

    case 24:                                // pyro
        G_Objects[i + 1].Number_of_Lmbs = 115;
        break;
    }
}

/*
================
set_body_parts

Fills body_part[ch], which says for 23 general limbs which limb of this fighter's model it is, and shows all limbs again. The models have their
limbs in different orders, so the rest of the game asks this table. ch is 0 or 1
================
*/
void set_body_parts(int ch)
{
    int *body_ptr;

    body_ptr = body_part[ch];
    memset(Hidden_Pieces[ch + 1], 0, 200);

    switch (G_Objects[ch + 1].character_type)
    {
    case 0:                                 // cyclops
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;
        body_ptr[15] = 4;

        body_ptr[18] = 57;
        body_ptr[19] = 83;

        body_ptr[21] = 117;
        body_ptr[20] = 117;
        body_ptr[22] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 116;
        break;

    case 1:                                 // wolverine
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;
        body_ptr[15] = 4;

        body_ptr[21] = 117;
        body_ptr[20] = 117;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 2:                                 // gambit
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 116;
        body_ptr[20] = 116;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 3:                                 // storm
        body_ptr[0] = 0;
        body_ptr[1] = 76;
        body_ptr[2] = 87;
        body_ptr[3] = 113;
        body_ptr[4] = 18;
        body_ptr[5] = 29;
        body_ptr[6] = 55;
        body_ptr[7] = 2;
        body_ptr[8] = 25;
        body_ptr[9] = 26;
        body_ptr[10] = 28;
        body_ptr[11] = 82;
        body_ptr[12] = 83;
        body_ptr[13] = 85;
        body_ptr[14] = 4;

        body_ptr[21] = 121;
        body_ptr[20] = 121;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 4:                                 // beast
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 5:                                 // phoenix
        body_ptr[0] = 0;
        body_ptr[1] = 115;
        body_ptr[2] = 116;
        body_ptr[3] = 117;
        body_ptr[4] = 110;
        body_ptr[5] = 111;
        body_ptr[6] = 112;
        body_ptr[7] = 2;
        body_ptr[8] = 5;
        body_ptr[9] = 6;
        body_ptr[10] = 8;
        body_ptr[11] = 86;
        body_ptr[12] = 87;
        body_ptr[13] = 89;
        body_ptr[14] = 30;

        body_ptr[21] = 120;
        body_ptr[20] = 120;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 6:                                 // toad
        body_ptr[0] = 0;
        body_ptr[1] = 130;
        body_ptr[2] = 131;
        body_ptr[3] = 132;
        body_ptr[4] = 125;
        body_ptr[5] = 126;
        body_ptr[6] = 127;
        body_ptr[7] = 2;
        body_ptr[8] = 101;
        body_ptr[9] = 102;
        body_ptr[10] = 104;
        body_ptr[11] = 75;
        body_ptr[12] = 76;
        body_ptr[13] = 78;
        body_ptr[14] = 4;

        body_ptr[21] = 135;
        body_ptr[20] = 135;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 7:                                 // mystique
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 121;
        body_ptr[20] = 121;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 8:                                 // sabretooth
        body_ptr[0] = 0;
        body_ptr[1] = 114;
        body_ptr[2] = 115;
        body_ptr[3] = 116;
        body_ptr[4] = 109;
        body_ptr[5] = 110;
        body_ptr[6] = 111;
        body_ptr[7] = 2;
        body_ptr[8] = 85;
        body_ptr[9] = 86;
        body_ptr[10] = 88;
        body_ptr[11] = 59;
        body_ptr[12] = 60;
        body_ptr[13] = 62;
        body_ptr[14] = 5;

        body_ptr[21] = 119;
        body_ptr[20] = 119;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 9:                                 // magneto
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 119;
        body_ptr[20] = 119;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 10:                                // nightcrawler
        body_ptr[0] = 0;
        body_ptr[1] = 110;
        body_ptr[2] = 111;
        body_ptr[3] = 112;
        body_ptr[4] = 105;
        body_ptr[5] = 106;
        body_ptr[6] = 107;
        body_ptr[7] = 2;
        body_ptr[8] = 81;
        body_ptr[9] = 82;
        body_ptr[10] = 84;
        body_ptr[11] = 55;
        body_ptr[12] = 56;
        body_ptr[13] = 58;
        body_ptr[14] = 5;

        body_ptr[21] = 131;
        body_ptr[20] = 131;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 11:                                // rogue
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 116;
        body_ptr[20] = 116;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 12:                                // forge
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 116;
        body_ptr[20] = 116;

        body_ptr[16] = 115;
        body_ptr[17] = 0;
        break;

    case 13:                                // juggernaut
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 14:                                // psylocke
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 116;
        body_ptr[20] = 116;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 15:                                // havok
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 116;
        body_ptr[20] = 116;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 16:                                // lady deathstrike
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 17:                                // psylocke in black
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 18:                                // bishop
        body_ptr[0] = 0;
        body_ptr[1] = 113;
        body_ptr[2] = 114;
        body_ptr[3] = 115;
        body_ptr[4] = 108;
        body_ptr[5] = 109;
        body_ptr[6] = 110;
        body_ptr[7] = 2;
        body_ptr[8] = 84;
        body_ptr[9] = 85;
        body_ptr[10] = 87;
        body_ptr[11] = 58;
        body_ptr[12] = 59;
        body_ptr[13] = 61;
        body_ptr[14] = 5;

        body_ptr[21] = 123;
        body_ptr[20] = 123;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 19:                                // dark phoenix
        body_ptr[0] = 0;
        body_ptr[1] = 115;
        body_ptr[2] = 116;
        body_ptr[3] = 117;
        body_ptr[4] = 110;
        body_ptr[5] = 111;
        body_ptr[6] = 112;
        body_ptr[7] = 2;
        body_ptr[8] = 5;
        body_ptr[9] = 6;
        body_ptr[10] = 8;
        body_ptr[11] = 86;
        body_ptr[12] = 87;
        body_ptr[13] = 89;
        body_ptr[14] = 30;

        body_ptr[21] = 120;
        body_ptr[20] = 120;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 20:                                // sentinel a
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 21:                                // sentinel b
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 116;
        body_ptr[20] = 116;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 22:                                // bastion
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 23:                                // blob
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;

    case 24:                                // pyro
        body_ptr[0] = 0;
        body_ptr[1] = 109;
        body_ptr[2] = 110;
        body_ptr[3] = 111;
        body_ptr[4] = 101;
        body_ptr[5] = 103;
        body_ptr[6] = 106;
        body_ptr[7] = 2;
        body_ptr[8] = 80;
        body_ptr[9] = 81;
        body_ptr[10] = 83;
        body_ptr[11] = 54;
        body_ptr[12] = 55;
        body_ptr[13] = 57;
        body_ptr[14] = 6;

        body_ptr[21] = 115;
        body_ptr[20] = 115;

        body_ptr[16] = 0;
        body_ptr[17] = 0;
        break;
    }
}

char *id_list[40] = {
    "cyclops", "wolveri", "gambit", "storm", "beast", "phoenix", "toad", "mystiqu", "sabreto", "magneto",
    "nightcr", "rogue", "forge", "juggern", "psylock", "havok", "ladydea", "bpsyloc", "bishop", "darkpho",
    "sentina", "sentinb", "bastion", "blob", "pyro", "front", "shared", "namhattan", "savage", "xmansion",
    "danger", "space", "morlock", "citadel", "egypt", "bar"
};

char *character_text[37] = {
    "CYCLOPS", "WOLVERINE", "GAMBIT", "STORM", "BEAST", "PHOENIX", "TOAD", "MYSTIQUE", "SABRETOOTH", "MAGNETO",
    "NIGHTCRAWLER", "ROGUE", "FORGE", "JUGGERNAUT", "PSYLOCKE", "HAVOK", "LADY DEATHSTRIKE", "BETSY",
    "BISHOP", "DARK PHOENIX", "SENTINEL A", "SENTINEL B", "BASTION", "BLOB", "PYRO"
};

short gSMICommands[25][5] = {
    { 0, 1, 0, 3 },
    { 0, 2, 1, 3, 1 },
    { 2, 1, 0, 2, 3 },
    { 1, 0, 2, 0, 2 },
    { 2, 1, 3, 1, 2 },
    { 1, 0, 3, 1, 2 },
    { 3, 2, 0, 2, 1 },
    { 1, 3, 1, 0, 3 },
    { 0, 2, 3, 1 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 },
    { 3, 0, 1, 0, 2 }
};

int absolute_anim_ranges_start[36] = {
    176, 311, 440, 575, 703, 856, 1002, 1151, 1293, 1439, 1563, 1682, 1827, 1954, 2071, 2195, 2321, 2450, 2559,
    2684, 2834, 2951, 3070, 3189, 3308, 0, 0, 3426, 3459, 3487, 3522, 3541, 3566, 3592, 3613, 3638
};

int absolute_anim_ranges_end[36] = {
    311, 440, 575, 703, 856, 1002, 1151, 1293, 1439, 1563, 1682, 1827, 1954, 2071, 2195, 2321, 2450, 2559, 2684,
    2834, 2951, 3070, 3189, 3308, 3426, 0, 176, 3459, 3487, 3522, 3541, 3566, 3592, 3613, 3638, 3660
};

int absolute_fx_anim_start[36] = {
    311, 440, 575, 703, 856, 1002, 1151, 1293, 1439, 1563, 1682, 1827, 1954, 2071, 2195, 2321, 2450, 2559, 2684,
    2834, 2951, 3070, 3189, 3308, 3426, 0, 176, 3458, 3486, 3521, 3540, 3565, 3591, 3612, 3637, 3659
};

int dash_bk_list[25] = {
    192, 322, 453, 587, 715, 869, 1014, 1164, 1306, 1451, 1574, 1693, 1839, 1965, 2082, 2209, 2332, 2461, 2570,
    2697, 2845, 2962, 3081, 3200, 3319
};

int dash_ft_list[25] = {
    191, 321, 452, 586, 714, 868, 1013, 1163, 1305, 1450, 1573, 1692, 1838, 1964, 2081, 2208, 2331, 2460, 2569,
    2696, 2844, 2961, 3080, 3199, 3318
};

int walk_bk_list[25] = {
    184, 314, 445, 579, 707, 861, 1006, 1156, 1298, 1443, 1566, 1685, 1830, 1957, 2074, 2201, 2324, 2453, 2562,
    2689, 2837, 2954, 3073, 3192, 3311
};

int walk_ft_list[25] = {
    183, 313, 444, 578, 706, 860, 1005, 1155, 1297, 1442, 1565, 1684, 1829, 1956, 2073, 2200, 2323, 2452, 2561,
    2688, 2836, 2953, 3072, 3191, 3310
};

int step_lf_list[25] = {
    194, 324, 455, 589, 717, 871, 1016, 1166, 1308, 1453, 1576, 1695, 1841, 1967, 2084, 2211, 2334, 2463, 2572,
    2699, 2847, 2964, 3083, 3202, 3321
};

int step_rt_list[25] = {
    193, 323, 454, 588, 716, 870, 1015, 1165, 1307, 1452, 1575, 1694, 1840, 1966, 2083, 2210, 2333, 2462, 2571,
    2698, 2846, 2963, 3082, 3201, 3320
};

int left_8_way_list[25] = {
    185, 315, 446, 580, 708, 862, 1007, 1157, 1299, 1444, 1567, 1686, 1831, 1958, 2075, 2202, 2325, 2454, 2563,
    2690, 2838, 2955, 3074, 3193, 3312
};

int right_8_way_list[25] = {
    186, 316, 447, 581, 709, 863, 1008, 1158, 1300, 1445, 1568, 1687, 1832, 1959, 2076, 2203, 2326, 2455, 2564,
    2691, 2839, 2956, 3075, 3194, 3313
};

int forward_right_8_way_list[25] = {
    187, 317, 448, 582, 710, 864, 1009, 1159, 1301, 1446, 1569, 1688, 1833, 1960, 2077, 2204, 2327, 2456, 2565,
    2692, 2840, 2957, 3076, 3195, 3314
};

int backward_right_8_way_list[25] = {
    188, 318, 449, 583, 711, 865, 1010, 1160, 1302, 1447, 1570, 1689, 1834, 1961, 2078, 2205, 2328, 2457, 2566,
    2693, 2841, 2958, 3077, 3196, 3315
};

int forward_left_8_way_list[25] = {
    189, 319, 450, 584, 712, 866, 1011, 1161, 1303, 1448, 1571, 1690, 1835, 1962, 2079, 2206, 2329, 2458, 2567,
    2694, 2842, 2959, 3078, 3197, 3316
};

int backward_left_8_way_list[25] = {
    190, 320, 451, 585, 713, 867, 1012, 1162, 1304, 1449, 1572, 1691, 1836, 1963, 2080, 2207, 2330, 2459, 2568,
    2695, 2843, 2960, 3079, 3198, 3317
};


short male_high_hit_sounds[] = { 10, 11, 12 };

short male_hit_sounds[] = { 10, 11, 12 };

HITDEF male_hit_list[2] = {
    { 3, 105, 5, 40, 1, male_hit_sounds },
    { 3, 105, 5, 40, 1, male_high_hit_sounds }
};

HITDEF *charact_hit_sounds[36] = {
    male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list,
    male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list,
    male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list, male_hit_list,
    male_hit_list, male_hit_list, male_hit_list, male_hit_list
};

SOUND_DEF pain_sound_list[36] = {
    { 42, 1 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 143, 3 },
    { 169, 2 },
    { 0, 0 },
    { 0, 0 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 },
    { 252, 1 }
};

FILE_SOUND_DEF vag_sound_list[36] = {
    { 419, 28, 24 },
    { 909, 52, 20 },
    { 497, 72, 18 },
    { 857, 90, 22 },
    { 315, 112, 17 },
    { 679, 129, 24 },
    { 883, 153, 32 },
    { 627, 185, 17 },
    { 783, 202, 25 },
    { 601, 227, 32 },
    { 653, 259, 23 },
    { 757, 282, 20 },
    { 471, 302, 30 },
    { 549, 332, 19 },
    { 705, 351, 21 },
    { 523, 372, 21 },
    { 575, 393, 17 },
    { 393, 410, 19 },
    { 341, 429, 18 },
    { 445, 447, 22 },
    { 809, 469, 22 },
    { 835, 491, 23 },
    { 289, 514, 18 },
    { 367, 532, 17 },
    { 731, 549, 13 },
    { 1295, 0, 5 },
    { 1613, 0, 28 },
    { 221, 562, 17 },
    { 243, 579, 14 },
    { 268, 593, 18 },
    { 197, 611, 22 },
    { 255, 633, 9 },
    { 232, 642, 18 },
    { 186, 660, 12 },
    { 208, 672, 18 },
    { 177, 690, 10 }
};

void (*object_anim_control[51])(G_Object_Type *object_p, int i) = {
    CyclopsAnimControl, WolveriAnimControl, GambitAnimControl, StormAnimControl, BeastAnimControl, PhoenixAnimControl,
    ToadAnimControl, MystiquAnimControl, SabretoAnimControl, MagnetoAnimControl, NightCrAnimControl, RogueAnimControl,
    ForgeAnimControl, JuggernAnimControl, PsylockAnimControl, HavokAnimControl, LadyDeaAnimControl,
    BPsylocAnimControl, BishopAnimControl, DarkPhoAnimControl, SentinAAnimControl, SentinBAnimControl,
    BastionAnimControl, BlobAnimControl, PyroAnimControl, NULL, SharedAnimControl, SharedAnimControl,
    SharedAnimControl, SharedAnimControl, SharedAnimControl, SharedAnimControl, SharedAnimControl, SharedAnimControl,
    SharedAnimControl
};

void (*object_end_anim_control[51])(G_Object_Type *object_p, int i) = {
    CyclopsEndAnimControl, WolveriEndAnimControl, GambitEndAnimControl, StormEndAnimControl, BeastEndAnimControl,
    PhoenixEndAnimControl, ToadEndAnimControl, MystiquEndAnimControl, SabretoEndAnimControl, MagnetoEndAnimControl,
    NightCrEndAnimControl, RogueEndAnimControl, ForgeEndAnimControl, JuggernEndAnimControl, PsylockEndAnimControl,
    HavokEndAnimControl, LadyDeaEndAnimControl, BPsylocEndAnimControl, BishopEndAnimControl, DarkPhoEndAnimControl,
    SentinAEndAnimControl, SentinBEndAnimControl, BastionEndAnimControl, BlobEndAnimControl, PyroEndAnimControl, NULL,
    SharedEndAnimControl, SharedEndAnimControl, SharedEndAnimControl, SharedEndAnimControl, SharedEndAnimControl,
    SharedEndAnimControl, SharedEndAnimControl, SharedEndAnimControl, SharedEndAnimControl
};

/*
================
Init_moves_to_anims

Says for each fighter which animation belongs to a move. -1 means that the fighter hasn't got this move
================
*/
void Init_moves_to_anims()
{
    memset(moves_to_anims, 0, sizeof(moves_to_anims));

    // Walking and evading start from the animation for standing. Those for the directions are in nav_anim_lookup

    // cyclops
    moves_to_anims[0][INTRO_MOVE] = CYCLOPS_T00_NTRO_ANIM;
    moves_to_anims[0][IDLE_MOVE] = CYCLOPS_A00_STND_ANIM;
    moves_to_anims[0][WALK_MOVE] = moves_to_anims[0][IDLE_MOVE];
    moves_to_anims[0][EVADE_MOVE] = moves_to_anims[0][IDLE_MOVE];
    moves_to_anims[0][CROUCH_MOVE] = CYCLOPS_A10_CRCH_ANIM;
    moves_to_anims[0][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[0][JUMP_MOVE] = CYCLOPS_F00_JMPU_ANIM;
    moves_to_anims[0][JUMPF_MOVE] = CYCLOPS_F10_JMPF_ANIM;
    moves_to_anims[0][JUMPB_MOVE] = CYCLOPS_F20_JMPB_ANIM;
    moves_to_anims[0][LAND_MOVE] = CYCLOPS_F30_JMPL_ANIM;
    moves_to_anims[0][DROP_MOVE] = CYCLOPS_A00_STND_ANIM;
    moves_to_anims[0][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[0][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[0][RUN_MOVE] = CYCLOPS_A80_SRUN_ANIM;

    moves_to_anims[0][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[0][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[0][HIT_HIGHF_MOVE] = CYCLOPS_B00_SRCF_ANIM;
    moves_to_anims[0][HIT_HIGHB_MOVE] = CYCLOPS_B20_SRCF_ANIM;
    moves_to_anims[0][HIT_HIGHL_MOVE] = CYCLOPS_B50_SRCL_ANIM;
    moves_to_anims[0][HIT_HIGHR_MOVE] = CYCLOPS_B60_SRCL_ANIM;
    moves_to_anims[0][HIT_MIDF_MOVE] = CYCLOPS_B20_SRCF_ANIM;
    moves_to_anims[0][HIT_MIDB_MOVE] = CYCLOPS_B00_SRCF_ANIM;
    moves_to_anims[0][HIT_MIDL_MOVE] = CYCLOPS_B60_SRCL_ANIM;
    moves_to_anims[0][HIT_MIDR_MOVE] = CYCLOPS_B50_SRCL_ANIM;
    moves_to_anims[0][HIT_LOWF_MOVE] = CYCLOPS_B30_SRCF_ANIM;
    moves_to_anims[0][HIT_LOWB_MOVE] = CYCLOPS_B40_SRCB_ANIM;
    moves_to_anims[0][HIT_LOWL_MOVE] = CYCLOPS_B70_SRCL_ANIM;
    moves_to_anims[0][HIT_LOWR_MOVE] = CYCLOPS_B80_SRCR_ANIM;
    moves_to_anims[0][HIT_HIGH_HARDF_MOVE] = CYCLOPS_B10_SRCF_ANIM;
    moves_to_anims[0][HIT_HIGH_HARDB_MOVE] = CYCLOPS_B20_SRCF_ANIM;
    moves_to_anims[0][HIT_HIGH_HARDL_MOVE] = CYCLOPS_B50_SRCL_ANIM;
    moves_to_anims[0][HIT_HIGH_HARDR_MOVE] = CYCLOPS_B60_SRCL_ANIM;
    moves_to_anims[0][HIT_MID_HARDF_MOVE] = CYCLOPS_B20_SRCF_ANIM;
    moves_to_anims[0][HIT_MID_HARDB_MOVE] = CYCLOPS_B00_SRCF_ANIM;
    moves_to_anims[0][HIT_MID_HARDL_MOVE] = CYCLOPS_B60_SRCL_ANIM;
    moves_to_anims[0][HIT_MID_HARDR_MOVE] = CYCLOPS_B50_SRCL_ANIM;
    moves_to_anims[0][HIT_CROUCHF_MOVE] = CYCLOPS_C00_CRCF_ANIM;
    moves_to_anims[0][HIT_CROUCHB_MOVE] = CYCLOPS_C10_CRCF_ANIM;
    moves_to_anims[0][HIT_CROUCHL_MOVE] = CYCLOPS_C20_CRCL_ANIM;
    moves_to_anims[0][HIT_CROUCHR_MOVE] = CYCLOPS_C30_CRCL_ANIM;
    moves_to_anims[0][HIT_CROUCH_HARDF_MOVE] = CYCLOPS_C00_CRCF_ANIM;
    moves_to_anims[0][HIT_CROUCH_HARDB_MOVE] = CYCLOPS_C10_CRCF_ANIM;
    moves_to_anims[0][HIT_CROUCH_HARDL_MOVE] = CYCLOPS_C20_CRCL_ANIM;
    moves_to_anims[0][HIT_CROUCH_HARDR_MOVE] = CYCLOPS_C30_CRCL_ANIM;
    moves_to_anims[0][HIT_CROUCH_LOWF_MOVE] = CYCLOPS_C10_CRCF_ANIM;
    moves_to_anims[0][HIT_CROUCH_LOWB_MOVE] = CYCLOPS_C00_CRCF_ANIM;
    moves_to_anims[0][HIT_CROUCH_LOWL_MOVE] = CYCLOPS_C30_CRCL_ANIM;
    moves_to_anims[0][HIT_CROUCH_LOWR_MOVE] = CYCLOPS_C20_CRCL_ANIM;
    moves_to_anims[0][BLOCK_MOVE] = CYCLOPS_A00_STND_ANIM;
    moves_to_anims[0][BLOCK_LOW_MOVE] = CYCLOPS_A00_STND_ANIM;
    moves_to_anims[0][BLOCK_STAND_HIGHF_MOVE] = CYCLOPS_D00_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_HIGHB_MOVE] = CYCLOPS_D00_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_HIGHL_MOVE] = CYCLOPS_D00_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_HIGHR_MOVE] = CYCLOPS_D00_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_MIDF_MOVE] = CYCLOPS_D10_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_MIDB_MOVE] = CYCLOPS_D10_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_MIDL_MOVE] = CYCLOPS_D10_SBLK_ANIM;
    moves_to_anims[0][BLOCK_STAND_MIDR_MOVE] = CYCLOPS_D10_SBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_MIDF_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_MIDB_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_MIDL_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_MIDR_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_LOWF_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_LOWB_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_LOWL_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_CROUCH_LOWR_MOVE] = CYCLOPS_E00_CBLK_ANIM;
    moves_to_anims[0][BLOCK_JUMPF_MOVE] = CYCLOPS_D20_ABLK_ANIM;
    moves_to_anims[0][BLOCK_JUMPB_MOVE] = CYCLOPS_D20_ABLK_ANIM;
    moves_to_anims[0][BLOCK_JUMPL_MOVE] = CYCLOPS_D20_ABLK_ANIM;
    moves_to_anims[0][BLOCK_JUMPR_MOVE] = CYCLOPS_D20_ABLK_ANIM;
    moves_to_anims[0][BLOCK_PRE_HIGH_MOVE] = CYCLOPS_A00_STND_ANIM;
    moves_to_anims[0][BLOCK_PRE_LOW_MOVE] = CYCLOPS_A00_STND_ANIM;
    moves_to_anims[0][TAUNT_MOVE] = CYCLOPS_Q00_TANT_ANIM;
    moves_to_anims[0][THROW_MISS_MOVE] = CYCLOPS_R00_THRW_ANIM;
    moves_to_anims[0][AIR_THROW_MISS_MOVE] = CYCLOPS_R01_ATHW_ANIM;

    moves_to_anims[0][SWAP_MOVE] = CYCLOPS_A00_STND_ANIM;

    moves_to_anims[0][SMI_MOVE] = CYCLOPS_M10_SUPR_ANIM;
    moves_to_anims[0][VICTORY_MOVE] = CYCLOPS_Q10_TANT_ANIM;
    moves_to_anims[0][RISING_ATTACK_TRIANGLE] = CYCLOPS_J10_GRND_ANIM;
    moves_to_anims[0][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[0][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[0][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[0][COUNTER1A_MOVE] = CYCLOPS_P01_CNTR_ANIM;
    moves_to_anims[0][COUNTER1B_MOVE] = CYCLOPS_P11_ACNT_ANIM;
    moves_to_anims[0][COUNTER1C_MOVE] = CYCLOPS_P02_CNTR_ANIM;
    moves_to_anims[0][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[0][COUNTER3_MOVE] = SHARED_SL00_CNT_ANIM;

    // wolverine
    moves_to_anims[1][INTRO_MOVE] = WOLVERI_T00_NTRO_ANIM;
    moves_to_anims[1][IDLE_MOVE] = WOLVERI_A00_STND_ANIM;
    moves_to_anims[1][WALK_MOVE] = moves_to_anims[1][IDLE_MOVE];
    moves_to_anims[1][EVADE_MOVE] = moves_to_anims[1][IDLE_MOVE];
    moves_to_anims[1][CROUCH_MOVE] = WOLVERI_A10_CRCH_ANIM;
    moves_to_anims[1][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[1][JUMP_MOVE] = WOLVERI_F00_JMPU_ANIM;
    moves_to_anims[1][JUMPF_MOVE] = WOLVERI_F10_JMPF_ANIM;
    moves_to_anims[1][JUMPB_MOVE] = WOLVERI_F20_JMPB_ANIM;
    moves_to_anims[1][LAND_MOVE] = WOLVERI_F30_JMPL_ANIM;
    moves_to_anims[1][DROP_MOVE] = WOLVERI_A00_STND_ANIM;
    moves_to_anims[1][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[1][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[1][RUN_MOVE] = WOLVERI_A80_SRUN_ANIM;

    moves_to_anims[1][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[1][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[1][HIT_HIGHF_MOVE] = WOLVERI_B00_SRCF_ANIM;
    moves_to_anims[1][HIT_HIGHB_MOVE] = WOLVERI_B20_SRCF_ANIM;
    moves_to_anims[1][HIT_HIGHL_MOVE] = WOLVERI_B50_SRCL_ANIM;
    moves_to_anims[1][HIT_HIGHR_MOVE] = WOLVERI_B60_SRCL_ANIM;
    moves_to_anims[1][HIT_MIDF_MOVE] = WOLVERI_B20_SRCF_ANIM;
    moves_to_anims[1][HIT_MIDB_MOVE] = WOLVERI_B00_SRCF_ANIM;
    moves_to_anims[1][HIT_MIDL_MOVE] = WOLVERI_B60_SRCL_ANIM;
    moves_to_anims[1][HIT_MIDR_MOVE] = WOLVERI_B50_SRCL_ANIM;
    moves_to_anims[1][HIT_LOWF_MOVE] = WOLVERI_B30_SRCF_ANIM;
    moves_to_anims[1][HIT_LOWB_MOVE] = WOLVERI_B40_SRCB_ANIM;
    moves_to_anims[1][HIT_LOWL_MOVE] = WOLVERI_B70_SRCL_ANIM;
    moves_to_anims[1][HIT_LOWR_MOVE] = WOLVERI_B80_SRCR_ANIM;
    moves_to_anims[1][HIT_HIGH_HARDF_MOVE] = WOLVERI_B10_SRCF_ANIM;
    moves_to_anims[1][HIT_HIGH_HARDB_MOVE] = WOLVERI_B20_SRCF_ANIM;
    moves_to_anims[1][HIT_HIGH_HARDL_MOVE] = WOLVERI_B50_SRCL_ANIM;
    moves_to_anims[1][HIT_HIGH_HARDR_MOVE] = WOLVERI_B60_SRCL_ANIM;
    moves_to_anims[1][HIT_MID_HARDF_MOVE] = WOLVERI_B20_SRCF_ANIM;
    moves_to_anims[1][HIT_MID_HARDB_MOVE] = WOLVERI_B00_SRCF_ANIM;
    moves_to_anims[1][HIT_MID_HARDL_MOVE] = WOLVERI_B60_SRCL_ANIM;
    moves_to_anims[1][HIT_MID_HARDR_MOVE] = WOLVERI_B50_SRCL_ANIM;
    moves_to_anims[1][HIT_CROUCHF_MOVE] = WOLVERI_C00_CRCF_ANIM;
    moves_to_anims[1][HIT_CROUCHB_MOVE] = WOLVERI_C10_CRCF_ANIM;
    moves_to_anims[1][HIT_CROUCHL_MOVE] = WOLVERI_C20_CRCL_ANIM;
    moves_to_anims[1][HIT_CROUCHR_MOVE] = WOLVERI_C30_CRCL_ANIM;
    moves_to_anims[1][HIT_CROUCH_HARDF_MOVE] = WOLVERI_C00_CRCF_ANIM;
    moves_to_anims[1][HIT_CROUCH_HARDB_MOVE] = WOLVERI_C10_CRCF_ANIM;
    moves_to_anims[1][HIT_CROUCH_HARDL_MOVE] = WOLVERI_C20_CRCL_ANIM;
    moves_to_anims[1][HIT_CROUCH_HARDR_MOVE] = WOLVERI_C30_CRCL_ANIM;
    moves_to_anims[1][HIT_CROUCH_LOWF_MOVE] = WOLVERI_C10_CRCF_ANIM;
    moves_to_anims[1][HIT_CROUCH_LOWB_MOVE] = WOLVERI_C00_CRCF_ANIM;
    moves_to_anims[1][HIT_CROUCH_LOWL_MOVE] = WOLVERI_C30_CRCL_ANIM;
    moves_to_anims[1][HIT_CROUCH_LOWR_MOVE] = WOLVERI_C20_CRCL_ANIM;
    moves_to_anims[1][BLOCK_MOVE] = WOLVERI_A00_STND_ANIM;
    moves_to_anims[1][BLOCK_LOW_MOVE] = WOLVERI_A00_STND_ANIM;
    moves_to_anims[1][BLOCK_STAND_HIGHF_MOVE] = WOLVERI_D00_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_HIGHB_MOVE] = WOLVERI_D00_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_HIGHL_MOVE] = WOLVERI_D00_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_HIGHR_MOVE] = WOLVERI_D00_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_MIDF_MOVE] = WOLVERI_D10_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_MIDB_MOVE] = WOLVERI_D10_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_MIDL_MOVE] = WOLVERI_D10_SBLK_ANIM;
    moves_to_anims[1][BLOCK_STAND_MIDR_MOVE] = WOLVERI_D10_SBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_MIDF_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_MIDB_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_MIDL_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_MIDR_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_LOWF_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_LOWB_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_LOWL_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_CROUCH_LOWR_MOVE] = WOLVERI_E00_CBLK_ANIM;
    moves_to_anims[1][BLOCK_JUMPF_MOVE] = WOLVERI_D20_ABLK_ANIM;
    moves_to_anims[1][BLOCK_JUMPB_MOVE] = WOLVERI_D20_ABLK_ANIM;
    moves_to_anims[1][BLOCK_JUMPL_MOVE] = WOLVERI_D20_ABLK_ANIM;
    moves_to_anims[1][BLOCK_JUMPR_MOVE] = WOLVERI_D20_ABLK_ANIM;
    moves_to_anims[1][BLOCK_PRE_HIGH_MOVE] = WOLVERI_A00_STND_ANIM;
    moves_to_anims[1][BLOCK_PRE_LOW_MOVE] = WOLVERI_A00_STND_ANIM;
    moves_to_anims[1][TAUNT_MOVE] = WOLVERI_Q00_TANT_ANIM;
    moves_to_anims[1][THROW_MISS_MOVE] = WOLVERI_R00_THRW_ANIM;
    moves_to_anims[1][AIR_THROW_MISS_MOVE] = WOLVERI_R01_THRW_ANIM;

    moves_to_anims[1][SWAP_MOVE] = WOLVERI_A00_STND_ANIM;

    moves_to_anims[1][SMI_MOVE] = WOLVERI_M10_SUPR_ANIM;
    moves_to_anims[1][VICTORY_MOVE] = WOLVERI_Q10_TANT_ANIM;
    moves_to_anims[1][RISING_ATTACK_TRIANGLE] = WOLVERI_J00_GRND_ANIM;
    moves_to_anims[1][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[1][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[1][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[1][COUNTER1A_MOVE] = WOLVERI_P01_CNTR_ANIM;
    moves_to_anims[1][COUNTER1B_MOVE] = WOLVERI_P11_ACNT_ANIM;
    moves_to_anims[1][COUNTER1C_MOVE] = WOLVERI_P02_CNTR_ANIM;
    moves_to_anims[1][COUNTER2_MOVE] = SHARED_SL20_CNT_ANIM;
    moves_to_anims[1][COUNTER3_MOVE] = SHARED_SL40_CNT_ANIM;

    // gambit
    moves_to_anims[2][INTRO_MOVE] = GAMBIT_T00_NTRO_ANIM;
    moves_to_anims[2][IDLE_MOVE] = GAMBIT_A00_STND_ANIM;
    moves_to_anims[2][WALK_MOVE] = moves_to_anims[2][IDLE_MOVE];
    moves_to_anims[2][EVADE_MOVE] = moves_to_anims[2][IDLE_MOVE];
    moves_to_anims[2][CROUCH_MOVE] = GAMBIT_A10_CRCH_ANIM;
    moves_to_anims[2][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[2][JUMP_MOVE] = GAMBIT_F00_JMPU_ANIM;
    moves_to_anims[2][JUMPF_MOVE] = GAMBIT_F10_JMPF_ANIM;
    moves_to_anims[2][JUMPB_MOVE] = GAMBIT_F20_JMPB_ANIM;
    moves_to_anims[2][LAND_MOVE] = GAMBIT_F30_JMPL_ANIM;
    moves_to_anims[2][DROP_MOVE] = GAMBIT_A00_STND_ANIM;
    moves_to_anims[2][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[2][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[2][RUN_MOVE] = GAMBIT_A80_SRUN_ANIM;

    moves_to_anims[2][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[2][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[2][HIT_HIGHF_MOVE] = GAMBIT_B00_SRCF_ANIM;
    moves_to_anims[2][HIT_HIGHB_MOVE] = GAMBIT_B20_SRCF_ANIM;
    moves_to_anims[2][HIT_HIGHL_MOVE] = GAMBIT_B50_SRCL_ANIM;
    moves_to_anims[2][HIT_HIGHR_MOVE] = GAMBIT_B60_SRCL_ANIM;
    moves_to_anims[2][HIT_MIDF_MOVE] = GAMBIT_B20_SRCF_ANIM;
    moves_to_anims[2][HIT_MIDB_MOVE] = GAMBIT_B00_SRCF_ANIM;
    moves_to_anims[2][HIT_MIDL_MOVE] = GAMBIT_B60_SRCL_ANIM;
    moves_to_anims[2][HIT_MIDR_MOVE] = GAMBIT_B50_SRCL_ANIM;
    moves_to_anims[2][HIT_LOWF_MOVE] = GAMBIT_B30_SRCF_ANIM;
    moves_to_anims[2][HIT_LOWB_MOVE] = GAMBIT_B40_SRCB_ANIM;
    moves_to_anims[2][HIT_LOWL_MOVE] = GAMBIT_B70_SRCL_ANIM;
    moves_to_anims[2][HIT_LOWR_MOVE] = GAMBIT_B80_SRCR_ANIM;
    moves_to_anims[2][HIT_HIGH_HARDF_MOVE] = GAMBIT_B10_SRCF_ANIM;
    moves_to_anims[2][HIT_HIGH_HARDB_MOVE] = GAMBIT_B20_SRCF_ANIM;
    moves_to_anims[2][HIT_HIGH_HARDL_MOVE] = GAMBIT_B50_SRCL_ANIM;
    moves_to_anims[2][HIT_HIGH_HARDR_MOVE] = GAMBIT_B60_SRCL_ANIM;
    moves_to_anims[2][HIT_MID_HARDF_MOVE] = GAMBIT_B20_SRCF_ANIM;
    moves_to_anims[2][HIT_MID_HARDB_MOVE] = GAMBIT_B00_SRCF_ANIM;
    moves_to_anims[2][HIT_MID_HARDL_MOVE] = GAMBIT_B60_SRCL_ANIM;
    moves_to_anims[2][HIT_MID_HARDR_MOVE] = GAMBIT_B50_SRCL_ANIM;
    moves_to_anims[2][HIT_CROUCHF_MOVE] = GAMBIT_C00_CRCF_ANIM;
    moves_to_anims[2][HIT_CROUCHB_MOVE] = GAMBIT_C10_CRCF_ANIM;
    moves_to_anims[2][HIT_CROUCHL_MOVE] = GAMBIT_C20_CRCL_ANIM;
    moves_to_anims[2][HIT_CROUCHR_MOVE] = GAMBIT_C30_CRCL_ANIM;
    moves_to_anims[2][HIT_CROUCH_HARDF_MOVE] = GAMBIT_C00_CRCF_ANIM;
    moves_to_anims[2][HIT_CROUCH_HARDB_MOVE] = GAMBIT_C10_CRCF_ANIM;
    moves_to_anims[2][HIT_CROUCH_HARDL_MOVE] = GAMBIT_C20_CRCL_ANIM;
    moves_to_anims[2][HIT_CROUCH_HARDR_MOVE] = GAMBIT_C30_CRCL_ANIM;
    moves_to_anims[2][HIT_CROUCH_LOWF_MOVE] = GAMBIT_C10_CRCF_ANIM;
    moves_to_anims[2][HIT_CROUCH_LOWB_MOVE] = GAMBIT_C00_CRCF_ANIM;
    moves_to_anims[2][HIT_CROUCH_LOWL_MOVE] = GAMBIT_C30_CRCL_ANIM;
    moves_to_anims[2][HIT_CROUCH_LOWR_MOVE] = GAMBIT_C20_CRCL_ANIM;

    moves_to_anims[2][BLOCK_STAND_HIGHF_MOVE] = GAMBIT_D00_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_HIGHB_MOVE] = GAMBIT_D00_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_HIGHL_MOVE] = GAMBIT_D00_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_HIGHR_MOVE] = GAMBIT_D00_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_MIDF_MOVE] = GAMBIT_D10_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_MIDB_MOVE] = GAMBIT_D10_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_MIDL_MOVE] = GAMBIT_D10_SBLK_ANIM;
    moves_to_anims[2][BLOCK_STAND_MIDR_MOVE] = GAMBIT_D10_SBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_MIDF_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_MIDB_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_MIDL_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_MIDR_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_LOWF_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_LOWB_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_LOWL_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_CROUCH_LOWR_MOVE] = GAMBIT_E00_CBLK_ANIM;
    moves_to_anims[2][BLOCK_JUMPF_MOVE] = GAMBIT_D20_ABLK_ANIM;
    moves_to_anims[2][BLOCK_JUMPB_MOVE] = GAMBIT_D20_ABLK_ANIM;
    moves_to_anims[2][BLOCK_JUMPL_MOVE] = GAMBIT_D20_ABLK_ANIM;
    moves_to_anims[2][BLOCK_JUMPR_MOVE] = GAMBIT_D20_ABLK_ANIM;

    moves_to_anims[2][THROW_MISS_MOVE] = GAMBIT_R00_THRW_ANIM;
    moves_to_anims[2][AIR_THROW_MISS_MOVE] = GAMBIT_R10_THRW_ANIM;

    moves_to_anims[2][SWAP_MOVE] = GAMBIT_A00_STND_ANIM;

    moves_to_anims[2][VICTORY_MOVE] = GAMBIT_Q10_TANT_ANIM;
    moves_to_anims[2][RISING_ATTACK_TRIANGLE] = GAMBIT_J00_GRND_ANIM;
    moves_to_anims[2][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[2][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[2][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[2][COUNTER1A_MOVE] = GAMBIT_P01_CNTR_ANIM;
    moves_to_anims[2][COUNTER1B_MOVE] = GAMBIT_P11_ACNT_ANIM;
    moves_to_anims[2][COUNTER1C_MOVE] = GAMBIT_P02_CNTR_ANIM;
    moves_to_anims[2][COUNTER2_MOVE] = SHARED_SL20_CNT_ANIM;
    moves_to_anims[2][COUNTER3_MOVE] = SHARED_SL00_CNT_ANIM;

    // storm
    moves_to_anims[3][INTRO_MOVE] = STORM_T00_NTRO_ANIM;
    moves_to_anims[3][IDLE_MOVE] = STORM_A00_STND_ANIM;
    moves_to_anims[3][WALK_MOVE] = moves_to_anims[3][IDLE_MOVE];
    moves_to_anims[3][EVADE_MOVE] = moves_to_anims[3][IDLE_MOVE];
    moves_to_anims[3][CROUCH_MOVE] = STORM_A10_CRCH_ANIM;
    moves_to_anims[3][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[3][JUMP_MOVE] = STORM_F00_JMPU_ANIM;
    moves_to_anims[3][JUMPF_MOVE] = STORM_F10_JMPF_ANIM;
    moves_to_anims[3][JUMPB_MOVE] = STORM_F20_JMPB_ANIM;
    moves_to_anims[3][LAND_MOVE] = STORM_F30_JMPL_ANIM;
    moves_to_anims[3][DROP_MOVE] = STORM_A00_STND_ANIM;
    moves_to_anims[3][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[3][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[3][RUN_MOVE] = STORM_A80_SRUN_ANIM;

    moves_to_anims[3][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[3][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[3][HIT_HIGHF_MOVE] = STORM_B00_SRCF_ANIM;
    moves_to_anims[3][HIT_HIGHB_MOVE] = STORM_B20_SRCF_ANIM;
    moves_to_anims[3][HIT_HIGHL_MOVE] = STORM_B50_SRCL_ANIM;
    moves_to_anims[3][HIT_HIGHR_MOVE] = STORM_B60_SRCL_ANIM;
    moves_to_anims[3][HIT_MIDF_MOVE] = STORM_B20_SRCF_ANIM;
    moves_to_anims[3][HIT_MIDB_MOVE] = STORM_B00_SRCF_ANIM;
    moves_to_anims[3][HIT_MIDL_MOVE] = STORM_B60_SRCL_ANIM;
    moves_to_anims[3][HIT_MIDR_MOVE] = STORM_B50_SRCL_ANIM;
    moves_to_anims[3][HIT_LOWF_MOVE] = STORM_B30_SRCF_ANIM;
    moves_to_anims[3][HIT_LOWB_MOVE] = STORM_B40_SRCB_ANIM;
    moves_to_anims[3][HIT_LOWL_MOVE] = STORM_B70_SRCL_ANIM;
    moves_to_anims[3][HIT_LOWR_MOVE] = STORM_B80_SRCR_ANIM;
    moves_to_anims[3][HIT_HIGH_HARDF_MOVE] = STORM_B10_SRCF_ANIM;
    moves_to_anims[3][HIT_HIGH_HARDB_MOVE] = STORM_B20_SRCF_ANIM;
    moves_to_anims[3][HIT_HIGH_HARDL_MOVE] = STORM_B50_SRCL_ANIM;
    moves_to_anims[3][HIT_HIGH_HARDR_MOVE] = STORM_B60_SRCL_ANIM;
    moves_to_anims[3][HIT_MID_HARDF_MOVE] = STORM_B20_SRCF_ANIM;
    moves_to_anims[3][HIT_MID_HARDB_MOVE] = STORM_B00_SRCF_ANIM;
    moves_to_anims[3][HIT_MID_HARDL_MOVE] = STORM_B60_SRCL_ANIM;
    moves_to_anims[3][HIT_MID_HARDR_MOVE] = STORM_B50_SRCL_ANIM;
    moves_to_anims[3][HIT_CROUCHF_MOVE] = STORM_C00_CRCF_ANIM;
    moves_to_anims[3][HIT_CROUCHB_MOVE] = STORM_C10_CRCF_ANIM;
    moves_to_anims[3][HIT_CROUCHL_MOVE] = STORM_C20_CRCL_ANIM;
    moves_to_anims[3][HIT_CROUCHR_MOVE] = STORM_C30_CRCL_ANIM;
    moves_to_anims[3][HIT_CROUCH_HARDF_MOVE] = STORM_C00_CRCF_ANIM;
    moves_to_anims[3][HIT_CROUCH_HARDB_MOVE] = STORM_C10_CRCF_ANIM;
    moves_to_anims[3][HIT_CROUCH_HARDL_MOVE] = STORM_C20_CRCL_ANIM;
    moves_to_anims[3][HIT_CROUCH_HARDR_MOVE] = STORM_C30_CRCL_ANIM;
    moves_to_anims[3][HIT_CROUCH_LOWF_MOVE] = STORM_C10_CRCF_ANIM;
    moves_to_anims[3][HIT_CROUCH_LOWB_MOVE] = STORM_C00_CRCF_ANIM;
    moves_to_anims[3][HIT_CROUCH_LOWL_MOVE] = STORM_C30_CRCL_ANIM;
    moves_to_anims[3][HIT_CROUCH_LOWR_MOVE] = STORM_C20_CRCL_ANIM;

    moves_to_anims[3][BLOCK_STAND_HIGHF_MOVE] = STORM_D00_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_HIGHB_MOVE] = STORM_D00_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_HIGHL_MOVE] = STORM_D00_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_HIGHR_MOVE] = STORM_D00_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_MIDF_MOVE] = STORM_D10_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_MIDB_MOVE] = STORM_D10_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_MIDL_MOVE] = STORM_D10_SBLK_ANIM;
    moves_to_anims[3][BLOCK_STAND_MIDR_MOVE] = STORM_D10_SBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_MIDF_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_MIDB_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_MIDL_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_MIDR_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_LOWF_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_LOWB_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_LOWL_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_CROUCH_LOWR_MOVE] = STORM_E00_CBLK_ANIM;
    moves_to_anims[3][BLOCK_JUMPF_MOVE] = STORM_D20_ABLK_ANIM;
    moves_to_anims[3][BLOCK_JUMPB_MOVE] = STORM_D20_ABLK_ANIM;
    moves_to_anims[3][BLOCK_JUMPL_MOVE] = STORM_D20_ABLK_ANIM;
    moves_to_anims[3][BLOCK_JUMPR_MOVE] = STORM_D20_ABLK_ANIM;

    moves_to_anims[3][THROW_MISS_MOVE] = STORM_R00_THRW_ANIM;
    moves_to_anims[3][AIR_THROW_MISS_MOVE] = STORM_R10_THRW_ANIM;

    moves_to_anims[3][SWAP_MOVE] = STORM_A00_STND_ANIM;

    moves_to_anims[3][VICTORY_MOVE] = STORM_Q10_TANT_ANIM;
    moves_to_anims[3][RISING_ATTACK_TRIANGLE] = STORM_J00_GRND_ANIM;
    moves_to_anims[3][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[3][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[3][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[3][COUNTER1A_MOVE] = STORM_P01_CNTR_ANIM;
    moves_to_anims[3][COUNTER1B_MOVE] = STORM_P11_ACNT_ANIM;
    moves_to_anims[3][COUNTER1C_MOVE] = STORM_P02_CNTR_ANIM;
    moves_to_anims[3][COUNTER2_MOVE] = 700;    // an animation of her own; it has no name
    moves_to_anims[3][COUNTER3_MOVE] = SHARED_SL60_CNT_ANIM;

    // beast
    moves_to_anims[4][INTRO_MOVE] = BEAST_T00_NTRO_ANIM;
    moves_to_anims[4][IDLE_MOVE] = BEAST_A00_STND_ANIM;
    moves_to_anims[4][WALK_MOVE] = moves_to_anims[4][IDLE_MOVE];
    moves_to_anims[4][EVADE_MOVE] = moves_to_anims[4][IDLE_MOVE];
    moves_to_anims[4][CROUCH_MOVE] = BEAST_A10_CRCH_ANIM;
    moves_to_anims[4][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[4][JUMP_MOVE] = BEAST_F00_JMPU_ANIM;
    moves_to_anims[4][JUMPF_MOVE] = BEAST_F10_JMPF_ANIM;
    moves_to_anims[4][JUMPB_MOVE] = BEAST_F20_JMPB_ANIM;
    moves_to_anims[4][LAND_MOVE] = BEAST_F30_JMPL_ANIM;
    moves_to_anims[4][DROP_MOVE] = BEAST_A00_STND_ANIM;
    moves_to_anims[4][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[4][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[4][RUN_MOVE] = BEAST_A80_SRUN_ANIM;

    moves_to_anims[4][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[4][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[4][HIT_HIGHF_MOVE] = BEAST_B00_SRCF_ANIM;
    moves_to_anims[4][HIT_HIGHB_MOVE] = BEAST_B20_SRCF_ANIM;
    moves_to_anims[4][HIT_HIGHL_MOVE] = BEAST_B50_SRCL_ANIM;
    moves_to_anims[4][HIT_HIGHR_MOVE] = BEAST_B60_SRCL_ANIM;
    moves_to_anims[4][HIT_MIDF_MOVE] = BEAST_B20_SRCF_ANIM;
    moves_to_anims[4][HIT_MIDB_MOVE] = BEAST_B00_SRCF_ANIM;
    moves_to_anims[4][HIT_MIDL_MOVE] = BEAST_B60_SRCL_ANIM;
    moves_to_anims[4][HIT_MIDR_MOVE] = BEAST_B50_SRCL_ANIM;
    moves_to_anims[4][HIT_LOWF_MOVE] = BEAST_B30_SRCF_ANIM;
    moves_to_anims[4][HIT_LOWB_MOVE] = BEAST_B40_SRCB_ANIM;
    moves_to_anims[4][HIT_LOWL_MOVE] = BEAST_B70_SRCL_ANIM;
    moves_to_anims[4][HIT_LOWR_MOVE] = BEAST_B80_SRCR_ANIM;
    moves_to_anims[4][HIT_HIGH_HARDF_MOVE] = BEAST_B10_SRCF_ANIM;
    moves_to_anims[4][HIT_HIGH_HARDB_MOVE] = BEAST_B20_SRCF_ANIM;
    moves_to_anims[4][HIT_HIGH_HARDL_MOVE] = BEAST_B50_SRCL_ANIM;
    moves_to_anims[4][HIT_HIGH_HARDR_MOVE] = BEAST_B60_SRCL_ANIM;
    moves_to_anims[4][HIT_MID_HARDF_MOVE] = BEAST_B20_SRCF_ANIM;
    moves_to_anims[4][HIT_MID_HARDB_MOVE] = BEAST_B00_SRCF_ANIM;
    moves_to_anims[4][HIT_MID_HARDL_MOVE] = BEAST_B60_SRCL_ANIM;
    moves_to_anims[4][HIT_MID_HARDR_MOVE] = BEAST_B50_SRCL_ANIM;
    moves_to_anims[4][HIT_CROUCHF_MOVE] = BEAST_C00_CRCF_ANIM;
    moves_to_anims[4][HIT_CROUCHB_MOVE] = BEAST_C10_CRCF_ANIM;
    moves_to_anims[4][HIT_CROUCHL_MOVE] = BEAST_C20_CRCL_ANIM;
    moves_to_anims[4][HIT_CROUCHR_MOVE] = BEAST_C30_CRCL_ANIM;
    moves_to_anims[4][HIT_CROUCH_HARDF_MOVE] = BEAST_C00_CRCF_ANIM;
    moves_to_anims[4][HIT_CROUCH_HARDB_MOVE] = BEAST_C10_CRCF_ANIM;
    moves_to_anims[4][HIT_CROUCH_HARDL_MOVE] = BEAST_C20_CRCL_ANIM;
    moves_to_anims[4][HIT_CROUCH_HARDR_MOVE] = BEAST_C30_CRCL_ANIM;
    moves_to_anims[4][HIT_CROUCH_LOWF_MOVE] = BEAST_C10_CRCF_ANIM;
    moves_to_anims[4][HIT_CROUCH_LOWB_MOVE] = BEAST_C00_CRCF_ANIM;
    moves_to_anims[4][HIT_CROUCH_LOWL_MOVE] = BEAST_C30_CRCL_ANIM;
    moves_to_anims[4][HIT_CROUCH_LOWR_MOVE] = BEAST_C20_CRCL_ANIM;
    moves_to_anims[4][BLOCK_MOVE] = BEAST_A00_STND_ANIM;
    moves_to_anims[4][BLOCK_LOW_MOVE] = BEAST_A00_STND_ANIM;
    moves_to_anims[4][BLOCK_STAND_HIGHF_MOVE] = BEAST_D00_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_HIGHB_MOVE] = BEAST_D00_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_HIGHL_MOVE] = BEAST_D00_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_HIGHR_MOVE] = BEAST_D00_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_MIDF_MOVE] = BEAST_D10_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_MIDB_MOVE] = BEAST_D10_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_MIDL_MOVE] = BEAST_D10_SBLK_ANIM;
    moves_to_anims[4][BLOCK_STAND_MIDR_MOVE] = BEAST_D10_SBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_MIDF_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_MIDB_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_MIDL_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_MIDR_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_LOWF_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_LOWB_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_LOWL_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_CROUCH_LOWR_MOVE] = BEAST_E00_CBLK_ANIM;
    moves_to_anims[4][BLOCK_JUMPF_MOVE] = BEAST_D20_ABLK_ANIM;
    moves_to_anims[4][BLOCK_JUMPB_MOVE] = BEAST_D20_ABLK_ANIM;
    moves_to_anims[4][BLOCK_JUMPL_MOVE] = BEAST_D20_ABLK_ANIM;
    moves_to_anims[4][BLOCK_JUMPR_MOVE] = BEAST_D20_ABLK_ANIM;
    moves_to_anims[4][BLOCK_PRE_HIGH_MOVE] = BEAST_A00_STND_ANIM;
    moves_to_anims[4][BLOCK_PRE_LOW_MOVE] = BEAST_A00_STND_ANIM;
    moves_to_anims[4][TAUNT_MOVE] = BEAST_Q00_TANT_ANIM;
    moves_to_anims[4][THROW_MISS_MOVE] = BEAST_R00_THRW_ANIM;
    moves_to_anims[4][AIR_THROW_MISS_MOVE] = BEAST_R01_ATHW_ANIM;

    moves_to_anims[4][SWAP_MOVE] = BEAST_A00_STND_ANIM;

    moves_to_anims[4][SMI_MOVE] = BEAST_M10_SUPR_ANIM;
    moves_to_anims[4][VICTORY_MOVE] = BEAST_Q10_TANT_ANIM;
    moves_to_anims[4][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[4][RISING_ATTACK_TRIANGLE] = BEAST_J10_GRND_ANIM;
    moves_to_anims[4][RISING_ATTACK_CIRCLE] = BEAST_J00_GRND_ANIM;
    moves_to_anims[4][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[4][COUNTER1A_MOVE] = BEAST_P01_CNTR_ANIM;
    moves_to_anims[4][COUNTER1B_MOVE] = BEAST_P11_ACNT_ANIM;
    moves_to_anims[4][COUNTER1C_MOVE] = BEAST_P02_CNTR_ANIM;
    moves_to_anims[4][COUNTER2_MOVE] = SHARED_SLD0_CNT_ANIM;
    moves_to_anims[4][COUNTER3_MOVE] = SHARED_SL50_CNT_ANIM;

    // phoenix
    moves_to_anims[5][INTRO_MOVE] = PHOENIX_T00_NTRO_ANIM;
    moves_to_anims[5][IDLE_MOVE] = PHOENIX_A00_STND_ANIM;
    moves_to_anims[5][WALK_MOVE] = moves_to_anims[5][IDLE_MOVE];
    moves_to_anims[5][EVADE_MOVE] = moves_to_anims[5][IDLE_MOVE];
    moves_to_anims[5][CROUCH_MOVE] = PHOENIX_A10_CRCH_ANIM;
    moves_to_anims[5][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[5][JUMP_MOVE] = PHOENIX_F00_JMPU_ANIM;
    moves_to_anims[5][JUMPF_MOVE] = PHOENIX_F10_JMPF_ANIM;
    moves_to_anims[5][JUMPB_MOVE] = PHOENIX_F20_JMPB_ANIM;
    moves_to_anims[5][LAND_MOVE] = PHOENIX_F30_JMPL_ANIM;
    moves_to_anims[5][DROP_MOVE] = PHOENIX_A00_STND_ANIM;
    moves_to_anims[5][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[5][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[5][RUN_MOVE] = PHOENIX_A80_SRUN_ANIM;

    moves_to_anims[5][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[5][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[5][HIT_HIGHF_MOVE] = PHOENIX_B00_SRCF_ANIM;
    moves_to_anims[5][HIT_HIGHB_MOVE] = PHOENIX_B20_SRCF_ANIM;
    moves_to_anims[5][HIT_HIGHL_MOVE] = PHOENIX_B50_SRCL_ANIM;
    moves_to_anims[5][HIT_HIGHR_MOVE] = PHOENIX_B60_SRCL_ANIM;
    moves_to_anims[5][HIT_MIDF_MOVE] = PHOENIX_B20_SRCF_ANIM;
    moves_to_anims[5][HIT_MIDB_MOVE] = PHOENIX_B00_SRCF_ANIM;
    moves_to_anims[5][HIT_MIDL_MOVE] = PHOENIX_B60_SRCL_ANIM;
    moves_to_anims[5][HIT_MIDR_MOVE] = PHOENIX_B50_SRCL_ANIM;
    moves_to_anims[5][HIT_LOWF_MOVE] = PHOENIX_B30_SRCF_ANIM;
    moves_to_anims[5][HIT_LOWB_MOVE] = PHOENIX_B40_SRCB_ANIM;
    moves_to_anims[5][HIT_LOWL_MOVE] = PHOENIX_B70_SRCL_ANIM;
    moves_to_anims[5][HIT_LOWR_MOVE] = PHOENIX_B80_SRCR_ANIM;
    moves_to_anims[5][HIT_HIGH_HARDF_MOVE] = PHOENIX_B10_SRCF_ANIM;
    moves_to_anims[5][HIT_HIGH_HARDB_MOVE] = PHOENIX_B20_SRCF_ANIM;
    moves_to_anims[5][HIT_HIGH_HARDL_MOVE] = PHOENIX_B50_SRCL_ANIM;
    moves_to_anims[5][HIT_HIGH_HARDR_MOVE] = PHOENIX_B60_SRCL_ANIM;
    moves_to_anims[5][HIT_MID_HARDF_MOVE] = PHOENIX_B20_SRCF_ANIM;
    moves_to_anims[5][HIT_MID_HARDB_MOVE] = PHOENIX_B00_SRCF_ANIM;
    moves_to_anims[5][HIT_MID_HARDL_MOVE] = PHOENIX_B60_SRCL_ANIM;
    moves_to_anims[5][HIT_MID_HARDR_MOVE] = PHOENIX_B50_SRCL_ANIM;
    moves_to_anims[5][HIT_CROUCHF_MOVE] = PHOENIX_C00_CRCF_ANIM;
    moves_to_anims[5][HIT_CROUCHB_MOVE] = PHOENIX_C10_CRCF_ANIM;
    moves_to_anims[5][HIT_CROUCHL_MOVE] = PHOENIX_C20_CRCL_ANIM;
    moves_to_anims[5][HIT_CROUCHR_MOVE] = PHOENIX_C30_CRCL_ANIM;
    moves_to_anims[5][HIT_CROUCH_HARDF_MOVE] = PHOENIX_C00_CRCF_ANIM;
    moves_to_anims[5][HIT_CROUCH_HARDB_MOVE] = PHOENIX_C10_CRCF_ANIM;
    moves_to_anims[5][HIT_CROUCH_HARDL_MOVE] = PHOENIX_C20_CRCL_ANIM;
    moves_to_anims[5][HIT_CROUCH_HARDR_MOVE] = PHOENIX_C30_CRCL_ANIM;
    moves_to_anims[5][HIT_CROUCH_LOWF_MOVE] = PHOENIX_C10_CRCF_ANIM;
    moves_to_anims[5][HIT_CROUCH_LOWB_MOVE] = PHOENIX_C00_CRCF_ANIM;
    moves_to_anims[5][HIT_CROUCH_LOWL_MOVE] = PHOENIX_C30_CRCL_ANIM;
    moves_to_anims[5][HIT_CROUCH_LOWR_MOVE] = PHOENIX_C20_CRCL_ANIM;

    moves_to_anims[5][BLOCK_STAND_HIGHF_MOVE] = PHOENIX_D00_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_HIGHB_MOVE] = PHOENIX_D00_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_HIGHL_MOVE] = PHOENIX_D00_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_HIGHR_MOVE] = PHOENIX_D00_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_MIDF_MOVE] = PHOENIX_D10_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_MIDB_MOVE] = PHOENIX_D10_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_MIDL_MOVE] = PHOENIX_D10_SBLK_ANIM;
    moves_to_anims[5][BLOCK_STAND_MIDR_MOVE] = PHOENIX_D10_SBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_MIDF_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_MIDB_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_MIDL_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_MIDR_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_LOWF_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_LOWB_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_LOWL_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_CROUCH_LOWR_MOVE] = PHOENIX_E00_CBLK_ANIM;
    moves_to_anims[5][BLOCK_JUMPF_MOVE] = PHOENIX_D20_ABLK_ANIM;
    moves_to_anims[5][BLOCK_JUMPB_MOVE] = PHOENIX_D20_ABLK_ANIM;
    moves_to_anims[5][BLOCK_JUMPL_MOVE] = PHOENIX_D20_ABLK_ANIM;
    moves_to_anims[5][BLOCK_JUMPR_MOVE] = PHOENIX_D20_ABLK_ANIM;

    moves_to_anims[5][THROW_MISS_MOVE] = PHOENIX_R00_THRW_ANIM;
    moves_to_anims[5][AIR_THROW_MISS_MOVE] = PHOENIX_R01_ATHW_ANIM;

    moves_to_anims[5][SWAP_MOVE] = PHOENIX_A00_STND_ANIM;

    moves_to_anims[5][SMI_MOVE] = PHOENIX_M10_SUPR_ANIM;
    moves_to_anims[5][VICTORY_MOVE] = PHOENIX_Q10_TANT_ANIM;
    moves_to_anims[5][RISING_ATTACK_TRIANGLE] = PHOENIX_J00_GRND_ANIM;
    moves_to_anims[5][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[5][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[5][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[5][COUNTER1A_MOVE] = PHOENIX_P01_CNTR_ANIM;
    moves_to_anims[5][COUNTER1B_MOVE] = PHOENIX_P11_ACNT_ANIM;
    moves_to_anims[5][COUNTER1C_MOVE] = PHOENIX_P02_CNTR_ANIM;
    moves_to_anims[5][COUNTER2_MOVE] = PHOENIX_SL90_CNT_ANIM;
    moves_to_anims[5][COUNTER3_MOVE] = SHARED_SL60_CNT_ANIM;

    // toad
    moves_to_anims[6][INTRO_MOVE] = TOAD_T00_NTRO_ANIM;
    moves_to_anims[6][IDLE_MOVE] = TOAD_A00_STND_ANIM;
    moves_to_anims[6][WALK_MOVE] = moves_to_anims[6][IDLE_MOVE];
    moves_to_anims[6][EVADE_MOVE] = moves_to_anims[6][IDLE_MOVE];
    moves_to_anims[6][CROUCH_MOVE] = TOAD_A10_CRCH_ANIM;
    moves_to_anims[6][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[6][JUMP_MOVE] = TOAD_F00_JMPU_ANIM;
    moves_to_anims[6][JUMPF_MOVE] = TOAD_F10_JMPF_ANIM;
    moves_to_anims[6][JUMPB_MOVE] = TOAD_F20_JMPB_ANIM;
    moves_to_anims[6][LAND_MOVE] = TOAD_F30_JMPL_ANIM;
    moves_to_anims[6][DROP_MOVE] = TOAD_A00_STND_ANIM;
    moves_to_anims[6][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[6][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[6][RUN_MOVE] = TOAD_A80_SRUN_ANIM;

    moves_to_anims[6][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[6][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[6][HIT_HIGHF_MOVE] = TOAD_B00_SRCF_ANIM;
    moves_to_anims[6][HIT_HIGHB_MOVE] = TOAD_B20_SRCF_ANIM;
    moves_to_anims[6][HIT_HIGHL_MOVE] = TOAD_B50_SRCL_ANIM;
    moves_to_anims[6][HIT_HIGHR_MOVE] = TOAD_B60_SRCL_ANIM;
    moves_to_anims[6][HIT_MIDF_MOVE] = TOAD_B20_SRCF_ANIM;
    moves_to_anims[6][HIT_MIDB_MOVE] = TOAD_B00_SRCF_ANIM;
    moves_to_anims[6][HIT_MIDL_MOVE] = TOAD_B60_SRCL_ANIM;
    moves_to_anims[6][HIT_MIDR_MOVE] = TOAD_B50_SRCL_ANIM;
    moves_to_anims[6][HIT_LOWF_MOVE] = TOAD_B30_SRCF_ANIM;
    moves_to_anims[6][HIT_LOWB_MOVE] = TOAD_B40_SRCB_ANIM;
    moves_to_anims[6][HIT_LOWL_MOVE] = TOAD_B70_SRCL_ANIM;
    moves_to_anims[6][HIT_LOWR_MOVE] = TOAD_B80_SRCR_ANIM;
    moves_to_anims[6][HIT_HIGH_HARDF_MOVE] = TOAD_B10_SRCF_ANIM;
    moves_to_anims[6][HIT_HIGH_HARDB_MOVE] = TOAD_B20_SRCF_ANIM;
    moves_to_anims[6][HIT_HIGH_HARDL_MOVE] = TOAD_B50_SRCL_ANIM;
    moves_to_anims[6][HIT_HIGH_HARDR_MOVE] = TOAD_B60_SRCL_ANIM;
    moves_to_anims[6][HIT_MID_HARDF_MOVE] = TOAD_B20_SRCF_ANIM;
    moves_to_anims[6][HIT_MID_HARDB_MOVE] = TOAD_B00_SRCF_ANIM;
    moves_to_anims[6][HIT_MID_HARDL_MOVE] = TOAD_B60_SRCL_ANIM;
    moves_to_anims[6][HIT_MID_HARDR_MOVE] = TOAD_B50_SRCL_ANIM;
    moves_to_anims[6][HIT_CROUCHF_MOVE] = TOAD_C00_CRCF_ANIM;
    moves_to_anims[6][HIT_CROUCHB_MOVE] = TOAD_C10_CRCF_ANIM;
    moves_to_anims[6][HIT_CROUCHL_MOVE] = TOAD_C20_CRCL_ANIM;
    moves_to_anims[6][HIT_CROUCHR_MOVE] = TOAD_C30_CRCL_ANIM;
    moves_to_anims[6][HIT_CROUCH_HARDF_MOVE] = TOAD_C00_CRCF_ANIM;
    moves_to_anims[6][HIT_CROUCH_HARDB_MOVE] = TOAD_C10_CRCF_ANIM;
    moves_to_anims[6][HIT_CROUCH_HARDL_MOVE] = TOAD_C20_CRCL_ANIM;
    moves_to_anims[6][HIT_CROUCH_HARDR_MOVE] = TOAD_C30_CRCL_ANIM;
    moves_to_anims[6][HIT_CROUCH_LOWF_MOVE] = TOAD_C10_CRCF_ANIM;
    moves_to_anims[6][HIT_CROUCH_LOWB_MOVE] = TOAD_C00_CRCF_ANIM;
    moves_to_anims[6][HIT_CROUCH_LOWL_MOVE] = TOAD_C30_CRCL_ANIM;
    moves_to_anims[6][HIT_CROUCH_LOWR_MOVE] = TOAD_C20_CRCL_ANIM;

    moves_to_anims[6][BLOCK_STAND_HIGHF_MOVE] = TOAD_D00_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_HIGHB_MOVE] = TOAD_D00_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_HIGHL_MOVE] = TOAD_D00_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_HIGHR_MOVE] = TOAD_D00_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_MIDF_MOVE] = TOAD_D10_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_MIDB_MOVE] = TOAD_D10_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_MIDL_MOVE] = TOAD_D10_SBLK_ANIM;
    moves_to_anims[6][BLOCK_STAND_MIDR_MOVE] = TOAD_D10_SBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_MIDF_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_MIDB_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_MIDL_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_MIDR_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_LOWF_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_LOWB_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_LOWL_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_CROUCH_LOWR_MOVE] = TOAD_E00_CBLK_ANIM;
    moves_to_anims[6][BLOCK_JUMPF_MOVE] = TOAD_D20_ABLK_ANIM;
    moves_to_anims[6][BLOCK_JUMPB_MOVE] = TOAD_D20_ABLK_ANIM;
    moves_to_anims[6][BLOCK_JUMPL_MOVE] = TOAD_D20_ABLK_ANIM;
    moves_to_anims[6][BLOCK_JUMPR_MOVE] = TOAD_D20_ABLK_ANIM;

    moves_to_anims[6][THROW_MISS_MOVE] = TOAD_R00_THRW_ANIM;
    moves_to_anims[6][AIR_THROW_MISS_MOVE] = TOAD_R10_THRW_ANIM;

    moves_to_anims[6][SWAP_MOVE] = TOAD_A00_STND_ANIM;

    moves_to_anims[6][VICTORY_MOVE] = TOAD_Q10_TANT_ANIM;
    moves_to_anims[6][RISING_ATTACK_TRIANGLE] = TOAD_J00_GRND_ANIM;
    moves_to_anims[6][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[6][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[6][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[6][COUNTER1A_MOVE] = TOAD_P01_CNTR_ANIM;
    moves_to_anims[6][COUNTER1B_MOVE] = TOAD_P11_ACNT_ANIM;
    moves_to_anims[6][COUNTER1C_MOVE] = TOAD_P02_CNTR_ANIM;
    moves_to_anims[6][COUNTER2_MOVE] = SHARED_SLD0_CNT_ANIM;
    moves_to_anims[6][COUNTER3_MOVE] = SHARED_SL50_CNT_ANIM;

    // mystique
    moves_to_anims[7][INTRO_MOVE] = MYSTIQU_T00_NTRO_ANIM;
    moves_to_anims[7][IDLE_MOVE] = MYSTIQU_A00_STND_ANIM;
    moves_to_anims[7][WALK_MOVE] = moves_to_anims[7][IDLE_MOVE];
    moves_to_anims[7][EVADE_MOVE] = moves_to_anims[7][IDLE_MOVE];
    moves_to_anims[7][CROUCH_MOVE] = MYSTIQU_A10_CRCH_ANIM;
    moves_to_anims[7][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[7][JUMP_MOVE] = MYSTIQU_F00_JMPU_ANIM;
    moves_to_anims[7][JUMPF_MOVE] = MYSTIQU_F10_JMPF_ANIM;
    moves_to_anims[7][JUMPB_MOVE] = MYSTIQU_F20_JMPB_ANIM;
    moves_to_anims[7][LAND_MOVE] = MYSTIQU_F30_JMPL_ANIM;
    moves_to_anims[7][DROP_MOVE] = MYSTIQU_A00_STND_ANIM;
    moves_to_anims[7][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[7][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[7][RUN_MOVE] = MYSTIQU_A80_SRUN_ANIM;

    moves_to_anims[7][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[7][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[7][HIT_HIGHF_MOVE] = MYSTIQU_B00_SRCF_ANIM;
    moves_to_anims[7][HIT_HIGHB_MOVE] = MYSTIQU_B20_SRCF_ANIM;
    moves_to_anims[7][HIT_HIGHL_MOVE] = MYSTIQU_B50_SRCL_ANIM;
    moves_to_anims[7][HIT_HIGHR_MOVE] = MYSTIQU_B60_SRCL_ANIM;
    moves_to_anims[7][HIT_MIDF_MOVE] = MYSTIQU_B20_SRCF_ANIM;
    moves_to_anims[7][HIT_MIDB_MOVE] = MYSTIQU_B00_SRCF_ANIM;
    moves_to_anims[7][HIT_MIDL_MOVE] = MYSTIQU_B60_SRCL_ANIM;
    moves_to_anims[7][HIT_MIDR_MOVE] = MYSTIQU_B50_SRCL_ANIM;
    moves_to_anims[7][HIT_LOWF_MOVE] = MYSTIQU_B30_SRCF_ANIM;
    moves_to_anims[7][HIT_LOWB_MOVE] = MYSTIQU_B40_SRCB_ANIM;
    moves_to_anims[7][HIT_LOWL_MOVE] = MYSTIQU_B70_SRCL_ANIM;
    moves_to_anims[7][HIT_LOWR_MOVE] = MYSTIQU_B80_SRCR_ANIM;
    moves_to_anims[7][HIT_HIGH_HARDF_MOVE] = MYSTIQU_B10_SRCF_ANIM;
    moves_to_anims[7][HIT_HIGH_HARDB_MOVE] = MYSTIQU_B20_SRCF_ANIM;
    moves_to_anims[7][HIT_HIGH_HARDL_MOVE] = MYSTIQU_B50_SRCL_ANIM;
    moves_to_anims[7][HIT_HIGH_HARDR_MOVE] = MYSTIQU_B60_SRCL_ANIM;
    moves_to_anims[7][HIT_MID_HARDF_MOVE] = MYSTIQU_B20_SRCF_ANIM;
    moves_to_anims[7][HIT_MID_HARDB_MOVE] = MYSTIQU_B00_SRCF_ANIM;
    moves_to_anims[7][HIT_MID_HARDL_MOVE] = MYSTIQU_B60_SRCL_ANIM;
    moves_to_anims[7][HIT_MID_HARDR_MOVE] = MYSTIQU_B50_SRCL_ANIM;
    moves_to_anims[7][HIT_CROUCHF_MOVE] = MYSTIQU_C00_CRCF_ANIM;
    moves_to_anims[7][HIT_CROUCHB_MOVE] = MYSTIQU_C10_CRCF_ANIM;
    moves_to_anims[7][HIT_CROUCHL_MOVE] = MYSTIQU_C20_CRCL_ANIM;
    moves_to_anims[7][HIT_CROUCHR_MOVE] = MYSTIQU_C30_CRCL_ANIM;
    moves_to_anims[7][HIT_CROUCH_HARDF_MOVE] = MYSTIQU_C00_CRCF_ANIM;
    moves_to_anims[7][HIT_CROUCH_HARDB_MOVE] = MYSTIQU_C10_CRCF_ANIM;
    moves_to_anims[7][HIT_CROUCH_HARDL_MOVE] = MYSTIQU_C20_CRCL_ANIM;
    moves_to_anims[7][HIT_CROUCH_HARDR_MOVE] = MYSTIQU_C30_CRCL_ANIM;
    moves_to_anims[7][HIT_CROUCH_LOWF_MOVE] = MYSTIQU_C10_CRCF_ANIM;
    moves_to_anims[7][HIT_CROUCH_LOWB_MOVE] = MYSTIQU_C00_CRCF_ANIM;
    moves_to_anims[7][HIT_CROUCH_LOWL_MOVE] = MYSTIQU_C30_CRCL_ANIM;
    moves_to_anims[7][HIT_CROUCH_LOWR_MOVE] = MYSTIQU_C20_CRCL_ANIM;

    moves_to_anims[7][BLOCK_STAND_HIGHF_MOVE] = MYSTIQU_D00_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_HIGHB_MOVE] = MYSTIQU_D00_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_HIGHL_MOVE] = MYSTIQU_D00_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_HIGHR_MOVE] = MYSTIQU_D00_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_MIDF_MOVE] = MYSTIQU_D10_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_MIDB_MOVE] = MYSTIQU_D10_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_MIDL_MOVE] = MYSTIQU_D10_SBLK_ANIM;
    moves_to_anims[7][BLOCK_STAND_MIDR_MOVE] = MYSTIQU_D10_SBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_MIDF_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_MIDB_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_MIDL_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_MIDR_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_LOWF_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_LOWB_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_LOWL_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_CROUCH_LOWR_MOVE] = MYSTIQU_E00_CBLK_ANIM;
    moves_to_anims[7][BLOCK_JUMPF_MOVE] = MYSTIQU_D20_ABLK_ANIM;
    moves_to_anims[7][BLOCK_JUMPB_MOVE] = MYSTIQU_D20_ABLK_ANIM;
    moves_to_anims[7][BLOCK_JUMPL_MOVE] = MYSTIQU_D20_ABLK_ANIM;
    moves_to_anims[7][BLOCK_JUMPR_MOVE] = MYSTIQU_D20_ABLK_ANIM;

    moves_to_anims[7][THROW_MISS_MOVE] = MYSTIQU_R00_THRW_ANIM;
    moves_to_anims[7][AIR_THROW_MISS_MOVE] = MYSTIQU_R10_THRW_ANIM;

    moves_to_anims[7][SWAP_MOVE] = MYSTIQU_A00_STND_ANIM;

    moves_to_anims[7][VICTORY_MOVE] = MYSTIQU_Q10_TANT_ANIM;
    moves_to_anims[7][RISING_ATTACK_TRIANGLE] = MYSTIQU_J00_GRND_ANIM;
    moves_to_anims[7][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[7][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[7][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[7][COUNTER1A_MOVE] = MYSTIQU_P01_CNTR_ANIM;
    moves_to_anims[7][COUNTER1B_MOVE] = MYSTIQU_P11_ACNT_ANIM;
    moves_to_anims[7][COUNTER1C_MOVE] = MYSTIQU_P02_CNTR_ANIM;
    moves_to_anims[7][COUNTER2_MOVE] = SHARED_SL20_CNT_ANIM;
    moves_to_anims[7][COUNTER3_MOVE] = SHARED_SL10_CNT_ANIM;

    // sabretooth
    moves_to_anims[8][INTRO_MOVE] = SABRETO_T00_NTRO_ANIM;
    moves_to_anims[8][IDLE_MOVE] = SABRETO_A00_STND_ANIM;
    moves_to_anims[8][WALK_MOVE] = moves_to_anims[8][IDLE_MOVE];
    moves_to_anims[8][EVADE_MOVE] = moves_to_anims[8][IDLE_MOVE];
    moves_to_anims[8][CROUCH_MOVE] = SABRETO_A10_CRCH_ANIM;
    moves_to_anims[8][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[8][JUMP_MOVE] = SABRETO_F00_JMPU_ANIM;
    moves_to_anims[8][JUMPF_MOVE] = SABRETO_F10_JMPF_ANIM;
    moves_to_anims[8][JUMPB_MOVE] = SABRETO_F20_JMPB_ANIM;
    moves_to_anims[8][LAND_MOVE] = SABRETO_F30_JMPL_ANIM;
    moves_to_anims[8][DROP_MOVE] = SABRETO_A00_STND_ANIM;
    moves_to_anims[8][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[8][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[8][RUN_MOVE] = SABRETO_A80_SRUN_ANIM;

    moves_to_anims[8][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[8][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[8][HIT_HIGHF_MOVE] = SABRETO_B00_SRCF_ANIM;
    moves_to_anims[8][HIT_HIGHB_MOVE] = SABRETO_B20_SRCF_ANIM;
    moves_to_anims[8][HIT_HIGHL_MOVE] = SABRETO_B50_SRCL_ANIM;
    moves_to_anims[8][HIT_HIGHR_MOVE] = SABRETO_B60_SRCL_ANIM;
    moves_to_anims[8][HIT_MIDF_MOVE] = SABRETO_B20_SRCF_ANIM;
    moves_to_anims[8][HIT_MIDB_MOVE] = SABRETO_B00_SRCF_ANIM;
    moves_to_anims[8][HIT_MIDL_MOVE] = SABRETO_B60_SRCL_ANIM;
    moves_to_anims[8][HIT_MIDR_MOVE] = SABRETO_B50_SRCL_ANIM;
    moves_to_anims[8][HIT_LOWF_MOVE] = SABRETO_B30_SRCF_ANIM;
    moves_to_anims[8][HIT_LOWB_MOVE] = SABRETO_B40_SRCB_ANIM;
    moves_to_anims[8][HIT_LOWL_MOVE] = SABRETO_B70_SRCL_ANIM;
    moves_to_anims[8][HIT_LOWR_MOVE] = SABRETO_B80_SRCR_ANIM;
    moves_to_anims[8][HIT_HIGH_HARDF_MOVE] = SABRETO_B10_SRCF_ANIM;
    moves_to_anims[8][HIT_HIGH_HARDB_MOVE] = SABRETO_B20_SRCF_ANIM;
    moves_to_anims[8][HIT_HIGH_HARDL_MOVE] = SABRETO_B50_SRCL_ANIM;
    moves_to_anims[8][HIT_HIGH_HARDR_MOVE] = SABRETO_B60_SRCL_ANIM;
    moves_to_anims[8][HIT_MID_HARDF_MOVE] = SABRETO_B20_SRCF_ANIM;
    moves_to_anims[8][HIT_MID_HARDB_MOVE] = SABRETO_B00_SRCF_ANIM;
    moves_to_anims[8][HIT_MID_HARDL_MOVE] = SABRETO_B60_SRCL_ANIM;
    moves_to_anims[8][HIT_MID_HARDR_MOVE] = SABRETO_B50_SRCL_ANIM;
    moves_to_anims[8][HIT_CROUCHF_MOVE] = SABRETO_C00_CRCF_ANIM;
    moves_to_anims[8][HIT_CROUCHB_MOVE] = SABRETO_C10_CRCF_ANIM;
    moves_to_anims[8][HIT_CROUCHL_MOVE] = SABRETO_C20_CRCL_ANIM;
    moves_to_anims[8][HIT_CROUCHR_MOVE] = SABRETO_C30_CRCL_ANIM;
    moves_to_anims[8][HIT_CROUCH_HARDF_MOVE] = SABRETO_C00_CRCF_ANIM;
    moves_to_anims[8][HIT_CROUCH_HARDB_MOVE] = SABRETO_C10_CRCF_ANIM;
    moves_to_anims[8][HIT_CROUCH_HARDL_MOVE] = SABRETO_C20_CRCL_ANIM;
    moves_to_anims[8][HIT_CROUCH_HARDR_MOVE] = SABRETO_C30_CRCL_ANIM;
    moves_to_anims[8][HIT_CROUCH_LOWF_MOVE] = SABRETO_C10_CRCF_ANIM;
    moves_to_anims[8][HIT_CROUCH_LOWB_MOVE] = SABRETO_C00_CRCF_ANIM;
    moves_to_anims[8][HIT_CROUCH_LOWL_MOVE] = SABRETO_C30_CRCL_ANIM;
    moves_to_anims[8][HIT_CROUCH_LOWR_MOVE] = SABRETO_C20_CRCL_ANIM;

    moves_to_anims[8][BLOCK_STAND_HIGHF_MOVE] = SABRETO_D00_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_HIGHB_MOVE] = SABRETO_D00_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_HIGHL_MOVE] = SABRETO_D00_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_HIGHR_MOVE] = SABRETO_D00_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_MIDF_MOVE] = SABRETO_D10_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_MIDB_MOVE] = SABRETO_D10_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_MIDL_MOVE] = SABRETO_D10_SBLK_ANIM;
    moves_to_anims[8][BLOCK_STAND_MIDR_MOVE] = SABRETO_D10_SBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_MIDF_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_MIDB_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_MIDL_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_MIDR_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_LOWF_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_LOWB_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_LOWL_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_CROUCH_LOWR_MOVE] = SABRETO_E00_CBLK_ANIM;
    moves_to_anims[8][BLOCK_JUMPF_MOVE] = SABRETO_D20_ABLK_ANIM;
    moves_to_anims[8][BLOCK_JUMPB_MOVE] = SABRETO_D20_ABLK_ANIM;
    moves_to_anims[8][BLOCK_JUMPL_MOVE] = SABRETO_D20_ABLK_ANIM;
    moves_to_anims[8][BLOCK_JUMPR_MOVE] = SABRETO_D20_ABLK_ANIM;

    moves_to_anims[8][THROW_MISS_MOVE] = SABRETO_R00_THRW_ANIM;
    moves_to_anims[8][AIR_THROW_MISS_MOVE] = SABRETO_R01_ATHW_ANIM;

    moves_to_anims[8][SWAP_MOVE] = SABRETO_A00_STND_ANIM;

    moves_to_anims[8][VICTORY_MOVE] = SABRETO_Q10_TANT_ANIM;
    moves_to_anims[8][RISING_ATTACK_TRIANGLE] = SABRETO_J00_GRND_ANIM;
    moves_to_anims[8][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[8][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[8][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[8][COUNTER1A_MOVE] = SABRETO_P01_CNTR_ANIM;
    moves_to_anims[8][COUNTER1B_MOVE] = SABRETO_P11_ACNT_ANIM;
    moves_to_anims[8][COUNTER1C_MOVE] = SABRETO_P02_CNTR_ANIM;
    moves_to_anims[8][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[8][COUNTER3_MOVE] = SHARED_SL10_CNT_ANIM;

    // magneto
    moves_to_anims[9][INTRO_MOVE] = MAGNETO_T00_NTRO_ANIM;
    moves_to_anims[9][IDLE_MOVE] = MAGNETO_A00_STND_ANIM;
    moves_to_anims[9][WALK_MOVE] = moves_to_anims[9][IDLE_MOVE];
    moves_to_anims[9][EVADE_MOVE] = moves_to_anims[9][IDLE_MOVE];
    moves_to_anims[9][CROUCH_MOVE] = MAGNETO_A10_CRCH_ANIM;
    moves_to_anims[9][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[9][JUMP_MOVE] = MAGNETO_F00_JMPU_ANIM;
    moves_to_anims[9][JUMPF_MOVE] = MAGNETO_F10_JMPF_ANIM;
    moves_to_anims[9][JUMPB_MOVE] = MAGNETO_F20_JMPB_ANIM;
    moves_to_anims[9][LAND_MOVE] = MAGNETO_F30_JMPL_ANIM;
    moves_to_anims[9][DROP_MOVE] = MAGNETO_A00_STND_ANIM;
    moves_to_anims[9][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[9][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[9][RUN_MOVE] = MAGNETO_A80_SRUN_ANIM;

    moves_to_anims[9][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[9][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[9][HIT_HIGHF_MOVE] = MAGNETO_B00_SRCF_ANIM;
    moves_to_anims[9][HIT_HIGHB_MOVE] = MAGNETO_B20_SRCF_ANIM;
    moves_to_anims[9][HIT_HIGHL_MOVE] = MAGNETO_B50_SRCL_ANIM;
    moves_to_anims[9][HIT_HIGHR_MOVE] = MAGNETO_B60_SRCL_ANIM;
    moves_to_anims[9][HIT_MIDF_MOVE] = MAGNETO_B20_SRCF_ANIM;
    moves_to_anims[9][HIT_MIDB_MOVE] = MAGNETO_B00_SRCF_ANIM;
    moves_to_anims[9][HIT_MIDL_MOVE] = MAGNETO_B60_SRCL_ANIM;
    moves_to_anims[9][HIT_MIDR_MOVE] = MAGNETO_B50_SRCL_ANIM;
    moves_to_anims[9][HIT_LOWF_MOVE] = MAGNETO_B30_SRCF_ANIM;
    moves_to_anims[9][HIT_LOWB_MOVE] = MAGNETO_B40_SRCB_ANIM;
    moves_to_anims[9][HIT_LOWL_MOVE] = MAGNETO_B70_SRCL_ANIM;
    moves_to_anims[9][HIT_LOWR_MOVE] = MAGNETO_B80_SRCR_ANIM;
    moves_to_anims[9][HIT_HIGH_HARDF_MOVE] = MAGNETO_B10_SRCF_ANIM;
    moves_to_anims[9][HIT_HIGH_HARDB_MOVE] = MAGNETO_B20_SRCF_ANIM;
    moves_to_anims[9][HIT_HIGH_HARDL_MOVE] = MAGNETO_B50_SRCL_ANIM;
    moves_to_anims[9][HIT_HIGH_HARDR_MOVE] = MAGNETO_B60_SRCL_ANIM;
    moves_to_anims[9][HIT_MID_HARDF_MOVE] = MAGNETO_B20_SRCF_ANIM;
    moves_to_anims[9][HIT_MID_HARDB_MOVE] = MAGNETO_B00_SRCF_ANIM;
    moves_to_anims[9][HIT_MID_HARDL_MOVE] = MAGNETO_B60_SRCL_ANIM;
    moves_to_anims[9][HIT_MID_HARDR_MOVE] = MAGNETO_B50_SRCL_ANIM;
    moves_to_anims[9][HIT_CROUCHF_MOVE] = MAGNETO_C00_CRCF_ANIM;
    moves_to_anims[9][HIT_CROUCHB_MOVE] = MAGNETO_C10_CRCF_ANIM;
    moves_to_anims[9][HIT_CROUCHL_MOVE] = MAGNETO_C20_CRCL_ANIM;
    moves_to_anims[9][HIT_CROUCHR_MOVE] = MAGNETO_C30_CRCL_ANIM;
    moves_to_anims[9][HIT_CROUCH_HARDF_MOVE] = MAGNETO_C00_CRCF_ANIM;
    moves_to_anims[9][HIT_CROUCH_HARDB_MOVE] = MAGNETO_C10_CRCF_ANIM;
    moves_to_anims[9][HIT_CROUCH_HARDL_MOVE] = MAGNETO_C20_CRCL_ANIM;
    moves_to_anims[9][HIT_CROUCH_HARDR_MOVE] = MAGNETO_C30_CRCL_ANIM;
    moves_to_anims[9][HIT_CROUCH_LOWF_MOVE] = MAGNETO_C10_CRCF_ANIM;
    moves_to_anims[9][HIT_CROUCH_LOWB_MOVE] = MAGNETO_C00_CRCF_ANIM;
    moves_to_anims[9][HIT_CROUCH_LOWL_MOVE] = MAGNETO_C30_CRCL_ANIM;
    moves_to_anims[9][HIT_CROUCH_LOWR_MOVE] = MAGNETO_C20_CRCL_ANIM;

    moves_to_anims[9][BLOCK_STAND_HIGHF_MOVE] = MAGNETO_D00_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_HIGHB_MOVE] = MAGNETO_D00_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_HIGHL_MOVE] = MAGNETO_D00_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_HIGHR_MOVE] = MAGNETO_D00_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_MIDF_MOVE] = MAGNETO_D10_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_MIDB_MOVE] = MAGNETO_D10_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_MIDL_MOVE] = MAGNETO_D10_SBLK_ANIM;
    moves_to_anims[9][BLOCK_STAND_MIDR_MOVE] = MAGNETO_D10_SBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_MIDF_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_MIDB_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_MIDL_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_MIDR_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_LOWF_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_LOWB_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_LOWL_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_CROUCH_LOWR_MOVE] = MAGNETO_E00_CBLK_ANIM;
    moves_to_anims[9][BLOCK_JUMPF_MOVE] = MAGNETO_D20_ABLK_ANIM;
    moves_to_anims[9][BLOCK_JUMPB_MOVE] = MAGNETO_D20_ABLK_ANIM;
    moves_to_anims[9][BLOCK_JUMPL_MOVE] = MAGNETO_D20_ABLK_ANIM;
    moves_to_anims[9][BLOCK_JUMPR_MOVE] = MAGNETO_D20_ABLK_ANIM;

    moves_to_anims[9][THROW_MISS_MOVE] = MAGNETO_R00_THRW_ANIM;
    moves_to_anims[9][AIR_THROW_MISS_MOVE] = MAGNETO_R10_THRW_ANIM;

    moves_to_anims[9][SWAP_MOVE] = MAGNETO_A00_STND_ANIM;

    moves_to_anims[9][VICTORY_MOVE] = MAGNETO_Q10_TANT_ANIM;
    moves_to_anims[9][RISING_ATTACK_TRIANGLE] = MAGNETO_J00_GRND_ANIM;
    moves_to_anims[9][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[9][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[9][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[9][COUNTER1A_MOVE] = MAGNETO_P01_CNTR_ANIM;
    moves_to_anims[9][COUNTER1B_MOVE] = MAGNETO_P11_ACNT_ANIM;
    moves_to_anims[9][COUNTER1C_MOVE] = MAGNETO_P02_CNTR_ANIM;
    moves_to_anims[9][COUNTER2_MOVE] = SHARED_SL80_CNT_ANIM;
    moves_to_anims[9][COUNTER3_MOVE] = SHARED_SL60_CNT_ANIM;

    // nightcrawler
    moves_to_anims[10][INTRO_MOVE] = NIGHTCR_T00_NTRO_ANIM;
    moves_to_anims[10][IDLE_MOVE] = NIGHTCR_A00_STND_ANIM;
    moves_to_anims[10][WALK_MOVE] = moves_to_anims[10][IDLE_MOVE];
    moves_to_anims[10][EVADE_MOVE] = moves_to_anims[10][IDLE_MOVE];
    moves_to_anims[10][CROUCH_MOVE] = NIGHTCR_A10_CRCH_ANIM;
    moves_to_anims[10][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[10][JUMP_MOVE] = NIGHTCR_F00_JMPU_ANIM;
    moves_to_anims[10][JUMPF_MOVE] = NIGHTCR_F10_JMPF_ANIM;
    moves_to_anims[10][JUMPB_MOVE] = NIGHTCR_F20_JMPB_ANIM;
    moves_to_anims[10][LAND_MOVE] = NIGHTCR_F30_JMPL_ANIM;
    moves_to_anims[10][DROP_MOVE] = NIGHTCR_A00_STND_ANIM;
    moves_to_anims[10][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[10][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[10][RUN_MOVE] = NIGHTCR_A80_SRUN_ANIM;

    moves_to_anims[10][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[10][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[10][HIT_HIGHF_MOVE] = NIGHTCR_B00_SRCF_ANIM;
    moves_to_anims[10][HIT_HIGHB_MOVE] = NIGHTCR_B20_SRCF_ANIM;
    moves_to_anims[10][HIT_HIGHL_MOVE] = NIGHTCR_B50_SRCL_ANIM;
    moves_to_anims[10][HIT_HIGHR_MOVE] = NIGHTCR_B60_SRCL_ANIM;
    moves_to_anims[10][HIT_MIDF_MOVE] = NIGHTCR_B20_SRCF_ANIM;
    moves_to_anims[10][HIT_MIDB_MOVE] = NIGHTCR_B00_SRCF_ANIM;
    moves_to_anims[10][HIT_MIDL_MOVE] = NIGHTCR_B60_SRCL_ANIM;
    moves_to_anims[10][HIT_MIDR_MOVE] = NIGHTCR_B50_SRCL_ANIM;
    moves_to_anims[10][HIT_LOWF_MOVE] = NIGHTCR_B30_SRCF_ANIM;
    moves_to_anims[10][HIT_LOWB_MOVE] = NIGHTCR_B40_SRCB_ANIM;
    moves_to_anims[10][HIT_LOWL_MOVE] = NIGHTCR_B70_SRCL_ANIM;
    moves_to_anims[10][HIT_LOWR_MOVE] = NIGHTCR_B80_SRCR_ANIM;
    moves_to_anims[10][HIT_HIGH_HARDF_MOVE] = NIGHTCR_B10_SRCF_ANIM;
    moves_to_anims[10][HIT_HIGH_HARDB_MOVE] = NIGHTCR_B20_SRCF_ANIM;
    moves_to_anims[10][HIT_HIGH_HARDL_MOVE] = NIGHTCR_B50_SRCL_ANIM;
    moves_to_anims[10][HIT_HIGH_HARDR_MOVE] = NIGHTCR_B60_SRCL_ANIM;
    moves_to_anims[10][HIT_MID_HARDF_MOVE] = NIGHTCR_B20_SRCF_ANIM;
    moves_to_anims[10][HIT_MID_HARDB_MOVE] = NIGHTCR_B00_SRCF_ANIM;
    moves_to_anims[10][HIT_MID_HARDL_MOVE] = NIGHTCR_B60_SRCL_ANIM;
    moves_to_anims[10][HIT_MID_HARDR_MOVE] = NIGHTCR_B50_SRCL_ANIM;
    moves_to_anims[10][HIT_CROUCHF_MOVE] = NIGHTCR_C00_CRCF_ANIM;
    moves_to_anims[10][HIT_CROUCHB_MOVE] = NIGHTCR_C10_CRCF_ANIM;
    moves_to_anims[10][HIT_CROUCHL_MOVE] = NIGHTCR_C20_CRCL_ANIM;
    moves_to_anims[10][HIT_CROUCHR_MOVE] = NIGHTCR_C30_CRCL_ANIM;
    moves_to_anims[10][HIT_CROUCH_HARDF_MOVE] = NIGHTCR_C00_CRCF_ANIM;
    moves_to_anims[10][HIT_CROUCH_HARDB_MOVE] = NIGHTCR_C10_CRCF_ANIM;
    moves_to_anims[10][HIT_CROUCH_HARDL_MOVE] = NIGHTCR_C20_CRCL_ANIM;
    moves_to_anims[10][HIT_CROUCH_HARDR_MOVE] = NIGHTCR_C30_CRCL_ANIM;
    moves_to_anims[10][HIT_CROUCH_LOWF_MOVE] = NIGHTCR_C10_CRCF_ANIM;
    moves_to_anims[10][HIT_CROUCH_LOWB_MOVE] = NIGHTCR_C00_CRCF_ANIM;
    moves_to_anims[10][HIT_CROUCH_LOWL_MOVE] = NIGHTCR_C30_CRCL_ANIM;
    moves_to_anims[10][HIT_CROUCH_LOWR_MOVE] = NIGHTCR_C20_CRCL_ANIM;

    moves_to_anims[10][BLOCK_STAND_HIGHF_MOVE] = NIGHTCR_D00_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_HIGHB_MOVE] = NIGHTCR_D00_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_HIGHL_MOVE] = NIGHTCR_D00_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_HIGHR_MOVE] = NIGHTCR_D00_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_MIDF_MOVE] = NIGHTCR_D10_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_MIDB_MOVE] = NIGHTCR_D10_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_MIDL_MOVE] = NIGHTCR_D10_SBLK_ANIM;
    moves_to_anims[10][BLOCK_STAND_MIDR_MOVE] = NIGHTCR_D10_SBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_MIDF_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_MIDB_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_MIDL_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_MIDR_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_LOWF_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_LOWB_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_LOWL_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_CROUCH_LOWR_MOVE] = NIGHTCR_E00_CBLK_ANIM;
    moves_to_anims[10][BLOCK_JUMPF_MOVE] = NIGHTCR_D20_ABLK_ANIM;
    moves_to_anims[10][BLOCK_JUMPB_MOVE] = NIGHTCR_D20_ABLK_ANIM;
    moves_to_anims[10][BLOCK_JUMPL_MOVE] = NIGHTCR_D20_ABLK_ANIM;
    moves_to_anims[10][BLOCK_JUMPR_MOVE] = NIGHTCR_D20_ABLK_ANIM;

    moves_to_anims[10][THROW_MISS_MOVE] = NIGHTCR_R00_THRW_ANIM;
    moves_to_anims[10][AIR_THROW_MISS_MOVE] = NIGHTCR_R01_ATHW_ANIM;

    moves_to_anims[10][SWAP_MOVE] = NIGHTCR_A00_STND_ANIM;

    moves_to_anims[10][VICTORY_MOVE] = NIGHTCR_Q10_TANT_ANIM;
    moves_to_anims[10][RISING_ATTACK_TRIANGLE] = NIGHTCR_J00_GRND_ANIM;
    moves_to_anims[10][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[10][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[10][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[10][COUNTER1A_MOVE] = NIGHTCR_P01_CNTR_ANIM;
    moves_to_anims[10][COUNTER1B_MOVE] = NIGHTCR_P11_ACNT_ANIM;
    moves_to_anims[10][COUNTER1C_MOVE] = NIGHTCR_P02_CNTR_ANIM;
    moves_to_anims[10][COUNTER2_MOVE] = SHARED_SLD0_CNT_ANIM;
    moves_to_anims[10][COUNTER3_MOVE] = SHARED_SL50_CNT_ANIM;

    // rogue
    moves_to_anims[11][INTRO_MOVE] = ROGUE_T00_NTRO_ANIM;
    moves_to_anims[11][IDLE_MOVE] = ROGUE_A00_STND_ANIM;
    moves_to_anims[11][WALK_MOVE] = moves_to_anims[11][IDLE_MOVE];
    moves_to_anims[11][EVADE_MOVE] = moves_to_anims[11][IDLE_MOVE];
    moves_to_anims[11][CROUCH_MOVE] = ROGUE_A10_CRCH_ANIM;
    moves_to_anims[11][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[11][JUMP_MOVE] = ROGUE_F00_JMPU_ANIM;
    moves_to_anims[11][JUMPF_MOVE] = ROGUE_F10_JMPF_ANIM;
    moves_to_anims[11][JUMPB_MOVE] = ROGUE_F20_JMPB_ANIM;
    moves_to_anims[11][LAND_MOVE] = ROGUE_F30_JMPL_ANIM;
    moves_to_anims[11][DROP_MOVE] = ROGUE_A00_STND_ANIM;
    moves_to_anims[11][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[11][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[11][RUN_MOVE] = ROGUE_A80_SRUN_ANIM;

    moves_to_anims[11][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[11][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[11][HIT_HIGHF_MOVE] = ROGUE_B00_SRCF_ANIM;
    moves_to_anims[11][HIT_HIGHB_MOVE] = ROGUE_B20_SRCF_ANIM;
    moves_to_anims[11][HIT_HIGHL_MOVE] = ROGUE_B50_SRCL_ANIM;
    moves_to_anims[11][HIT_HIGHR_MOVE] = ROGUE_B60_SRCL_ANIM;
    moves_to_anims[11][HIT_MIDF_MOVE] = ROGUE_B20_SRCF_ANIM;
    moves_to_anims[11][HIT_MIDB_MOVE] = ROGUE_B00_SRCF_ANIM;
    moves_to_anims[11][HIT_MIDL_MOVE] = ROGUE_B60_SRCL_ANIM;
    moves_to_anims[11][HIT_MIDR_MOVE] = ROGUE_B50_SRCL_ANIM;
    moves_to_anims[11][HIT_LOWF_MOVE] = ROGUE_B30_SRCF_ANIM;
    moves_to_anims[11][HIT_LOWB_MOVE] = ROGUE_B40_SRCB_ANIM;
    moves_to_anims[11][HIT_LOWL_MOVE] = ROGUE_B70_SRCL_ANIM;
    moves_to_anims[11][HIT_LOWR_MOVE] = ROGUE_B80_SRCR_ANIM;
    moves_to_anims[11][HIT_HIGH_HARDF_MOVE] = ROGUE_B10_SRCF_ANIM;
    moves_to_anims[11][HIT_HIGH_HARDB_MOVE] = ROGUE_B20_SRCF_ANIM;
    moves_to_anims[11][HIT_HIGH_HARDL_MOVE] = ROGUE_B50_SRCL_ANIM;
    moves_to_anims[11][HIT_HIGH_HARDR_MOVE] = ROGUE_B60_SRCL_ANIM;
    moves_to_anims[11][HIT_MID_HARDF_MOVE] = ROGUE_B20_SRCF_ANIM;
    moves_to_anims[11][HIT_MID_HARDB_MOVE] = ROGUE_B00_SRCF_ANIM;
    moves_to_anims[11][HIT_MID_HARDL_MOVE] = ROGUE_B60_SRCL_ANIM;
    moves_to_anims[11][HIT_MID_HARDR_MOVE] = ROGUE_B50_SRCL_ANIM;
    moves_to_anims[11][HIT_CROUCHF_MOVE] = ROGUE_C00_CRCF_ANIM;
    moves_to_anims[11][HIT_CROUCHB_MOVE] = ROGUE_C10_CRCF_ANIM;
    moves_to_anims[11][HIT_CROUCHL_MOVE] = ROGUE_C20_CRCL_ANIM;
    moves_to_anims[11][HIT_CROUCHR_MOVE] = ROGUE_C30_CRCL_ANIM;
    moves_to_anims[11][HIT_CROUCH_HARDF_MOVE] = ROGUE_C00_CRCF_ANIM;
    moves_to_anims[11][HIT_CROUCH_HARDB_MOVE] = ROGUE_C10_CRCF_ANIM;
    moves_to_anims[11][HIT_CROUCH_HARDL_MOVE] = ROGUE_C20_CRCL_ANIM;
    moves_to_anims[11][HIT_CROUCH_HARDR_MOVE] = ROGUE_C30_CRCL_ANIM;
    moves_to_anims[11][HIT_CROUCH_LOWF_MOVE] = ROGUE_C10_CRCF_ANIM;
    moves_to_anims[11][HIT_CROUCH_LOWB_MOVE] = ROGUE_C00_CRCF_ANIM;
    moves_to_anims[11][HIT_CROUCH_LOWL_MOVE] = ROGUE_C30_CRCL_ANIM;
    moves_to_anims[11][HIT_CROUCH_LOWR_MOVE] = ROGUE_C20_CRCL_ANIM;

    moves_to_anims[11][BLOCK_STAND_HIGHF_MOVE] = ROGUE_D00_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_HIGHB_MOVE] = ROGUE_D00_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_HIGHL_MOVE] = ROGUE_D00_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_HIGHR_MOVE] = ROGUE_D00_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_MIDF_MOVE] = ROGUE_D10_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_MIDB_MOVE] = ROGUE_D10_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_MIDL_MOVE] = ROGUE_D10_SBLK_ANIM;
    moves_to_anims[11][BLOCK_STAND_MIDR_MOVE] = ROGUE_D10_SBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_MIDF_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_MIDB_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_MIDL_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_MIDR_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_LOWF_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_LOWB_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_LOWL_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_CROUCH_LOWR_MOVE] = ROGUE_E00_CBLK_ANIM;
    moves_to_anims[11][BLOCK_JUMPF_MOVE] = ROGUE_D20_ABLK_ANIM;
    moves_to_anims[11][BLOCK_JUMPB_MOVE] = ROGUE_D20_ABLK_ANIM;
    moves_to_anims[11][BLOCK_JUMPL_MOVE] = ROGUE_D20_ABLK_ANIM;
    moves_to_anims[11][BLOCK_JUMPR_MOVE] = ROGUE_D20_ABLK_ANIM;

    moves_to_anims[11][THROW_MISS_MOVE] = ROGUE_R00_THRW_ANIM;
    moves_to_anims[11][AIR_THROW_MISS_MOVE] = ROGUE_R01_ATHW_ANIM;

    moves_to_anims[11][SWAP_MOVE] = ROGUE_A00_STND_ANIM;

    moves_to_anims[11][VICTORY_MOVE] = ROGUE_Q10_TANT_ANIM;
    moves_to_anims[11][RISING_ATTACK_TRIANGLE] = ROGUE_J00_GRND_ANIM;
    moves_to_anims[11][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[11][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[11][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[11][COUNTER1A_MOVE] = ROGUE_P01_CNTR_ANIM;
    moves_to_anims[11][COUNTER1B_MOVE] = ROGUE_P11_ACNT_ANIM;
    moves_to_anims[11][COUNTER1C_MOVE] = ROGUE_P02_CNTR_ANIM;
    moves_to_anims[11][COUNTER2_MOVE] = SHARED_SL80_CNT_ANIM;
    moves_to_anims[11][COUNTER3_MOVE] = SHARED_SL70_CNT_ANIM;

    // forge
    moves_to_anims[12][INTRO_MOVE] = FORGE_T00_NTRO_ANIM;
    moves_to_anims[12][IDLE_MOVE] = FORGE_A00_STND_ANIM;
    moves_to_anims[12][WALK_MOVE] = moves_to_anims[12][IDLE_MOVE];
    moves_to_anims[12][EVADE_MOVE] = moves_to_anims[12][IDLE_MOVE];
    moves_to_anims[12][CROUCH_MOVE] = FORGE_A10_CRCH_ANIM;
    moves_to_anims[12][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[12][JUMP_MOVE] = FORGE_F00_JMPU_ANIM;
    moves_to_anims[12][JUMPF_MOVE] = FORGE_F10_JMPF_ANIM;
    moves_to_anims[12][JUMPB_MOVE] = FORGE_F20_JMPB_ANIM;
    moves_to_anims[12][LAND_MOVE] = FORGE_F30_JMPL_ANIM;
    moves_to_anims[12][DROP_MOVE] = FORGE_A00_STND_ANIM;
    moves_to_anims[12][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[12][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[12][RUN_MOVE] = FORGE_A80_SRUN_ANIM;

    moves_to_anims[12][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[12][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[12][HIT_HIGHF_MOVE] = FORGE_B00_SRCF_ANIM;
    moves_to_anims[12][HIT_HIGHB_MOVE] = FORGE_B20_SRCF_ANIM;
    moves_to_anims[12][HIT_HIGHL_MOVE] = FORGE_B50_SRCL_ANIM;
    moves_to_anims[12][HIT_HIGHR_MOVE] = FORGE_B60_SRCL_ANIM;
    moves_to_anims[12][HIT_MIDF_MOVE] = FORGE_B20_SRCF_ANIM;
    moves_to_anims[12][HIT_MIDB_MOVE] = FORGE_B00_SRCF_ANIM;
    moves_to_anims[12][HIT_MIDL_MOVE] = FORGE_B60_SRCL_ANIM;
    moves_to_anims[12][HIT_MIDR_MOVE] = FORGE_B50_SRCL_ANIM;
    moves_to_anims[12][HIT_LOWF_MOVE] = FORGE_B30_SRCF_ANIM;
    moves_to_anims[12][HIT_LOWB_MOVE] = FORGE_B40_SRCB_ANIM;
    moves_to_anims[12][HIT_LOWL_MOVE] = FORGE_B70_SRCL_ANIM;
    moves_to_anims[12][HIT_LOWR_MOVE] = FORGE_B80_SRCR_ANIM;
    moves_to_anims[12][HIT_HIGH_HARDF_MOVE] = FORGE_B10_SRCF_ANIM;
    moves_to_anims[12][HIT_HIGH_HARDB_MOVE] = FORGE_B20_SRCF_ANIM;
    moves_to_anims[12][HIT_HIGH_HARDL_MOVE] = FORGE_B50_SRCL_ANIM;
    moves_to_anims[12][HIT_HIGH_HARDR_MOVE] = FORGE_B60_SRCL_ANIM;
    moves_to_anims[12][HIT_MID_HARDF_MOVE] = FORGE_B20_SRCF_ANIM;
    moves_to_anims[12][HIT_MID_HARDB_MOVE] = FORGE_B00_SRCF_ANIM;
    moves_to_anims[12][HIT_MID_HARDL_MOVE] = FORGE_B60_SRCL_ANIM;
    moves_to_anims[12][HIT_MID_HARDR_MOVE] = FORGE_B50_SRCL_ANIM;
    moves_to_anims[12][HIT_CROUCHF_MOVE] = FORGE_C00_CRCF_ANIM;
    moves_to_anims[12][HIT_CROUCHB_MOVE] = FORGE_C10_CRCF_ANIM;
    moves_to_anims[12][HIT_CROUCHL_MOVE] = FORGE_C20_CRCL_ANIM;
    moves_to_anims[12][HIT_CROUCHR_MOVE] = FORGE_C30_CRCL_ANIM;
    moves_to_anims[12][HIT_CROUCH_HARDF_MOVE] = FORGE_C00_CRCF_ANIM;
    moves_to_anims[12][HIT_CROUCH_HARDB_MOVE] = FORGE_C10_CRCF_ANIM;
    moves_to_anims[12][HIT_CROUCH_HARDL_MOVE] = FORGE_C20_CRCL_ANIM;
    moves_to_anims[12][HIT_CROUCH_HARDR_MOVE] = FORGE_C30_CRCL_ANIM;
    moves_to_anims[12][HIT_CROUCH_LOWF_MOVE] = FORGE_C10_CRCF_ANIM;
    moves_to_anims[12][HIT_CROUCH_LOWB_MOVE] = FORGE_C00_CRCF_ANIM;
    moves_to_anims[12][HIT_CROUCH_LOWL_MOVE] = FORGE_C30_CRCL_ANIM;
    moves_to_anims[12][HIT_CROUCH_LOWR_MOVE] = FORGE_C20_CRCL_ANIM;

    moves_to_anims[12][BLOCK_STAND_HIGHF_MOVE] = FORGE_D00_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_HIGHB_MOVE] = FORGE_D00_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_HIGHL_MOVE] = FORGE_D00_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_HIGHR_MOVE] = FORGE_D00_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_MIDF_MOVE] = FORGE_D10_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_MIDB_MOVE] = FORGE_D10_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_MIDL_MOVE] = FORGE_D10_SBLK_ANIM;
    moves_to_anims[12][BLOCK_STAND_MIDR_MOVE] = FORGE_D10_SBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_MIDF_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_MIDB_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_MIDL_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_MIDR_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_LOWF_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_LOWB_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_LOWL_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_CROUCH_LOWR_MOVE] = FORGE_E00_CBLK_ANIM;
    moves_to_anims[12][BLOCK_JUMPF_MOVE] = FORGE_D20_ABLK_ANIM;
    moves_to_anims[12][BLOCK_JUMPB_MOVE] = FORGE_D20_ABLK_ANIM;
    moves_to_anims[12][BLOCK_JUMPL_MOVE] = FORGE_D20_ABLK_ANIM;
    moves_to_anims[12][BLOCK_JUMPR_MOVE] = FORGE_D20_ABLK_ANIM;

    moves_to_anims[12][THROW_MISS_MOVE] = FORGE_R00_THRW_ANIM;
    moves_to_anims[12][AIR_THROW_MISS_MOVE] = FORGE_R01_ATHW_ANIM;

    moves_to_anims[12][SWAP_MOVE] = FORGE_A00_STND_ANIM;

    moves_to_anims[12][VICTORY_MOVE] = FORGE_Q10_TANT_ANIM;
    moves_to_anims[12][RISING_ATTACK_TRIANGLE] = FORGE_J00_GRND_ANIM;
    moves_to_anims[12][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[12][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[12][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[12][COUNTER1A_MOVE] = FORGE_P01_CNTR_ANIM;
    moves_to_anims[12][COUNTER1B_MOVE] = FORGE_P11_ACNT_ANIM;
    moves_to_anims[12][COUNTER1C_MOVE] = FORGE_P02_CNTR_ANIM;
    moves_to_anims[12][COUNTER2_MOVE] = SHARED_SL20_CNT_ANIM;
    moves_to_anims[12][COUNTER3_MOVE] = SHARED_SL00_CNT_ANIM;

    // juggernaut
    moves_to_anims[13][INTRO_MOVE] = JUGGERN_T00_NTRO_ANIM;
    moves_to_anims[13][IDLE_MOVE] = JUGGERN_A00_STND_ANIM;
    moves_to_anims[13][WALK_MOVE] = moves_to_anims[13][IDLE_MOVE];
    moves_to_anims[13][EVADE_MOVE] = moves_to_anims[13][IDLE_MOVE];
    moves_to_anims[13][CROUCH_MOVE] = JUGGERN_A10_CRCH_ANIM;
    moves_to_anims[13][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[13][JUMP_MOVE] = JUGGERN_F00_JMPU_ANIM;
    moves_to_anims[13][JUMPF_MOVE] = JUGGERN_F10_JMPF_ANIM;
    moves_to_anims[13][JUMPB_MOVE] = JUGGERN_F20_JMPB_ANIM;
    moves_to_anims[13][LAND_MOVE] = JUGGERN_F30_JMPL_ANIM;
    moves_to_anims[13][DROP_MOVE] = JUGGERN_A00_STND_ANIM;
    moves_to_anims[13][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[13][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[13][RUN_MOVE] = JUGGERN_A80_SRUN_ANIM;

    moves_to_anims[13][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[13][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[13][HIT_HIGHF_MOVE] = JUGGERN_B00_SRCF_ANIM;
    moves_to_anims[13][HIT_HIGHB_MOVE] = JUGGERN_B20_SRCF_ANIM;
    moves_to_anims[13][HIT_HIGHL_MOVE] = JUGGERN_B50_SRCL_ANIM;
    moves_to_anims[13][HIT_HIGHR_MOVE] = JUGGERN_B60_SRCL_ANIM;
    moves_to_anims[13][HIT_MIDF_MOVE] = JUGGERN_B20_SRCF_ANIM;
    moves_to_anims[13][HIT_MIDB_MOVE] = JUGGERN_B00_SRCF_ANIM;
    moves_to_anims[13][HIT_MIDL_MOVE] = JUGGERN_B60_SRCL_ANIM;
    moves_to_anims[13][HIT_MIDR_MOVE] = JUGGERN_B50_SRCL_ANIM;
    moves_to_anims[13][HIT_LOWF_MOVE] = JUGGERN_B30_SRCF_ANIM;
    moves_to_anims[13][HIT_LOWB_MOVE] = JUGGERN_B40_SRCB_ANIM;
    moves_to_anims[13][HIT_LOWL_MOVE] = JUGGERN_B70_SRCL_ANIM;
    moves_to_anims[13][HIT_LOWR_MOVE] = JUGGERN_B80_SRCR_ANIM;
    moves_to_anims[13][HIT_HIGH_HARDF_MOVE] = JUGGERN_B10_SRCF_ANIM;
    moves_to_anims[13][HIT_HIGH_HARDB_MOVE] = JUGGERN_B20_SRCF_ANIM;
    moves_to_anims[13][HIT_HIGH_HARDL_MOVE] = JUGGERN_B50_SRCL_ANIM;
    moves_to_anims[13][HIT_HIGH_HARDR_MOVE] = JUGGERN_B60_SRCL_ANIM;
    moves_to_anims[13][HIT_MID_HARDF_MOVE] = JUGGERN_B20_SRCF_ANIM;
    moves_to_anims[13][HIT_MID_HARDB_MOVE] = JUGGERN_B00_SRCF_ANIM;
    moves_to_anims[13][HIT_MID_HARDL_MOVE] = JUGGERN_B60_SRCL_ANIM;
    moves_to_anims[13][HIT_MID_HARDR_MOVE] = JUGGERN_B50_SRCL_ANIM;
    moves_to_anims[13][HIT_CROUCHF_MOVE] = JUGGERN_C00_CRCF_ANIM;
    moves_to_anims[13][HIT_CROUCHB_MOVE] = JUGGERN_C10_CRCF_ANIM;
    moves_to_anims[13][HIT_CROUCHL_MOVE] = JUGGERN_C20_CRCL_ANIM;
    moves_to_anims[13][HIT_CROUCHR_MOVE] = JUGGERN_C30_CRCL_ANIM;
    moves_to_anims[13][HIT_CROUCH_HARDF_MOVE] = JUGGERN_C00_CRCF_ANIM;
    moves_to_anims[13][HIT_CROUCH_HARDB_MOVE] = JUGGERN_C10_CRCF_ANIM;
    moves_to_anims[13][HIT_CROUCH_HARDL_MOVE] = JUGGERN_C20_CRCL_ANIM;
    moves_to_anims[13][HIT_CROUCH_HARDR_MOVE] = JUGGERN_C30_CRCL_ANIM;
    moves_to_anims[13][HIT_CROUCH_LOWF_MOVE] = JUGGERN_C10_CRCF_ANIM;
    moves_to_anims[13][HIT_CROUCH_LOWB_MOVE] = JUGGERN_C00_CRCF_ANIM;
    moves_to_anims[13][HIT_CROUCH_LOWL_MOVE] = JUGGERN_C30_CRCL_ANIM;
    moves_to_anims[13][HIT_CROUCH_LOWR_MOVE] = JUGGERN_C20_CRCL_ANIM;

    moves_to_anims[13][BLOCK_STAND_HIGHF_MOVE] = JUGGERN_D00_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_HIGHB_MOVE] = JUGGERN_D00_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_HIGHL_MOVE] = JUGGERN_D00_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_HIGHR_MOVE] = JUGGERN_D00_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_MIDF_MOVE] = JUGGERN_D10_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_MIDB_MOVE] = JUGGERN_D10_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_MIDL_MOVE] = JUGGERN_D10_SBLK_ANIM;
    moves_to_anims[13][BLOCK_STAND_MIDR_MOVE] = JUGGERN_D10_SBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_MIDF_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_MIDB_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_MIDL_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_MIDR_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_LOWF_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_LOWB_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_LOWL_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_CROUCH_LOWR_MOVE] = JUGGERN_E00_CBLK_ANIM;
    moves_to_anims[13][BLOCK_JUMPF_MOVE] = JUGGERN_D20_ABLK_ANIM;
    moves_to_anims[13][BLOCK_JUMPB_MOVE] = JUGGERN_D20_ABLK_ANIM;
    moves_to_anims[13][BLOCK_JUMPL_MOVE] = JUGGERN_D20_ABLK_ANIM;
    moves_to_anims[13][BLOCK_JUMPR_MOVE] = JUGGERN_D20_ABLK_ANIM;

    moves_to_anims[13][THROW_MISS_MOVE] = JUGGERN_R00_THRW_ANIM;
    moves_to_anims[13][AIR_THROW_MISS_MOVE] = JUGGERN_R01_ATHW_ANIM;

    moves_to_anims[13][SWAP_MOVE] = JUGGERN_A00_STND_ANIM;

    moves_to_anims[13][VICTORY_MOVE] = JUGGERN_Q10_TANT_ANIM;
    moves_to_anims[13][RISING_ATTACK_TRIANGLE] = JUGGERN_J00_GRND_ANIM;
    moves_to_anims[13][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[13][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[13][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[13][COUNTER1A_MOVE] = JUGGERN_P01_CNTR_ANIM;
    moves_to_anims[13][COUNTER1B_MOVE] = JUGGERN_P11_ACNT_ANIM;
    moves_to_anims[13][COUNTER1C_MOVE] = JUGGERN_P02_CNTR_ANIM;
    moves_to_anims[13][COUNTER2_MOVE] = JUGGERN_SLB0_CNT_ANIM;
    moves_to_anims[13][COUNTER3_MOVE] = JUGGERN_SLA0_CNT_ANIM;

    // psylocke
    moves_to_anims[14][INTRO_MOVE] = PSYLOCK_T00_NTRO_ANIM;
    moves_to_anims[14][IDLE_MOVE] = PSYLOCK_A00_STND_ANIM;
    moves_to_anims[14][WALK_MOVE] = moves_to_anims[14][IDLE_MOVE];
    moves_to_anims[14][EVADE_MOVE] = moves_to_anims[14][IDLE_MOVE];
    moves_to_anims[14][CROUCH_MOVE] = PSYLOCK_A10_CRCH_ANIM;
    moves_to_anims[14][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[14][JUMP_MOVE] = PSYLOCK_F00_JMPU_ANIM;
    moves_to_anims[14][JUMPF_MOVE] = PSYLOCK_F10_JMPF_ANIM;
    moves_to_anims[14][JUMPB_MOVE] = PSYLOCK_F20_JMPB_ANIM;
    moves_to_anims[14][LAND_MOVE] = PSYLOCK_F30_JMPL_ANIM;
    moves_to_anims[14][DROP_MOVE] = PSYLOCK_A00_STND_ANIM;
    moves_to_anims[14][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[14][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[14][RUN_MOVE] = PSYLOCK_A80_SRUN_ANIM;

    moves_to_anims[14][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[14][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[14][HIT_HIGHF_MOVE] = PSYLOCK_B00_SRCF_ANIM;
    moves_to_anims[14][HIT_HIGHB_MOVE] = PSYLOCK_B20_SRCF_ANIM;
    moves_to_anims[14][HIT_HIGHL_MOVE] = PSYLOCK_B50_SRCL_ANIM;
    moves_to_anims[14][HIT_HIGHR_MOVE] = PSYLOCK_B60_SRCL_ANIM;
    moves_to_anims[14][HIT_MIDF_MOVE] = PSYLOCK_B20_SRCF_ANIM;
    moves_to_anims[14][HIT_MIDB_MOVE] = PSYLOCK_B00_SRCF_ANIM;
    moves_to_anims[14][HIT_MIDL_MOVE] = PSYLOCK_B60_SRCL_ANIM;
    moves_to_anims[14][HIT_MIDR_MOVE] = PSYLOCK_B50_SRCL_ANIM;
    moves_to_anims[14][HIT_LOWF_MOVE] = PSYLOCK_B30_SRCF_ANIM;
    moves_to_anims[14][HIT_LOWB_MOVE] = PSYLOCK_B40_SRCB_ANIM;
    moves_to_anims[14][HIT_LOWL_MOVE] = PSYLOCK_B70_SRCL_ANIM;
    moves_to_anims[14][HIT_LOWR_MOVE] = PSYLOCK_B80_SRCR_ANIM;
    moves_to_anims[14][HIT_HIGH_HARDF_MOVE] = PSYLOCK_B10_SRCF_ANIM;
    moves_to_anims[14][HIT_HIGH_HARDB_MOVE] = PSYLOCK_B20_SRCF_ANIM;
    moves_to_anims[14][HIT_HIGH_HARDL_MOVE] = PSYLOCK_B50_SRCL_ANIM;
    moves_to_anims[14][HIT_HIGH_HARDR_MOVE] = PSYLOCK_B60_SRCL_ANIM;
    moves_to_anims[14][HIT_MID_HARDF_MOVE] = PSYLOCK_B20_SRCF_ANIM;
    moves_to_anims[14][HIT_MID_HARDB_MOVE] = PSYLOCK_B00_SRCF_ANIM;
    moves_to_anims[14][HIT_MID_HARDL_MOVE] = PSYLOCK_B60_SRCL_ANIM;
    moves_to_anims[14][HIT_MID_HARDR_MOVE] = PSYLOCK_B50_SRCL_ANIM;
    moves_to_anims[14][HIT_CROUCHF_MOVE] = PSYLOCK_C00_CRCF_ANIM;
    moves_to_anims[14][HIT_CROUCHB_MOVE] = PSYLOCK_C10_CRCF_ANIM;
    moves_to_anims[14][HIT_CROUCHL_MOVE] = PSYLOCK_C20_CRCL_ANIM;
    moves_to_anims[14][HIT_CROUCHR_MOVE] = PSYLOCK_C30_CRCL_ANIM;
    moves_to_anims[14][HIT_CROUCH_HARDF_MOVE] = PSYLOCK_C00_CRCF_ANIM;
    moves_to_anims[14][HIT_CROUCH_HARDB_MOVE] = PSYLOCK_C10_CRCF_ANIM;
    moves_to_anims[14][HIT_CROUCH_HARDL_MOVE] = PSYLOCK_C20_CRCL_ANIM;
    moves_to_anims[14][HIT_CROUCH_HARDR_MOVE] = PSYLOCK_C30_CRCL_ANIM;
    moves_to_anims[14][HIT_CROUCH_LOWF_MOVE] = PSYLOCK_C10_CRCF_ANIM;
    moves_to_anims[14][HIT_CROUCH_LOWB_MOVE] = PSYLOCK_C00_CRCF_ANIM;
    moves_to_anims[14][HIT_CROUCH_LOWL_MOVE] = PSYLOCK_C30_CRCL_ANIM;
    moves_to_anims[14][HIT_CROUCH_LOWR_MOVE] = PSYLOCK_C20_CRCL_ANIM;

    moves_to_anims[14][BLOCK_STAND_HIGHF_MOVE] = PSYLOCK_D00_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_HIGHB_MOVE] = PSYLOCK_D00_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_HIGHL_MOVE] = PSYLOCK_D00_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_HIGHR_MOVE] = PSYLOCK_D00_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_MIDF_MOVE] = PSYLOCK_D10_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_MIDB_MOVE] = PSYLOCK_D10_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_MIDL_MOVE] = PSYLOCK_D10_SBLK_ANIM;
    moves_to_anims[14][BLOCK_STAND_MIDR_MOVE] = PSYLOCK_D10_SBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_MIDF_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_MIDB_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_MIDL_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_MIDR_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_LOWF_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_LOWB_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_LOWL_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_CROUCH_LOWR_MOVE] = PSYLOCK_E00_CBLK_ANIM;
    moves_to_anims[14][BLOCK_JUMPF_MOVE] = PSYLOCK_D20_ABLK_ANIM;
    moves_to_anims[14][BLOCK_JUMPB_MOVE] = PSYLOCK_D20_ABLK_ANIM;
    moves_to_anims[14][BLOCK_JUMPL_MOVE] = PSYLOCK_D20_ABLK_ANIM;
    moves_to_anims[14][BLOCK_JUMPR_MOVE] = PSYLOCK_D20_ABLK_ANIM;

    moves_to_anims[14][THROW_MISS_MOVE] = PSYLOCK_R00_THRW_ANIM;
    moves_to_anims[14][AIR_THROW_MISS_MOVE] = PSYLOCK_R01_ATHW_ANIM;

    moves_to_anims[14][SWAP_MOVE] = PSYLOCK_A00_STND_ANIM;

    moves_to_anims[14][VICTORY_MOVE] = PSYLOCK_Q10_TANT_ANIM;
    moves_to_anims[14][RISING_ATTACK_TRIANGLE] = PSYLOCK_J00_GRND_ANIM;
    moves_to_anims[14][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[14][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[14][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[14][COUNTER1A_MOVE] = PSYLOCK_P01_CNTR_ANIM;
    moves_to_anims[14][COUNTER1B_MOVE] = PSYLOCK_P11_ACNT_ANIM;
    moves_to_anims[14][COUNTER1C_MOVE] = PSYLOCK_P02_CNTR_ANIM;
    moves_to_anims[14][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[14][COUNTER3_MOVE] = SHARED_SL40_CNT_ANIM;

    // havok
    moves_to_anims[15][INTRO_MOVE] = HAVOK_T00_NTRO_ANIM;
    moves_to_anims[15][IDLE_MOVE] = HAVOK_A00_STND_ANIM;
    moves_to_anims[15][WALK_MOVE] = moves_to_anims[15][IDLE_MOVE];
    moves_to_anims[15][EVADE_MOVE] = moves_to_anims[15][IDLE_MOVE];
    moves_to_anims[15][CROUCH_MOVE] = HAVOK_A10_CRCH_ANIM;
    moves_to_anims[15][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[15][JUMP_MOVE] = HAVOK_F00_JMPU_ANIM;
    moves_to_anims[15][JUMPF_MOVE] = HAVOK_F10_JMPF_ANIM;
    moves_to_anims[15][JUMPB_MOVE] = HAVOK_F20_JMPB_ANIM;
    moves_to_anims[15][LAND_MOVE] = HAVOK_F30_JMPL_ANIM;
    moves_to_anims[15][DROP_MOVE] = HAVOK_A00_STND_ANIM;
    moves_to_anims[15][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[15][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[15][RUN_MOVE] = HAVOK_A80_SRUN_ANIM;

    moves_to_anims[15][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[15][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[15][HIT_HIGHF_MOVE] = HAVOK_B00_SRCF_ANIM;
    moves_to_anims[15][HIT_HIGHB_MOVE] = HAVOK_B20_SRCF_ANIM;
    moves_to_anims[15][HIT_HIGHL_MOVE] = HAVOK_B50_SRCL_ANIM;
    moves_to_anims[15][HIT_HIGHR_MOVE] = HAVOK_B60_SRCL_ANIM;
    moves_to_anims[15][HIT_MIDF_MOVE] = HAVOK_B20_SRCF_ANIM;
    moves_to_anims[15][HIT_MIDB_MOVE] = HAVOK_B00_SRCF_ANIM;
    moves_to_anims[15][HIT_MIDL_MOVE] = HAVOK_B60_SRCL_ANIM;
    moves_to_anims[15][HIT_MIDR_MOVE] = HAVOK_B50_SRCL_ANIM;
    moves_to_anims[15][HIT_LOWF_MOVE] = HAVOK_B30_SRCF_ANIM;
    moves_to_anims[15][HIT_LOWB_MOVE] = HAVOK_B40_SRCB_ANIM;
    moves_to_anims[15][HIT_LOWL_MOVE] = HAVOK_B70_SRCL_ANIM;
    moves_to_anims[15][HIT_LOWR_MOVE] = HAVOK_B80_SRCR_ANIM;
    moves_to_anims[15][HIT_HIGH_HARDF_MOVE] = HAVOK_B10_SRCF_ANIM;
    moves_to_anims[15][HIT_HIGH_HARDB_MOVE] = HAVOK_B20_SRCF_ANIM;
    moves_to_anims[15][HIT_HIGH_HARDL_MOVE] = HAVOK_B50_SRCL_ANIM;
    moves_to_anims[15][HIT_HIGH_HARDR_MOVE] = HAVOK_B60_SRCL_ANIM;
    moves_to_anims[15][HIT_MID_HARDF_MOVE] = HAVOK_B20_SRCF_ANIM;
    moves_to_anims[15][HIT_MID_HARDB_MOVE] = HAVOK_B00_SRCF_ANIM;
    moves_to_anims[15][HIT_MID_HARDL_MOVE] = HAVOK_B60_SRCL_ANIM;
    moves_to_anims[15][HIT_MID_HARDR_MOVE] = HAVOK_B50_SRCL_ANIM;
    moves_to_anims[15][HIT_CROUCHF_MOVE] = HAVOK_C00_CRCF_ANIM;
    moves_to_anims[15][HIT_CROUCHB_MOVE] = HAVOK_C10_CRCF_ANIM;
    moves_to_anims[15][HIT_CROUCHL_MOVE] = HAVOK_C20_CRCL_ANIM;
    moves_to_anims[15][HIT_CROUCHR_MOVE] = HAVOK_C30_CRCL_ANIM;
    moves_to_anims[15][HIT_CROUCH_HARDF_MOVE] = HAVOK_C00_CRCF_ANIM;
    moves_to_anims[15][HIT_CROUCH_HARDB_MOVE] = HAVOK_C10_CRCF_ANIM;
    moves_to_anims[15][HIT_CROUCH_HARDL_MOVE] = HAVOK_C20_CRCL_ANIM;
    moves_to_anims[15][HIT_CROUCH_HARDR_MOVE] = HAVOK_C30_CRCL_ANIM;
    moves_to_anims[15][HIT_CROUCH_LOWF_MOVE] = HAVOK_C10_CRCF_ANIM;
    moves_to_anims[15][HIT_CROUCH_LOWB_MOVE] = HAVOK_C00_CRCF_ANIM;
    moves_to_anims[15][HIT_CROUCH_LOWL_MOVE] = HAVOK_C30_CRCL_ANIM;
    moves_to_anims[15][HIT_CROUCH_LOWR_MOVE] = HAVOK_C20_CRCL_ANIM;

    moves_to_anims[15][BLOCK_STAND_HIGHF_MOVE] = HAVOK_D00_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_HIGHB_MOVE] = HAVOK_D00_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_HIGHL_MOVE] = HAVOK_D00_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_HIGHR_MOVE] = HAVOK_D00_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_MIDF_MOVE] = HAVOK_D10_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_MIDB_MOVE] = HAVOK_D10_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_MIDL_MOVE] = HAVOK_D10_SBLK_ANIM;
    moves_to_anims[15][BLOCK_STAND_MIDR_MOVE] = HAVOK_D10_SBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_MIDF_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_MIDB_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_MIDL_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_MIDR_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_LOWF_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_LOWB_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_LOWL_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_CROUCH_LOWR_MOVE] = HAVOK_E00_CBLK_ANIM;
    moves_to_anims[15][BLOCK_JUMPF_MOVE] = HAVOK_D20_ABLK_ANIM;
    moves_to_anims[15][BLOCK_JUMPB_MOVE] = HAVOK_D20_ABLK_ANIM;
    moves_to_anims[15][BLOCK_JUMPL_MOVE] = HAVOK_D20_ABLK_ANIM;
    moves_to_anims[15][BLOCK_JUMPR_MOVE] = HAVOK_D20_ABLK_ANIM;

    moves_to_anims[15][THROW_MISS_MOVE] = HAVOK_R00_THRW_ANIM;
    moves_to_anims[15][AIR_THROW_MISS_MOVE] = HAVOK_R01_ATHW_ANIM;

    moves_to_anims[15][SWAP_MOVE] = HAVOK_A00_STND_ANIM;

    moves_to_anims[15][VICTORY_MOVE] = HAVOK_Q10_TANT_ANIM;
    moves_to_anims[15][RISING_ATTACK_TRIANGLE] = HAVOK_J00_GRND_ANIM;
    moves_to_anims[15][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[15][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[15][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[15][COUNTER1A_MOVE] = HAVOK_P01_CNTR_ANIM;
    moves_to_anims[15][COUNTER1B_MOVE] = HAVOK_P11_ACNT_ANIM;
    moves_to_anims[15][COUNTER1C_MOVE] = HAVOK_P02_CNTR_ANIM;
    moves_to_anims[15][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[15][COUNTER3_MOVE] = SHARED_SL00_CNT_ANIM;

    // lady deathstrike
    moves_to_anims[16][INTRO_MOVE] = LADYDEA_T00_NTRO_ANIM;
    moves_to_anims[16][IDLE_MOVE] = LADYDEA_A00_STND_ANIM;
    moves_to_anims[16][WALK_MOVE] = moves_to_anims[16][IDLE_MOVE];
    moves_to_anims[16][EVADE_MOVE] = moves_to_anims[16][IDLE_MOVE];
    moves_to_anims[16][CROUCH_MOVE] = LADYDEA_A10_CRCH_ANIM;
    moves_to_anims[16][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[16][JUMP_MOVE] = LADYDEA_F00_JMPU_ANIM;
    moves_to_anims[16][JUMPF_MOVE] = LADYDEA_F10_JMPF_ANIM;
    moves_to_anims[16][JUMPB_MOVE] = LADYDEA_F20_JMPB_ANIM;
    moves_to_anims[16][LAND_MOVE] = LADYDEA_F30_JMPL_ANIM;
    moves_to_anims[16][DROP_MOVE] = LADYDEA_A00_STND_ANIM;
    moves_to_anims[16][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[16][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[16][RUN_MOVE] = LADYDEA_A80_SRUN_ANIM;

    moves_to_anims[16][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[16][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[16][HIT_HIGHF_MOVE] = LADYDEA_B00_SRCF_ANIM;
    moves_to_anims[16][HIT_HIGHB_MOVE] = LADYDEA_B20_SRCF_ANIM;
    moves_to_anims[16][HIT_HIGHL_MOVE] = LADYDEA_B50_SRCL_ANIM;
    moves_to_anims[16][HIT_HIGHR_MOVE] = LADYDEA_B60_SRCL_ANIM;
    moves_to_anims[16][HIT_MIDF_MOVE] = LADYDEA_B20_SRCF_ANIM;
    moves_to_anims[16][HIT_MIDB_MOVE] = LADYDEA_B00_SRCF_ANIM;
    moves_to_anims[16][HIT_MIDL_MOVE] = LADYDEA_B60_SRCL_ANIM;
    moves_to_anims[16][HIT_MIDR_MOVE] = LADYDEA_B50_SRCL_ANIM;
    moves_to_anims[16][HIT_LOWF_MOVE] = LADYDEA_B30_SRCF_ANIM;
    moves_to_anims[16][HIT_LOWB_MOVE] = LADYDEA_B40_SRCB_ANIM;
    moves_to_anims[16][HIT_LOWL_MOVE] = LADYDEA_B70_SRCL_ANIM;
    moves_to_anims[16][HIT_LOWR_MOVE] = LADYDEA_B80_SRCR_ANIM;
    moves_to_anims[16][HIT_HIGH_HARDF_MOVE] = LADYDEA_B10_SRCF_ANIM;
    moves_to_anims[16][HIT_HIGH_HARDB_MOVE] = LADYDEA_B20_SRCF_ANIM;
    moves_to_anims[16][HIT_HIGH_HARDL_MOVE] = LADYDEA_B50_SRCL_ANIM;
    moves_to_anims[16][HIT_HIGH_HARDR_MOVE] = LADYDEA_B60_SRCL_ANIM;
    moves_to_anims[16][HIT_MID_HARDF_MOVE] = LADYDEA_B20_SRCF_ANIM;
    moves_to_anims[16][HIT_MID_HARDB_MOVE] = LADYDEA_B00_SRCF_ANIM;
    moves_to_anims[16][HIT_MID_HARDL_MOVE] = LADYDEA_B60_SRCL_ANIM;
    moves_to_anims[16][HIT_MID_HARDR_MOVE] = LADYDEA_B50_SRCL_ANIM;
    moves_to_anims[16][HIT_CROUCHF_MOVE] = LADYDEA_C00_CRCF_ANIM;
    moves_to_anims[16][HIT_CROUCHB_MOVE] = LADYDEA_C10_CRCF_ANIM;
    moves_to_anims[16][HIT_CROUCHL_MOVE] = LADYDEA_C20_CRCL_ANIM;
    moves_to_anims[16][HIT_CROUCHR_MOVE] = LADYDEA_C30_CRCL_ANIM;
    moves_to_anims[16][HIT_CROUCH_HARDF_MOVE] = LADYDEA_C00_CRCF_ANIM;
    moves_to_anims[16][HIT_CROUCH_HARDB_MOVE] = LADYDEA_C10_CRCF_ANIM;
    moves_to_anims[16][HIT_CROUCH_HARDL_MOVE] = LADYDEA_C20_CRCL_ANIM;
    moves_to_anims[16][HIT_CROUCH_HARDR_MOVE] = LADYDEA_C30_CRCL_ANIM;
    moves_to_anims[16][HIT_CROUCH_LOWF_MOVE] = LADYDEA_C10_CRCF_ANIM;
    moves_to_anims[16][HIT_CROUCH_LOWB_MOVE] = LADYDEA_C00_CRCF_ANIM;
    moves_to_anims[16][HIT_CROUCH_LOWL_MOVE] = LADYDEA_C30_CRCL_ANIM;
    moves_to_anims[16][HIT_CROUCH_LOWR_MOVE] = LADYDEA_C20_CRCL_ANIM;

    moves_to_anims[16][BLOCK_STAND_HIGHF_MOVE] = LADYDEA_D00_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_HIGHB_MOVE] = LADYDEA_D00_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_HIGHL_MOVE] = LADYDEA_D00_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_HIGHR_MOVE] = LADYDEA_D00_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_MIDF_MOVE] = LADYDEA_D10_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_MIDB_MOVE] = LADYDEA_D10_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_MIDL_MOVE] = LADYDEA_D10_SBLK_ANIM;
    moves_to_anims[16][BLOCK_STAND_MIDR_MOVE] = LADYDEA_D10_SBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_MIDF_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_MIDB_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_MIDL_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_MIDR_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_LOWF_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_LOWB_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_LOWL_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_CROUCH_LOWR_MOVE] = LADYDEA_E00_CBLK_ANIM;
    moves_to_anims[16][BLOCK_JUMPF_MOVE] = LADYDEA_D20_ABLK_ANIM;
    moves_to_anims[16][BLOCK_JUMPB_MOVE] = LADYDEA_D20_ABLK_ANIM;
    moves_to_anims[16][BLOCK_JUMPL_MOVE] = LADYDEA_D20_ABLK_ANIM;
    moves_to_anims[16][BLOCK_JUMPR_MOVE] = LADYDEA_D20_ABLK_ANIM;

    moves_to_anims[16][THROW_MISS_MOVE] = LADYDEA_R00_THRW_ANIM;
    moves_to_anims[16][AIR_THROW_MISS_MOVE] = LADYDEA_R01_ATHW_ANIM;

    moves_to_anims[16][SWAP_MOVE] = LADYDEA_A00_STND_ANIM;

    moves_to_anims[16][VICTORY_MOVE] = LADYDEA_Q10_TANT_ANIM;
    moves_to_anims[16][RISING_ATTACK_TRIANGLE] = LADYDEA_J00_GRND_ANIM;
    moves_to_anims[16][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[16][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[16][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[16][COUNTER1A_MOVE] = LADYDEA_P01_CNTR_ANIM;
    moves_to_anims[16][COUNTER1B_MOVE] = LADYDEA_P11_ACNT_ANIM;
    moves_to_anims[16][COUNTER1C_MOVE] = LADYDEA_P02_CNTR_ANIM;
    moves_to_anims[16][COUNTER2_MOVE] = SHARED_SL20_CNT_ANIM;
    moves_to_anims[16][COUNTER3_MOVE] = SHARED_SL40_CNT_ANIM;

    // psylocke in black
    moves_to_anims[17][INTRO_MOVE] = BPSYLOC_T00_NTRO_ANIM;
    moves_to_anims[17][IDLE_MOVE] = BPSYLOC_A00_STND_ANIM;
    moves_to_anims[17][WALK_MOVE] = moves_to_anims[17][IDLE_MOVE];
    moves_to_anims[17][EVADE_MOVE] = moves_to_anims[17][IDLE_MOVE];
    moves_to_anims[17][CROUCH_MOVE] = BPSYLOC_A10_CRCH_ANIM;
    moves_to_anims[17][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[17][JUMP_MOVE] = BPSYLOC_F00_JMPU_ANIM;
    moves_to_anims[17][JUMPF_MOVE] = BPSYLOC_F10_JMPF_ANIM;
    moves_to_anims[17][JUMPB_MOVE] = BPSYLOC_F20_JMPB_ANIM;
    moves_to_anims[17][LAND_MOVE] = BPSYLOC_F30_JMPL_ANIM;
    moves_to_anims[17][DROP_MOVE] = BPSYLOC_A00_STND_ANIM;
    moves_to_anims[17][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[17][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[17][RUN_MOVE] = BPSYLOC_A80_SRUN_ANIM;

    moves_to_anims[17][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[17][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[17][HIT_HIGHF_MOVE] = BPSYLOC_B00_SRCF_ANIM;
    moves_to_anims[17][HIT_HIGHB_MOVE] = BPSYLOC_B20_SRCF_ANIM;
    moves_to_anims[17][HIT_HIGHL_MOVE] = BPSYLOC_B50_SRCL_ANIM;
    moves_to_anims[17][HIT_HIGHR_MOVE] = BPSYLOC_B60_SRCL_ANIM;
    moves_to_anims[17][HIT_MIDF_MOVE] = BPSYLOC_B20_SRCF_ANIM;
    moves_to_anims[17][HIT_MIDB_MOVE] = BPSYLOC_B00_SRCF_ANIM;
    moves_to_anims[17][HIT_MIDL_MOVE] = BPSYLOC_B60_SRCL_ANIM;
    moves_to_anims[17][HIT_MIDR_MOVE] = BPSYLOC_B50_SRCL_ANIM;
    moves_to_anims[17][HIT_LOWF_MOVE] = BPSYLOC_B30_SRCF_ANIM;
    moves_to_anims[17][HIT_LOWB_MOVE] = BPSYLOC_B40_SRCB_ANIM;
    moves_to_anims[17][HIT_LOWL_MOVE] = BPSYLOC_B70_SRCL_ANIM;
    moves_to_anims[17][HIT_LOWR_MOVE] = BPSYLOC_B80_SRCR_ANIM;
    moves_to_anims[17][HIT_HIGH_HARDF_MOVE] = BPSYLOC_B10_SRCF_ANIM;
    moves_to_anims[17][HIT_HIGH_HARDB_MOVE] = BPSYLOC_B20_SRCF_ANIM;
    moves_to_anims[17][HIT_HIGH_HARDL_MOVE] = BPSYLOC_B50_SRCL_ANIM;
    moves_to_anims[17][HIT_HIGH_HARDR_MOVE] = BPSYLOC_B60_SRCL_ANIM;
    moves_to_anims[17][HIT_MID_HARDF_MOVE] = BPSYLOC_B20_SRCF_ANIM;
    moves_to_anims[17][HIT_MID_HARDB_MOVE] = BPSYLOC_B00_SRCF_ANIM;
    moves_to_anims[17][HIT_MID_HARDL_MOVE] = BPSYLOC_B60_SRCL_ANIM;
    moves_to_anims[17][HIT_MID_HARDR_MOVE] = BPSYLOC_B50_SRCL_ANIM;
    moves_to_anims[17][HIT_CROUCHF_MOVE] = BPSYLOC_C00_CRCF_ANIM;
    moves_to_anims[17][HIT_CROUCHB_MOVE] = BPSYLOC_C10_CRCF_ANIM;
    moves_to_anims[17][HIT_CROUCHL_MOVE] = BPSYLOC_C20_CRCL_ANIM;
    moves_to_anims[17][HIT_CROUCHR_MOVE] = BPSYLOC_C30_CRCL_ANIM;
    moves_to_anims[17][HIT_CROUCH_HARDF_MOVE] = BPSYLOC_C00_CRCF_ANIM;
    moves_to_anims[17][HIT_CROUCH_HARDB_MOVE] = BPSYLOC_C10_CRCF_ANIM;
    moves_to_anims[17][HIT_CROUCH_HARDL_MOVE] = BPSYLOC_C20_CRCL_ANIM;
    moves_to_anims[17][HIT_CROUCH_HARDR_MOVE] = BPSYLOC_C30_CRCL_ANIM;
    moves_to_anims[17][HIT_CROUCH_LOWF_MOVE] = BPSYLOC_C10_CRCF_ANIM;
    moves_to_anims[17][HIT_CROUCH_LOWB_MOVE] = BPSYLOC_C00_CRCF_ANIM;
    moves_to_anims[17][HIT_CROUCH_LOWL_MOVE] = BPSYLOC_C30_CRCL_ANIM;
    moves_to_anims[17][HIT_CROUCH_LOWR_MOVE] = BPSYLOC_C20_CRCL_ANIM;

    moves_to_anims[17][BLOCK_STAND_HIGHF_MOVE] = BPSYLOC_D00_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_HIGHB_MOVE] = BPSYLOC_D00_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_HIGHL_MOVE] = BPSYLOC_D00_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_HIGHR_MOVE] = BPSYLOC_D00_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_MIDF_MOVE] = BPSYLOC_D10_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_MIDB_MOVE] = BPSYLOC_D10_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_MIDL_MOVE] = BPSYLOC_D10_SBLK_ANIM;
    moves_to_anims[17][BLOCK_STAND_MIDR_MOVE] = BPSYLOC_D10_SBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_MIDF_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_MIDB_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_MIDL_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_MIDR_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_LOWF_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_LOWB_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_LOWL_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_CROUCH_LOWR_MOVE] = BPSYLOC_E00_CBLK_ANIM;
    moves_to_anims[17][BLOCK_JUMPF_MOVE] = BPSYLOC_D20_ABLK_ANIM;
    moves_to_anims[17][BLOCK_JUMPB_MOVE] = BPSYLOC_D20_ABLK_ANIM;
    moves_to_anims[17][BLOCK_JUMPL_MOVE] = BPSYLOC_D20_ABLK_ANIM;
    moves_to_anims[17][BLOCK_JUMPR_MOVE] = BPSYLOC_D20_ABLK_ANIM;

    moves_to_anims[17][THROW_MISS_MOVE] = BPSYLOC_R00_THRW_ANIM;
    moves_to_anims[17][AIR_THROW_MISS_MOVE] = BPSYLOC_R10_THRW_ANIM;

    moves_to_anims[17][SWAP_MOVE] = BPSYLOC_A00_STND_ANIM;

    moves_to_anims[17][VICTORY_MOVE] = BPSYLOC_Q10_TANT_ANIM;
    moves_to_anims[17][RISING_ATTACK_TRIANGLE] = BPSYLOC_J00_GRND_ANIM;
    moves_to_anims[17][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[17][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[17][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[17][COUNTER1A_MOVE] = BPSYLOC_P01_CNTR_ANIM;
    moves_to_anims[17][COUNTER1B_MOVE] = BPSYLOC_P11_ACNT_ANIM;
    moves_to_anims[17][COUNTER1C_MOVE] = BPSYLOC_P02_CNTR_ANIM;
    moves_to_anims[17][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[17][COUNTER3_MOVE] = SHARED_SL10_CNT_ANIM;

    // bishop
    moves_to_anims[18][INTRO_MOVE] = BISHOP_T00_NTRO_ANIM;
    moves_to_anims[18][IDLE_MOVE] = BISHOP_A00_STND_ANIM;
    moves_to_anims[18][WALK_MOVE] = moves_to_anims[18][IDLE_MOVE];
    moves_to_anims[18][EVADE_MOVE] = moves_to_anims[18][IDLE_MOVE];
    moves_to_anims[18][CROUCH_MOVE] = BISHOP_A10_CRCH_ANIM;
    moves_to_anims[18][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[18][JUMP_MOVE] = BISHOP_F00_JMPU_ANIM;
    moves_to_anims[18][JUMPF_MOVE] = BISHOP_F10_JMPF_ANIM;
    moves_to_anims[18][JUMPB_MOVE] = BISHOP_F20_JMPB_ANIM;
    moves_to_anims[18][LAND_MOVE] = BISHOP_F30_JMPL_ANIM;
    moves_to_anims[18][DROP_MOVE] = BISHOP_A00_STND_ANIM;
    moves_to_anims[18][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[18][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[18][RUN_MOVE] = BISHOP_A80_SRUN_ANIM;

    moves_to_anims[18][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[18][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[18][HIT_HIGHF_MOVE] = BISHOP_B00_SRCF_ANIM;
    moves_to_anims[18][HIT_HIGHB_MOVE] = BISHOP_B20_SRCF_ANIM;
    moves_to_anims[18][HIT_HIGHL_MOVE] = BISHOP_B50_SRCL_ANIM;
    moves_to_anims[18][HIT_HIGHR_MOVE] = BISHOP_B60_SRCL_ANIM;
    moves_to_anims[18][HIT_MIDF_MOVE] = BISHOP_B20_SRCF_ANIM;
    moves_to_anims[18][HIT_MIDB_MOVE] = BISHOP_B00_SRCF_ANIM;
    moves_to_anims[18][HIT_MIDL_MOVE] = BISHOP_B60_SRCL_ANIM;
    moves_to_anims[18][HIT_MIDR_MOVE] = BISHOP_B50_SRCL_ANIM;
    moves_to_anims[18][HIT_LOWF_MOVE] = BISHOP_B30_SRCF_ANIM;
    moves_to_anims[18][HIT_LOWB_MOVE] = BISHOP_B40_SRCB_ANIM;
    moves_to_anims[18][HIT_LOWL_MOVE] = BISHOP_B70_SRCL_ANIM;
    moves_to_anims[18][HIT_LOWR_MOVE] = BISHOP_B80_SRCR_ANIM;
    moves_to_anims[18][HIT_HIGH_HARDF_MOVE] = BISHOP_B10_SRCF_ANIM;
    moves_to_anims[18][HIT_HIGH_HARDB_MOVE] = BISHOP_B20_SRCF_ANIM;
    moves_to_anims[18][HIT_HIGH_HARDL_MOVE] = BISHOP_B50_SRCL_ANIM;
    moves_to_anims[18][HIT_HIGH_HARDR_MOVE] = BISHOP_B60_SRCL_ANIM;
    moves_to_anims[18][HIT_MID_HARDF_MOVE] = BISHOP_B20_SRCF_ANIM;
    moves_to_anims[18][HIT_MID_HARDB_MOVE] = BISHOP_B00_SRCF_ANIM;
    moves_to_anims[18][HIT_MID_HARDL_MOVE] = BISHOP_B60_SRCL_ANIM;
    moves_to_anims[18][HIT_MID_HARDR_MOVE] = BISHOP_B50_SRCL_ANIM;
    moves_to_anims[18][HIT_CROUCHF_MOVE] = BISHOP_C00_CRCF_ANIM;
    moves_to_anims[18][HIT_CROUCHB_MOVE] = BISHOP_C10_CRCF_ANIM;
    moves_to_anims[18][HIT_CROUCHL_MOVE] = BISHOP_C20_CRCL_ANIM;
    moves_to_anims[18][HIT_CROUCHR_MOVE] = BISHOP_C30_CRCL_ANIM;
    moves_to_anims[18][HIT_CROUCH_HARDF_MOVE] = BISHOP_C00_CRCF_ANIM;
    moves_to_anims[18][HIT_CROUCH_HARDB_MOVE] = BISHOP_C10_CRCF_ANIM;
    moves_to_anims[18][HIT_CROUCH_HARDL_MOVE] = BISHOP_C20_CRCL_ANIM;
    moves_to_anims[18][HIT_CROUCH_HARDR_MOVE] = BISHOP_C30_CRCL_ANIM;
    moves_to_anims[18][HIT_CROUCH_LOWF_MOVE] = BISHOP_C10_CRCF_ANIM;
    moves_to_anims[18][HIT_CROUCH_LOWB_MOVE] = BISHOP_C00_CRCF_ANIM;
    moves_to_anims[18][HIT_CROUCH_LOWL_MOVE] = BISHOP_C30_CRCL_ANIM;
    moves_to_anims[18][HIT_CROUCH_LOWR_MOVE] = BISHOP_C20_CRCL_ANIM;

    moves_to_anims[18][BLOCK_STAND_HIGHF_MOVE] = BISHOP_D00_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_HIGHB_MOVE] = BISHOP_D00_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_HIGHL_MOVE] = BISHOP_D00_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_HIGHR_MOVE] = BISHOP_D00_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_MIDF_MOVE] = BISHOP_D10_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_MIDB_MOVE] = BISHOP_D10_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_MIDL_MOVE] = BISHOP_D10_SBLK_ANIM;
    moves_to_anims[18][BLOCK_STAND_MIDR_MOVE] = BISHOP_D10_SBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_MIDF_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_MIDB_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_MIDL_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_MIDR_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_LOWF_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_LOWB_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_LOWL_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_CROUCH_LOWR_MOVE] = BISHOP_E00_CBLK_ANIM;
    moves_to_anims[18][BLOCK_JUMPF_MOVE] = BISHOP_D20_ABLK_ANIM;
    moves_to_anims[18][BLOCK_JUMPB_MOVE] = BISHOP_D20_ABLK_ANIM;
    moves_to_anims[18][BLOCK_JUMPL_MOVE] = BISHOP_D20_ABLK_ANIM;
    moves_to_anims[18][BLOCK_JUMPR_MOVE] = BISHOP_D20_ABLK_ANIM;

    moves_to_anims[18][THROW_MISS_MOVE] = BISHOP_R00_THRW_ANIM;
    moves_to_anims[18][AIR_THROW_MISS_MOVE] = BISHOP_R01_ATHW_ANIM;

    moves_to_anims[18][SWAP_MOVE] = BISHOP_A00_STND_ANIM;

    moves_to_anims[18][VICTORY_MOVE] = BISHOP_Q10_TANT_ANIM;
    moves_to_anims[18][RISING_ATTACK_TRIANGLE] = BISHOP_J00_GRND_ANIM;
    moves_to_anims[18][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[18][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[18][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[18][COUNTER1A_MOVE] = BISHOP_P01_CNTR_ANIM;
    moves_to_anims[18][COUNTER1B_MOVE] = BISHOP_P11_ACNT_ANIM;
    moves_to_anims[18][COUNTER1C_MOVE] = BISHOP_P02_CNTR_ANIM;
    moves_to_anims[18][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[18][COUNTER3_MOVE] = SHARED_SL10_CNT_ANIM;

    // dark phoenix
    moves_to_anims[19][INTRO_MOVE] = DARKPHO_T00_NTRO_ANIM;
    moves_to_anims[19][IDLE_MOVE] = DARKPHO_A00_STND_ANIM;
    moves_to_anims[19][WALK_MOVE] = moves_to_anims[19][IDLE_MOVE];
    moves_to_anims[19][EVADE_MOVE] = moves_to_anims[19][IDLE_MOVE];
    moves_to_anims[19][CROUCH_MOVE] = DARKPHO_A10_CRCH_ANIM;
    moves_to_anims[19][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[19][JUMP_MOVE] = DARKPHO_F00_JMPU_ANIM;
    moves_to_anims[19][JUMPF_MOVE] = DARKPHO_F10_JMPF_ANIM;
    moves_to_anims[19][JUMPB_MOVE] = DARKPHO_F20_JMPB_ANIM;
    moves_to_anims[19][LAND_MOVE] = DARKPHO_F30_JMPL_ANIM;
    moves_to_anims[19][DROP_MOVE] = DARKPHO_A00_STND_ANIM;
    moves_to_anims[19][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[19][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[19][RUN_MOVE] = DARKPHO_A80_SRUN_ANIM;

    moves_to_anims[19][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[19][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[19][HIT_HIGHF_MOVE] = DARKPHO_B00_SRCF_ANIM;
    moves_to_anims[19][HIT_HIGHB_MOVE] = DARKPHO_B20_SRCF_ANIM;
    moves_to_anims[19][HIT_HIGHL_MOVE] = DARKPHO_B50_SRCL_ANIM;
    moves_to_anims[19][HIT_HIGHR_MOVE] = DARKPHO_B60_SRCL_ANIM;
    moves_to_anims[19][HIT_MIDF_MOVE] = DARKPHO_B20_SRCF_ANIM;
    moves_to_anims[19][HIT_MIDB_MOVE] = DARKPHO_B00_SRCF_ANIM;
    moves_to_anims[19][HIT_MIDL_MOVE] = DARKPHO_B60_SRCL_ANIM;
    moves_to_anims[19][HIT_MIDR_MOVE] = DARKPHO_B50_SRCL_ANIM;
    moves_to_anims[19][HIT_LOWF_MOVE] = DARKPHO_B30_SRCF_ANIM;
    moves_to_anims[19][HIT_LOWB_MOVE] = DARKPHO_B40_SRCB_ANIM;
    moves_to_anims[19][HIT_LOWL_MOVE] = DARKPHO_B70_SRCL_ANIM;
    moves_to_anims[19][HIT_LOWR_MOVE] = DARKPHO_B80_SRCR_ANIM;
    moves_to_anims[19][HIT_HIGH_HARDF_MOVE] = DARKPHO_B10_SRCF_ANIM;
    moves_to_anims[19][HIT_HIGH_HARDB_MOVE] = DARKPHO_B20_SRCF_ANIM;
    moves_to_anims[19][HIT_HIGH_HARDL_MOVE] = DARKPHO_B50_SRCL_ANIM;
    moves_to_anims[19][HIT_HIGH_HARDR_MOVE] = DARKPHO_B60_SRCL_ANIM;
    moves_to_anims[19][HIT_MID_HARDF_MOVE] = DARKPHO_B20_SRCF_ANIM;
    moves_to_anims[19][HIT_MID_HARDB_MOVE] = DARKPHO_B00_SRCF_ANIM;
    moves_to_anims[19][HIT_MID_HARDL_MOVE] = DARKPHO_B60_SRCL_ANIM;
    moves_to_anims[19][HIT_MID_HARDR_MOVE] = DARKPHO_B50_SRCL_ANIM;
    moves_to_anims[19][HIT_CROUCHF_MOVE] = DARKPHO_C00_CRCF_ANIM;
    moves_to_anims[19][HIT_CROUCHB_MOVE] = DARKPHO_C10_CRCF_ANIM;
    moves_to_anims[19][HIT_CROUCHL_MOVE] = DARKPHO_C20_CRCL_ANIM;
    moves_to_anims[19][HIT_CROUCHR_MOVE] = DARKPHO_C30_CRCL_ANIM;
    moves_to_anims[19][HIT_CROUCH_HARDF_MOVE] = DARKPHO_C00_CRCF_ANIM;
    moves_to_anims[19][HIT_CROUCH_HARDB_MOVE] = DARKPHO_C10_CRCF_ANIM;
    moves_to_anims[19][HIT_CROUCH_HARDL_MOVE] = DARKPHO_C20_CRCL_ANIM;
    moves_to_anims[19][HIT_CROUCH_HARDR_MOVE] = DARKPHO_C30_CRCL_ANIM;
    moves_to_anims[19][HIT_CROUCH_LOWF_MOVE] = DARKPHO_C10_CRCF_ANIM;
    moves_to_anims[19][HIT_CROUCH_LOWB_MOVE] = DARKPHO_C00_CRCF_ANIM;
    moves_to_anims[19][HIT_CROUCH_LOWL_MOVE] = DARKPHO_C30_CRCL_ANIM;
    moves_to_anims[19][HIT_CROUCH_LOWR_MOVE] = DARKPHO_C20_CRCL_ANIM;

    moves_to_anims[19][BLOCK_STAND_HIGHF_MOVE] = DARKPHO_D00_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_HIGHB_MOVE] = DARKPHO_D00_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_HIGHL_MOVE] = DARKPHO_D00_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_HIGHR_MOVE] = DARKPHO_D00_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_MIDF_MOVE] = DARKPHO_D10_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_MIDB_MOVE] = DARKPHO_D10_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_MIDL_MOVE] = DARKPHO_D10_SBLK_ANIM;
    moves_to_anims[19][BLOCK_STAND_MIDR_MOVE] = DARKPHO_D10_SBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_MIDF_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_MIDB_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_MIDL_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_MIDR_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_LOWF_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_LOWB_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_LOWL_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_CROUCH_LOWR_MOVE] = DARKPHO_E00_CBLK_ANIM;
    moves_to_anims[19][BLOCK_JUMPF_MOVE] = DARKPHO_D20_ABLK_ANIM;
    moves_to_anims[19][BLOCK_JUMPB_MOVE] = DARKPHO_D20_ABLK_ANIM;
    moves_to_anims[19][BLOCK_JUMPL_MOVE] = DARKPHO_D20_ABLK_ANIM;
    moves_to_anims[19][BLOCK_JUMPR_MOVE] = DARKPHO_D20_ABLK_ANIM;

    moves_to_anims[19][THROW_MISS_MOVE] = DARKPHO_R00_THRW_ANIM;
    moves_to_anims[19][AIR_THROW_MISS_MOVE] = DARKPHO_R01_ATHW_ANIM;

    moves_to_anims[19][SWAP_MOVE] = DARKPHO_A00_STND_ANIM;

    moves_to_anims[19][VICTORY_MOVE] = DARKPHO_Q10_TANT_ANIM;
    moves_to_anims[19][RISING_ATTACK_TRIANGLE] = DARKPHO_J00_GRND_ANIM;
    moves_to_anims[19][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[19][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[19][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[19][COUNTER1A_MOVE] = DARKPHO_P01_CNTR_ANIM;
    moves_to_anims[19][COUNTER1B_MOVE] = DARKPHO_P11_ACNT_ANIM;
    moves_to_anims[19][COUNTER1C_MOVE] = DARKPHO_P02_CNTR_ANIM;
    moves_to_anims[19][COUNTER2_MOVE] = DARKPHO_SL90_CNT_ANIM;
    moves_to_anims[19][COUNTER3_MOVE] = SHARED_SL60_CNT_ANIM;

    // sentinel a
    moves_to_anims[20][INTRO_MOVE] = SENTINA_T00_NTRO_ANIM;
    moves_to_anims[20][IDLE_MOVE] = SENTINA_A00_STND_ANIM;
    moves_to_anims[20][WALK_MOVE] = moves_to_anims[20][IDLE_MOVE];
    moves_to_anims[20][EVADE_MOVE] = moves_to_anims[20][IDLE_MOVE];
    moves_to_anims[20][CROUCH_MOVE] = SENTINA_A10_CRCH_ANIM;
    moves_to_anims[20][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[20][JUMP_MOVE] = SENTINA_F00_JMPU_ANIM;
    moves_to_anims[20][JUMPF_MOVE] = SENTINA_F10_JMPF_ANIM;
    moves_to_anims[20][JUMPB_MOVE] = SENTINA_F20_JMPB_ANIM;
    moves_to_anims[20][LAND_MOVE] = SENTINA_F30_JMPL_ANIM;
    moves_to_anims[20][DROP_MOVE] = SENTINA_A00_STND_ANIM;
    moves_to_anims[20][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[20][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[20][RUN_MOVE] = SENTINA_A80_SRUN_ANIM;

    moves_to_anims[20][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[20][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[20][HIT_HIGHF_MOVE] = SENTINA_B00_SRCF_ANIM;
    moves_to_anims[20][HIT_HIGHB_MOVE] = SENTINA_B20_SRCF_ANIM;
    moves_to_anims[20][HIT_HIGHL_MOVE] = SENTINA_B50_SRCL_ANIM;
    moves_to_anims[20][HIT_HIGHR_MOVE] = SENTINA_B60_SRCL_ANIM;
    moves_to_anims[20][HIT_MIDF_MOVE] = SENTINA_B20_SRCF_ANIM;
    moves_to_anims[20][HIT_MIDB_MOVE] = SENTINA_B00_SRCF_ANIM;
    moves_to_anims[20][HIT_MIDL_MOVE] = SENTINA_B60_SRCL_ANIM;
    moves_to_anims[20][HIT_MIDR_MOVE] = SENTINA_B50_SRCL_ANIM;
    moves_to_anims[20][HIT_LOWF_MOVE] = SENTINA_B30_SRCF_ANIM;
    moves_to_anims[20][HIT_LOWB_MOVE] = SENTINA_B40_SRCB_ANIM;
    moves_to_anims[20][HIT_LOWL_MOVE] = SENTINA_B70_SRCL_ANIM;
    moves_to_anims[20][HIT_LOWR_MOVE] = SENTINA_B80_SRCR_ANIM;
    moves_to_anims[20][HIT_HIGH_HARDF_MOVE] = SENTINA_B10_SRCF_ANIM;
    moves_to_anims[20][HIT_HIGH_HARDB_MOVE] = SENTINA_B20_SRCF_ANIM;
    moves_to_anims[20][HIT_HIGH_HARDL_MOVE] = SENTINA_B50_SRCL_ANIM;
    moves_to_anims[20][HIT_HIGH_HARDR_MOVE] = SENTINA_B60_SRCL_ANIM;
    moves_to_anims[20][HIT_MID_HARDF_MOVE] = SENTINA_B20_SRCF_ANIM;
    moves_to_anims[20][HIT_MID_HARDB_MOVE] = SENTINA_B00_SRCF_ANIM;
    moves_to_anims[20][HIT_MID_HARDL_MOVE] = SENTINA_B60_SRCL_ANIM;
    moves_to_anims[20][HIT_MID_HARDR_MOVE] = SENTINA_B50_SRCL_ANIM;
    moves_to_anims[20][HIT_CROUCHF_MOVE] = SENTINA_C00_CRCF_ANIM;
    moves_to_anims[20][HIT_CROUCHB_MOVE] = SENTINA_C10_CRCF_ANIM;
    moves_to_anims[20][HIT_CROUCHL_MOVE] = SENTINA_C20_CRCL_ANIM;
    moves_to_anims[20][HIT_CROUCHR_MOVE] = SENTINA_C30_CRCL_ANIM;
    moves_to_anims[20][HIT_CROUCH_HARDF_MOVE] = SENTINA_C00_CRCF_ANIM;
    moves_to_anims[20][HIT_CROUCH_HARDB_MOVE] = SENTINA_C10_CRCF_ANIM;
    moves_to_anims[20][HIT_CROUCH_HARDL_MOVE] = SENTINA_C20_CRCL_ANIM;
    moves_to_anims[20][HIT_CROUCH_HARDR_MOVE] = SENTINA_C30_CRCL_ANIM;
    moves_to_anims[20][HIT_CROUCH_LOWF_MOVE] = SENTINA_C10_CRCF_ANIM;
    moves_to_anims[20][HIT_CROUCH_LOWB_MOVE] = SENTINA_C00_CRCF_ANIM;
    moves_to_anims[20][HIT_CROUCH_LOWL_MOVE] = SENTINA_C30_CRCL_ANIM;
    moves_to_anims[20][HIT_CROUCH_LOWR_MOVE] = SENTINA_C20_CRCL_ANIM;

    moves_to_anims[20][BLOCK_STAND_HIGHF_MOVE] = SENTINA_D00_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_HIGHB_MOVE] = SENTINA_D00_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_HIGHL_MOVE] = SENTINA_D00_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_HIGHR_MOVE] = SENTINA_D00_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_MIDF_MOVE] = SENTINA_D10_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_MIDB_MOVE] = SENTINA_D10_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_MIDL_MOVE] = SENTINA_D10_SBLK_ANIM;
    moves_to_anims[20][BLOCK_STAND_MIDR_MOVE] = SENTINA_D10_SBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_MIDF_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_MIDB_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_MIDL_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_MIDR_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_LOWF_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_LOWB_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_LOWL_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_CROUCH_LOWR_MOVE] = SENTINA_E00_CBLK_ANIM;
    moves_to_anims[20][BLOCK_JUMPF_MOVE] = SENTINA_D20_ABLK_ANIM;
    moves_to_anims[20][BLOCK_JUMPB_MOVE] = SENTINA_D20_ABLK_ANIM;
    moves_to_anims[20][BLOCK_JUMPL_MOVE] = SENTINA_D20_ABLK_ANIM;
    moves_to_anims[20][BLOCK_JUMPR_MOVE] = SENTINA_D20_ABLK_ANIM;

    moves_to_anims[20][THROW_MISS_MOVE] = SENTINA_R00_THRW_ANIM;
    moves_to_anims[20][AIR_THROW_MISS_MOVE] = SENTINA_R01_ATHW_ANIM;

    moves_to_anims[20][SWAP_MOVE] = SENTINA_A00_STND_ANIM;

    moves_to_anims[20][VICTORY_MOVE] = SENTINA_Q10_TANT_ANIM;
    moves_to_anims[20][RISING_ATTACK_TRIANGLE] = SENTINA_J00_GRND_ANIM;
    moves_to_anims[20][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[20][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[20][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[20][COUNTER1A_MOVE] = SENTINA_P01_CNTR_ANIM;
    moves_to_anims[20][COUNTER1B_MOVE] = SENTINA_P10_ACNT_ANIM;
    moves_to_anims[20][COUNTER1C_MOVE] = SENTINA_P02_CNTR_ANIM;
    moves_to_anims[20][COUNTER2_MOVE] = SHARED_SLB0_CNT_ANIM;
    moves_to_anims[20][COUNTER3_MOVE] = SHARED_SLA0_CNT_ANIM;

    // sentinel b
    moves_to_anims[21][INTRO_MOVE] = SENTINB_T00_NTRO_ANIM;
    moves_to_anims[21][IDLE_MOVE] = SENTINB_A00_STND_ANIM;
    moves_to_anims[21][WALK_MOVE] = moves_to_anims[21][IDLE_MOVE];
    moves_to_anims[21][EVADE_MOVE] = moves_to_anims[21][IDLE_MOVE];
    moves_to_anims[21][CROUCH_MOVE] = SENTINB_A10_CRCH_ANIM;
    moves_to_anims[21][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[21][JUMP_MOVE] = SENTINB_F00_JMPU_ANIM;
    moves_to_anims[21][JUMPF_MOVE] = SENTINB_F10_JMPF_ANIM;
    moves_to_anims[21][JUMPB_MOVE] = SENTINB_F20_JMPB_ANIM;
    moves_to_anims[21][LAND_MOVE] = SENTINB_F30_JMPL_ANIM;
    moves_to_anims[21][DROP_MOVE] = SENTINB_A00_STND_ANIM;
    moves_to_anims[21][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[21][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[21][RUN_MOVE] = SENTINB_A80_SRUN_ANIM;

    moves_to_anims[21][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[21][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[21][HIT_HIGHF_MOVE] = SENTINB_B00_SRCF_ANIM;
    moves_to_anims[21][HIT_HIGHB_MOVE] = SENTINB_B20_SRCF_ANIM;
    moves_to_anims[21][HIT_HIGHL_MOVE] = SENTINB_B50_SRCL_ANIM;
    moves_to_anims[21][HIT_HIGHR_MOVE] = SENTINB_B60_SRCL_ANIM;
    moves_to_anims[21][HIT_MIDF_MOVE] = SENTINB_B20_SRCF_ANIM;
    moves_to_anims[21][HIT_MIDB_MOVE] = SENTINB_B00_SRCF_ANIM;
    moves_to_anims[21][HIT_MIDL_MOVE] = SENTINB_B60_SRCL_ANIM;
    moves_to_anims[21][HIT_MIDR_MOVE] = SENTINB_B50_SRCL_ANIM;
    moves_to_anims[21][HIT_LOWF_MOVE] = SENTINB_B30_SRCF_ANIM;
    moves_to_anims[21][HIT_LOWB_MOVE] = SENTINB_B40_SRCB_ANIM;
    moves_to_anims[21][HIT_LOWL_MOVE] = SENTINB_B70_SRCL_ANIM;
    moves_to_anims[21][HIT_LOWR_MOVE] = SENTINB_B80_SRCR_ANIM;
    moves_to_anims[21][HIT_HIGH_HARDF_MOVE] = SENTINB_B10_SRCF_ANIM;
    moves_to_anims[21][HIT_HIGH_HARDB_MOVE] = SENTINB_B20_SRCF_ANIM;
    moves_to_anims[21][HIT_HIGH_HARDL_MOVE] = SENTINB_B50_SRCL_ANIM;
    moves_to_anims[21][HIT_HIGH_HARDR_MOVE] = SENTINB_B60_SRCL_ANIM;
    moves_to_anims[21][HIT_MID_HARDF_MOVE] = SENTINB_B20_SRCF_ANIM;
    moves_to_anims[21][HIT_MID_HARDB_MOVE] = SENTINB_B00_SRCF_ANIM;
    moves_to_anims[21][HIT_MID_HARDL_MOVE] = SENTINB_B60_SRCL_ANIM;
    moves_to_anims[21][HIT_MID_HARDR_MOVE] = SENTINB_B50_SRCL_ANIM;
    moves_to_anims[21][HIT_CROUCHF_MOVE] = SENTINB_C00_CRCF_ANIM;
    moves_to_anims[21][HIT_CROUCHB_MOVE] = SENTINB_C10_CRCF_ANIM;
    moves_to_anims[21][HIT_CROUCHL_MOVE] = SENTINB_C20_CRCL_ANIM;
    moves_to_anims[21][HIT_CROUCHR_MOVE] = SENTINB_C30_CRCL_ANIM;
    moves_to_anims[21][HIT_CROUCH_HARDF_MOVE] = SENTINB_C00_CRCF_ANIM;
    moves_to_anims[21][HIT_CROUCH_HARDB_MOVE] = SENTINB_C10_CRCF_ANIM;
    moves_to_anims[21][HIT_CROUCH_HARDL_MOVE] = SENTINB_C20_CRCL_ANIM;
    moves_to_anims[21][HIT_CROUCH_HARDR_MOVE] = SENTINB_C30_CRCL_ANIM;
    moves_to_anims[21][HIT_CROUCH_LOWF_MOVE] = SENTINB_C10_CRCF_ANIM;
    moves_to_anims[21][HIT_CROUCH_LOWB_MOVE] = SENTINB_C00_CRCF_ANIM;
    moves_to_anims[21][HIT_CROUCH_LOWL_MOVE] = SENTINB_C30_CRCL_ANIM;
    moves_to_anims[21][HIT_CROUCH_LOWR_MOVE] = SENTINB_C20_CRCL_ANIM;

    moves_to_anims[21][BLOCK_STAND_HIGHF_MOVE] = SENTINB_D00_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_HIGHB_MOVE] = SENTINB_D00_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_HIGHL_MOVE] = SENTINB_D00_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_HIGHR_MOVE] = SENTINB_D00_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_MIDF_MOVE] = SENTINB_D10_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_MIDB_MOVE] = SENTINB_D10_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_MIDL_MOVE] = SENTINB_D10_SBLK_ANIM;
    moves_to_anims[21][BLOCK_STAND_MIDR_MOVE] = SENTINB_D10_SBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_MIDF_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_MIDB_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_MIDL_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_MIDR_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_LOWF_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_LOWB_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_LOWL_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_CROUCH_LOWR_MOVE] = SENTINB_E00_CBLK_ANIM;
    moves_to_anims[21][BLOCK_JUMPF_MOVE] = SENTINB_D20_ABLK_ANIM;
    moves_to_anims[21][BLOCK_JUMPB_MOVE] = SENTINB_D20_ABLK_ANIM;
    moves_to_anims[21][BLOCK_JUMPL_MOVE] = SENTINB_D20_ABLK_ANIM;
    moves_to_anims[21][BLOCK_JUMPR_MOVE] = SENTINB_D20_ABLK_ANIM;

    moves_to_anims[21][THROW_MISS_MOVE] = SENTINB_R00_THRW_ANIM;
    moves_to_anims[21][AIR_THROW_MISS_MOVE] = SENTINB_R01_ATHW_ANIM;

    moves_to_anims[21][SWAP_MOVE] = SENTINB_A00_STND_ANIM;

    moves_to_anims[21][VICTORY_MOVE] = SENTINB_Q10_TANT_ANIM;
    moves_to_anims[21][RISING_ATTACK_TRIANGLE] = SENTINB_J00_GRND_ANIM;
    moves_to_anims[21][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[21][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[21][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[21][COUNTER1A_MOVE] = SENTINB_P01_CNTR_ANIM;
    moves_to_anims[21][COUNTER1B_MOVE] = SENTINB_P11_ACNT_ANIM;
    moves_to_anims[21][COUNTER1C_MOVE] = SENTINB_P02_CNTR_ANIM;
    moves_to_anims[21][COUNTER2_MOVE] = SHARED_SL80_CNT_ANIM;
    moves_to_anims[21][COUNTER3_MOVE] = SHARED_SL60_CNT_ANIM;

    // bastion
    moves_to_anims[22][INTRO_MOVE] = BASTION_T00_NTRO_ANIM;
    moves_to_anims[22][IDLE_MOVE] = BASTION_A00_STND_ANIM;
    moves_to_anims[22][WALK_MOVE] = moves_to_anims[22][IDLE_MOVE];
    moves_to_anims[22][EVADE_MOVE] = moves_to_anims[22][IDLE_MOVE];
    moves_to_anims[22][CROUCH_MOVE] = BASTION_A10_CRCH_ANIM;
    moves_to_anims[22][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[22][JUMP_MOVE] = BASTION_F00_JMPU_ANIM;
    moves_to_anims[22][JUMPF_MOVE] = BASTION_F10_JMPF_ANIM;
    moves_to_anims[22][JUMPB_MOVE] = BASTION_F20_JMPB_ANIM;
    moves_to_anims[22][LAND_MOVE] = BASTION_F30_JMPL_ANIM;
    moves_to_anims[22][DROP_MOVE] = BASTION_A00_STND_ANIM;
    moves_to_anims[22][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[22][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[22][RUN_MOVE] = BASTION_A80_SRUN_ANIM;

    moves_to_anims[22][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[22][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[22][HIT_HIGHF_MOVE] = BASTION_B00_SRCF_ANIM;
    moves_to_anims[22][HIT_HIGHB_MOVE] = BASTION_B20_SRCF_ANIM;
    moves_to_anims[22][HIT_HIGHL_MOVE] = BASTION_B50_SRCL_ANIM;
    moves_to_anims[22][HIT_HIGHR_MOVE] = BASTION_B60_SRCL_ANIM;
    moves_to_anims[22][HIT_MIDF_MOVE] = BASTION_B20_SRCF_ANIM;
    moves_to_anims[22][HIT_MIDB_MOVE] = BASTION_B00_SRCF_ANIM;
    moves_to_anims[22][HIT_MIDL_MOVE] = BASTION_B60_SRCL_ANIM;
    moves_to_anims[22][HIT_MIDR_MOVE] = BASTION_B50_SRCL_ANIM;
    moves_to_anims[22][HIT_LOWF_MOVE] = BASTION_B30_SRCF_ANIM;
    moves_to_anims[22][HIT_LOWB_MOVE] = BASTION_B40_SRCB_ANIM;
    moves_to_anims[22][HIT_LOWL_MOVE] = BASTION_B70_SRCL_ANIM;
    moves_to_anims[22][HIT_LOWR_MOVE] = BASTION_B80_SRCR_ANIM;
    moves_to_anims[22][HIT_HIGH_HARDF_MOVE] = BASTION_B10_SRCF_ANIM;
    moves_to_anims[22][HIT_HIGH_HARDB_MOVE] = BASTION_B20_SRCF_ANIM;
    moves_to_anims[22][HIT_HIGH_HARDL_MOVE] = BASTION_B50_SRCL_ANIM;
    moves_to_anims[22][HIT_HIGH_HARDR_MOVE] = BASTION_B60_SRCL_ANIM;
    moves_to_anims[22][HIT_MID_HARDF_MOVE] = BASTION_B20_SRCF_ANIM;
    moves_to_anims[22][HIT_MID_HARDB_MOVE] = BASTION_B00_SRCF_ANIM;
    moves_to_anims[22][HIT_MID_HARDL_MOVE] = BASTION_B60_SRCL_ANIM;
    moves_to_anims[22][HIT_MID_HARDR_MOVE] = BASTION_B50_SRCL_ANIM;
    moves_to_anims[22][HIT_CROUCHF_MOVE] = BASTION_C00_CRCF_ANIM;
    moves_to_anims[22][HIT_CROUCHB_MOVE] = BASTION_C10_CRCF_ANIM;
    moves_to_anims[22][HIT_CROUCHL_MOVE] = BASTION_C20_CRCL_ANIM;
    moves_to_anims[22][HIT_CROUCHR_MOVE] = BASTION_C30_CRCL_ANIM;
    moves_to_anims[22][HIT_CROUCH_HARDF_MOVE] = BASTION_C00_CRCF_ANIM;
    moves_to_anims[22][HIT_CROUCH_HARDB_MOVE] = BASTION_C10_CRCF_ANIM;
    moves_to_anims[22][HIT_CROUCH_HARDL_MOVE] = BASTION_C20_CRCL_ANIM;
    moves_to_anims[22][HIT_CROUCH_HARDR_MOVE] = BASTION_C30_CRCL_ANIM;
    moves_to_anims[22][HIT_CROUCH_LOWF_MOVE] = BASTION_C10_CRCF_ANIM;
    moves_to_anims[22][HIT_CROUCH_LOWB_MOVE] = BASTION_C00_CRCF_ANIM;
    moves_to_anims[22][HIT_CROUCH_LOWL_MOVE] = BASTION_C30_CRCL_ANIM;
    moves_to_anims[22][HIT_CROUCH_LOWR_MOVE] = BASTION_C20_CRCL_ANIM;

    moves_to_anims[22][BLOCK_STAND_HIGHF_MOVE] = BASTION_D00_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_HIGHB_MOVE] = BASTION_D00_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_HIGHL_MOVE] = BASTION_D00_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_HIGHR_MOVE] = BASTION_D00_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_MIDF_MOVE] = BASTION_D10_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_MIDB_MOVE] = BASTION_D10_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_MIDL_MOVE] = BASTION_D10_SBLK_ANIM;
    moves_to_anims[22][BLOCK_STAND_MIDR_MOVE] = BASTION_D10_SBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_MIDF_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_MIDB_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_MIDL_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_MIDR_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_LOWF_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_LOWB_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_LOWL_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_CROUCH_LOWR_MOVE] = BASTION_E00_CBLK_ANIM;
    moves_to_anims[22][BLOCK_JUMPF_MOVE] = BASTION_D20_ABLK_ANIM;
    moves_to_anims[22][BLOCK_JUMPB_MOVE] = BASTION_D20_ABLK_ANIM;
    moves_to_anims[22][BLOCK_JUMPL_MOVE] = BASTION_D20_ABLK_ANIM;
    moves_to_anims[22][BLOCK_JUMPR_MOVE] = BASTION_D20_ABLK_ANIM;

    moves_to_anims[22][THROW_MISS_MOVE] = BASTION_R00_THRW_ANIM;
    moves_to_anims[22][AIR_THROW_MISS_MOVE] = BASTION_R01_ATHW_ANIM;

    moves_to_anims[22][SWAP_MOVE] = BASTION_A00_STND_ANIM;

    moves_to_anims[22][VICTORY_MOVE] = BASTION_Q10_TANT_ANIM;
    moves_to_anims[22][RISING_ATTACK_TRIANGLE] = BASTION_J00_GRND_ANIM;
    moves_to_anims[22][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[22][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[22][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[22][COUNTER1A_MOVE] = BASTION_P01_CNTR_ANIM;
    moves_to_anims[22][COUNTER1B_MOVE] = BASTION_P11_ACNT_ANIM;
    moves_to_anims[22][COUNTER1C_MOVE] = BASTION_P02_CNTR_ANIM;
    moves_to_anims[22][COUNTER2_MOVE] = SHARED_SL30_CNT_ANIM;
    moves_to_anims[22][COUNTER3_MOVE] = SHARED_SL10_CNT_ANIM;

    // blob
    moves_to_anims[23][INTRO_MOVE] = BLOB_T00_NTRO_ANIM;
    moves_to_anims[23][IDLE_MOVE] = BLOB_A00_STND_ANIM;
    moves_to_anims[23][WALK_MOVE] = moves_to_anims[23][IDLE_MOVE];
    moves_to_anims[23][EVADE_MOVE] = moves_to_anims[23][IDLE_MOVE];
    moves_to_anims[23][CROUCH_MOVE] = BLOB_A10_CRCH_ANIM;
    moves_to_anims[23][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[23][JUMP_MOVE] = BLOB_F00_JMPU_ANIM;
    moves_to_anims[23][JUMPF_MOVE] = BLOB_F10_JMPF_ANIM;
    moves_to_anims[23][JUMPB_MOVE] = BLOB_F20_JMPB_ANIM;
    moves_to_anims[23][LAND_MOVE] = BLOB_F30_JMPL_ANIM;
    moves_to_anims[23][DROP_MOVE] = BLOB_A00_STND_ANIM;
    moves_to_anims[23][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[23][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[23][RUN_MOVE] = BLOB_A80_SRUN_ANIM;

    moves_to_anims[23][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[23][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[23][HIT_HIGHF_MOVE] = BLOB_B00_SRCF_ANIM;
    moves_to_anims[23][HIT_HIGHB_MOVE] = BLOB_B20_SRCF_ANIM;
    moves_to_anims[23][HIT_HIGHL_MOVE] = BLOB_B50_SRCL_ANIM;
    moves_to_anims[23][HIT_HIGHR_MOVE] = BLOB_B60_SRCL_ANIM;
    moves_to_anims[23][HIT_MIDF_MOVE] = BLOB_B20_SRCF_ANIM;
    moves_to_anims[23][HIT_MIDB_MOVE] = BLOB_B00_SRCF_ANIM;
    moves_to_anims[23][HIT_MIDL_MOVE] = BLOB_B60_SRCL_ANIM;
    moves_to_anims[23][HIT_MIDR_MOVE] = BLOB_B50_SRCL_ANIM;
    moves_to_anims[23][HIT_LOWF_MOVE] = BLOB_B30_SRCF_ANIM;
    moves_to_anims[23][HIT_LOWB_MOVE] = BLOB_B40_SRCB_ANIM;
    moves_to_anims[23][HIT_LOWL_MOVE] = BLOB_B70_SRCL_ANIM;
    moves_to_anims[23][HIT_LOWR_MOVE] = BLOB_B80_SRCR_ANIM;
    moves_to_anims[23][HIT_HIGH_HARDF_MOVE] = BLOB_B10_SRCF_ANIM;
    moves_to_anims[23][HIT_HIGH_HARDB_MOVE] = BLOB_B20_SRCF_ANIM;
    moves_to_anims[23][HIT_HIGH_HARDL_MOVE] = BLOB_B50_SRCL_ANIM;
    moves_to_anims[23][HIT_HIGH_HARDR_MOVE] = BLOB_B60_SRCL_ANIM;
    moves_to_anims[23][HIT_MID_HARDF_MOVE] = BLOB_B20_SRCF_ANIM;
    moves_to_anims[23][HIT_MID_HARDB_MOVE] = BLOB_B00_SRCF_ANIM;
    moves_to_anims[23][HIT_MID_HARDL_MOVE] = BLOB_B60_SRCL_ANIM;
    moves_to_anims[23][HIT_MID_HARDR_MOVE] = BLOB_B50_SRCL_ANIM;
    moves_to_anims[23][HIT_CROUCHF_MOVE] = BLOB_C00_CRCF_ANIM;
    moves_to_anims[23][HIT_CROUCHB_MOVE] = BLOB_C10_CRCF_ANIM;
    moves_to_anims[23][HIT_CROUCHL_MOVE] = BLOB_C20_CRCL_ANIM;
    moves_to_anims[23][HIT_CROUCHR_MOVE] = BLOB_C30_CRCL_ANIM;
    moves_to_anims[23][HIT_CROUCH_HARDF_MOVE] = BLOB_C00_CRCF_ANIM;
    moves_to_anims[23][HIT_CROUCH_HARDB_MOVE] = BLOB_C10_CRCF_ANIM;
    moves_to_anims[23][HIT_CROUCH_HARDL_MOVE] = BLOB_C20_CRCL_ANIM;
    moves_to_anims[23][HIT_CROUCH_HARDR_MOVE] = BLOB_C30_CRCL_ANIM;
    moves_to_anims[23][HIT_CROUCH_LOWF_MOVE] = BLOB_C10_CRCF_ANIM;
    moves_to_anims[23][HIT_CROUCH_LOWB_MOVE] = BLOB_C00_CRCF_ANIM;
    moves_to_anims[23][HIT_CROUCH_LOWL_MOVE] = BLOB_C30_CRCL_ANIM;
    moves_to_anims[23][HIT_CROUCH_LOWR_MOVE] = BLOB_C20_CRCL_ANIM;

    moves_to_anims[23][BLOCK_STAND_HIGHF_MOVE] = BLOB_D00_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_HIGHB_MOVE] = BLOB_D00_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_HIGHL_MOVE] = BLOB_D00_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_HIGHR_MOVE] = BLOB_D00_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_MIDF_MOVE] = BLOB_D10_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_MIDB_MOVE] = BLOB_D10_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_MIDL_MOVE] = BLOB_D10_SBLK_ANIM;
    moves_to_anims[23][BLOCK_STAND_MIDR_MOVE] = BLOB_D10_SBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_MIDF_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_MIDB_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_MIDL_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_MIDR_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_LOWF_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_LOWB_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_LOWL_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_CROUCH_LOWR_MOVE] = BLOB_E00_CBLK_ANIM;
    moves_to_anims[23][BLOCK_JUMPF_MOVE] = BLOB_D20_ABLK_ANIM;
    moves_to_anims[23][BLOCK_JUMPB_MOVE] = BLOB_D20_ABLK_ANIM;
    moves_to_anims[23][BLOCK_JUMPL_MOVE] = BLOB_D20_ABLK_ANIM;
    moves_to_anims[23][BLOCK_JUMPR_MOVE] = BLOB_D20_ABLK_ANIM;

    moves_to_anims[23][THROW_MISS_MOVE] = BLOB_R00_THRW_ANIM;
    moves_to_anims[23][AIR_THROW_MISS_MOVE] = BLOB_R01_ATHW_ANIM;

    moves_to_anims[23][SWAP_MOVE] = BLOB_A00_STND_ANIM;

    moves_to_anims[23][VICTORY_MOVE] = BLOB_Q10_TANT_ANIM;
    moves_to_anims[23][RISING_ATTACK_TRIANGLE] = BLOB_J00_GRND_ANIM;
    moves_to_anims[23][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[23][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[23][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[23][COUNTER1A_MOVE] = BLOB_P01_CNTR_ANIM;
    moves_to_anims[23][COUNTER1B_MOVE] = BLOB_P11_ACNT_ANIM;
    moves_to_anims[23][COUNTER1C_MOVE] = BLOB_P02_CNTR_ANIM;
    moves_to_anims[23][COUNTER2_MOVE] = BLOB_SLB0_CNT_ANIM;
    moves_to_anims[23][COUNTER3_MOVE] = BLOB_SLA0_CNT_ANIM;

    // pyro
    moves_to_anims[24][INTRO_MOVE] = PYRO_T00_NTRO_ANIM;
    moves_to_anims[24][IDLE_MOVE] = PYRO_A00_STND_ANIM;
    moves_to_anims[24][WALK_MOVE] = moves_to_anims[24][IDLE_MOVE];
    moves_to_anims[24][EVADE_MOVE] = moves_to_anims[24][IDLE_MOVE];
    moves_to_anims[24][CROUCH_MOVE] = PYRO_A10_CRCH_ANIM;
    moves_to_anims[24][GET_UP_MOVE] = SHARED_SB40_GUP_ANIM;
    moves_to_anims[24][JUMP_MOVE] = PYRO_F00_JMPU_ANIM;
    moves_to_anims[24][JUMPF_MOVE] = PYRO_F10_JMPF_ANIM;
    moves_to_anims[24][JUMPB_MOVE] = PYRO_F20_JMPB_ANIM;
    moves_to_anims[24][LAND_MOVE] = PYRO_F30_JMPL_ANIM;
    moves_to_anims[24][DROP_MOVE] = PYRO_A00_STND_ANIM;
    moves_to_anims[24][TECH_ROLLF_MOVE] = SHARED_ZOLD_007_ANIM;
    moves_to_anims[24][TECH_ROLLB_MOVE] = SHARED_ZOLD_008_ANIM;
    moves_to_anims[24][RUN_MOVE] = PYRO_A80_SRUN_ANIM;

    moves_to_anims[24][FALL_MOVE] = SHARED_SA40_WAL_ANIM;
    moves_to_anims[24][LIE_MOVE] = SHARED_ZOLD_001_ANIM;

    moves_to_anims[24][HIT_HIGHF_MOVE] = PYRO_B00_SRCF_ANIM;
    moves_to_anims[24][HIT_HIGHB_MOVE] = PYRO_B20_SRCF_ANIM;
    moves_to_anims[24][HIT_HIGHL_MOVE] = PYRO_B50_SRCL_ANIM;
    moves_to_anims[24][HIT_HIGHR_MOVE] = PYRO_B60_SRCL_ANIM;
    moves_to_anims[24][HIT_MIDF_MOVE] = PYRO_B20_SRCF_ANIM;
    moves_to_anims[24][HIT_MIDB_MOVE] = PYRO_B00_SRCF_ANIM;
    moves_to_anims[24][HIT_MIDL_MOVE] = PYRO_B60_SRCL_ANIM;
    moves_to_anims[24][HIT_MIDR_MOVE] = PYRO_B50_SRCL_ANIM;
    moves_to_anims[24][HIT_LOWF_MOVE] = PYRO_B30_SRCF_ANIM;
    moves_to_anims[24][HIT_LOWB_MOVE] = PYRO_B40_SRCB_ANIM;
    moves_to_anims[24][HIT_LOWL_MOVE] = PYRO_B70_SRCL_ANIM;
    moves_to_anims[24][HIT_LOWR_MOVE] = PYRO_B80_SRCR_ANIM;
    moves_to_anims[24][HIT_HIGH_HARDF_MOVE] = PYRO_B10_SRCF_ANIM;
    moves_to_anims[24][HIT_HIGH_HARDB_MOVE] = PYRO_B20_SRCF_ANIM;
    moves_to_anims[24][HIT_HIGH_HARDL_MOVE] = PYRO_B50_SRCL_ANIM;
    moves_to_anims[24][HIT_HIGH_HARDR_MOVE] = PYRO_B60_SRCL_ANIM;
    moves_to_anims[24][HIT_MID_HARDF_MOVE] = PYRO_B20_SRCF_ANIM;
    moves_to_anims[24][HIT_MID_HARDB_MOVE] = PYRO_B00_SRCF_ANIM;
    moves_to_anims[24][HIT_MID_HARDL_MOVE] = PYRO_B60_SRCL_ANIM;
    moves_to_anims[24][HIT_MID_HARDR_MOVE] = PYRO_B50_SRCL_ANIM;
    moves_to_anims[24][HIT_CROUCHF_MOVE] = PYRO_C00_CRCF_ANIM;
    moves_to_anims[24][HIT_CROUCHB_MOVE] = PYRO_C10_CRCF_ANIM;
    moves_to_anims[24][HIT_CROUCHL_MOVE] = PYRO_C20_CRCL_ANIM;
    moves_to_anims[24][HIT_CROUCHR_MOVE] = PYRO_C30_CRCL_ANIM;
    moves_to_anims[24][HIT_CROUCH_HARDF_MOVE] = PYRO_C00_CRCF_ANIM;
    moves_to_anims[24][HIT_CROUCH_HARDB_MOVE] = PYRO_C10_CRCF_ANIM;
    moves_to_anims[24][HIT_CROUCH_HARDL_MOVE] = PYRO_C20_CRCL_ANIM;
    moves_to_anims[24][HIT_CROUCH_HARDR_MOVE] = PYRO_C30_CRCL_ANIM;
    moves_to_anims[24][HIT_CROUCH_LOWF_MOVE] = PYRO_C10_CRCF_ANIM;
    moves_to_anims[24][HIT_CROUCH_LOWB_MOVE] = PYRO_C00_CRCF_ANIM;
    moves_to_anims[24][HIT_CROUCH_LOWL_MOVE] = PYRO_C30_CRCL_ANIM;
    moves_to_anims[24][HIT_CROUCH_LOWR_MOVE] = PYRO_C20_CRCL_ANIM;

    moves_to_anims[24][BLOCK_STAND_HIGHF_MOVE] = PYRO_D00_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_HIGHB_MOVE] = PYRO_D00_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_HIGHL_MOVE] = PYRO_D00_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_HIGHR_MOVE] = PYRO_D00_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_MIDF_MOVE] = PYRO_D10_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_MIDB_MOVE] = PYRO_D10_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_MIDL_MOVE] = PYRO_D10_SBLK_ANIM;
    moves_to_anims[24][BLOCK_STAND_MIDR_MOVE] = PYRO_D10_SBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_MIDF_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_MIDB_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_MIDL_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_MIDR_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_LOWF_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_LOWB_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_LOWL_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_CROUCH_LOWR_MOVE] = PYRO_E00_CBLK_ANIM;
    moves_to_anims[24][BLOCK_JUMPF_MOVE] = PYRO_D20_ABLK_ANIM;
    moves_to_anims[24][BLOCK_JUMPB_MOVE] = PYRO_D20_ABLK_ANIM;
    moves_to_anims[24][BLOCK_JUMPL_MOVE] = PYRO_D20_ABLK_ANIM;
    moves_to_anims[24][BLOCK_JUMPR_MOVE] = PYRO_D20_ABLK_ANIM;

    moves_to_anims[24][THROW_MISS_MOVE] = PYRO_R00_THRW_ANIM;
    moves_to_anims[24][AIR_THROW_MISS_MOVE] = PYRO_R01_ATHW_ANIM;

    moves_to_anims[24][SWAP_MOVE] = PYRO_A00_STND_ANIM;

    moves_to_anims[24][VICTORY_MOVE] = PYRO_Q10_TANT_ANIM;
    moves_to_anims[24][RISING_ATTACK_TRIANGLE] = PYRO_J00_GRND_ANIM;
    moves_to_anims[24][RISING_ATTACK_CIRCLE] = -1;
    moves_to_anims[24][RISING_ATTACK_CROSS] = -1;
    moves_to_anims[24][RISING_ATTACK_SQUARE] = -1;

    moves_to_anims[24][COUNTER1A_MOVE] = PYRO_P01_CNTR_ANIM;
    moves_to_anims[24][COUNTER1B_MOVE] = PYRO_P11_ACNT_ANIM;
    moves_to_anims[24][COUNTER1C_MOVE] = PYRO_P02_CNTR_ANIM;
    moves_to_anims[24][COUNTER2_MOVE] = SHARED_SL20_CNT_ANIM;
    moves_to_anims[24][COUNTER3_MOVE] = SHARED_SL40_CNT_ANIM;
}

/*
================
init_jump

How far and how high each fighter jumps: high is the super jump, norm the plain one. Speeds are per frame, and negative ones go up
================
*/
void init_jump()
{
    FAST_FALL_TRANSITION_HEIGHT = -1000.0f;

    // cyclops
    Jump_Info[0].high_y = -30;
    Jump_Info[0].high_vx = 15;
    Jump_Info[0].high_vy = -360;
    Jump_Info[0].high_gravity = 26;
    Jump_Info[0].high_steps = 14;
    Jump_Info[0].high_gravity_fly = 15;
    Jump_Info[0].fly_time = 15;

    Jump_Info[0].norm_y = -30;
    Jump_Info[0].norm_vx = 60;
    Jump_Info[0].norm_vy = -150;
    Jump_Info[0].norm_gravity = 17;
    Jump_Info[0].norm_steps = 10;

    // magneto
    Jump_Info[9].high_y = -30;
    Jump_Info[9].high_vx = 40;
    Jump_Info[9].high_vy = -350;
    Jump_Info[9].high_gravity = 25;
    Jump_Info[9].high_steps = 15;
    Jump_Info[9].high_gravity_fly = 19;
    Jump_Info[9].fly_time = 180;

    Jump_Info[9].norm_y = -30;
    Jump_Info[9].norm_vx = 60;
    Jump_Info[9].norm_vy = -150;
    Jump_Info[9].norm_gravity = 17;
    Jump_Info[9].norm_steps = 10;

    // wolverine
    Jump_Info[1].high_y = -30;
    Jump_Info[1].high_vx = 15;
    Jump_Info[1].high_vy = -320;
    Jump_Info[1].high_gravity = 25;
    Jump_Info[1].high_steps = 15;
    Jump_Info[1].high_gravity_fly = 15;
    Jump_Info[1].fly_time = 15;

    Jump_Info[1].norm_y = -30;
    Jump_Info[1].norm_vx = 60;
    Jump_Info[1].norm_vy = -150;
    Jump_Info[1].norm_gravity = 17;
    Jump_Info[1].norm_steps = 10;

    // gambit
    Jump_Info[2].high_y = -30;
    Jump_Info[2].high_vx = 15;
    Jump_Info[2].high_vy = -360;
    Jump_Info[2].high_gravity = 26;
    Jump_Info[2].high_steps = 14;
    Jump_Info[2].high_gravity_fly = 15;
    Jump_Info[2].fly_time = 15;

    Jump_Info[2].norm_y = -30;
    Jump_Info[2].norm_vx = 60;
    Jump_Info[2].norm_vy = -150;
    Jump_Info[2].norm_gravity = 17;
    Jump_Info[2].norm_steps = 10;

    // storm
    Jump_Info[3].high_y = -30;
    Jump_Info[3].high_vx = 40;
    Jump_Info[3].high_vy = -350;
    Jump_Info[3].high_gravity = 25;
    Jump_Info[3].high_steps = 15;
    Jump_Info[3].high_gravity_fly = 19;
    Jump_Info[3].fly_time = 180;

    Jump_Info[3].norm_y = -30;
    Jump_Info[3].norm_vx = 60;
    Jump_Info[3].norm_vy = -150;
    Jump_Info[3].norm_gravity = 17;
    Jump_Info[3].norm_steps = 10;

    // beast
    Jump_Info[4].high_y = -30;
    Jump_Info[4].high_vx = 15;
    Jump_Info[4].high_vy = -450;
    Jump_Info[4].high_gravity = 32;
    Jump_Info[4].high_steps = 14;
    Jump_Info[4].high_gravity_fly = 15;
    Jump_Info[4].fly_time = 15;

    Jump_Info[4].norm_y = 1;
    Jump_Info[4].norm_vx = 60;
    Jump_Info[4].norm_vy = -250;
    Jump_Info[4].norm_gravity = 25;
    Jump_Info[4].norm_steps = 10;

    // sabretooth
    Jump_Info[8].high_y = -30;
    Jump_Info[8].high_vx = 15;
    Jump_Info[8].high_vy = -300;
    Jump_Info[8].high_gravity = 28;
    Jump_Info[8].high_steps = 15;
    Jump_Info[8].high_gravity_fly = 15;
    Jump_Info[8].fly_time = 15;

    Jump_Info[8].norm_y = 140;
    Jump_Info[8].norm_vx = 60;
    Jump_Info[8].norm_vy = -150;
    Jump_Info[8].norm_gravity = 17;
    Jump_Info[8].norm_steps = 10;

    // toad
    Jump_Info[6].high_y = -30;
    Jump_Info[6].high_vx = 15;
    Jump_Info[6].high_vy = -530;
    Jump_Info[6].high_gravity = 35;
    Jump_Info[6].high_steps = 15;
    Jump_Info[6].high_gravity_fly = 15;
    Jump_Info[6].fly_time = 15;

    Jump_Info[6].norm_y = -30;
    Jump_Info[6].norm_vx = 60;
    Jump_Info[6].norm_vy = -150;
    Jump_Info[6].norm_gravity = 17;
    Jump_Info[6].norm_steps = 10;

    // phoenix
    Jump_Info[5].high_y = -30;
    Jump_Info[5].high_vx = 40;
    Jump_Info[5].high_vy = -350;
    Jump_Info[5].high_gravity = 25;
    Jump_Info[5].high_steps = 15;
    Jump_Info[5].high_gravity_fly = 19;
    Jump_Info[5].fly_time = 180;

    Jump_Info[5].norm_y = -30;
    Jump_Info[5].norm_vx = 60;
    Jump_Info[5].norm_vy = -150;
    Jump_Info[5].norm_gravity = 17;
    Jump_Info[5].norm_steps = 10;

    // mystique
    Jump_Info[7].high_y = -30;
    Jump_Info[7].high_vx = 15;
    Jump_Info[7].high_vy = -300;
    Jump_Info[7].high_gravity = 27;
    Jump_Info[7].high_steps = 15;
    Jump_Info[7].high_gravity_fly = 15;
    Jump_Info[7].fly_time = 15;

    Jump_Info[7].norm_y = -30;
    Jump_Info[7].norm_vx = 60;
    Jump_Info[7].norm_vy = -150;
    Jump_Info[7].norm_gravity = 17;
    Jump_Info[7].norm_steps = 10;

    // nightcrawler
    Jump_Info[10].high_y = -30;
    Jump_Info[10].high_vx = 15;
    Jump_Info[10].high_vy = -300;
    Jump_Info[10].high_gravity = 27;
    Jump_Info[10].high_steps = 15;
    Jump_Info[10].high_gravity_fly = 15;
    Jump_Info[10].fly_time = 15;

    Jump_Info[10].norm_y = -30;
    Jump_Info[10].norm_vx = 60;
    Jump_Info[10].norm_vy = -150;
    Jump_Info[10].norm_gravity = 17;
    Jump_Info[10].norm_steps = 10;

    // rogue
    Jump_Info[11].high_y = -30;
    Jump_Info[11].high_vx = 15;
    Jump_Info[11].high_vy = -300;
    Jump_Info[11].high_gravity = 27;
    Jump_Info[11].high_steps = 15;
    Jump_Info[11].high_gravity_fly = 15;
    Jump_Info[11].fly_time = 15;

    Jump_Info[11].norm_y = -30;
    Jump_Info[11].norm_vx = 60;
    Jump_Info[11].norm_vy = -150;
    Jump_Info[11].norm_gravity = 17;
    Jump_Info[11].norm_steps = 10;

    // forge
    Jump_Info[12].high_y = -30;
    Jump_Info[12].high_vx = 15;
    Jump_Info[12].high_vy = -300;
    Jump_Info[12].high_gravity = 27;
    Jump_Info[12].high_steps = 15;
    Jump_Info[12].high_gravity_fly = 15;
    Jump_Info[12].fly_time = 15;

    Jump_Info[12].norm_y = -30;
    Jump_Info[12].norm_vx = 60;
    Jump_Info[12].norm_vy = -150;
    Jump_Info[12].norm_gravity = 17;
    Jump_Info[12].norm_steps = 10;

    // juggernaut
    Jump_Info[13].high_y = -30;
    Jump_Info[13].high_vx = 15;
    Jump_Info[13].high_vy = -200;
    Jump_Info[13].high_gravity = 30;
    Jump_Info[13].high_steps = 15;
    Jump_Info[13].high_gravity_fly = 15;
    Jump_Info[13].fly_time = 15;

    Jump_Info[13].norm_y = -30;
    Jump_Info[13].norm_vx = 60;
    Jump_Info[13].norm_vy = -125;
    Jump_Info[13].norm_gravity = 15;
    Jump_Info[13].norm_steps = 10;

    // psylocke
    Jump_Info[14].high_y = -30;
    Jump_Info[14].high_vx = 15;
    Jump_Info[14].high_vy = -300;
    Jump_Info[14].high_gravity = 27;
    Jump_Info[14].high_steps = 15;
    Jump_Info[14].high_gravity_fly = 15;
    Jump_Info[14].fly_time = 15;

    Jump_Info[14].norm_y = -30;
    Jump_Info[14].norm_vx = 65;
    Jump_Info[14].norm_vy = -170;
    Jump_Info[14].norm_gravity = 16;
    Jump_Info[14].norm_steps = 10;

    // havok
    Jump_Info[15].high_y = -30;
    Jump_Info[15].high_vx = 15;
    Jump_Info[15].high_vy = -300;
    Jump_Info[15].high_gravity = 27;
    Jump_Info[15].high_steps = 15;
    Jump_Info[15].high_gravity_fly = 15;
    Jump_Info[15].fly_time = 15;

    Jump_Info[15].norm_y = -30;
    Jump_Info[15].norm_vx = 60;
    Jump_Info[15].norm_vy = -150;
    Jump_Info[15].norm_gravity = 17;
    Jump_Info[15].norm_steps = 10;

    // lady deathstrike
    Jump_Info[16].high_y = -30;
    Jump_Info[16].high_vx = 15;
    Jump_Info[16].high_vy = -300;
    Jump_Info[16].high_gravity = 27;
    Jump_Info[16].high_steps = 15;
    Jump_Info[16].high_gravity_fly = 15;
    Jump_Info[16].fly_time = 15;

    Jump_Info[16].norm_y = -30;
    Jump_Info[16].norm_vx = 60;
    Jump_Info[16].norm_vy = -150;
    Jump_Info[16].norm_gravity = 17;
    Jump_Info[16].norm_steps = 10;

    // psylocke in black
    Jump_Info[17].high_y = -30;
    Jump_Info[17].high_vx = 15;
    Jump_Info[17].high_vy = -300;
    Jump_Info[17].high_gravity = 27;
    Jump_Info[17].high_steps = 15;
    Jump_Info[17].high_gravity_fly = 15;
    Jump_Info[17].fly_time = 15;

    Jump_Info[17].norm_y = -30;
    Jump_Info[17].norm_vx = 65;
    Jump_Info[17].norm_vy = -170;
    Jump_Info[17].norm_gravity = 16;
    Jump_Info[17].norm_steps = 10;

    // bishop
    Jump_Info[18].high_y = -30;
    Jump_Info[18].high_vx = 15;
    Jump_Info[18].high_vy = -300;
    Jump_Info[18].high_gravity = 27;
    Jump_Info[18].high_steps = 15;
    Jump_Info[18].high_gravity_fly = 15;
    Jump_Info[18].fly_time = 15;

    Jump_Info[18].norm_y = -30;
    Jump_Info[18].norm_vx = 60;
    Jump_Info[18].norm_vy = -150;
    Jump_Info[18].norm_gravity = 17;
    Jump_Info[18].norm_steps = 10;

    // dark phoenix
    Jump_Info[19].high_y = -30;
    Jump_Info[19].high_vx = 15;
    Jump_Info[19].high_vy = -300;
    Jump_Info[19].high_gravity = 27;
    Jump_Info[19].high_steps = 15;
    Jump_Info[19].high_gravity_fly = 15;
    Jump_Info[19].fly_time = 15;

    Jump_Info[19].norm_y = -30;
    Jump_Info[19].norm_vx = 60;
    Jump_Info[19].norm_vy = -150;
    Jump_Info[19].norm_gravity = 17;
    Jump_Info[19].norm_steps = 10;

    // sentinel a
    Jump_Info[20].high_y = -30;
    Jump_Info[20].high_vx = 15;
    Jump_Info[20].high_vy = -200;
    Jump_Info[20].high_gravity = 30;
    Jump_Info[20].high_steps = 15;
    Jump_Info[20].high_gravity_fly = 15;
    Jump_Info[20].fly_time = 15;

    Jump_Info[20].norm_y = -30;
    Jump_Info[20].norm_vx = 60;
    Jump_Info[20].norm_vy = -125;
    Jump_Info[20].norm_gravity = 15;
    Jump_Info[20].norm_steps = 10;

    // sentinel b
    Jump_Info[21].high_y = -30;
    Jump_Info[21].high_vx = 15;
    Jump_Info[21].high_vy = -300;
    Jump_Info[21].high_gravity = 27;
    Jump_Info[21].high_steps = 15;
    Jump_Info[21].high_gravity_fly = 15;
    Jump_Info[21].fly_time = 15;

    Jump_Info[21].norm_y = -30;
    Jump_Info[21].norm_vx = 60;
    Jump_Info[21].norm_vy = -150;
    Jump_Info[21].norm_gravity = 17;
    Jump_Info[21].norm_steps = 10;

    // bastion
    Jump_Info[22].high_y = -30;
    Jump_Info[22].high_vx = 15;
    Jump_Info[22].high_vy = -300;
    Jump_Info[22].high_gravity = 27;
    Jump_Info[22].high_steps = 15;
    Jump_Info[22].high_gravity_fly = 15;
    Jump_Info[22].fly_time = 15;

    Jump_Info[22].norm_y = -30;
    Jump_Info[22].norm_vx = 60;
    Jump_Info[22].norm_vy = -150;
    Jump_Info[22].norm_gravity = 17;
    Jump_Info[22].norm_steps = 10;

    // blob
    Jump_Info[23].high_y = -30;
    Jump_Info[23].high_vx = 15;
    Jump_Info[23].high_vy = -300;
    Jump_Info[23].high_gravity = 27;
    Jump_Info[23].high_steps = 15;
    Jump_Info[23].high_gravity_fly = 15;
    Jump_Info[23].fly_time = 15;

    Jump_Info[23].norm_y = -30;
    Jump_Info[23].norm_vx = 40;
    Jump_Info[23].norm_vy = -80;
    Jump_Info[23].norm_gravity = 12;
    Jump_Info[23].norm_steps = 40;

    // pyro
    Jump_Info[24].high_y = -30;
    Jump_Info[24].high_vx = 15;
    Jump_Info[24].high_vy = -300;
    Jump_Info[24].high_gravity = 27;
    Jump_Info[24].high_steps = 15;
    Jump_Info[24].high_gravity_fly = 15;
    Jump_Info[24].fly_time = 15;

    Jump_Info[24].norm_y = -30;
    Jump_Info[24].norm_vx = 60;
    Jump_Info[24].norm_vy = -150;
    Jump_Info[24].norm_gravity = 17;
    Jump_Info[24].norm_steps = 10;
}

/*
================
Initialise_Per_Limb

Takes back what was added to the limbs of this fighter
================
*/
void Initialise_Per_Limb(G_Object_Type *object_p)
{
    int ch;

    ch = object_p->object_number - 1;
    memset(character_adjust[ch + 1], 0, sizeof(character_adjust[0]));
}

/*
================
get_dying_type

Always 0
================
*/
int get_dying_type(int opp)
{
    return 0;
}

/*
================
get_dying_type_wall

Always 0
================
*/
int get_dying_type_wall(int opp)
{
    return 0;
}

/*
================
get_snap_to_face

Turns the fighter opp, who has been hit, to face the attacker, if the attack asks for it. Both are 0 or 1
================
*/
void get_snap_to_face(int attacker, int opp)
{
    int dir;
    float x1;
    float z1;
    float x2;
    float z2;
    int react_type;

    // get_reaction_direction calls this function, unless the flag is set
    g_snap_to_face_flag = 1;
    dir = get_reaction_direction(attacker, opp);
    g_snap_to_face_flag = 0;
    react_type = get_reaction_type(opp);

    if ((G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_snap_to_face[G_Objects[attacker + 1].hit_transition_state][react_type])
            || G_Objects[attacker + 1].gen_snap_to_face[dir][react_type])
    {
        x1 = G_Objects[opp + 1].x;
        z1 = G_Objects[opp + 1].z;
        x2 = G_Objects[attacker + 1].x;
        z2 = G_Objects[attacker + 1].z;

        G_Objects[opp + 1].yr = ratan2(x1 - x2, z1 - z2);

        if (G_Objects[opp + 1].yr > 2048.0f)
        {
            G_Objects[opp + 1].yr -= 4096.0f;
        }

        if (G_Objects[opp + 1].yr < -2048.0f)
        {
            G_Objects[opp + 1].yr += 4096.0f;
        }
    }
}

/*
================
get_reaction_direction

From which side a hit reaches the fighter opp: 0 front, 1 back, 2 left, 3 right, in the order of the HIT_ moves. Left and right change places when he
is mirrored. Turns him first if the attack asks for it. 0 when opp is negative
================
*/
int get_reaction_direction(int attacker, int opp)
{
    float ang;
    int direction;

    if (opp < 0)
    {
        direction = HIT_MIDF_MOVE;
    }
    else
    {
        if (!g_snap_to_face_flag)
        {
            get_snap_to_face(attacker, opp);
        }

        ang = angle_diff(G_Objects[attacker + 1].yr, G_Objects[opp + 1].yr);

        if (ang >= -512.0f && ang <= 512.0f)
        {
            direction = HIT_MIDB_MOVE;
        }
        else if (ang > -1536.0f && ang < -512.0f)
        {
            if (!G_Objects[opp + 1].flipped_f)
            {
                direction = HIT_MIDR_MOVE;
            }
            else
            {
                direction = HIT_MIDL_MOVE;
            }
        }
        else if (ang < 1536.0f && ang > 512.0f)
        {
            if (!G_Objects[opp + 1].flipped_f)
            {
                direction = HIT_MIDL_MOVE;
            }
            else
            {
                direction = HIT_MIDR_MOVE;
            }
        }
        else
        {
            direction = HIT_MIDF_MOVE;
        }
    }

    return direction - HIT_MIDF_MOVE;
}

/*
================
get_reaction_type

Which of an attack's reactions counts for the fighter opp, the second index of the gen_ tables: 0 hit on the ground, 1 blocked, 2 hit in the air,
3 blocked in the air, 14 and 15 those of iGround_React_f. With -2 or -3 for opp it is 10 or 13
================
*/
int get_reaction_type(int opp)
{
    int st;
    G_Object_Type *opp_p;

    if (opp == -2)
    {
        return 10;
    }

    if (opp == -3)
    {
        return 13;
    }

    opp_p = &G_Objects[opp + 1];

    if (opp_p->iGround_React_f == 1 && !(opp_p->state & STATE_IN_AIR) && opp_p->current_move != FALL_MOVE)
    {
        return 15;
    }

    if (opp_p->iGround_React_f == 2 && !(opp_p->state & STATE_IN_AIR) && opp_p->current_move != FALL_MOVE)
    {
        return 14;
    }

    // 8 stands for blocking here
    st = opp_p->pre_hit_state;

    if (opp_p->current_move == BLOCK_MOVE)
    {
        st |= 8;
    }

    st &= STATE_CROUCHING | STATE_STANDING | 8 | STATE_IN_AIR;

    switch (st)
    {
    case 0:
    case STATE_IN_AIR:
        return 2;

    case STATE_IN_AIR | 8:
        return 3;

    case STATE_CROUCHING:
    case STATE_STANDING:
    default:
        return 0;

    case STATE_CROUCHING | 8:
    case STATE_STANDING | 8:
        return 1;
    }
}

/*
================
get_attacker_reaction_type

The second index of the gen_ tables for the attacker himself
================
*/
int get_attacker_reaction_type(int opp)
{
    return 11;
}

/*
================
get_wall_reaction_type

The second index of the gen_ tables for a fighter who is thrown against a wall: 4 hit on the ground, 5 while blocking, 6 in the air
================
*/
int get_wall_reaction_type(G_Object_Type *opp_p)
{
    int st;

    st = opp_p->pre_hit_state;

    if (opp_p->current_move == BLOCK_MOVE)
    {
        st |= 8;
    }

    st &= STATE_CROUCHING | STATE_STANDING | 8 | STATE_IN_AIR;

    switch (st)
    {
    case 0:
    case STATE_IN_AIR:
        return 6;

    case STATE_CROUCHING:
    case STATE_STANDING:
    default:
        return 4;

    case STATE_CROUCHING | 8:
    case STATE_STANDING | 8:
        return 5;
    }
}

/*
================
init_default_reaction

The reactions that an attack has when its animation says nothing else. The first index is the side of the hit (get_reaction_direction), the second
the kind of the reaction (get_reaction_type)
================
*/
void init_default_reaction()
{
    int state;

    for (state = 0; state < 4; state++)
    {
        default_reaction.gen_hitter_freeze[state][0] = 0;
        default_reaction.gen_hittee_freeze[state][0] = 0;
        default_reaction.gen_hitter_freeze[state][2] = 0;
        default_reaction.gen_hittee_freeze[state][2] = 0;
        default_reaction.gen_hitter_freeze[state][1] = 0;
        default_reaction.gen_hittee_freeze[state][1] = 0;
        default_reaction.gen_hittee_freeze[state][15] = 0;

        default_reaction.gen_distance[state][0] = 1;
        default_reaction.gen_slide[state][0] = 1000;
        default_reaction.gen_slide_steps[state][0] = 12;
        default_reaction.gen_slide_friction[state][0] = 3;
        default_reaction.gen_reaction_required[state][0] = 0;
        default_reaction.gen_fly_h[state][0] = 0;
        default_reaction.gen_fly_v[state][0] = 0;
        default_reaction.gen_fly_g[state][0] = 0;
        default_reaction.gen_landing_required[state][0] = SHARED_SB00_BNC_ANIM;
        default_reaction.gen_get_up_required[state][0] = SHARED_SB40_GUP_ANIM;

        default_reaction.gen_distance[state][2] = 1;
        default_reaction.gen_slide[state][2] = 750;
        default_reaction.gen_slide_steps[state][2] = 12;
        default_reaction.gen_slide_friction[state][2] = -2;
        default_reaction.gen_reaction_required[state][2] = SHARED_SC00_FLT_ANIM;
        default_reaction.gen_fly_h[state][2] = 1;
        default_reaction.gen_fly_v[state][2] = 45;
        default_reaction.gen_fly_g[state][2] = 25;
        default_reaction.gen_landing_required[state][2] = SHARED_SB00_BNC_ANIM;
        default_reaction.gen_get_up_required[state][2] = SHARED_SB40_GUP_ANIM;

        default_reaction.gen_distance[state][1] = 1;
        default_reaction.gen_slide[state][1] = 1000;
        default_reaction.gen_slide_steps[state][1] = 12;
        default_reaction.gen_slide_friction[state][1] = 3;
        default_reaction.gen_reaction_required[state][1] = 0;
        default_reaction.gen_fly_h[state][1] = 0;
        default_reaction.gen_fly_v[state][1] = 0;
        default_reaction.gen_fly_g[state][1] = 0;
        default_reaction.gen_landing_required[state][1] = SHARED_SB00_BNC_ANIM;
        default_reaction.gen_get_up_required[state][1] = SHARED_SB40_GUP_ANIM;

        default_reaction.gen_distance[state][15] = 1;
        default_reaction.gen_slide[state][15] = 1000;
        default_reaction.gen_slide_steps[state][15] = 12;
        default_reaction.gen_slide_friction[state][15] = 3;
        default_reaction.gen_reaction_required[state][15] = SHARED_SB00_BNC_ANIM;
        default_reaction.gen_fly_h[state][15] = 0;
        default_reaction.gen_fly_v[state][15] = 0;
        default_reaction.gen_fly_g[state][15] = 0;
        default_reaction.gen_landing_required[state][15] = SHARED_SB00_BNC_ANIM;
        default_reaction.gen_get_up_required[state][15] = SHARED_SB40_GUP_ANIM;

        default_reaction.gen_distance[state][14] = 1;
        default_reaction.gen_slide[state][14] = 1000;
        default_reaction.gen_slide_steps[state][14] = 12;
        default_reaction.gen_slide_friction[state][14] = 3;
        default_reaction.gen_reaction_required[state][14] = SHARED_SB21_BNC_ANIM;
        default_reaction.gen_fly_h[state][14] = 0;
        default_reaction.gen_fly_v[state][14] = 0;
        default_reaction.gen_fly_g[state][14] = 0;
        default_reaction.gen_landing_required[state][14] = SHARED_SB21_BNC_ANIM;
        default_reaction.gen_get_up_required[state][14] = SHARED_SB60_GUP_ANIM;

        default_reaction.gen_distance[state][3] = 1;
        default_reaction.gen_slide[state][3] = 750;
        default_reaction.gen_slide_steps[state][3] = 12;
        default_reaction.gen_slide_friction[state][3] = -2;
        default_reaction.gen_fly_h[state][3] = 1;
        default_reaction.gen_fly_v[state][3] = 45;
        default_reaction.gen_fly_g[state][3] = 25;
    }
}

int beam_to_body_part_table[6] = { 0, 14, 5, 2, 6, 3 };

/*
================
CheckBeamToPoint

Does the beam pass this point within g_collision_y_range? If so, it is cut off there, and intersection gets the place. A beam that has been cut off
already hits in any case
================
*/
int CheckBeamToPoint(beamdesc_t *pBeam, float *point, float *intersection)
{
    pxVec4f line_start;
    pxVec4f line_end;
    float dist_squared;
    int range_flag;

    BeamSystem_BuildBeamLine(pBeam, line_start, line_end);
    dist_squared = tgtPoint2LineLimitedSquared(point, line_start, line_end, intersection, 1, &range_flag);

    if ((range_flag >= 0 && dist_squared < g_collision_y_range * g_collision_y_range) || (pBeam->nFlags & 0x2000))
    {
        GS_Object_Type *temp_obj;

        temp_obj = (GS_Object_Type *) pBeam->pEndObject;
        temp_obj->x = intersection[0];
        temp_obj->y = intersection[1];
        temp_obj->z = intersection[2];

        pBeam->nFlags |= 0x2000;

        if (pBeam->nHitBeamTime)
        {
            pBeam->nFlags |= 0x4000;
        }

        pBeam->fBeamLen = Distance_3D_vec4_t(line_start, intersection);
        BeamSystem_SetBeamLine(pBeam);
        return 1;
    }

    return 0;
}

/*
================
CheckInitialBeamToCharacterCollision

Does a new beam of the fighter pObject hit the other one? Tests six parts of his body
================
*/
int CheckInitialBeamToCharacterCollision(beamdesc_t *pBeam, G_Object_Type *pObject)
{
    int i;
    int flag;
    int body_part;
    int character;
    pxVec4f point;
    pxVec4f intersection;

    flag = 0;
    character = (pObject->object_number ^ 3) - 1;

    if ((!G_Objects[character + 1].uninteruptable_f && G_Objects[character + 1].iGround_React_f && pObject->gen_reaction_required[0][15])
            || !G_Objects[character + 1].uninteruptable_f || G_Objects[character + 1].uninteruptable_f == 4)
    {
        if (pObject->hit_y_range)
        {
            g_collision_y_range = pObject->hit_y_range;
        }
        else
        {
            g_collision_y_range = 300.0f;
        }

        for (i = 0; i < 6; i++)
        {
            if (!(pBeam->nFlags & 0x1000))
            {
                body_part = beam_to_body_part_table[i];

                point[0] = Spheres[character][body_part].x;
                point[1] = Spheres[character][body_part].y;
                point[2] = Spheres[character][body_part].z;
                point[3] = 0.0f;

                flag = CheckBeamToPoint(pBeam, point, intersection);

                if (flag)
                {
                    break;
                }
            }
        }
    }

    return flag;
}

/*
================
CheckBeamToCharacterCollision

Does one of the attacker's beams hit this part of the other fighter's body? attack_part and g_hit_part then say where
================
*/
int CheckBeamToCharacterCollision(int attacker, int character, int body_part)
{
    int flag;
    pxVec4f point;
    pxVec4f intersection;
    beamdesc_t *pBeam;
    G_Object_Type *attacker_p;

    flag = 0;
    attacker_p = &G_Objects[attacker + 1];

    if (BeamSystem_ActiveBeams())
    {
        BeamSystem_ResetStartObjectIterator();

        while ((pBeam = BeamSystem_GetBeamByStartObject(attacker_p)) != NULL)
        {
            if (!(pBeam->nFlags & 0x1000))
            {
                pxMath_SetFVector(point, Spheres[character][body_part].x, Spheres[character][body_part].y, Spheres[character][body_part].z, 0.0f);
                flag = CheckBeamToPoint(pBeam, point, intersection);

                if (flag)
                {
                    attacker_p->remulti_delay = abs(anim_p_info[attacker_p->animation_info.current_animation]->remultihit_delay);

                    attack_part.x = intersection[0];
                    attack_part.y = intersection[1];
                    attack_part.z = intersection[2];
                    g_hit_part = body_part;
                }
            }
        }
    }

    return flag;
}

/*
================
Character_Is_Hit_Weapon

Does the weapon of fighter i touch part k of fighter j's body? 0 when attacking_part isn't the weapon, 1 no, 2 yes. attack_part and g_hit_part say
where. The weapons are limbs of the model, tested at one or more points. If none of them hits, the beams count, but not for somebody who can't be
interrupted
================
*/
int Character_Is_Hit_Weapon(int i, int attacking_part, int j, int k)
{
    int hit;                                    // our name
    G_Object_Type *attacker_p;
    G_Object_Type *opp_p;                       // our name
    float distance;                             // our name

    hit = 1;
    attacker_p = &G_Objects[i + 1];
    opp_p = &G_Objects[j + 1];

    if (attacking_part != 17)
    {
        return 0;
    }

    switch (attacker_p->character_type)
    {
    case 2:                                 // gambit, three points of his staff
        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 115, 0, 0, 300);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }

        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 115, 0, 0, 0);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }

        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 115, 0, 0, -300);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }
        break;

    case 7:                                 // mystique
        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 116, 0, 0, 300);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }
        break;

    case 14:                                // psylocke
        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 115, 0, 0, -400);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }
        break;

    case 12:                                // forge
        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 115, 0, 0, 300);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }

        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 115, 0, 0, -100);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }
        break;

    case 6:    // toad, along his tongue
    {
        int mm;
        float tcollision;

        mm = 55;

        while (mm < 73)
        {
            tcollision = g_collision_dist_range;
            tgtGet_Sub_Object_Position(attacker_p, &tsobject, mm, 0, 0, 0);
            distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

            if (distance < tcollision)
            {
                if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
                {
                    attack_part.x = tsobject.x;
                    attack_part.y = tsobject.y;
                    attack_part.z = tsobject.z;
                    g_hit_part = k;
                    return 2;
                }
            }

            if (mm < 70)
            {
                mm += 2;
            }
            else
            {
                mm++;
            }
        }

        break;
    }

    case 18:                                // bishop, both guns
        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 118, -50, 0, 0);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }

        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 119, 50, 0, 0);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < g_collision_dist_range)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }
        break;

    case 10:    // nightcrawler, along his tail
    {
        int mm;
        float tcollision;

        mm = 117;

        while (mm < 126)
        {
            tcollision = g_collision_dist_range;
            tgtGet_Sub_Object_Position(attacker_p, &tsobject, mm, 0, 0, 0);
            distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

            if (distance < tcollision)
            {
                if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
                {
                    attack_part.x = tsobject.x;
                    attack_part.y = tsobject.y;
                    attack_part.z = tsobject.z;
                    g_hit_part = k;
                    return 2;
                }
            }

            mm += 2;
        }

        tgtGet_Sub_Object_Position(attacker_p, &tsobject, 128, 0, 0, -400);
        distance = NewDistance_2D(tsobject.x, tsobject.z, Spheres[j][k].x, Spheres[j][k].z);

        if (distance < tcollision)
        {
            if (fabsf(tsobject.y - Spheres[j][k].y) < g_collision_y_range)
            {
                attack_part.x = tsobject.x;
                attack_part.y = tsobject.y;
                attack_part.z = tsobject.z;
                g_hit_part = k;
                return 2;
            }
        }
        break;
    }
    }

    if ((!opp_p->uninteruptable_f && opp_p->iGround_React_f && attacker_p->gen_reaction_required[0][15])
            || !opp_p->uninteruptable_f || opp_p->uninteruptable_f == 4)
    {
        hit = CheckBeamToCharacterCollision(i, j, k) + 1;
    }

    return hit;
}

/*
================
Init_Character_Specific_Cameras

Moves the camera away from the fighters according to the bigger one of the two: the sentinel and the blob need the most room
================
*/
void Init_Character_Specific_Cameras(G_Object_Type *pObject)
{
    int ii;
    int jj;
    int iBiggest_Character;

    for (ii = 0; ii < 2; ii++)
    {
        for (jj = 0; jj < 2; jj++)
        {
            if (Char_Type_To_Size[G_Objects[jj + 1].character_type] < Char_Type_To_Size[G_Objects[ii + 1].character_type])
            {
                break;
            }

            iBiggest_Character = G_Objects[ii + 1].character_type;
        }
    }

    switch (iBiggest_Character)
    {
    case 20:                                // sentinel a
    case 23:                                // blob
        camera_info.min_dist = -2500.0f;
        camera_info.max_dist = -4400.0f;
        camera_info.view_angle = 0.6f;
        camera_info.move_limit = 64.0f;
        camera_info.height_offset = 160.0f;
        camera_info.focus_height_offset = 160.0f;
        camera_info.yr_step = 12.0f;
        camera_info.yr_limit = 0.0f;
        camera_info.fMax_Height = -340.0f;
        break;

    case 13:                                // juggernaut
        camera_info.min_dist = -2100.0f;
        camera_info.max_dist = -4400.0f;
        camera_info.view_angle = 0.6f;
        camera_info.move_limit = 64.0f;
        camera_info.height_offset = 160.0f;
        camera_info.focus_height_offset = 200.0f;
        camera_info.yr_step = 12.0f;
        camera_info.yr_limit = 0.0f;
        camera_info.fMax_Height = -340.0f;
        break;

    default:
        camera_info.min_dist = -1800.0f;
        camera_info.max_dist = -4500.0f;
        camera_info.view_angle = 0.6f;
        camera_info.move_limit = 64.0f;
        camera_info.height_offset = 260.0f;
        camera_info.focus_height_offset = 300.0f;
        camera_info.yr_step = 12.0f;
        camera_info.yr_limit = 0.0f;
        camera_info.fMax_Height = -340.0f;
        break;
    }
}

/*
================
Hide_And_Unhide_Parts

Hides a limb of a fighter's model, or shows it again when iOn_Off_f is false. iObj_Number is 1 or 2. -1 for iId stands for the limbs 115 to 118
================
*/
void Hide_And_Unhide_Parts(int iObj_Number, int iId, bool iOn_Off_f)
{
    if (iId < 0)
    {
        switch (iId)
        {
        case -1:
            Hidden_Pieces[iObj_Number][115] = iOn_Off_f;
            Hidden_Pieces[iObj_Number][116] = iOn_Off_f;
            Hidden_Pieces[iObj_Number][117] = iOn_Off_f;
            Hidden_Pieces[iObj_Number][118] = iOn_Off_f;
            break;
        }
    }
    else
    {
        Hidden_Pieces[iObj_Number][iId] = iOn_Off_f;
    }
}

/*
================
func_0011E610

Puts the weapons on a fighter's model back to where they are at the start (set_individual_links): when an attack or a throw gets through, the
fighter's own animation can't put them away any more. Only nightcrawler, psylocke and bishop have limbs that change
================
*/
void func_0011E610(G_Object_Type *object_p)
{
    switch (object_p->character_type)
    {
    case 18:                                // bishop
        Hidden_Pieces[object_p->object_number][118] = 1;
        Hidden_Pieces[object_p->object_number][119] = 1;
        Hidden_Pieces[object_p->object_number][122] = 1;
        Hidden_Pieces[object_p->object_number][120] = 0;
        Hidden_Pieces[object_p->object_number][120] = 0;    // BUG: 120 again, so the gun at his other side (121) can stay hidden
        break;

    case 10:                                // nightcrawler
        if (!object_p->flipped_f)
        {
            Hidden_Pieces[object_p->object_number][128] = 1;
            Hidden_Pieces[object_p->object_number][129] = 1;
            Hidden_Pieces[object_p->object_number][130] = 0;
        }
        else
        {
            Hidden_Pieces[object_p->object_number][128] = 1;
            Hidden_Pieces[object_p->object_number][129] = 0;
            Hidden_Pieces[object_p->object_number][130] = 1;
        }
        break;

    case 14:                                // psylocke
        Hidden_Pieces[object_p->object_number][115] = 1;
        break;
    }
}
