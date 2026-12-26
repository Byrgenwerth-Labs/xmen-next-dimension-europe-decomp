// Transition.cpp -- arena transitions, character interactions and Danger Room transitions

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "graphlib.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int G_Transition_f = 0;
TRANSITION_ITEM game_transition_list[161] = {
    {
        0.0f, 0.0f, -3000.0f, 0.0f, 5000.0f, -1.5f, 0.4f, 0.7f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1, -1,
        -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -5000.0f, 3500.0f, 5500.0f, -1.57f, 0.4f, 0.7f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -1300.0f, 250.0f, 1800.0f, -1.57f, 1.4f, 1.0f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -5000.0f, 3500.0f, 5500.0f, -1.57f, 0.4f, 0.7f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, -1200.0f, 1500.0f, 5500.0f, 4.7f, 2.5f, 2.0f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -1200.0f, 1500.0f, 5500.0f, 4.7f, 2.5f, 2.0f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 64, -1, 0, { { 0 } }
    },
    {
        800.0f, 0.0f, 4000.0f, 1500.0f, 4000.0f, 2.14f, 2.5f, 1.55f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1,
        -1, -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 1200.0f, 1500.0f, 5500.0f, 1.7f, 2.5f, 2.0f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 1000.0f, 0.0f, 1500.0f, 5500.0f, 3.14f, 1.5f, 1.55f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 1000.0f, 0.0f, 1500.0f, 5500.0f, 3.14f, 1.5f, 1.55f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 1000.0f, 0.0f, 1500.0f, 5500.0f, 3.14f, 1.5f, 1.55f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 1000.0f, 0.0f, 1500.0f, 5500.0f, 3.14f, 1.5f, 1.55f, 256.0f, CHARACTER_INTERACTION, 0, 0, 0, -1, -1,
        -1, -1, 0, -1, 0, { { 0 } }
    },
    {
        2000.0f, 0.0f, -14000.0f, 8500.0f, 21096.0f, -1.57f, 1.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3454, 3455, 0,
        1, -1, 4, -1, 2, 0, 0, { { 0 } }
    },
    {
        -3500.0f, 0.0f, -14000.0f, 8500.0f, 21096.0f, -1.57f, 1.9f, 0.7f, 256.0f, TRANSITION_TYPE_2, 3452, 3453, 0,
        1, -1, 4, -1, 0, 1, 0, { { 0 } }
    },
    {
        4000.0f, 0.0f, -12000.0f, 5000.0f, 24096.0f, -1.5f, 2.0f, 1.7f, 256.0f, TRANSITION_TYPE_1, 3469, 3470, 0,
        2, -1, 4, -1, 0, 2, 0, { { 0 } }
    },
    {
        -5000.0f, 0.0f, 0.0f, 3100.0f, 10000.0f, 0.0f, 1.5f, 0.5f, 256.0f, TRANSITION_TYPE_1, 3471, 3472, 2, 1, -1,
        4, -1, 0, -1, 0, { { 0 } }
    },
    {
        -250.0f, 0.0f, -10500.0f, 7000.0f, 10500.0f, -1.5f, 0.75f, 0.8f, 256.0f, TRANSITION_TYPE_1, 3473, 3474, 2,
        1, -1, 4, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8500.0f, 2500.0f, 5250.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3486, 3487, 0, 0,
        -1, 4, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -2500.0f, 2500.0f, 6000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3480, 3481, 0, 0,
        -1, 4, -1, 0, -1, 0, { { 0 } }
    },
    {
        -250.0f, 0.0f, -4000.0f, 0.0f, 6000.0f, -1.57f, 0.7f, 1.0f, 256.0f, TRANSITION_TYPE_1, 3482, 3483, 1, 1,
        -1, 4, -1, 48, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -7500.0f, 2000.0f, 6500.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3488, 3489, 2, 2,
        -1, 4, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -2500.0f, 2800.0f, 6000.0f, -1.57f, 1.0f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3480, 3481, 2, 2,
        -1, 4, 0, -1, 0, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8500.0f, 2800.0f, 6000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3486, 3487, 2, 2,
        -1, 4, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 2800.0f, 6000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3486, 3487, 1, 1,
        -1, 4, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 1500.0f, 6000.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3480, 3481, 1, 1, -1, 4,
        -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 4, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 4, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 4, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, -20000.0f, 10000.0f, 32096.0f, -1.4f, 1.5f, 1.0f, 256.0f, TRANSITION_TYPE_2, 3496, 3497, 0, 3,
        -1, 5, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -19000.0f, 9000.0f, 25096.0f, -1.5f, 1.0f, 1.0f, 256.0f, TRANSITION_TYPE_1, 3498, 3499, 0, 1,
        -1, 5, -1, 0, -1, 0, { { 0 } }
    },
    {
        9000.0f, 0.0f, -15000.0f, 8500.0f, 22096.0f, -2.0f, 1.0f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3500, 3501, 1,
        3, -1, 5, -1, 0, -1, 0, { { 0 } }
    },
    {
        6000.0f, 0.0f, -12000.0f, 8500.0f, 22096.0f, -1.0f, 1.0f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3502, 3503, 2,
        3, -1, 5, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -19000.0f, 9000.0f, 25096.0f, -1.5f, 1.0f, 1.0f, 256.0f, TRANSITION_TYPE_1, 3498, 3499, 0, 2,
        -1, 5, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -10000.0f, 4000.0f, 7000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3514, 3515, 3, 3,
        -1, 5, -1, 1, -1, 0, { { 0 } }
    },
    {
        1000.0f, 0.0f, 8000.0f, 4000.0f, 8000.0f, 1.4f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3518, 3519, 0, 0,
        -1, 5, -1, 1, -1, 0, { { 0 } }
    },
    {
        -250.0f, 0.0f, -10000.0f, 4000.0f, 7000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3514, 3515, 3,
        3, -1, 5, -1, 1, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 5, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        -2000.0f, 0.0f, -22000.0f, 500.0f, 22096.0f, -1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3533, 3534, 1,
        2, -1, 6, -1, 1, -1, 0, { { 0 } }
    },
    {
        30000.0f, 0.0f, 5000.0f, 500.0f, 27000.0f, 3.14f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3533, 3534, 0, 2,
        -1, 6, -1, 1, 1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -10000.0f, 3500.0f, 22096.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3535, 3536, 0, 1,
        -1, 6, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -5000.0f, 5000.0f, 18000.0f, -1.57f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3537, 3538, 4, 0,
        -1, 6, -1, 8, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8000.0f, 500.0f, 22096.0f, -1.57f, 1.9f, 1.5f, 256.0f, TRANSITION_TYPE_1, 3539, 3540, 3, 4,
        -1, 6, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8000.0f, 1200.0f, 18096.0f, -1.57f, 6.28f, 0.7f, 256.0f, TRANSITION_TYPE_2, 3531, 3532, 2, 3,
        -1, 6, -1, 4, 2, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -12000.0f, 6500.0f, 11000.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3551, 3552, 2, 2,
        -1, 6, -1, 16, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -12000.0f, 5000.0f, 9500.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3553, 3554, 2, 2,
        -1, 6, -1, 16, -1, 0, { { 0 } }
    },
    {
        -500.0f, 0.0f, -12000.0f, 7000.0f, 10500.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3549, 3550, 4,
        4, -1, 6, -1, 16, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 1000.0f, 4000.0f, -1.53f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3547, 3548, 2, 2, -1, 6,
        -1, 16, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -11000.0f, 4500.0f, 8000.0f, -1.6f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3555, 3556, 4, 4,
        -1, 6, -1, 16, -1, 0, { { 0 } }
    },
    {
        -10000.0f, 0.0f, 0.0f, 4000.0f, 8000.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3553, 3554, 4, 4,
        -1, 6, -1, 16, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 6, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 6, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 6, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 6, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, -2500.0f, 2500.0f, 6000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3566, 3567, 1, 1,
        -1, 7, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8000.0f, 3000.0f, 6500.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3572, 3573, 2, 2,
        -1, 7, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 2000.0f, 6500.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3566, 3567, 2, 2, -1, 7,
        -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8000.0f, 4000.0f, 7000.0f, -1.57f, 0.3f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3568, 3569, 2, 2,
        -1, 7, -1, 0, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 7, -1, 1, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 7, -1, 1, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 7, -1, 1, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 7, -1, 1, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 7, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, -10.0f, -10000.0f, 4000.0f, 8000.0f, -1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_2, 3584, 3585, 0, 1,
        -1, 8, -1, 1, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -7500.0f, 0.0f, 9000.0f, -1.57f, 1.4f, 0.7f, 256.0f, TRANSITION_TYPE_3, 3586, 3587, 1, 2, -1,
        8, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -10000.0f, 3500.0f, 6500.0f, -1.57f, 0.3f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3595, 3596, 0, 0,
        -1, 8, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 2800.0f, 5500.0f, -1.57f, 0.3f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3599, 3600, 0, 0,
        -1, 8, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -1000.0f, 3000.0f, 6500.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3591, 3592, 0, 0,
        -1, 8, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 2800.0f, 5500.0f, -1.57f, 0.3f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3599, 3600, 1, 1,
        -1, 8, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 3000.0f, 6500.0f, -1.57f, 0.5f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3597, 3598, 2, 2,
        -1, 8, -1, 0, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 8, -1, 1, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 8, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        4000.0f, -30.0f, -3000.0f, 3000.0f, 8000.0f, -1.57f, 1.3f, 0.7f, 256.0f, TRANSITION_TYPE_2, 3608, 3609, 0,
        1, -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        -9000.0f, 0.0f, 300.0f, 5000.0f, 7500.0f, 0.0f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3610, 3611, 0, 0,
        -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -6500.0f, 4000.0f, 7000.0f, -1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3612, 3613, 1, 2,
        -1, 9, -1, 0, -1, -1, { { 0 } }
    },
    {
        0.0f, 0.0f, -11000.0f, 3300.0f, 6500.0f, -1.57f, 0.8f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3621, 3622, 0, 0,
        -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -10000.0f, 3700.0f, 10000.0f, -1.57f, 1.0f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3623, 3624, 1, 1,
        -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 2500.0f, 5250.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3623, 3624, 0, 0,
        -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        300.0f, 0.0f, -8000.0f, 1700.0f, 5000.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3623, 3624, 2, 2,
        -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        1500.0f, 0.0f, -10000.0f, 3700.0f, 8000.0f, -2.0f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3623, 3624, 0, 0,
        -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 2800.0f, 5500.0f, -1.57f, 0.3f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3623, 3624, 0, 0,
        -1, 9, -1, 0, 0, -1, { { 0 } }
    },
    {
        4000.0f, -30.0f, -3000.0f, 3000.0f, 8000.0f, -0.87f, 1.3f, 0.7f, 256.0f, TRANSITION_TYPE_2, 3608, 3609, 0,
        1, -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        4000.0f, -30.0f, -3000.0f, 3000.0f, 8000.0f, -2.27f, 1.3f, 0.7f, 256.0f, TRANSITION_TYPE_2, 3608, 3609, 0,
        1, -1, 9, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 9, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 9, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 9, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 9, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 9, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        750.0f, 0.0f, -20000.0f, 8500.0f, 23000.0f, -1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3633, 3634, 0,
        1, -1, 10, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -11000.0f, 3300.0f, 6500.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3642, 3643, 0, 0,
        -1, 10, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -10000.0f, 3800.0f, 7500.0f, -1.6f, 0.3f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3646, 3647, 0, 0,
        -1, 10, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -2500.0f, 2500.0f, 6000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3638, 3639, 0, 0,
        -1, 10, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -9000.0f, 2500.0f, 6000.0f, -1.57f, 0.4f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3644, 3645, 1, 1,
        -1, 10, -1, 0, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 10, -1, 1, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 10, -1, 1, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 10, -1, 1, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 10, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        -8000.0f, 0.0f, 0.0f, 2500.0f, 10000.0f, 0.0f, 2.8f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3654, 3655, 0, 1, -1,
        11, -1, 0, -1, 0, { { 0 } }
    },
    {
        17500.0f, 0.0f, 0.0f, 2500.0f, 10000.0f, 3.0f, 2.8f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3654, 3655, 0, 1, -1,
        11, -1, 0, -1, 0, { { 0 } }
    },
    {
        -12000.0f, 0.0f, -21000.0f, 0.0f, 20000.0f, 0.0f, 2.8f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3654, 3655, 0, 1,
        -1, 11, -1, 0, -1, 0, { { 0 } }
    },
    {
        22000.0f, 0.0f, -21000.0f, 0.0f, 20000.0f, 3.0f, 2.8f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3654, 3655, 0, 1,
        -1, 11, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -20000.0f, 0.0f, 7000.0f, -1.57f, 1.57f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3669, 3670, 0, 0, -1,
        11, -1, 0, -1, 0, { { 0 } }
    },
    {
        200.0f, 0.0f, 6000.0f, 1000.0f, 7000.0f, 1.57f, 1.2f, 0.7f, 256.0f, TRANSITION_TYPE_3, 3660, 3661, 1, 2,
        -1, 11, -1, 32, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -6600.0f, 4000.0f, 7000.0f, -1.57f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3662, 3663, 2, 0,
        -1, 11, -1, 0, -1, 0, { { 0 } }
    },
    {
        100.0f, 0.0f, -10000.0f, 4000.0f, 6500.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3673, 3674, 2, 2,
        -1, 11, -1, 1, -1, 0, { { 0 } }
    },
    {
        150.0f, 0.0f, -12000.0f, 4000.0f, 6500.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3671, 3672, 2, 2,
        -1, 11, -1, 0, -1, 0, { { 0 } }
    },
    {
        75.0f, 0.0f, -12000.0f, 4000.0f, 6500.0f, -1.57f, 0.7f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3671, 3672, 1, 1,
        -1, 11, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -12000.0f, 4000.0f, 7000.0f, -1.57f, 1.16f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3671, 3672, 0, 0,
        -1, 11, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 11, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 11, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 11, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 11, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 11, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        6000.0f, 0.0f, 0.0f, 2000.0f, 7000.0f, 3.1f, 0.8f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3682, 3683, 0, 1, -1,
        12, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -6000.0f, 4200.0f, 8000.0f, -1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3684, 3685, 1, 2,
        -1, 12, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -8000.0f, 3000.0f, 6000.0f, -1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3695, 3696, 0, 0,
        -1, 12, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -10000.0f, 4000.0f, 7000.0f, -1.57f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3695, 3696, 0, 0,
        -1, 12, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -11000.0f, 4000.0f, 7000.0f, -1.57f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3693, 3694, 1, 1,
        -1, 12, -1, 0, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, -3500.0f, 4000.0f, 7000.0f, -1.57f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3689, 3690, 2, 2,
        -1, 12, -1, 0, -1, 0, { { 0 } }
    },
    {
        500.0f, 0.0f, -9000.0f, 3500.0f, 6000.0f, -1.57f, 0.6f, 0.7f, 256.0f, TRANSITION_TYPE_1, 3695, 3696, 2, 2,
        -1, 12, -1, 0, -1, 0, { { 0 } }
    },
    {
        -4593.0f, -24145.0f, 1000.0f, 8500.0f, 12096.0f, 1.57f, 0.9f, 0.7f, 256.0f, TRANSITION_TYPE_1, 0, 0, 0, 1,
        -1, 12, -1, 1, -1, 0, { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, TRANSITION_TYPE_1, 0, 0, 0, 0, -1, 12, -1, 0, 0, 0,
        { { 0 } }
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, NULL_TRANSITION, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0,
        { { 0 } }
    }
};
TRANSITION_DEF transition_list = { 0, 0, 6, game_transition_list };
unsigned char background_transition_start[9] = { 16, 32, 48, 64, 80, 96, 112, 128, 144 };
unsigned char background_transition_end[9] = { 32, 48, 64, 80, 96, 112, 128, 144, 160 };
int G_Transition_Number;
TRANSITION_ITEM *G_Transition_ptr;
TRANSITION_SPLINE_DEF transition_spline_list[4];
float trans_obj_x;
float trans_obj_y;
float trans_obj_z;
float trans_obj_yr;
unsigned int g_last_transition_time;

/*
================
InitTransitionInstances

Initialises the transition list, spline table and active transition state for an arena
================
*/
void InitTransitionInstances()
{
    int i;
    int count;
    TRANSITION_ITEM *transition_ptr;

    transition_ptr = transition_list.transition;
    count = 0;

    while (transition_ptr->type != NULL_TRANSITION)
    {
        transition_ptr->instance_count = 0;

        for (i = 0; i < 24; i++)
        {
            transition_ptr->instances[i].flags = 0;
            transition_ptr->instances[i].break_group = -1;
            transition_ptr->instances[i].only_break = -1;
            transition_ptr->instances[i].bitflags = 0;
        }

        transition_ptr++;
        count++;
    }

    transition_list.count = count;

    for (i = 0; i < MAX_SPLINES; i++)
    {
        transition_spline_list[i].ptr = NULL;
    }

    G_Transition_f = 0;
}

/*
================
ResetTransitionInstanceFlags

Clears the per-instance flags on every transition item in the transition list
================
*/
void ResetTransitionInstanceFlags()
{
    int i;
    TRANSITION_ITEM *transition_ptr;

    transition_ptr = transition_list.transition;

    while (transition_ptr->type != NULL_TRANSITION)
    {
        for (i = 0; i < 24; i++)
        {
            transition_ptr->instances[i].flags = 0;
        }

        transition_ptr++;
    }
}

/*
================
AdjustInteractionPosition

Turns a place and an angle that are given beside an object of the arena into those of the world, and keeps those of the object in trans_obj_x and so
on. Without interaction_ptr it takes the instance that the debug menu shows. A transition without instances has its place in the world already
================
*/
void AdjustInteractionPosition(TRANSITION_ITEM *transition, INTERACTION_DEF *interaction_ptr, float *trans_x, float *trans_y, float *trans_z,
        float *trans_yr)
{
    pxVec4f trans_vec;

    pxMath_SetFVector(trans_vec, *trans_x, *trans_y, *trans_z, 0.0f);

    if (transition->instance_count)
    {
        if (!interaction_ptr)
        {
            interaction_ptr = transition->instances;
            interaction_ptr += transition_list.interaction_view;
        }

        tgtGet_Sub_Object_Position(G_Objects, &tsobject, interaction_ptr->object, 0, 0, 0);
        tgtGet_Sub_Object_Rotation(G_Objects, &tsobject, interaction_ptr->object);
        tsobject.yr = interaction_ptr->angle;

        trans_obj_x = tsobject.x;
        if (transition->flag & 1)
        {
            trans_obj_y = tsobject.y;
        }
        else
        {
            trans_obj_y = G_Camera.floor_height;
        }
        trans_obj_z = tsobject.z;
        trans_obj_yr = tsobject.yr;

        Rotate2DCoords(tsobject.yr * 6.2831853f / 4096.0f, trans_vec, trans_vec);
        trans_vec[0] += tsobject.x;
        trans_vec[1] += G_Camera.floor_height;
        trans_vec[2] += tsobject.z;
        *trans_x = trans_vec[0];
        *trans_y = trans_vec[1];
        *trans_z = trans_vec[2];

        *trans_yr += tsobject.yr * 6.2831853f / 4096.0f;
        if (*trans_yr > 3.1415927f)
        {
            *trans_yr -= 6.2831853f;
        }
        else if (*trans_yr < -3.1415927f)
        {
            *trans_yr += 6.2831853f;
        }
    }
}

/*
================
DisplayTransitionInfo

Debug display (G_Flags2.transition): draws on the floor what CheckTransition looks at. The area of the transition is red on its near side and green on
the far one, its spline is grey. When flag says that the transition would start now, the sector where the opponent has to stand is white, and a line
joins the place with both fighters
================
*/
void DisplayTransitionInfo(TRANSITION_ITEM *transition, G_Object_Type *object1_p, G_Object_Type *object2_p, int flag)
{
    int i;
    float ang1;
    float ang2;
    float temp_ang;
    float dist;
    float step;
    float trans_x;
    float trans_y;
    float trans_z;
    float trans_yr;
    float avg_angle;
    float opponent_angle;
    float transition_angle;
    int line_count;
    float lines[80][4];
    int rgba[80][4];
    pxVec4f temp_vec;

    line_count = 0;

    trans_x = transition->x;
    trans_y = transition->y;
    trans_z = transition->z;
    trans_yr = transition->target_direction;
    if (trans_yr > 3.1415927f)
    {
        trans_yr -= 6.2831853f;
    }
    else if (trans_yr < -3.1415927f)
    {
        trans_yr += 6.2831853f;
    }

    AdjustInteractionPosition(transition, NULL, &trans_x, &trans_y, &trans_z, &trans_yr);
    trans_y += -32.0f;

    // The place in front of the first fighter
    tgtGet_Sub_Object_Position(object1_p, &sub_object, body_part[object1_p->object_number - 1][0], 0, 0, 0);
    avg_angle = (object1_p->yr - 1024.0f) * 6.2831853f / 4096.0f;
    if (avg_angle < -3.1415927f)
    {
        avg_angle += 6.2831853f;
    }
    else if (avg_angle > 3.1415927f)
    {
        avg_angle -= 6.2831853f;
    }
    pxMath_SetFVector(temp_vec, transition->offset, 0.0f, 0.0f, 0.0f);
    Rotate2DCoords(avg_angle, temp_vec, temp_vec);
    sub_object.x += temp_vec[0];
    sub_object.z += temp_vec[2];

    tgtGet_Sub_Object_Position(object2_p, &sub_object2, body_part[object2_p->object_number - 1][0], 0, 0, 0);

    // The area, between two arcs around its middle
    ang1 = trans_yr - transition->target_angle * 0.5f;
    ang2 = ang1 + transition->target_angle;
    if (ang1 > 3.1415927f)
    {
        ang1 -= 6.2831853f;
    }
    else if (ang1 < -3.1415927f)
    {
        ang1 += 6.2831853f;
    }
    if (ang2 > 3.1415927f)
    {
        ang2 -= 6.2831853f;
    }
    else if (ang2 < -3.1415927f)
    {
        ang2 += 6.2831853f;
    }

    step = transition->target_angle * 0.125f;
    if (ang1 - ang2 - transition->target_angle > 0.5f || ang1 - ang2 - transition->target_angle < -0.5f)
    {
        step = -step;
    }

    pxMath_SetFVector(temp_vec, transition->min_dist, 0.0f, 0.0f, 0.0f);
    Rotate2DCoords(ang1, temp_vec, temp_vec);
    lines[line_count][0] = trans_x + temp_vec[0];
    lines[line_count][1] = trans_y;
    lines[line_count][2] = trans_z + temp_vec[2];
    lines[line_count][3] = 1.0f;
    rgba[line_count][0] = 192;
    rgba[line_count][1] = 32;
    rgba[line_count][2] = 32;
    rgba[line_count][3] = 0;
    line_count++;

    lines[line_count][0] = trans_x;
    lines[line_count][1] = trans_y;
    lines[line_count][2] = trans_z;
    lines[line_count][3] = 1.0f;
    rgba[line_count][0] = 192;
    rgba[line_count][1] = 32;
    rgba[line_count][2] = 32;
    rgba[line_count][3] = 0;
    line_count++;

    pxMath_SetFVector(temp_vec, transition->min_dist, 0.0f, 0.0f, 0.0f);
    Rotate2DCoords(ang2, temp_vec, temp_vec);
    lines[line_count][0] = trans_x + temp_vec[0];
    lines[line_count][1] = trans_y;
    lines[line_count][2] = trans_z + temp_vec[2];
    lines[line_count][3] = 1.0f;
    rgba[line_count][0] = 192;
    rgba[line_count][1] = 32;
    rgba[line_count][2] = 32;
    rgba[line_count][3] = 0;
    line_count++;

    temp_ang = ang2;
    for (i = 0; i < 8; i++)
    {
        temp_ang += step;
        if (temp_ang < -3.1415927f)
        {
            temp_ang += 6.2831853f;
        }
        else if (temp_ang > 3.1415927f)
        {
            temp_ang -= 6.2831853f;
        }

        pxMath_SetFVector(temp_vec, transition->min_dist, 0.0f, 0.0f, 0.0f);
        Rotate2DCoords(temp_ang, temp_vec, temp_vec);
        lines[line_count][0] = trans_x + temp_vec[0];
        lines[line_count][1] = trans_y;
        lines[line_count][2] = trans_z + temp_vec[2];
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 192;
        rgba[line_count][1] = 32;
        rgba[line_count][2] = 32;
        rgba[line_count][3] = 0;
        line_count++;
    }

    pxMath_SetFVector(temp_vec, transition->max_dist, 0.0f, 0.0f, 0.0f);
    Rotate2DCoords(ang1, temp_vec, temp_vec);
    lines[line_count][0] = trans_x + temp_vec[0];
    lines[line_count][1] = trans_y;
    lines[line_count][2] = trans_z + temp_vec[2];
    lines[line_count][3] = 1.0f;
    rgba[line_count][0] = 32;
    rgba[line_count][1] = 192;
    rgba[line_count][2] = 32;
    rgba[line_count][3] = 0;
    line_count++;

    lines[line_count][0] = trans_x;
    lines[line_count][1] = trans_y;
    lines[line_count][2] = trans_z;
    lines[line_count][3] = 1.0f;
    rgba[line_count][0] = 32;
    rgba[line_count][1] = 192;
    rgba[line_count][2] = 32;
    rgba[line_count][3] = 0;
    line_count++;

    pxMath_SetFVector(temp_vec, transition->max_dist, 0.0f, 0.0f, 0.0f);
    Rotate2DCoords(ang2, temp_vec, temp_vec);
    lines[line_count][0] = trans_x + temp_vec[0];
    lines[line_count][1] = trans_y;
    lines[line_count][2] = trans_z + temp_vec[2];
    lines[line_count][3] = 1.0f;
    rgba[line_count][0] = 32;
    rgba[line_count][1] = 192;
    rgba[line_count][2] = 32;
    rgba[line_count][3] = 0;
    line_count++;

    temp_ang = ang2;
    for (i = 0; i < 8; i++)
    {
        temp_ang += step;
        if (temp_ang < -3.1415927f)
        {
            temp_ang += 6.2831853f;
        }
        else if (temp_ang > 3.1415927f)
        {
            temp_ang -= 6.2831853f;
        }

        pxMath_SetFVector(temp_vec, transition->max_dist, 0.0f, 0.0f, 0.0f);
        Rotate2DCoords(temp_ang, temp_vec, temp_vec);
        lines[line_count][0] = trans_x + temp_vec[0];
        lines[line_count][1] = trans_y;
        lines[line_count][2] = trans_z + temp_vec[2];
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 32;
        rgba[line_count][1] = 192;
        rgba[line_count][2] = 32;
        rgba[line_count][3] = 0;
        line_count++;
    }

    ASSERT_M(line_count < MAX_LINES, 6757);
    DrawLinesRGBA(&lines[0][0], &rgba[0][0], line_count);

    if (transition->spline != -1 && transition_spline_list[transition->spline].ptr)
    {
        int count;
        NEW_WALLSECTION_DEF *ptr;       // our name

        line_count = 0;
        count = transition_spline_list[transition->spline].count;
        ptr = transition_spline_list[transition->spline].ptr;
        for (i = 0; i < count + 1; i++)
        {
            lines[line_count][0] = ptr[i % count].point1[0];
            lines[line_count][1] = trans_y;
            lines[line_count][2] = ptr[i % count].point1[2];
            lines[line_count][3] = 1.0f;
            rgba[line_count][0] = 192;
            rgba[line_count][1] = 192;
            rgba[line_count][2] = 192;
            rgba[line_count][3] = 0;
            line_count++;
        }

        ASSERT_M(line_count < MAX_LINES, 6806);
        DrawLinesRGBA(&lines[0][0], &rgba[0][0], line_count);
    }

    if (flag)
    {
        line_count = 0;

        dist = NewDistance_2D(sub_object.x, sub_object.z, sub_object2.x, sub_object2.z);

        transition_angle = atan2f(trans_x - sub_object.x, trans_z - sub_object.z);
        if (transition_angle < -3.1415927f)
        {
            transition_angle += 6.2831853f;
        }
        else if (transition_angle > 3.1415927f)
        {
            transition_angle -= 6.2831853f;
        }

        opponent_angle = atan2f(sub_object2.x - sub_object.x, sub_object2.z - sub_object.z);
        if (opponent_angle < -3.1415927f)
        {
            opponent_angle += 6.2831853f;
        }
        else if (opponent_angle > 3.1415927f)
        {
            opponent_angle -= 6.2831853f;
        }

        // Halfway between the two directions
        avg_angle = transition_angle + angle_diff_rad(opponent_angle, transition_angle) * 0.5f;
        if (avg_angle < -3.1415927f)
        {
            avg_angle += 6.2831853f;
        }
        else if (avg_angle > 3.1415927f)
        {
            avg_angle -= 6.2831853f;
        }

        ang1 = avg_angle - transition->opponent_angle * 0.5f;
        if (ang1 < -3.1415927f)
        {
            ang1 += 6.2831853f;
        }
        pxMath_SetFVector(temp_vec, 0.0f, dist, 0.0f, 0.0f);
        Rotate2DCoords(ang1, temp_vec, temp_vec);
        lines[line_count][0] = sub_object.x + temp_vec[0];
        lines[line_count][1] = trans_y;
        lines[line_count][2] = sub_object.z + temp_vec[2];
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 192;
        rgba[line_count][1] = 192;
        rgba[line_count][2] = 192;
        rgba[line_count][3] = 0;
        line_count++;

        lines[line_count][0] = sub_object.x;
        lines[line_count][1] = trans_y;
        lines[line_count][2] = sub_object.z;
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 192;
        rgba[line_count][1] = 192;
        rgba[line_count][2] = 192;
        rgba[line_count][3] = 0;
        line_count++;

        ang2 = avg_angle + transition->opponent_angle * 0.5f;
        if (ang2 > 3.1415927f)
        {
            ang2 -= 6.2831853f;
        }
        pxMath_SetFVector(temp_vec, 0.0f, dist, 0.0f, 0.0f);
        Rotate2DCoords(ang2, temp_vec, temp_vec);
        lines[line_count][0] = sub_object.x + temp_vec[0];
        lines[line_count][1] = trans_y;
        lines[line_count][2] = sub_object.z + temp_vec[2];
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 192;
        rgba[line_count][1] = 192;
        rgba[line_count][2] = 192;
        rgba[line_count][3] = 0;
        line_count++;

        step = transition->opponent_angle * 0.125f;
        if (ang1 - ang2 - transition->opponent_angle > 0.5f || ang1 - ang2 - transition->opponent_angle < -0.5f)
        {
            step = -step;
        }

        for (i = 0; i < 8; i++)
        {
            ang2 += step;
            if (ang2 < -3.1415927f)
            {
                ang2 += 6.2831853f;
            }
            else if (ang2 > 3.1415927f)
            {
                ang2 -= 6.2831853f;
            }

            pxMath_SetFVector(temp_vec, 0.0f, dist, 0.0f, 0.0f);
            Rotate2DCoords(ang2, temp_vec, temp_vec);
            lines[line_count][0] = sub_object.x + temp_vec[0];
            lines[line_count][1] = trans_y;
            lines[line_count][2] = sub_object.z + temp_vec[2];
            lines[line_count][3] = 1.0f;
            rgba[line_count][0] = 192;
            rgba[line_count][1] = 192;
            rgba[line_count][2] = 192;
            rgba[line_count][3] = 0;
            line_count++;
        }

        ASSERT_M(line_count < MAX_LINES, 7019);
        DrawLinesRGBA(&lines[0][0], &rgba[0][0], line_count);

        // From the transition to the first fighter and on to the second
        line_count = 0;
        lines[line_count][0] = trans_x;
        lines[line_count][1] = trans_y;
        lines[line_count][2] = trans_z;
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 192;
        rgba[line_count][1] = 32;
        rgba[line_count][2] = 192;
        rgba[line_count][3] = 0;
        line_count++;

        lines[line_count][0] = sub_object.x;
        lines[line_count][1] = trans_y;
        lines[line_count][2] = sub_object.z;
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 192;
        rgba[line_count][1] = 32;
        rgba[line_count][2] = 192;
        rgba[line_count][3] = 0;
        line_count++;

        lines[line_count][0] = sub_object2.x;
        lines[line_count][1] = trans_y;
        lines[line_count][2] = sub_object2.z;
        lines[line_count][3] = 1.0f;
        rgba[line_count][0] = 32;
        rgba[line_count][1] = 192;
        rgba[line_count][2] = 192;
        rgba[line_count][3] = 0;
        line_count++;

        DrawLinesRGBA(&lines[0][0], &rgba[0][0], line_count);
    }
}

/*
================
CheckTransition

Returns 1 when the two fighters stand so that a transition, or an attack that uses something in the arena, can start: at the right distance from its
place (or inside its spline), the attacker on the right side of it, and the opponent between the attacker and the place. The place, at which the
animations are played, is then in interaction_info. interaction_ptr is the instance to look at; NULL is right for a transition that has none
================
*/
int CheckTransition(TRANSITION_ITEM *transition, INTERACTION_DEF *interaction_ptr, G_Object_Type *attacker_p, G_Object_Type *opponent_p)
{
    int flag;
    int within_arena;
    int within_spline;
    int attacker_area;
    int opponent_area;
    float dist1;
    float dist2;
    float trans_x;
    float trans_y;
    float trans_z;
    float trans_yr;
    float targ_angle1;
    float targ_angle2;          // our name
    float attack_angle;
    float opponent_angle;
    float transition_angle;
    float target_ang_diff;
    pxVec4f point;
    pxVec4f temp_vec;

    flag = 0;
    within_arena = 0;
    within_spline = 0;

    if (params2.game_mode == GAME_MODE_PRACTICE && g_Con.Practice.iNo_Sequences_f)
    {
        return 0;
    }

    if ((transition->transition_arena != -1 && transition->transition_arena != Background_Number)
            || (transition->transition_sub_arena != -1 && transition->transition_sub_arena != Background_Sub_Number))
    {
        return 0;
    }

    if ((transition->flag & 4) && !g_xmansion_court_f)
    {
        return 0;
    }

    trans_x = transition->x;
    trans_y = transition->y;
    trans_z = transition->z;
    trans_yr = transition->target_direction;
    if (trans_yr > 3.1415927f)
    {
        trans_yr -= 6.2831853f;
    }
    else if (trans_yr < -3.1415927f)
    {
        trans_yr += 6.2831853f;
    }

    AdjustInteractionPosition(transition, interaction_ptr, &trans_x, &trans_y, &trans_z, &trans_yr);

    tgtGet_Sub_Object_Position(attacker_p, &sub_object, body_part[attacker_p->object_number - 1][0], 0, 0, 0);
    dist1 = NewDistance_2D(trans_x, trans_z, sub_object.x, sub_object.z);
    if (transition->spline == -1)
    {
        if (dist1 < transition->min_dist || dist1 > transition->max_dist)
        {
            return 0;
        }
    }

    // What counts for the angles is a place in front of the attacker
    attack_angle = (attacker_p->yr - 1024.0f) * 6.2831853f / 4096.0f;
    if (attack_angle < -3.1415927f)
    {
        attack_angle += 6.2831853f;
    }
    else if (attack_angle > 3.1415927f)
    {
        attack_angle -= 6.2831853f;
    }
    pxMath_SetFVector(temp_vec, transition->offset, 0.0f, 0.0f, 0.0f);
    Rotate2DCoords(attack_angle, temp_vec, temp_vec);
    sub_object.x += temp_vec[0];
    sub_object.z += temp_vec[2];

    tgtGet_Sub_Object_Position(opponent_p, &sub_object2, body_part[opponent_p->object_number - 1][0], 0, 0, 0);
    dist2 = NewDistance_2D(trans_x, trans_z, sub_object2.x, sub_object2.z);
    if (transition->spline == -1)
    {
        if (dist2 < transition->min_dist || dist2 > transition->max_dist)
        {
            return 0;
        }
    }

    targ_angle1 = -(transition->target_angle * 0.5f);
    targ_angle2 = transition->target_angle * 0.5f;

    attack_angle = atan2f(sub_object.x - trans_x, sub_object.z - trans_z) + 4.712389f;
    attack_angle -= trans_yr;
    if (attack_angle < -3.1415927f)
    {
        attack_angle += 6.2831853f;
    }
    else if (attack_angle > 3.1415927f)
    {
        attack_angle -= 6.2831853f;
    }

    transition_angle = atan2f(trans_x - sub_object.x, trans_z - sub_object.z);
    if (transition_angle < -3.1415927f)
    {
        transition_angle += 6.2831853f;
    }
    else if (transition_angle > 3.1415927f)
    {
        transition_angle -= 6.2831853f;
    }

    opponent_angle = atan2f(sub_object2.x - sub_object.x, sub_object2.z - sub_object.z);
    if (opponent_angle < -3.1415927f)
    {
        opponent_angle += 6.2831853f;
    }
    else if (opponent_angle > 3.1415927f)
    {
        opponent_angle -= 6.2831853f;
    }

    target_ang_diff = angle_diff_rad(opponent_angle, transition_angle);
    if (target_ang_diff < 0.0f)
    {
        target_ang_diff = -target_ang_diff;
    }

    if (transition->spline != -1)
    {
        pxMath_SetFVector(point, sub_object.x, sub_object.y, sub_object.z, 1.0f);
        attacker_area = WithinWallCheck(point, transition_spline_list[transition->spline].count, transition_spline_list[transition->spline].ptr);
        pxMath_SetFVector(point, sub_object2.x, sub_object2.y, sub_object2.z, 1.0f);
        opponent_area = WithinWallCheck(point, transition_spline_list[transition->spline].count, transition_spline_list[transition->spline].ptr);
        if (attacker_area && opponent_area)
        {
            within_spline = 1;
        }
    }
    else
    {
        if (dist1 > transition->min_dist && dist2 > transition->min_dist && dist1 < transition->max_dist && dist2 < transition->max_dist)
        {
            within_spline = 1;
        }
    }

    if (transition->type == CHARACTER_INTERACTION)
    {
        within_arena = 1;
    }
    else if ((transition->flag & 0x10) || Background_Sub_Number == transition->start_sub_arena)
    {
        within_arena = 1;
    }

    if (within_arena && within_spline && attack_angle > targ_angle1 && attack_angle < targ_angle2 && target_ang_diff < transition->opponent_angle)
    {
        flag = 1;

        if (transition->instance_count == 0)
        {
            interaction_info.x = 0.0f;
            interaction_info.y = 0.0f;
            interaction_info.z = 0.0f;
            interaction_info.yr = 0.0f;
        }
        else
        {
            interaction_info.x = trans_obj_x;
            interaction_info.y = trans_obj_y;
            interaction_info.z = trans_obj_z;
            interaction_info.yr = trans_obj_yr;
        }
    }

    return flag;
}

/*
================
CheckForInteraction

Returns the animation that a fighter plays in place of anim, when anim has triggers for something in the arena and the fighters stand right for one of
them. Otherwise it returns anim itself
================
*/
int CheckForInteraction(G_Object_Type *object_p, int anim)
{
    int i;
    int t;
    int type;
    int new_anim;
    float trans_x;
    float trans_y;
    float trans_z;
    float trans_yr;
    TRANSITION_ITEM *transition;
    TRANSITION_ITEM *transition_ptr;
    INTERACTION_DEF *interaction_ptr;

    transition_ptr = transition_list.transition;

    object_p->interaction_count = 0;
    Pre_Scan_Triggers_To_Frame(object_p, anim, 1);

    for (i = 0; i < object_p->interaction_count; i++)
    {
        type = (object_p->interaction_list[i] >> 16) & 0xFF;
        new_anim = object_p->interaction_list[i] & 0xFFFF;

        if (anim_p_info[new_anim])
        {
            transition = &transition_ptr[type];

            // Some are there only when the hole in the tomb has been broken open
            if (!(transition->flag & 0x40) || (Background_Number == 11 && Background_Sub_Number == 1 && !g_egypt_hole_f))
            {
                interaction_ptr = transition->instances;
                for (t = 0; t < transition->instance_count; t++)
                {
                    if ((interaction_ptr->bitflags >> Background_Sub_Number) & 1)
                    {
                        trans_x = transition->x;
                        trans_y = transition->y;
                        trans_z = transition->z;
                        trans_yr = transition->target_direction;
                        if (trans_yr > 3.1415927f)
                        {
                            trans_yr -= 6.2831853f;
                        }
                        else if (trans_yr < -3.1415927f)
                        {
                            trans_yr += 6.2831853f;
                        }

                        AdjustInteractionPosition(transition, interaction_ptr, &trans_x, &trans_y, &trans_z, &trans_yr);
                        if (CheckTransition(transition, interaction_ptr, object_p, &G_Objects[object_p->object_number ^ 3]))
                        {
                            gpGamePhysic->ThisGroupCanBreak(interaction_ptr->only_break);
                            if (interaction_ptr->break_group != -1)
                            {
                                if (gpGamePhysic->IsGroupBroken(interaction_ptr->break_group))
                                {
                                    return anim;
                                }
                                gpGamePhysic->GroupMakeEasyBreak(interaction_ptr->break_group);
                            }

                            object_p->interaction_f = 1;
                            return new_anim;
                        }
                    }
                    interaction_ptr++;
                }
            }
        }
    }

    return anim;
}

int g_last_transition = -1;

/*
================
CheckForTransition

Looks whether the hit of attacker_p sends the opponent to another part of the arena. hit_transitions has the transitions that the attack can start,
each with the time after which it begins. The first one that fits is prepared: ProcessTransitions starts it when its time has come. Returns the
reaction, the transition's type and 3, 0 when the way is broken already and leads nowhere, or -1 for no transition
================
*/
int CheckForTransition(G_Object_Type *attacker_p, G_Object_Type *opponent_p)
{
    int i;
    int t;
    int flag;
    int state;
    int value;
    int delay;
    int location;
    int start;
    int end;
    int timer;
    G_Object_Type *temp_p;
    TRANSITION_ITEM *transition;
    TRANSITION_ITEM *transition_ptr;

    state = -1;
    transition_ptr = transition_list.transition;

    start = background_transition_start[Background_Number - 4];
    end = background_transition_end[Background_Number - 4];

    for (t = 0; t < attacker_p->hit_transition_count; t++)
    {
        value = attacker_p->hit_transitions[t];
        location = value & 0xFF;
        delay = (value >> 8) & 0xFF;
        timer = 0;
        // guess: this is where the time could have come from. The original has only the 0, and an order of its instructions that needs something here.
        // BUG: it is never true, because hit_transitions keeps only 16 bits
        if (value > 0xFFFF)
        {
            timer = value >> 16;
        }

        if (location >= start && location < end)
        {
            transition = &transition_ptr[location];
            for (i = 0; i < transition->instance_count; i++)
            {
                if (((transition->instances[i].bitflags >> Background_Sub_Number) & 1) == 0
                        || (g_last_transition == location && g_game_frame_count < g_last_transition_time)
                        || ((transition->flag & 0x20) && (transition->instances[i].flags & 1)))
                {
                    flag = 0;
                }
                else
                {
                    flag = CheckTransition(transition, &transition->instances[i], attacker_p, opponent_p);
                }

                if (transition->instances[i].break_group != -1)
                {
                    if (gpGamePhysic->IsGroupBroken(transition->instances[i].break_group)
                            && transition->start_sub_arena == transition->end_sub_arena)
                    {
                        return 0;
                    }
                }

                if (flag)
                {
                    gpGamePhysic->ThisGroupCanBreak(transition->instances[i].only_break);
                    if (transition->instances[i].break_group != -1)
                    {
                        if (!gpGamePhysic->IsGroupBroken(transition->instances[i].break_group))
                        {
                            gpGamePhysic->GroupMakeEasyBreak(transition->instances[i].break_group);
                        }
                    }

                    if (attacker_p->Transition_On_Frame_f)
                    {
                        temp_p = attacker_p;
                        attacker_p = opponent_p;
                        opponent_p = temp_p;
                    }

                    opponent_p->transition_att_anim = transition->attacker_animation;
                    opponent_p->transition_opp_anim = transition->opponent_animation;
                    opponent_p->transition_time = delay;
                    opponent_p->transition_used = location;
                    attacker_p->transition_used = location;

                    state = transition->type + 3;
                    camera_info.max_dist = -5500.0f;

                    g_last_transition = location;
                    g_last_transition_time = g_game_frame_count + timer;

                    if (transition->flag & 0x20)
                    {
                        transition->instances[i].flags |= 1;
                    }
                    break;
                }
            }

            if (state != -1)
            {
                break;
            }
        }
    }

    if (G_Message_Level >= 4 && t == attacker_p->hit_transition_count)
    {
        printf("No matching transition found!!!\n");
    }

    return state;
}

/*
================
IsTransitionActive

Returns 1 if an arena transition or airborne transition animation is in progress for either
fighter, or 0 otherwise
================
*/
int IsTransitionActive()
{
    int flag;

    flag = 0;

    if (G_Objects[1].transition_time || G_Objects[2].transition_time || G_Transition_f)
    {
        flag = 1;
    }

    if (G_Objects[1].animation_info.current_animation == SHARED_SA90_AIR_ANIM
            || G_Objects[2].animation_info.current_animation == SHARED_SA90_AIR_ANIM)
    {
        flag = 1;
    }

    return flag;
}

/*
================
ProcessTransitions

Starts the transitions that CheckForTransition has prepared, when their time has come: both fighters play its animations from the same place, and the
arena changes to the part where they arrive. With the debug flag it also draws the transition that the menu has chosen
================
*/
void ProcessTransitions(G_Object_Type *attacker_p, G_Object_Type *opponent_p)
{
    int i;
    G_Object_Type *object1_p;
    G_Object_Type *object2_p;
    TRANSITION_ITEM *transition_ptr;

    transition_ptr = transition_list.transition;

    if (!G_Transition_f)
    {
        object1_p = &G_Objects[1];
        object2_p = &G_Objects[2];

        for (i = 0; i < 2; i++)
        {
            TRANSITION_ITEM *transition;

            if (G_Flags2.transition)
            {
                int flag;

                transition = &transition_ptr[transition_list.view];
                if (transition->type != CHARACTER_INTERACTION)
                {
                    flag = CheckTransition(transition, NULL, object1_p, object2_p);
                }
                else
                {
                    flag = CheckTransition(transition, &transition->instances[transition_list.interaction_view], object1_p, object2_p);
                }
                DisplayTransitionInfo(transition, object1_p, object2_p, flag);
            }

            if (object1_p->transition_time)
            {
                object1_p->transition_time--;
                if (object1_p->transition_time == 0)
                {
                    int iSubObjID;

                    start_animation_at_frame(i ^ 1, object1_p->transition_att_anim, 0);
                    start_animation_at_frame(i, object1_p->transition_opp_anim, 0);

                    campos_init = -1;
                    target_angle = 0.0f;
                    world_coords = 1;

                    G_Transition_f = (i + 1) ^ 3;

                    object1_p->x = interaction_info.x;
                    object1_p->y = interaction_info.y;
                    object1_p->z = interaction_info.z;
                    object1_p->vx = 0.0f;
                    object1_p->vy = 0.0f;
                    object1_p->vz = 0.0f;
                    object1_p->xr = 0.0f;
                    object1_p->yr = interaction_info.yr;
                    object1_p->zr = 0.0f;
                    object1_p->chain_toflip_f = 1;
                    object1_p->current_move = IDLE_MOVE;
                    object1_p->fall_gravity = 0;
                    object1_p->state = STATE_STANDING;
                    object1_p->floating = 0;
                    object1_p->flipped_f = 0;
                    object1_p->start_jump_f = 0;
                    object1_p->ending_combo_f = 0;
                    object1_p->last_b_f_l_r_dir = 0;
                    clear_buffered_moves(1 << (object1_p->object_number - 1));
                    object1_p->flyback_f = 0;
                    object1_p->idle_loop = 0;
                    object1_p->idle_end_frame = 0;
                    object1_p->alternate_idle_node = 0;
                    object1_p->transition_f = 1;
                    object1_p->interrupt_jump_f = 0;
                    object1_p->landing_state = -1;

                    object2_p->x = interaction_info.x;
                    object2_p->y = interaction_info.y;
                    object2_p->z = interaction_info.z;
                    object2_p->vx = 0.0f;
                    object2_p->vy = 0.0f;
                    object2_p->vz = 0.0f;
                    object2_p->xr = 0.0f;
                    object2_p->yr = interaction_info.yr;
                    object2_p->zr = 0.0f;
                    object2_p->chain_toflip_f = 1;
                    object2_p->current_move = IDLE_MOVE;
                    object2_p->fall_gravity = 0;
                    object2_p->state = STATE_STANDING;
                    object2_p->floating = 0;
                    object2_p->flipped_f = 0;
                    object2_p->start_jump_f = 0;
                    object2_p->ending_combo_f = 0;
                    object2_p->last_b_f_l_r_dir = 0;
                    clear_buffered_moves(1 << (object2_p->object_number - 1));
                    object2_p->flyback_f = 0;
                    object2_p->idle_loop = 0;
                    object2_p->idle_end_frame = 0;
                    object2_p->alternate_idle_node = 0;
                    object2_p->transition_f = 1;
                    object2_p->interrupt_jump_f = 0;
                    object2_p->landing_state = -1;

                    G_Transition_Number = object1_p->transition_used;
                    G_Transition_ptr = &transition_ptr[object1_p->transition_used];

                    Sound_Sub_Number = Background_Sub_Number;
                    Background_Sub_Number = G_Transition_ptr->end_sub_arena;
                    if (G_Transition_ptr->visibility_area != -1)
                    {
                        Visibility_Sub_Number = G_Transition_ptr->visibility_area;
                    }
                    else
                    {
                        Visibility_Sub_Number = Background_Sub_Number;
                    }

                    iSubObjID = GetCharacterArenaStartSubObjectID(0, G_Transition_ptr->end_sub_arena);
                    if (iSubObjID != -1)
                    {
                        tgtGet_Sub_Object_Position(G_Objects, &sub_object, iSubObjID, 0, 0, 0);
                        object1_p->floor_height = sub_object.y;
                        object2_p->floor_height = sub_object.y;
                    }
                    else
                    {
                        object1_p->floor_height = 0.0f;
                        object2_p->floor_height = 0.0f;
                    }
                }
            }

            object1_p++;
            object2_p--;
        }
    }
}

/*
================
EndTransition

Finishes the active transition when called for the fighter that triggered it, restoring camera
distance, fighter positions, visibility and sound sub-arena state
================
*/
void EndTransition(G_Object_Type *object_p)
{
    if (object_p->object_number == G_Transition_f)
    {
        camera_info.max_dist = -4500.0f;
        SetCharacterPositions(0);

        if (Background_Number == 11
                && G_Transition_ptr->start_sub_arena == 1
                && G_Transition_ptr->end_sub_arena == 2)
        {
            SetArenaCollision(0);
            g_egypt_hole_f = 1;
        }

        Visibility_Sub_Number = Background_Sub_Number;
        Sound_Sub_Number = -1;
        G_Transition_f = 0;
    }
}

float lift_ypos = 0.0f;
float lift_offset = 0.0f;
float lift_control_ypos = 0.0f;
float lift_control_offset = 0.0f;
float orig_sort = 0.0f;

/*
================
ResetTransitionInfo

Puts the lift of the X-Mansion (487) and its control (486) back to where they were before a transition moved them
================
*/
void ResetTransitionInfo()
{
    if (Background_Number == 6)
    {
        if (lift_ypos != 0.0f)
        {
            tgtGet_Sub_Object_Position(G_Objects, &tsobject, 487, 0, 0, 0);
            tsobject.y = lift_ypos;
            tgtSet_Sub_Object_Position(G_Objects, &tsobject, 487);
        }

        if (lift_control_ypos != 0.0f)
        {
            tgtGet_Sub_Object_Position(G_Objects, &tsobject, 486, 0, 0, 0);
            tsobject.y = lift_control_ypos;
            tgtSet_Sub_Object_Position(G_Objects, &tsobject, 486);
        }
    }
}

/*
================
StartElevatorSound

Plays the X-Mansion elevator sound at the current camera position
================
*/
void StartElevatorSound()
{
    pxVec4f pos;

    pxMath_SetFVector(pos, G_Camera.x, G_Camera.y, G_Camera.z, 0.0f);
    PlayPositionalSound(XMANSION_MAN_ES01_SOUND, 24, 95, 0, 0, pos);
}

/*
================
UpdateTransition

Is called every frame. While the fighters fall down the lift shaft of the X-Mansion, the lift and its control go down with the victim, the camera sees
them in front of everything, and the arena changes near the end. When no transition runs, both go back to their places
================
*/
void UpdateTransition()
{
    float y;
    G_Object_Type *victim_p;

    victim_p = &G_Objects[G_Transition_f ^ 3];

    if (orig_sort == 0.0f)
    {
        orig_sort = G_Flags.sort_adjust;
    }

    if (G_Transition_f)
    {
        if (G_Transition_ptr->flag & 8)
        {
            tgtGet_Sub_Object_Position(victim_p, &tsobject, body_part[(G_Transition_f ^ 3) - 1][0], 0, 0, 0);
            y = tsobject.y;

            if (victim_p->animation_info.frame >= 221 && victim_p->animation_info.frame <= 312)
            {
                tgtGet_Sub_Object_Position(G_Objects, &tsobject, 487, 0, 0, 0);
                if (lift_ypos == 0.0f)
                {
                    lift_ypos = tsobject.y;
                    lift_offset = tsobject.y - y;
                }
                tsobject.y = y + lift_offset;
                tgtSet_Sub_Object_Position(G_Objects, &tsobject, 487);

                tgtGet_Sub_Object_Position(G_Objects, &tsobject, 486, 0, 0, 0);
                if (lift_control_ypos == 0.0f)
                {
                    lift_control_ypos = tsobject.y;
                    lift_control_offset = tsobject.y - y;
                }
                tsobject.y = y + lift_control_offset;
                tgtSet_Sub_Object_Position(G_Objects, &tsobject, 486);
            }

            if (victim_p->animation_info.frame == 258)
            {
                StartElevatorSound();
            }

            if (victim_p->animation_info.frame >= 259 && victim_p->animation_info.frame <= 312)
            {
                G_Flags.sort_adjust = 0.0f;
            }
            else
            {
                G_Flags.sort_adjust = orig_sort;
            }

            if (victim_p->animation_info.frame < 312)
            {
                Background_Sub_Number = 4;
                Visibility_Sub_Number = 4;
            }
            else if (victim_p->animation_info.frame == 312)
            {
                Background_Sub_Number = G_Transition_ptr->end_sub_arena;
                Visibility_Sub_Number = Background_Sub_Number;
            }
        }
    }
    else
    {
        ResetTransitionInfo();
    }
}

/*
================
Check_For_Transition_On_Frame

Checks whether either living fighter requested a frame-triggered transition, runs the
transition test against the opponent, and clears both fighters' trigger flags
================
*/
void Check_For_Transition_On_Frame()
{
    int ii;
    int jj;

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        if (G_Objects[ii + 1].energy_meter && G_Objects[ii + 1].Transition_On_Frame_f == 1)
        {
            G_Objects[ii + 1].hit_transition_state = CheckForTransition(&G_Objects[ii + 1], &G_Objects[(ii + 1) ^ 3]);

            for (jj = 0; jj < MAX_PLAYERS; jj++)
            {
                G_Objects[jj + 1].Transition_On_Frame_f = 0;
            }

            break;
        }
    }
}

