// GetOpponentDirection of control.cpp, between GetFaceCharacterAngle and CalculateSeperation
//
// OPEN: 2 of 82 instructions differ, one of them is missing: the original works out &G_Objects[opponent] into s2 and copies it to a0 for the second
// call (`addu s2,v1,s0`, `move a0,s2`), ours works it out in a0. s2 outlives the call, so the address was used once more behind it, by something
// that left no code. The same two calls match in GetFaceCharacterAngle, where the address is used behind them.
// Tried: the checks inside the macro in another order, twice, behind the call and not at all; `do { } while (0)` in place of the macro's braces (26 to 44
// differ); G_Objects + opponent; positions of the object read before and after the call; x2 and z2 exchanged; `if` on the address or a position behind the call
// (18 and 20 differ).

/*
================
GetOpponentDirection

Returns the direction from fighter opponent to fighter charac (both numbers from 1 on), from -2048 to 2048, measured from pelvis to pelvis
================
*/
float GetOpponentDirection(int charac, int opponent)
{
    float x1;
    float x2;
    float z1;
    float z2;
    float ang;
    GS_Object_Type pelvis_info;

    tgtGet_Sub_Object_Position(&G_Objects[charac], &pelvis_info, body_part[charac - 1][0], 0, 0, 0);
    x1 = pelvis_info.x;
    z1 = pelvis_info.z;

    tgtGet_Sub_Object_Position(&G_Objects[opponent], &pelvis_info, body_part[opponent - 1][0], 0, 0, 0);
    x2 = pelvis_info.x;
    z2 = pelvis_info.z;

    ang = ratan2(x1 - x2, z1 - z2);

    if (ang > 2048.0f)
    {
        ang -= 4096.0f;
    }
    else if (ang < -2048.0f)
    {
        ang += 4096.0f;
    }

    return ang;
}
