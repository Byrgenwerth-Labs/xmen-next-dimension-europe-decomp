// StormAnimControl of Anim_sto.cpp, its first function
//
// OPEN: 0 of 35 instructions differ, but what stands under the last `if` is made up. The original has `lw v0,current_move(object_p)` on line 71,
// one line in front of the closing brace, and does nothing with it. The compiler leaves such a load for a test whose statements were thrown away
// late, because nobody reads what they set. It has to be one test against 0 (IDLE_MOVE) with a test of a float inside; 47 other forms give other
// code. Without the `if` 4 of 35 instructions differ.

/*
================
StormAnimControl

Is called every frame while an animation of Storm's own runs. In her third version, a Storm who isn't turned yet is turned to the opponent and
mirrored to fit
================
*/
void StormAnimControl(G_Object_Type *object_p, int i)
{
    if (object_p->character_sub_type == 2)
    {
        if (object_p->yr == 0.0f)
        {
            if (object_p->x < G_Objects[object_p->last_nearest_player + 1].x)
            {
                object_p->flipped_f = 0;
                object_p->yr = -1024.0f;
            }
            else
            {
                object_p->flipped_f = 1;
                object_p->yr = 1024.0f;
            }
        }

        if (object_p->current_move == IDLE_MOVE)
        {
            if (object_p->yr < 0.0f)
            {
                // guess: something was worked out here that nobody reads
                object_p++;
                i++;
            }
        }
    }
}