DANGER_TRANS g_Dan_Tran = {
    60, 1, 30, 10, 255, 128, 3800, 255, { 941, 942, 943, 944 }, { 0.0f }, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, { 0, 0, 0, 0, 0, 0, 0 }
};

/*
================
DT_Update_Danger_Transition

Changes the room that the Danger Room shows, without a pause in the fight: now and then the walls fade out into the fog, the screen flashes, and
another one of the three rooms comes out of the fog. It waits when a fighter is beaten or stands too far from the middle; from room 2 it goes on in
any case
================
*/
void DT_Update_Danger_Transition()
{
    int ii;
    int iChar_Dist[2];
    int iRand;

    if (Background_Number != 7)
    {
        return;
    }

    if (!g_Danger_Transition_f)
    {
        DT_Hide_Unhide_Grid(0);
        return;
    }

    // One of the other two rooms, for when it is needed
    iRand = rand_pete() % 2 + 1;
    ii = (Background_Sub_Number + iRand) % 3;

    if (rand_pete() % 1800 == 0)
    {
        if (g_Dan_Tran.iState == 0)
        {
            g_Dan_Tran.iState = 1;
        }
    }

    if (G_Objects[1].energy_meter == 0 || G_Objects[2].energy_meter == 0 || intro_f)
    {
        if (g_Dan_Tran.iState == 1)
        {
            g_Dan_Tran.iState = 0;
        }
    }

    iChar_Dist[0] = (int) Distance_2D(G_Objects[1].x, G_Objects[1].z, g_Dan_Tran.vecCenter[0], g_Dan_Tran.vecCenter[2]);
    iChar_Dist[1] = (int) Distance_2D(G_Objects[2].x, G_Objects[2].z, g_Dan_Tran.vecCenter[0], g_Dan_Tran.vecCenter[2]);
    if (iChar_Dist[0] > g_Dan_Tran.iMax_Center_Range || iChar_Dist[1] > g_Dan_Tran.iMax_Center_Range)
    {
        if (g_Dan_Tran.iState == 1 && Background_Sub_Number != 2)
        {
            g_Dan_Tran.iState = 0;
        }
    }

    switch (g_Dan_Tran.iState)
    {
    case 0:     // nothing
        DT_Hide_Unhide_Grid(0);
        break;

    case 1:     // start
        DT_Hide_Unhide_Grid(1);
        if (Background_Sub_Number != 0)
        {
            for (ii = 0; ii < 4; ii++)
            {
                arena_subs_transparency[g_Dan_Tran.pGrid[ii]] = 1;
                g_Dan_Tran.fCurr_Fade_Alpha = 1.0f;
            }
        }

        g_Dan_Tran.iFade_Count = g_Dan_Tran.iFade_Time;
        g_Dan_Tran.iFade_And_Fog_Count = g_Dan_Tran.iFade_And_Fog_Time;
        g_Dan_Tran.iFog_Count = g_Dan_Tran.iFog_Time;

        // What each frame adds. All of these divisions are of whole numbers
        g_Dan_Tran.fFade_Amount = g_Dan_Tran.iMax_Fade_Alpha / (g_Dan_Tran.iFade_Time + g_Dan_Tran.iFade_And_Fog_Time);
        g_Dan_Tran.fFog_Amount = gFog_p->iNear / (g_Dan_Tran.iFog_Time + g_Dan_Tran.iFade_And_Fog_Time);
        g_Dan_Tran.fFog_Color_Amount = (g_Dan_Tran.iMax_Fog_Color - gFog_p->r) / (g_Dan_Tran.iFog_Time + g_Dan_Tran.iFade_And_Fog_Time);
        g_Dan_Tran.fFog_Max_Adj = (g_Dan_Tran.iMax_Fog_Max - gFog_p->iMax) / g_Dan_Tran.iFade_Time;

        g_Dan_Tran.fCurr_Fog_Dist = gFog_p->iNear;
        g_Dan_Tran.fCurr_Fog_Color = gFog_p->r;
        g_Dan_Tran.iTotal_Count = 0;

        if (g_Dan_Tran.Fog_Backup.iFar == 0)
        {
            g_Dan_Tran.Fog_Backup = *gFog_p;
        }
        g_Dan_Tran.iState = 2;
        break;

    case 2:     // the grid appears
        DT_Update_Fade(0);
        g_Dan_Tran.fCurr_Fog_Max += g_Dan_Tran.fFog_Max_Adj;
        if (g_Dan_Tran.fCurr_Fog_Max > g_Dan_Tran.iMax_Fog_Max)
        {
            g_Dan_Tran.fCurr_Fog_Max = g_Dan_Tran.iMax_Fog_Max;
        }
        gFog_p->iMax = (int) g_Dan_Tran.fCurr_Fog_Max;
        g_Dan_Tran.iTotal_Count++;

        g_Dan_Tran.iFade_Count--;
        if (g_Dan_Tran.iFade_Count < 0)
        {
            g_Dan_Tran.iState = 3;
        }
        break;

    case 3:     // the fog comes, too
        DT_Update_Fade(0);
        g_Dan_Tran.iTotal_Count++;
        DT_Update_Fog(0);

        g_Dan_Tran.iFade_And_Fog_Count--;
        if (g_Dan_Tran.iFade_And_Fog_Count < 0)
        {
            g_Dan_Tran.iState = 4;
        }
        break;

    case 4:     // until nothing but fog is left
        DT_Update_Fade(0);
        g_Dan_Tran.iTotal_Count++;
        DT_Update_Fog(0);

        g_Dan_Tran.iFog_Count--;
        if (g_Dan_Tran.iFog_Count < 0)
        {
            Start_Screen_Flash(g_Dan_Tran.iFlash_Time, 1, 128, 128, 128);
            g_Dan_Tran.iState = 5;
        }
        break;

    case 5:     // the other room
        if ((iChar_Dist[0] < g_Dan_Tran.iMax_Center_Range && iChar_Dist[1] < g_Dan_Tran.iMax_Center_Range) || Background_Sub_Number == 2)
        {
            Background_Sub_Number = ii;
            Visibility_Sub_Number = ii;
            DT_Hide_Unhide_Grid(1);
        }
        g_Dan_Tran.iTotal_Count++;
        DT_Update_Fade(0);
        DT_Update_Fog(0);

        g_Dan_Tran.iFade_Count = g_Dan_Tran.iFade_Time;
        g_Dan_Tran.iFade_And_Fog_Count = g_Dan_Tran.iFade_And_Fog_Time;
        g_Dan_Tran.iFog_Count = g_Dan_Tran.iFog_Time;
        g_Dan_Tran.iState = 6;
        break;

    case 6:     // the fog goes
        DT_Update_Fog(1);
        g_Dan_Tran.iTotal_Count++;
        DT_Update_Fade(0);

        g_Dan_Tran.iFog_Count--;
        if (g_Dan_Tran.iFog_Count < 0)
        {
            g_Dan_Tran.iState = 7;
        }
        break;

    case 7:     // and the grid with it
        DT_Update_Fade(1);
        DT_Update_Fog(1);
        g_Dan_Tran.iTotal_Count++;

        g_Dan_Tran.iFade_And_Fog_Count--;
        if (g_Dan_Tran.iFade_And_Fog_Count < 0)
        {
            g_Dan_Tran.iState = 8;
        }
        break;

    case 8:
        DT_Update_Fade(1);
        g_Dan_Tran.fCurr_Fog_Max -= g_Dan_Tran.fFog_Max_Adj;
        if (g_Dan_Tran.fCurr_Fog_Max < g_Dan_Tran.Fog_Backup.iMax)
        {
            g_Dan_Tran.fCurr_Fog_Max = g_Dan_Tran.Fog_Backup.iMax;
        }
        gFog_p->iMax = (int) g_Dan_Tran.fCurr_Fog_Max;
        g_Dan_Tran.iTotal_Count++;

        g_Dan_Tran.iFade_Count--;
        if (g_Dan_Tran.iFade_Count < 0)
        {
            g_Dan_Tran.iState = 9;
        }
        break;

    case 9:     // the end
        *gFog_p = g_Dan_Tran.Fog_Backup;
        g_Dan_Tran.iTotal_Count = 0;
        DT_Hide_Unhide_Grid(0);
        g_Dan_Tran.iState = 0;
        break;
    }

    DT_Update_Sound();
}

