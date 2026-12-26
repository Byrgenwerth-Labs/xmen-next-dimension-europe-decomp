// SFX_Cntl.cpp -- the sounds of things in the arenas: which part of the arena makes which sound, and when

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

// what makes a sound in each arena; an entry of -1 ends the list
SFX_CNTL_DEF citadel_sound_list[9] = {
    { 1, 66, CITADEL_CIT_WD01_SOUND, 0, 50, 0, 60, 5, 0, 0, 0, 900, 25000, 0, 0, 0, 0, 0 },
    { 1, 12, CITADEL_CIT_CP01_SOUND, 0, 50, 0, 20, 5, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 13, CITADEL_CIT_CP01_SOUND, 0, 50, 0, 20, 5, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 57, CITADEL_CIT_MO01_SOUND, 0, 50, 0, 30, 5, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 58, CITADEL_CIT_MO01_SOUND, 0, 50, 0, 30, 5, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 239, CITADEL_CIT_LV02_SOUND, 1, 50, 3, 50, 2, 0, 0, 0, 7000, 25000, 0, 0, 0, 0, 0 },
    { 1, 242, CITADEL_CIT_LV02_SOUND, 1, 50, 5, 55, 3, 0, 0, 0, 7000, 25000, 0, 0, 0, 0, 0 },
    { 1, 281, CITADEL_CIT_LV01_SOUND, 1, 75, 3, 50, 2, 0, 0, 0, 7000, 30000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF danger_sound_list[24] = {
    { 1, 1152, DANGER_DAN_CT01_SOUND, 1, 62, 0, 85, 0, 0, 0, 0, 3000, 14000, 0, 0, 0, 0, 0 },
    { 0, 842, DANGER_DAN_CH01_SOUND, 1, 63, 3, 70, 2, 0, 0, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 842, DANGER_DAN_CH02_SOUND, 1, 60, 0, 85, 7, 20, 0, 0, 4200, 11000, 0, 0, 0, 0, 0 },
    { 0, 843, DANGER_DAN_CH02_SOUND, 1, 60, 0, 80, 5, 10, 0, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 843, DANGER_DAN_CH01_SOUND, 1, 60, 2, 65, 2, 30, 0, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 844, DANGER_DAN_CH01_SOUND, 1, 60, 0, 85, 2, 20, 20, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 844, DANGER_DAN_CH02_SOUND, 1, 60, 0, 85, 5, 40, 0, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 844, DANGER_DAN_CH01_SOUND, 1, 60, 0, 85, 2, 30, 10, 2, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 845, DANGER_DAN_CH02_SOUND, 1, 60, 0, 85, 2, 0, 0, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 845, DANGER_DAN_CH01_SOUND, 1, 60, 0, 85, 2, 60, 20, 1, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 570, DANGER_DAN_GF02_SOUND, 2, 60, 3, 60, 7, 15, 250, 10, 4000, 10000, 0, 0, 0, 0, 0 },
    { 0, 686, DANGER_DAN_RI01_SOUND, 2, 55, 3, 60, 7, 110, 245, 45, 500, 3000, 0, 0, 0, 0, 0 },
    { 0, 50, DANGER_DAN_GF01_SOUND, 2, 60, 3, 10, 7, 10, 25, 15, 50, 300, 0, 0, 0, 0, 0 },
    { 0, 977, DANGER_DAN_GF04_SOUND, 2, 55, 3, 60, 7, 110, 245, 45, 7000, 19000, 0, 0, 0, 0, 0 },
    { 0, 992, DANGER_DAN_GF02_SOUND, 2, 60, 3, 70, 15, 0, 122, 15, 7000, 21000, 0, 0, 0, 0, 0 },
    { 0, 999, DANGER_DAN_GF03_SOUND, 2, 70, 5, 60, 10, 35, 145, 35, 7000, 30000, 0, 0, 0, 0, 0 },
    { 0, 1019, DANGER_DAN_EX01_SOUND, 2, 50, 3, 80, 7, 0, 250, 10, 8000, 27000, 0, 0, 0, 0, 0 },
    { 0, 1008, DANGER_DAN_EX03_SOUND, 2, 60, 7, 75, 15, 20, 175, 15, 8000, 22000, 0, 0, 0, 0, 0 },
    { 0, 32, DANGER_DAN_EX04_SOUND, 2, 40, 10, 90, 10, 50, 350, 40, 8000, 15000, 0, 0, 0, 0, 0 },
    { 0, 50, DANGER_DAN_RI01_SOUND, 2, 60, 5, 55, 5, 25, 75, 40, 500, 2000, 0, 0, 0, 0, 0 },
    { 0, 50, DANGER_DAN_RI01_SOUND, 2, 60, 5, 55, 5, 28, 75, 40, 500, 2000, 0, 0, 0, 0, 0 },
    { 0, 32, DANGER_DAN_RI01_SOUND, 2, 65, 5, 55, 10, 50, 125, 15, 3000, 9000, 0, 0, 0, 0, 0 },
    { 1, 4, DANGER_DAN_RA01_SOUND, 2, 50, 5, 45, 0, 0, 0, 0, 20000, 20000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF egypt_sound_list[51] = {
    { 1, 851, EGYPT_TMB_SB01_SOUND, 0, 92, 5, 10, 5, 10, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 852, EGYPT_TMB_SB01_SOUND, 0, 92, 5, 10, 5, 10, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 853, EGYPT_TMB_SB01_SOUND, 0, 92, 5, 10, 5, 10, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 0, 346, EGYPT_TMB_SP01_SOUND, 0, 45, 0, 40, 0, 100, 75, 5, 1024, 25000, 0, 0, 0, 0, 0 },
    { 0, 326, EGYPT_TMB_SP01_SOUND, 0, 30, 0, 30, 0, 0, 75, 10, 5000, 27000, 0, 0, 0, 0, 0 },
    { 0, 363, EGYPT_TMB_SP01_SOUND, 0, 55, 0, 20, 0, 0, 500, 5, 5000, 27000, 0, 0, 0, 0, 0 },
    { 1, 777, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 778, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 779, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 780, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 781, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 782, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 783, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 784, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 785, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 786, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 787, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 788, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 789, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 1, 790, EGYPT_TMB_FR01_SOUND, 0, 64, 4, 12, 3, 0, 0, 0, 875, 3800, 0, 0, 0, 0, 0 },
    { 0, 200, EGYPT_TMB_SD01_SOUND, 1, 64, 7, 96, 4, 7, 0, 0, 1000, 4000, 0, 0, 0, 0, 0 },
    { 0, 201, EGYPT_TMB_SD01_SOUND, 1, 60, 3, 98, 2, 0, 0, 0, 1000, 4000, 0, 0, 0, 0, 0 },
    { 0, 203, EGYPT_TMB_SD01_SOUND, 1, 72, 2, 97, 3, 0, 0, 0, 1000, 4000, 0, 0, 0, 0, 0 },
    { 0, 204, EGYPT_TMB_SD01_SOUND, 1, 64, 2, 98, 2, 3, 0, 0, 1000, 4000, 0, 0, 0, 0, 0 },
    { 0, 208, EGYPT_TMB_SD01_SOUND, 1, 64, 2, 97, 3, 9, 0, 0, 1000, 4000, 0, 0, 0, 0, 0 },
    { 1, 240, EGYPT_TMB_FR02_SOUND, 1, 64, 5, 50, 5, 4, 0, 0, 1100, 8000, 0, 0, 0, 0, 0 },
    { 1, 241, EGYPT_TMB_FR02_SOUND, 1, 64, 5, 50, 5, 0, 0, 0, 1100, 8000, 0, 0, 0, 0, 0 },
    { 1, 840, EGYPT_TMB_SB01_SOUND, 1, 95, 5, 10, 5, 5, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 842, EGYPT_TMB_SB01_SOUND, 1, 90, 5, 10, 5, 0, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 844, EGYPT_TMB_SB01_SOUND, 1, 87, 5, 10, 5, 10, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 846, EGYPT_TMB_SB01_SOUND, 1, 92, 5, 35, 5, 25, 0, 0, 900, 6000, 0, 0, 0, 0, 0 },
    { 1, 847, EGYPT_TMB_SB01_SOUND, 1, 97, 5, 10, 5, 15, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 610, EGYPT_TMB_FR01_SOUND, 2, 60, 5, 35, 5, 30, 0, 0, 400, 2000, 0, 0, 0, 0, 0 },
    { 1, 611, EGYPT_TMB_FR01_SOUND, 2, 60, 5, 35, 5, 20, 0, 0, 400, 2000, 0, 0, 0, 0, 0 },
    { 1, 709, EGYPT_TMB_FR01_SOUND, 2, 60, 5, 25, 5, 15, 0, 0, 400, 1500, 0, 0, 0, 0, 0 },
    { 1, 710, EGYPT_TMB_FR01_SOUND, 2, 60, 5, 35, 5, 10, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 711, EGYPT_TMB_FR01_SOUND, 2, 60, 5, 40, 5, 0, 0, 0, 900, 3000, 0, 0, 0, 0, 0 },
    { 1, 712, EGYPT_TMB_FR01_SOUND, 2, 60, 5, 35, 5, 0, 0, 0, 400, 1500, 0, 0, 0, 0, 0 },
    { 0, 623, EGYPT_TMB_BB01_SOUND, 2, 60, 0, 40, 0, 0, 35, 10, 500, 8000, 0, 0, 0, 0, 0 },
    { 0, 623, EGYPT_TMB_BB02_SOUND, 2, 64, 0, 45, 0, 7, 55, 5, 500, 6000, 0, 0, 0, 0, 0 },
    { 0, 619, EGYPT_TMB_BB01_SOUND, 2, 65, 0, 25, 0, 0, 0, 0, 400, 4000, 0, 0, 0, 0, 0 },
    { 1, 624, EGYPT_TMB_PL01_SOUND, 2, 60, 0, 40, 0, 0, 100, 8, 2000, 11000, 0, 0, 0, 0, 0 },
    { 1, 621, EGYPT_TMB_PL01_SOUND, 2, 60, 0, 40, 0, 0, 0, 0, 2000, 11000, 0, 0, 0, 0, 0 },
    { 0, 539, EGYPT_TMB_TP02_SOUND, 2, 50, 0, 55, 2, 2, 20, 2, 500, 6700, 0, 0, 0, 0, 0 },
    { 1, 859, EGYPT_TMB_SB01_SOUND, 2, 92, 5, 15, 5, 10, 0, 0, 1000, 5500, 0, 0, 0, 0, 0 },
    { 1, 863, EGYPT_TMB_SB01_SOUND, 2, 95, 5, 10, 5, 10, 0, 0, 900, 4000, 0, 0, 0, 0, 0 },
    { 1, 864, EGYPT_TMB_SB01_SOUND, 2, 92, 5, 10, 5, 10, 0, 0, 1000, 5700, 0, 0, 0, 0, 0 },
    { 1, 866, EGYPT_TMB_SB01_SOUND, 2, 87, 5, 10, 5, 10, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 868, EGYPT_TMB_SB01_SOUND, 2, 90, 5, 25, 5, 10, 0, 0, 900, 3700, 0, 0, 0, 0, 0 },
    { 1, 869, EGYPT_TMB_SB01_SOUND, 2, 85, 5, 25, 5, 10, 0, 0, 1000, 4000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF manhattan_sound_list[5] = {
    { 1, 1604, MANHATTAN_STR_HB01_SOUND, 0, 25, 2, 85, 5, 0, 0, 0, 1000, 30000, 0, 0, 0, 0, 0 },
    { 1, 584, MANHATTAN_STR_RF01_SOUND, 1, 60, 2, 40, 5, 0, 0, 0, 1000, 40000, 0, 0, 0, 0, 0 },
    { 1, 1427, MANHATTAN_STR_RF01_SOUND, 1, 60, 2, 15, 5, 0, 0, 0, 1000, 25000, 0, 0, 0, 0, 0 },
    { 1, 1428, MANHATTAN_STR_RF01_SOUND, 1, 60, 2, 15, 5, 0, 0, 0, 1000, 25000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF morlock_sound_list[28] = {
    { 1, 520, MORLOCK_MOR_TR01_SOUND, 0, 68, 2, 30, 5, 0, 0, 0, 10000, 70000, 0, 0, 0, 0, 0 },
    { 0, 520, MORLOCK_MOR_HRN1_SOUND, 0, 60, 0, 50, 0, 75, 700, 25, 10000, 67000, 0, 0, 0, 0, 0 },
    { 1, 521, MORLOCK_MOR_TR01_SOUND, 0, 67, 2, 25, 5, 0, 0, 0, 10000, 70000, 0, 0, 0, 0, 0 },
    { 0, 521, MORLOCK_MOR_HRN1_SOUND, 0, 65, 0, 50, 2, 75, 700, 25, 10000, 67000, 0, 0, 0, 0, 0 },
    { 0, 204, MORLOCK_MOR_PH01_SOUND, 0, 65, 0, 25, 0, 150, 60, 0, 700, 5000, 0, 0, 0, 0, 0 },
    { 0, 63, MORLOCK_MOR_EL01_SOUND, 0, 70, 5, 40, 2, 10, 15, 1, 900, 7000, 0, 0, 0, 0, 0 },
    { 1, 63, MORLOCK_MOR_EL02_SOUND, 0, 60, 0, 35, 0, 10, 0, 0, 900, 7000, 0, 0, 0, 0, 0 },
    { 1, 1031, MORLOCK_MOR_RF01_SOUND, 1, 60, 0, 30, 0, 10, 0, 0, 5000, 15000, 0, 0, 0, 0, 0 },
    { 0, 63, MORLOCK_MOR_EL01_SOUND, 1, 70, 5, 30, 2, 10, 15, 1, 900, 7000, 0, 0, 0, 0, 0 },
    { 1, 63, MORLOCK_MOR_EL02_SOUND, 1, 60, 0, 30, 0, 10, 0, 0, 900, 7000, 0, 0, 0, 0, 0 },
    { 1, 556, MORLOCK_MOR_WT01_SOUND, 1, 70, 5, 35, 2, 10, 0, 0, 1000, 7000, 0, 0, 0, 0, 0 },
    { 1, 1141, MORLOCK_MOR_WT02_SOUND, 1, 70, 5, 35, 2, 10, 0, 0, 900, 3000, 0, 0, 0, 0, 0 },
    { 1, 1140, MORLOCK_MOR_WT02_SOUND, 1, 50, 2, 35, 2, 100, 0, 0, 900, 3000, 0, 0, 0, 0, 0 },
    { 1, 1127, MORLOCK_MOR_WT01_SOUND, 1, 75, 2, 35, 2, 250, 0, 0, 900, 3000, 0, 0, 0, 0, 0 },
    { 1, 1158, MORLOCK_MOR_ST01_SOUND, 1, 60, 0, 30, 0, 10, 0, 0, 1000, 12500, 0, 0, 0, 0, 0 },
    { 1, 1177, MORLOCK_MOR_RA01_SOUND, 1, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1178, MORLOCK_MOR_RA01_SOUND, 1, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1179, MORLOCK_MOR_RA01_SOUND, 1, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1159, MORLOCK_MOR_RA01_SOUND, 1, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 931, MORLOCK_MOR_WA01_SOUND, 2, 60, 0, 30, 0, 10, 0, 0, 5000, 20000, 0, 0, 0, 0, 0 },
    { 1, 932, MORLOCK_MOR_WA01_SOUND, 2, 60, 0, 30, 0, 10, 0, 0, 4000, 20000, 0, 0, 0, 0, 0 },
    { 1, 1070, MORLOCK_MOR_ST01_SOUND, 2, 60, 0, 20, 2, 10, 0, 0, 2000, 5900, 0, 0, 0, 0, 0 },
    { 1, 1172, MORLOCK_MOR_RA01_SOUND, 2, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1173, MORLOCK_MOR_RA01_SOUND, 2, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1174, MORLOCK_MOR_RA01_SOUND, 2, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1175, MORLOCK_MOR_RA01_SOUND, 2, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { 1, 1176, MORLOCK_MOR_RA01_SOUND, 2, 60, 10, 25, 5, 10, 0, 0, 100, 2500, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF savage_sound_list[11] = {
    { 1, 648, SAVAGE_SAV_WA01_SOUND, 0, 75, 2, 35, 5, 10, 0, 0, 2000, 5000, 0, 0, 0, 0, 0 },
    { 1, 648, SAVAGE_SAV_WA02_SOUND, 0, 75, 2, 35, 5, 10, 0, 0, 4000, 10000, 0, 0, 0, 0, 0 },
    { 1, 649, SAVAGE_SAV_WA01_SOUND, 0, 75, 0, 25, 0, 10, 0, 0, 2000, 5000, 0, 0, 0, 0, 0 },
    { 1, 652, SAVAGE_SAV_WA02_SOUND, 1, 75, 2, 35, 5, 10, 0, 0, 5000, 15000, 0, 0, 0, 0, 0 },
    { 1, 652, SAVAGE_SAV_WA02_SOUND, 2, 75, 2, 35, 5, 10, 0, 0, 5000, 15000, 0, 0, 0, 0, 0 },
    { 1, 523, SAVAGE_SAV_WA02_SOUND, 3, 60, 0, 80, 0, 10, 0, 0, 5000, 12000, 0, 0, 0, 0, 0 },
    { 1, 485, SAVAGE_SAV_WA01_SOUND, 3, 60, 0, 40, 0, 10, 0, 0, 2000, 10000, 0, 0, 0, 0, 0 },
    { 0, 313, SAVAGE_SAV_JN01_SOUND, 3, 60, 0, 80, 0, 10, 125, 15, 5000, 12000, 0, 0, 0, 0, 0 },
    { 0, 350, SAVAGE_SAV_DF01_SOUND, 3, 50, 2, 60, 10, 10, 25, 2, 5000, 13000, 0, 0, 0, 0, 0 },
    { 0, 350, SAVAGE_SAV_DI01_SOUND, 3, 60, 1, 70, 10, 10, 1000, 50, 5000, 15000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF space_sound_list[39] = {
    { 1, 408, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 409, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 410, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 411, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 415, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 416, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 418, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 419, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 420, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 421, SPACE_SPC_MO01_SOUND, 0, 60, 2, 30, 5, 0, 0, 0, 900, 9000, 0, 0, 0, 0, 0 },
    { 1, 209, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 242, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 260, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 293, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 296, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 314, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 220, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 230, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 248, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 274, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 284, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 302, SPACE_SPC_CP01_SOUND, 0, 60, 5, 10, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 619, SPACE_SPC_PF01_SOUND, 0, 60, 5, 45, 2, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 101, SPACE_SPC_GN01_SOUND, 0, 60, 5, 30, 2, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 106, SPACE_SPC_GN01_SOUND, 0, 60, 5, 30, 2, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 707, SPACE_SPC_MO01_SOUND, 1, 60, 5, 25, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 886, SPACE_SPC_MO01_SOUND, 1, 60, 5, 25, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 887, SPACE_SPC_MO01_SOUND, 1, 60, 5, 25, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 859, SPACE_SPC_MO01_SOUND, 1, 60, 5, 25, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 863, SPACE_SPC_MO01_SOUND, 1, 60, 5, 25, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 862, SPACE_SPC_MO01_SOUND, 1, 60, 5, 25, 2, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 815, SPACE_SPC_PF01_SOUND, 1, 60, 5, 45, 2, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 817, SPACE_SPC_PF01_SOUND, 2, 60, 5, 50, 2, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 664, SPACE_SPC_GN01_SOUND, 2, 60, 5, 20, 2, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 1121, SPACE_SPC_FD01_SOUND, 2, 60, 5, 40, 0, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 1122, SPACE_SPC_FD01_SOUND, 2, 60, 5, 40, 0, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 1123, SPACE_SPC_FD01_SOUND, 2, 60, 5, 40, 0, 0, 0, 0, 900, 7000, 0, 0, 0, 0, 0 },
    { 1, 1124, SPACE_SPC_FD01_SOUND, 2, 60, 5, 40, 0, 0, 0, 0, 900, 7000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF xmansion_sound_list[4] = {
    { 1, 749, XMANSION_MAN_CL01_SOUND, 0, 60, 0, 35, 0, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 627, XMANSION_MAN_CL01_SOUND, 1, 60, 0, 35, 0, 0, 0, 0, 900, 5000, 0, 0, 0, 0, 0 },
    { 1, 555, XMANSION_MAN_GN01_SOUND, 4, 60, 0, 35, 3, 0, 0, 0, 900, 12500, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
SFX_CNTL_DEF bar_sound_list[4] = {    // our name
    { 1, 1934, BAR_BAR_TE01_SOUND, 2, 50, 0, 90, 5, 0, 0, 0, 900, 25000, 0, 0, 0, 0, 0 },
    { 0, 609, BAR_BAR_CT01_SOUND, 2, 50, 10, 35, 5, 0, 250, 15, 900, 10000, 0, 0, 0, 0, 0 },
    { 1, 1975, BAR_BAR_CR01_SOUND, 2, 50, 0, 60, 5, 0, 0, 0, 900, 10000, 0, 0, 0, 0, 0 },
    { -1, -1, GENERAL_START_SOUND, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
int Sound_Sub_Number = -1;

/*
================
GetBackgroundSFXList

The sounds of the arena that is loaded, or NULL
================
*/
SFX_CNTL_DEF *GetBackgroundSFXList()
{
    SFX_CNTL_DEF *ptr;

    switch (Background_Number)
    {
    case 10:
        ptr = citadel_sound_list;
        break;

    case 7:
        ptr = danger_sound_list;
        break;

    case 11:
        ptr = egypt_sound_list;
        break;

    case 4:
        ptr = manhattan_sound_list;
        break;

    case 9:
        ptr = morlock_sound_list;
        break;

    case 5:
        ptr = savage_sound_list;
        break;

    case 8:
        ptr = space_sound_list;
        break;

    case 6:
        ptr = xmansion_sound_list;
        break;

    case 12:
        ptr = bar_sound_list;
        break;

    default:
        ptr = NULL;
        break;
    }

    return ptr;
}

/*
================
InitArenaSFX

Sets the sounds of the arena to their first pitch, volume and waiting time. None of them plays yet
================
*/
void InitArenaSFX()
{
    SFX_CNTL_DEF *sfx_ptr;

    sfx_ptr = GetBackgroundSFXList();
    if (sfx_ptr)
    {
        while (sfx_ptr->obj != -1)
        {
            sfx_ptr->voice1 = -1;
            sfx_ptr->voice2 = -1;
            sfx_ptr->count = sfx_ptr->init_count;
            sfx_ptr->pitch = sfx_ptr->init_pitch;
            sfx_ptr->volume = sfx_ptr->init_volume;
            sfx_ptr++;
        }
    }

    Sound_Sub_Number = -1;
}

/*
================
UpdateArenaSFX

Plays the sounds of the arena, once per frame. Each comes from a part of the arena, with a pitch and a volume that vary, and waits before
it comes again. Only those of the part where the fight is (Background_Sub_Number) or of Sound_Sub_Number are heard. type 1: a hidden part
is silent, and the time runs while it sounds. type 0: it plays to its end and then waits. flag 1: only forgets the voices
================
*/
void UpdateArenaSFX(int flag)
{
    SFX_CNTL_DEF *init_ptr;
    SFX_CNTL_DEF *sfx_ptr;
    pxVec4f pos;
    int hidden_f;

    init_ptr = GetBackgroundSFXList();
    if (init_ptr)
    {
        sfx_ptr = init_ptr;

        if (flag == 1)
        {
            while (sfx_ptr->obj != -1)
            {
                sfx_ptr->voice1 = -1;
                sfx_ptr->voice2 = -1;
                sfx_ptr++;
            }
            return;
        }

        // voices that have ended
        while (sfx_ptr->obj != -1)
        {
            if (sfx_ptr->voice1 != -1)
            {
                if (!pxSoundStatusVoice(sfx_ptr->voice1))
                {
                    sfx_ptr->voice1 = -1;
                }
            }
            if (sfx_ptr->voice2 != -1)
            {
                if (!pxSoundStatusVoice(sfx_ptr->voice2))
                {
                    sfx_ptr->voice2 = -1;
                }
            }
            sfx_ptr++;
        }

        sfx_ptr = init_ptr;
        while (sfx_ptr->obj != -1)
        {
            tgtGet_Sub_Object_Position(&G_Objects[0], &sub_object, sfx_ptr->obj, 0, 0, 0);

            hidden_f = CheckSubsHiddenFlag(sfx_ptr->obj);

            if (sfx_ptr->area == Background_Sub_Number || sfx_ptr->area == Sound_Sub_Number)
            {
                switch (sfx_ptr->type)
                {
                case 1:
                    if ((sfx_ptr->count == 0 || sfx_ptr->voice1 != -1) && !(hidden_f & 0x10))
                    {
                        if (sfx_ptr->count == 0)
                        {
                            if (sfx_ptr->pitch_range)
                            {
                                sfx_ptr->pitch = sfx_ptr->init_pitch + (rand_pete() % (sfx_ptr->pitch_range * 2) - sfx_ptr->pitch_range);
                            }
                            if (sfx_ptr->volume_range)
                            {
                                sfx_ptr->volume = sfx_ptr->init_volume + (rand_pete() % (sfx_ptr->volume_range * 2) - sfx_ptr->volume_range);
                            }
                        }

                        if (sfx_ptr->voice1 == -1)
                        {
                            pxMath_SetFVector(pos, sub_object.x, sub_object.y, sub_object.z, 0.0f);
                            PlayPositionalSound(sfx_ptr->sound, sfx_ptr->volume, sfx_ptr->pitch, sfx_ptr->min_dist, sfx_ptr->max_dist, pos);

                            sfx_ptr->voice1 = effect_channel_1;
                            sfx_ptr->voice2 = effect_channel_2;
                        }
                        else
                        {
                            pxMath_SetFVector(pos, sub_object.x, sub_object.y, sub_object.z, 0.0f);
                            UpdatePositionalSound(sfx_ptr->voice1, sfx_ptr->voice2, sfx_ptr->volume, sfx_ptr->min_dist, sfx_ptr->max_dist, pos);

                            if (effect_channel_1 == -1)
                            {
                                pxSoundStopVoice(sfx_ptr->voice1);
                                sfx_ptr->voice1 = -1;

                                if (sfx_ptr->voice2 != -1)
                                {
                                    pxSoundStopVoice(sfx_ptr->voice2);
                                    sfx_ptr->voice2 = -1;
                                }
                            }

                            if (sfx_ptr->voice1 != -1)
                            {
                                pxSoundVoicePitch(sfx_ptr->voice1, sfx_ptr->pitch);
                            }
                            if (sfx_ptr->voice2 != -1)
                            {
                                pxSoundVoicePitch(sfx_ptr->voice2, sfx_ptr->pitch);
                            }
                        }
                    }
                    else if ((hidden_f & 0x10) && sfx_ptr->voice1 != -1)
                    {
                        pxSoundStopVoice(sfx_ptr->voice1);
                        sfx_ptr->voice1 = -1;

                        if (sfx_ptr->voice2 != -1)
                        {
                            pxSoundStopVoice(sfx_ptr->voice2);
                            sfx_ptr->voice2 = -1;
                        }
                    }

                    if (sfx_ptr->count == 0)
                    {
                        if (sfx_ptr->repeat_range)
                        {
                            sfx_ptr->count = sfx_ptr->repeat + (rand_pete() % (sfx_ptr->repeat_range * 2) - sfx_ptr->repeat_range);
                            if (sfx_ptr->count < 0)
                            {
                                sfx_ptr->count = 0;
                            }
                        }
                        else
                        {
                            sfx_ptr->count = sfx_ptr->repeat;
                        }
                    }
                    else
                    {
                        sfx_ptr->count--;
                    }
                    break;

                case 0:
                    if (sfx_ptr->count == 0 && sfx_ptr->voice1 == -1 && !(CheckSubsHiddenFlag(sfx_ptr->obj) & 0x10))
                    {
                        if (sfx_ptr->pitch_range)
                        {
                            sfx_ptr->pitch = sfx_ptr->init_pitch + (rand_pete() % (sfx_ptr->pitch_range * 2) - sfx_ptr->pitch_range);
                        }
                        if (sfx_ptr->volume_range)
                        {
                            sfx_ptr->volume = sfx_ptr->init_volume + (rand_pete() % (sfx_ptr->volume_range * 2) - sfx_ptr->volume_range);
                        }

                        pxMath_SetFVector(pos, sub_object.x, sub_object.y, sub_object.z, 0.0f);
                        PlayPositionalSound(sfx_ptr->sound, sfx_ptr->volume, sfx_ptr->pitch, sfx_ptr->min_dist, sfx_ptr->max_dist, pos);

                        sfx_ptr->voice1 = effect_channel_1;
                        sfx_ptr->voice2 = effect_channel_2;

                        if (sfx_ptr->repeat_range)
                        {
                            sfx_ptr->count = sfx_ptr->repeat + (rand_pete() % (sfx_ptr->repeat_range * 2) - sfx_ptr->repeat_range);
                            if (sfx_ptr->count < 0)
                            {
                                sfx_ptr->count = 0;
                            }
                        }
                        else
                        {
                            sfx_ptr->count = sfx_ptr->repeat;
                        }
                    }
                    else if (sfx_ptr->voice1 != -1)
                    {
                        pxMath_SetFVector(pos, sub_object.x, sub_object.y, sub_object.z, 0.0f);
                        UpdatePositionalSound(sfx_ptr->voice1, sfx_ptr->voice2, sfx_ptr->volume, sfx_ptr->min_dist, sfx_ptr->max_dist, pos);
                    }
                    else if (sfx_ptr->count)
                    {
                        sfx_ptr->count--;
                    }
                    break;
                }
            }
            else if (sfx_ptr->voice1 != -1)
            {
                pxSoundStopVoice(sfx_ptr->voice1);
                sfx_ptr->voice1 = -1;

                if (sfx_ptr->voice2 != -1)
                {
                    pxSoundStopVoice(sfx_ptr->voice2);
                    sfx_ptr->voice2 = -1;
                }
            }

            sfx_ptr++;
        }
    }
}