/*
================
DT_Hide_Unhide_Grid

Hides or shows the four Danger Room floor grid sub-objects. With iFlag 0 they are hidden outside
sub-arena 0 and shown in sub-arena 0; with iFlag 1 they are always shown
================
*/
void DT_Hide_Unhide_Grid(int iFlag)
{
    int ii;

    switch (iFlag)
    {
    case 0:
        for (ii = 0; ii < 4; ii++)
        {
            if (Background_Sub_Number != 0)
            {
                SetSubsHiddenFlag(g_Dan_Tran.pGrid[ii], 2);
            }
            else
            {
                SetSubsHiddenFlag(g_Dan_Tran.pGrid[ii], ~3);
            }
        }
        break;
    case 1:
        for (ii = 0; ii < 4; ii++)
        {
            SetSubsHiddenFlag(g_Dan_Tran.pGrid[ii], ~3);
        }
        break;
    }
}

/*
================
DT_Update_Fog

Steps the Danger Room transition fog distance and colour towards the transition peak (iFlag 0)
or back towards the saved fog settings (iFlag 1) and applies them to gFog_p
================
*/
void DT_Update_Fog(int iFlag)
{
    switch (iFlag)
    {
    case 0:
        g_Dan_Tran.fCurr_Fog_Dist -= g_Dan_Tran.fFog_Amount;
        if (g_Dan_Tran.fCurr_Fog_Dist < 0.0f)
        {
            g_Dan_Tran.fCurr_Fog_Dist = 0.0f;
        }

        g_Dan_Tran.fCurr_Fog_Color += g_Dan_Tran.fFog_Color_Amount;
        if (g_Dan_Tran.fCurr_Fog_Color > g_Dan_Tran.iMax_Fog_Color)
        {
            g_Dan_Tran.fCurr_Fog_Color = g_Dan_Tran.iMax_Fog_Color;
        }

        gFog_p->iNear = (int) g_Dan_Tran.fCurr_Fog_Dist;
        gFog_p->r = (int) g_Dan_Tran.fCurr_Fog_Color;
        gFog_p->g = (int) g_Dan_Tran.fCurr_Fog_Color;
        gFog_p->b = (int) g_Dan_Tran.fCurr_Fog_Color;
        break;
    case 1:
        g_Dan_Tran.fCurr_Fog_Dist += g_Dan_Tran.fFog_Amount;
        if (g_Dan_Tran.fCurr_Fog_Dist > g_Dan_Tran.Fog_Backup.iNear)
        {
            g_Dan_Tran.fCurr_Fog_Dist = g_Dan_Tran.Fog_Backup.iNear;
        }

        g_Dan_Tran.fCurr_Fog_Color -= g_Dan_Tran.fFog_Color_Amount;
        if (g_Dan_Tran.fCurr_Fog_Color < g_Dan_Tran.Fog_Backup.r)
        {
            g_Dan_Tran.fCurr_Fog_Color = g_Dan_Tran.Fog_Backup.r;
        }

        gFog_p->iNear = (int) g_Dan_Tran.fCurr_Fog_Dist;
        gFog_p->r = (int) g_Dan_Tran.fCurr_Fog_Color;
        gFog_p->g = (int) g_Dan_Tran.fCurr_Fog_Color;
        gFog_p->b = (int) g_Dan_Tran.fCurr_Fog_Color;
        break;
    }
}

/*
================
DT_Update_Fade

Makes the grid of the Danger Room more visible by one step (iFlag 0), or less (iFlag 1), and hides it when it can't be seen any more
================
*/
void DT_Update_Fade(int iFlag)
{
    int ii;

    switch (iFlag)
    {
    case 0:
        g_Dan_Tran.fCurr_Fade_Alpha += g_Dan_Tran.fFade_Amount;
        if (g_Dan_Tran.fCurr_Fade_Alpha > g_Dan_Tran.iMax_Fade_Alpha)
        {
            g_Dan_Tran.fCurr_Fade_Alpha = g_Dan_Tran.iMax_Fade_Alpha;
        }

        if (Background_Sub_Number != 0)
        {
            for (ii = 0; ii < 4; ii++)
            {
                arena_subs_transparency[g_Dan_Tran.pGrid[ii]] = (int) g_Dan_Tran.fCurr_Fade_Alpha;
            }
        }
        break;
    case 1:
        g_Dan_Tran.fCurr_Fade_Alpha -= g_Dan_Tran.fFade_Amount;
        if (g_Dan_Tran.fCurr_Fade_Alpha < 1.0f)
        {
            DT_Hide_Unhide_Grid(0);
            g_Dan_Tran.fCurr_Fade_Alpha = 1.0f;
        }

        if (Background_Sub_Number != 0)
        {
            for (ii = 0; ii < 4; ii++)
            {
                arena_subs_transparency[g_Dan_Tran.pGrid[ii]] = (int) g_Dan_Tran.fCurr_Fade_Alpha;
            }
        }
        break;
    }
}

/*
================
DT_Update_Sound

Plays the two sounds of a change of the room, one at its first frame and one at the hundredth
================
*/
void DT_Update_Sound()
{
    int sound;
    int volume;
    int pitch;
    pxVec4f pos;

    sound = 0;
    switch (g_Dan_Tran.iTotal_Count)
    {
    case 1:
        sound = DANGER_DAN_TE01_SOUND;
        volume = 100;
        pitch = 60;
        break;
    case 100:
        sound = DANGER_DAN_TE02_SOUND;
        volume = 100;
        pitch = 60;
        break;
    }

    if (sound)
    {
        pxMath_SetFVector(pos, tsobject.x, tsobject.y, tsobject.z, 0.0f);
        PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
    }
}
