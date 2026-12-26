// Menu.cpp -- the debug menus, the viewer that shows single animations and edits their events, and the camera moved by hand

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

// By the number of the sound; each is the name of its constant (GENERAL_CURSOR_SOUND)
char *sound_names[654] = {
    "GENERAL_CURSOR_SOUND", "GENERAL_GEN_BF01_SOUND", "GENERAL_GEN_BF02_SOUND", "GENERAL_GEN_BF03_SOUND",
    "GENERAL_GEN_BL00_SOUND", "GENERAL_GEN_FT01_SOUND", "GENERAL_GEN_FT02_SOUND", "GENERAL_GEN_FT10_SOUND",
    "GENERAL_GEN_FT11_SOUND", "GENERAL_GEN_GRB1_SOUND", "GENERAL_GEN_HI01_SOUND", "GENERAL_GEN_HI02_SOUND",
    "GENERAL_GEN_HI03_SOUND", "GENERAL_GEN_SL01_SOUND", "GENERAL_GEN_SL02_SOUND", "GENERAL_GEN_SL03_SOUND",
    "GENERAL_GEN_SL11_SOUND", "GENERAL_GEN_SL12_SOUND", "GENERAL_GEN_SP02_SOUND", "GENERAL_GEN_SP03_SOUND",
    "GENERAL_GEN_SP04_SOUND", "GENERAL_GEN_TU01_SOUND", "GENERAL_GEN_TU02_SOUND", "GENERAL_GEN_TU03_SOUND",
    "GENERAL_GEN_WS01_SOUND", "GENERAL_GEN_WS02_SOUND", "GENERAL_GEN_WS03_SOUND", "CYCLOPS_CYC_AT01_SOUND",
    "CYCLOPS_CYC_AT02_SOUND", "CYCLOPS_CYC_AT03_SOUND", "CYCLOPS_CYC_AT04_SOUND", "CYCLOPS_CYC_CH50_SOUND",
    "CYCLOPS_CYC_CLN1_SOUND", "CYCLOPS_CYC_ET50_SOUND", "CYCLOPS_CYC_FK80_SOUND", "CYCLOPS_CYC_HB50_SOUND",
    "CYCLOPS_CYC_IN03_SOUND", "CYCLOPS_CYC_IN05_SOUND", "CYCLOPS_CYC_LP03_SOUND", "CYCLOPS_CYC_OU01_SOUND",
    "CYCLOPS_CYC_OU02_SOUND", "CYCLOPS_CYC_PN50_SOUND", "CYCLOPS_CYC_PN51_SOUND", "CYCLOPS_CYC_PN52_SOUND",
    "CYCLOPS_CYC_TA01_SOUND", "CYCLOPS_CYC_TA02_SOUND", "CYCLOPS_CYC_TA03_SOUND", "CYCLOPS_CYC_TA04_SOUND",
    "CYCLOPS_CYC_TA05_SOUND", "CYCLOPS_CYC_TNT1_SOUND", "CYCLOPS_CYC_TNT2_SOUND", "CYCLOPS_CYC_TNT3_SOUND",
    "CYCLOPS_CYC_TNT4_SOUND", "CYCLOPS_CYC_XX10_SOUND", "CYCLOPS_CYC_XX11_SOUND", "WOLVERI_WOL_AT01_SOUND",
    "WOLVERI_WOL_AT02_SOUND", "WOLVERI_WOL_AT03_SOUND", "WOLVERI_WOL_CL01_SOUND", "WOLVERI_WOL_EN01_SOUND",
    "WOLVERI_WOL_HE01_SOUND", "WOLVERI_WOL_HI01_SOUND", "WOLVERI_WOL_HI02_SOUND", "WOLVERI_WOL_HI03_SOUND",
    "WOLVERI_WOL_LA01_SOUND", "WOLVERI_WOL_LF00_SOUND", "WOLVERI_WOL_SB01_SOUND", "WOLVERI_WOL_TA01_SOUND",
    "WOLVERI_WOL_TA02_SOUND", "WOLVERI_WOL_TA03_SOUND", "WOLVERI_WOL_TA04_SOUND", "WOLVERI_WOL_TA05_SOUND",
    "WOLVERI_WOL_TA06_SOUND", "WOLVERI_WOL_TA07_SOUND", "WOLVERI_WOL_TNT1_SOUND", "GAMBIT_GAM_AT01_SOUND",
    "GAMBIT_GAM_AT02_SOUND", "GAMBIT_GAM_EG01_SOUND", "GAMBIT_GAM_EG02_SOUND", "GAMBIT_GAM_EG03_SOUND",
    "GAMBIT_GAM_SC01_SOUND", "GAMBIT_GAM_SH01_SOUND", "GAMBIT_GAM_ST01_SOUND", "GAMBIT_GAM_TA01_SOUND",
    "GAMBIT_GAM_TA02_SOUND", "GAMBIT_GAM_TA03_SOUND", "GAMBIT_GAM_TA04_SOUND", "GAMBIT_GAM_TA05_SOUND",
    "STORM_STO_AT01_SOUND", "STORM_STO_AT02_SOUND", "STORM_STO_AT03_SOUND", "STORM_STO_AT04_SOUND",
    "STORM_STO_CP01_SOUND", "STORM_STO_EB01_SOUND", "STORM_STO_EB02_SOUND", "STORM_STO_EL01_SOUND",
    "STORM_STO_EL02_SOUND", "STORM_STO_EL03_SOUND", "STORM_STO_LT01_SOUND", "STORM_STO_LT02_SOUND",
    "STORM_STO_LT03_SOUND", "STORM_STO_TA01_SOUND", "STORM_STO_TA02_SOUND", "STORM_STO_TA03_SOUND",
    "STORM_STO_TA04_SOUND", "STORM_STO_TA05_SOUND", "STORM_STO_WD01_SOUND", "STORM_STO_WD02_SOUND",
    "STORM_STO_WD03_SOUND", "BEAST_BEA_AT01_SOUND", "BEAST_BEA_AT02_SOUND", "BEAST_BEA_AT03_SOUND",
    "BEAST_BEA_AT04_SOUND", "BEAST_BEA_AT05_SOUND", "BEAST_BEA_AT06_SOUND", "BEAST_BEA_FT10_SOUND",
    "BEAST_BEA_FT11_SOUND", "BEAST_BEA_FT12_SOUND", "BEAST_BEA_FT13_SOUND", "BEAST_BEA_TA01_SOUND",
    "BEAST_BEA_TA02_SOUND", "BEAST_BEA_TA03_SOUND", "BEAST_BEA_TA04_SOUND", "BEAST_BEA_TNT1_SOUND",
    "BEAST_BEA_TNT2_SOUND", "BEAST_BEA_WINS_SOUND", "PHOENIX_PHO_AT01_SOUND", "PHOENIX_PHO_AT02_SOUND",
    "PHOENIX_PHO_AT03_SOUND", "PHOENIX_PHO_AT50_SOUND", "PHOENIX_PHO_AT51_SOUND", "PHOENIX_PHO_AT52_SOUND",
    "PHOENIX_PHO_BD10_SOUND", "PHOENIX_PHO_BL10_SOUND", "PHOENIX_PHO_EN10_SOUND", "PHOENIX_PHO_FR10_SOUND",
    "PHOENIX_PHO_FR11_SOUND", "PHOENIX_PHO_FR12_SOUND", "PHOENIX_PHO_FR50_SOUND", "PHOENIX_PHO_LH50_SOUND",
    "PHOENIX_PHO_PN50_SOUND", "PHOENIX_PHO_PN51_SOUND", "PHOENIX_PHO_PN52_SOUND", "PHOENIX_PHO_PN53_SOUND",
    "PHOENIX_PHO_TA01_SOUND", "PHOENIX_PHO_TA02_SOUND", "PHOENIX_PHO_TA03_SOUND", "PHOENIX_PHO_TA04_SOUND",
    "PHOENIX_PHO_TNT1_SOUND", "PHOENIX_PHO_TNT3_SOUND", "PHOENIX_PHO_WINS_SOUND", "TOAD_TOD_AT01_SOUND",
    "TOAD_TOD_AT50_SOUND", "TOAD_TOD_AT51_SOUND", "TOAD_TOD_AT52_SOUND", "TOAD_TOD_CM10_SOUND",
    "TOAD_TOD_EG01_SOUND", "TOAD_TOD_FK50_SOUND", "TOAD_TOD_HP01_SOUND", "TOAD_TOD_LA01_SOUND",
    "TOAD_TOD_LA03_SOUND", "TOAD_TOD_LA04_SOUND", "TOAD_TOD_LA05_SOUND", "TOAD_TOD_MI51_SOUND",
    "TOAD_TOD_MI52_SOUND", "TOAD_TOD_MI53_SOUND", "TOAD_TOD_MI54_SOUND", "TOAD_TOD_MI55_SOUND",
    "TOAD_TOD_PN50_SOUND", "TOAD_TOD_PN51_SOUND", "TOAD_TOD_PN52_SOUND", "TOAD_TOD_SP01_SOUND",
    "TOAD_TOD_SP10_SOUND", "TOAD_TOD_TA01_SOUND", "TOAD_TOD_TA02_SOUND", "TOAD_TOD_TA03_SOUND",
    "TOAD_TOD_TG01_SOUND", "TOAD_TOD_TG02_SOUND", "TOAD_TOD_TNT1_SOUND", "TOAD_TOD_TNT2_SOUND",
    "TOAD_TOD_TNT3_SOUND", "TOAD_TOD_TNT4_SOUND", "TOAD_TOD_TW10_SOUND", "TOAD_TOD_TW11_SOUND",
    "TOAD_TOD_WP01_SOUND", "MYSTIQU_MYS_AT01_SOUND", "MYSTIQU_MYS_AT02_SOUND", "MYSTIQU_MYS_BR01_SOUND",
    "MYSTIQU_MYS_BR02_SOUND", "MYSTIQU_MYS_CH01_SOUND", "MYSTIQU_MYS_LA01_SOUND", "MYSTIQU_MYS_LA02_SOUND",
    "MYSTIQU_MYS_SH01_SOUND", "MYSTIQU_MYS_SH02_SOUND", "MYSTIQU_MYS_TA01_SOUND", "MYSTIQU_MYS_TA02_SOUND",
    "MYSTIQU_MYS_TA03_SOUND", "MYSTIQU_MYS_TA05_SOUND", "MYSTIQU_MYS_TA06_SOUND", "SABRETO_SAB_AT01_SOUND",
    "SABRETO_SAB_AT02_SOUND", "SABRETO_SAB_AT03_SOUND", "SABRETO_SAB_AT04_SOUND", "SABRETO_SAB_AT05_SOUND",
    "SABRETO_SAB_BR01_SOUND", "SABRETO_SAB_GR01_SOUND", "SABRETO_SAB_GR02_SOUND", "SABRETO_SAB_GR03_SOUND",
    "SABRETO_SAB_HE01_SOUND", "SABRETO_SAB_LA01_SOUND", "SABRETO_SAB_LA02_SOUND", "SABRETO_SAB_RA01_SOUND",
    "SABRETO_SAB_RH01_SOUND", "SABRETO_SAB_RH02_SOUND", "SABRETO_SAB_ST01_SOUND", "SABRETO_SAB_ST02_SOUND",
    "SABRETO_SAB_ST03_SOUND", "SABRETO_SAB_TA01_SOUND", "SABRETO_SAB_TA02_SOUND", "SABRETO_SAB_TA03_SOUND",
    "SABRETO_SAB_TA04_SOUND", "SABRETO_SAB_TA05_SOUND", "MAGNETO_MAG_AM50_SOUND", "MAGNETO_MAG_AT01_SOUND",
    "MAGNETO_MAG_AT02_SOUND", "MAGNETO_MAG_AT03_SOUND", "MAGNETO_MAG_AT04_SOUND", "MAGNETO_MAG_AT05_SOUND",
    "MAGNETO_MAG_AT50_SOUND", "MAGNETO_MAG_AT51_SOUND", "MAGNETO_MAG_AT52_SOUND", "MAGNETO_MAG_AT53_SOUND",
    "MAGNETO_MAG_BL11_SOUND", "MAGNETO_MAG_BL12_SOUND", "MAGNETO_MAG_CR50_SOUND", "MAGNETO_MAG_EL50_SOUND",
    "MAGNETO_MAG_EW50_SOUND", "MAGNETO_MAG_LA01_SOUND", "MAGNETO_MAG_LA02_SOUND", "MAGNETO_MAG_LA03_SOUND",
    "MAGNETO_MAG_LA04_SOUND", "MAGNETO_MAG_LT50_SOUND", "MAGNETO_MAG_MG10_SOUND", "MAGNETO_MAG_MG11_SOUND",
    "MAGNETO_MAG_MG12_SOUND", "MAGNETO_MAG_ML50_SOUND", "MAGNETO_MAG_PC10_SOUND", "MAGNETO_MAG_PN50_SOUND",
    "MAGNETO_MAG_PN51_SOUND", "MAGNETO_MAG_TA01_SOUND", "MAGNETO_MAG_TA02_SOUND", "MAGNETO_MAG_TA03_SOUND",
    "MAGNETO_MAG_TA04_SOUND", "MAGNETO_MAG_TNT1_SOUND", "MAGNETO_MAG_TNT2_SOUND", "NIGHTCR_NIG_BA01_SOUND",
    "NIGHTCR_NIG_BA02_SOUND", "NIGHTCR_NIG_DM01_SOUND", "NIGHTCR_NIG_DM02_SOUND", "NIGHTCR_NIG_DM03_SOUND",
    "NIGHTCR_NIG_DM04_SOUND", "NIGHTCR_NIG_DM05_SOUND", "NIGHTCR_NIG_GR01_SOUND", "NIGHTCR_NIG_GR02_SOUND",
    "NIGHTCR_NIG_GR03_SOUND", "NIGHTCR_NIG_LA01_SOUND", "NIGHTCR_NIG_SG01_SOUND", "NIGHTCR_NIG_SW01_SOUND",
    "NIGHTCR_NIG_SW02_SOUND", "NIGHTCR_NIG_SW03_SOUND", "NIGHTCR_NIG_SW04_SOUND", "NIGHTCR_NIG_TA01_SOUND",
    "NIGHTCR_NIG_TA03_SOUND", "NIGHTCR_NIG_TA04_SOUND", "NIGHTCR_NIG_TNT1_SOUND", "NIGHTCR_NIG_TNT2_SOUND",
    "NIGHTCR_NIG_TNT3_SOUND", "NIGHTCR_NIG_TNT4_SOUND", "ROGUE_ROG_AT01_SOUND", "ROGUE_ROG_AT02_SOUND",
    "ROGUE_ROG_AT03_SOUND", "ROGUE_ROG_CH01_SOUND", "ROGUE_ROG_DR01_SOUND", "ROGUE_ROG_DR02_SOUND",
    "ROGUE_ROG_FL01_SOUND", "ROGUE_ROG_FL02_SOUND", "ROGUE_ROG_FL03_SOUND", "ROGUE_ROG_FL04_SOUND",
    "ROGUE_ROG_FL05_SOUND", "ROGUE_ROG_GR01_SOUND", "ROGUE_ROG_GR02_SOUND", "ROGUE_ROG_GS01_SOUND",
    "ROGUE_ROG_TA01_SOUND", "ROGUE_ROG_TA02_SOUND", "ROGUE_ROG_TA03_SOUND", "ROGUE_ROG_TA04_SOUND",
    "ROGUE_ROG_TA05_SOUND", "ROGUE_ROG_TA06_SOUND", "FORGE_FOR_AT01_SOUND", "FORGE_FOR_AT02_SOUND",
    "FORGE_FOR_AT03_SOUND", "FORGE_FOR_BL01_SOUND", "FORGE_FOR_BL02_SOUND", "FORGE_FOR_BL03_SOUND",
    "FORGE_FOR_BL04_SOUND", "FORGE_FOR_BN01_SOUND", "FORGE_FOR_BN02_SOUND", "FORGE_FOR_BN03_SOUND",
    "FORGE_FOR_BY01_SOUND", "FORGE_FOR_BY02_SOUND", "FORGE_FOR_CH01_SOUND", "FORGE_FOR_CH02_SOUND",
    "FORGE_FOR_CH03_SOUND", "FORGE_FOR_CH04_SOUND", "FORGE_FOR_FR01_SOUND", "FORGE_FOR_FR02_SOUND",
    "FORGE_FOR_GN01_SOUND", "FORGE_FOR_GN02_SOUND", "FORGE_FOR_GN03_SOUND", "FORGE_FOR_GN04_SOUND",
    "FORGE_FOR_SP01_SOUND", "FORGE_FOR_SP02_SOUND", "FORGE_FOR_TA01_SOUND", "FORGE_FOR_TA02_SOUND",
    "FORGE_FOR_TA03_SOUND", "FORGE_FOR_TA04_SOUND", "FORGE_FOR_TA05_SOUND", "FORGE_FOR_VO01_SOUND",
    "JUGGERN_JUG_AT01_SOUND", "JUGGERN_JUG_AT03_SOUND", "JUGGERN_JUG_AT05_SOUND", "JUGGERN_JUG_ATK1_SOUND",
    "JUGGERN_JUG_ATK2_SOUND", "JUGGERN_JUG_FT01_SOUND", "JUGGERN_JUG_FT02_SOUND", "JUGGERN_JUG_HT02_SOUND",
    "JUGGERN_JUG_HT03_SOUND", "JUGGERN_JUG_LA01_SOUND", "JUGGERN_JUG_LA02_SOUND", "JUGGERN_JUG_RP01_SOUND",
    "JUGGERN_JUG_RP02_SOUND", "JUGGERN_JUG_TA01_SOUND", "JUGGERN_JUG_TA02_SOUND", "JUGGERN_JUG_TA03_SOUND",
    "JUGGERN_JUG_TA04_SOUND", "JUGGERN_JUG_TA05_SOUND", "JUGGERN_JUG_TA06_SOUND", "PSYLOCK_PSY_AT01_SOUND",
    "PSYLOCK_PSY_AT02_SOUND", "PSYLOCK_PSY_AT03_SOUND", "PSYLOCK_PSY_AT04_SOUND", "PSYLOCK_PSY_AT05_SOUND",
    "PSYLOCK_PSY_ET01_SOUND", "PSYLOCK_PSY_KD01_SOUND", "PSYLOCK_PSY_KS01_SOUND", "PSYLOCK_PSY_KT01_SOUND",
    "PSYLOCK_PSY_KT02_SOUND", "PSYLOCK_PSY_KT03_SOUND", "PSYLOCK_PSY_PS01_SOUND", "PSYLOCK_PSY_TA01_SOUND",
    "PSYLOCK_PSY_TA02_SOUND", "PSYLOCK_PSY_TA03_SOUND", "PSYLOCK_PSY_TA04_SOUND", "PSYLOCK_PSY_TA05_SOUND",
    "PSYLOCK_PSY_TA06_SOUND", "PSYLOCK_PSY_WH01_SOUND", "HAVOK_HAV_AT01_SOUND", "HAVOK_HAV_AT02_SOUND",
    "HAVOK_HAV_AT03_SOUND", "HAVOK_HAV_CH01_SOUND", "HAVOK_HAV_CH02_SOUND", "HAVOK_HAV_CH03_SOUND",
    "HAVOK_HAV_EB01_SOUND", "HAVOK_HAV_FK80_SOUND", "HAVOK_HAV_LA01_SOUND", "HAVOK_HAV_LA02_SOUND",
    "HAVOK_HAV_PR01_SOUND", "HAVOK_HAV_PR02_SOUND", "HAVOK_HAV_PR03_SOUND", "HAVOK_HAV_PR04_SOUND",
    "HAVOK_HAV_TA01_SOUND", "HAVOK_HAV_TA02_SOUND", "HAVOK_HAV_TA03_SOUND", "HAVOK_HAV_TA04_SOUND",
    "HAVOK_HAV_TNT1_SOUND", "HAVOK_HAV_TNT2_SOUND", "HAVOK_HAV_TNT3_SOUND", "LADYDEA_LAD_AS01_SOUND",
    "LADYDEA_LAD_IN01_SOUND", "LADYDEA_LAD_IN03_SOUND", "LADYDEA_LAD_IN04_SOUND", "LADYDEA_LAD_OU01_SOUND",
    "LADYDEA_LAD_PK01_SOUND", "LADYDEA_LAD_PK04_SOUND", "LADYDEA_LAD_PK06_SOUND", "LADYDEA_LAD_PK07_SOUND",
    "LADYDEA_LAD_SC01_SOUND", "LADYDEA_LAD_TA01_SOUND", "LADYDEA_LAD_TA02_SOUND", "LADYDEA_LAD_TA03_SOUND",
    "LADYDEA_LAD_WR01_SOUND", "LADYDEA_LAD_WR02_SOUND", "LADYDEA_LAD_WR04_SOUND", "BPSYLOC_PSY_AT01_SOUND",
    "BPSYLOC_PSY_AT02_SOUND", "BPSYLOC_PSY_AT03_SOUND", "BPSYLOC_PSY_AT04_SOUND", "BPSYLOC_PSY_AT05_SOUND",
    "BPSYLOC_PSY_ET01_SOUND", "BPSYLOC_PSY_KD01_SOUND", "BPSYLOC_PSY_KS01_SOUND", "BPSYLOC_PSY_KT03_SOUND",
    "BPSYLOC_PSY_PS01_SOUND", "BPSYLOC_PSY_TA01_SOUND", "BPSYLOC_PSY_TA02_SOUND", "BPSYLOC_PSY_TA03_SOUND",
    "BPSYLOC_PSY_TA04_SOUND", "BPSYLOC_PSY_TA05_SOUND", "BPSYLOC_PSY_TA06_SOUND", "BPSYLOC_PSY_WH01_SOUND",
    "BISHOP_BIS_AB01_SOUND", "BISHOP_BIS_AT01_SOUND", "BISHOP_BIS_AT02_SOUND", "BISHOP_BIS_AT03_SOUND",
    "BISHOP_BIS_AT04_SOUND", "BISHOP_BIS_AT05_SOUND", "BISHOP_BIS_BE01_SOUND", "BISHOP_BIS_CH01_SOUND",
    "BISHOP_BIS_GH01_SOUND", "BISHOP_BIS_GN01_SOUND", "BISHOP_BIS_GN02_SOUND", "BISHOP_BIS_VO01_SOUND",
    "BISHOP_BIS_VO02_SOUND", "BISHOP_BIS_WH02_SOUND", "DARKPHO_PHO_AT01_SOUND", "DARKPHO_PHO_AT02_SOUND",
    "DARKPHO_PHO_AT03_SOUND", "DARKPHO_PHO_AT50_SOUND", "DARKPHO_PHO_AT51_SOUND", "DARKPHO_PHO_AT52_SOUND",
    "DARKPHO_PHO_BD10_SOUND", "DARKPHO_PHO_BL10_SOUND", "DARKPHO_PHO_EN10_SOUND", "DARKPHO_PHO_FR10_SOUND",
    "DARKPHO_PHO_FR11_SOUND", "DARKPHO_PHO_FR12_SOUND", "DARKPHO_PHO_FR50_SOUND", "DARKPHO_PHO_IN01_SOUND",
    "DARKPHO_PHO_LA01_SOUND", "DARKPHO_PHO_LA02_SOUND", "DARKPHO_PHO_LH50_SOUND", "DARKPHO_PHO_PN50_SOUND",
    "DARKPHO_PHO_PN51_SOUND", "DARKPHO_PHO_PN52_SOUND", "DARKPHO_PHO_PN53_SOUND", "DARKPHO_PHO_TA01_SOUND",
    "DARKPHO_PHO_TA05_SOUND", "DARKPHO_PHO_TNT1_SOUND", "DARKPHO_PHO_TNT3_SOUND", "SENTINA_SNA_EL01_SOUND",
    "SENTINA_SNA_EL02_SOUND", "SENTINA_SNA_FT01_SOUND", "SENTINA_SNA_HT01_SOUND", "SENTINA_SNA_HT02_SOUND",
    "SENTINA_SNA_HT03_SOUND", "SENTINA_SNA_HT04_SOUND", "SENTINA_SNA_HT05_SOUND", "SENTINA_SNA_LD01_SOUND",
    "SENTINA_SNA_TA01_SOUND", "SENTINA_SNA_TA02_SOUND", "SENTINA_SNA_TA03_SOUND", "SENTINA_SNA_TA04_SOUND",
    "SENTINA_SNA_WV01_SOUND", "SENTINA_SNA_WV02_SOUND", "SENTINB_SNB_BS01_SOUND", "SENTINB_SNB_EL01_SOUND",
    "SENTINB_SNB_EL02_SOUND", "SENTINB_SNB_EL03_SOUND", "SENTINB_SNB_EN01_SOUND", "SENTINB_SNB_EN02_SOUND",
    "SENTINB_SNB_FL01_SOUND", "SENTINB_SNB_HT01_SOUND", "SENTINB_SNB_HT02_SOUND", "SENTINB_SNB_SH01_SOUND",
    "SENTINB_SNB_SH02_SOUND", "SENTINB_SNB_WS01_SOUND", "SENTINB_SNB_WS02_SOUND", "SENTINB_SNB_WV01_SOUND",
    "SENTINB_SNB_WV02_SOUND", "SENTINB_SNB_WV03_SOUND", "SENTINB_SNB_WV04_SOUND", "BASTION_BAS_AT01_SOUND",
    "BASTION_BAS_AT02_SOUND", "BASTION_BAS_AT03_SOUND", "BASTION_BAS_AT04_SOUND", "BASTION_BAS_AT05_SOUND",
    "BASTION_BAS_EX01_SOUND", "BASTION_BAS_EX02_SOUND", "BASTION_BAS_EX03_SOUND", "BASTION_BAS_IN02_SOUND",
    "BASTION_BAS_LA01_SOUND", "BASTION_BAS_SH01_SOUND", "BASTION_BAS_SH02_SOUND", "BASTION_BAS_TA04_SOUND",
    "BASTION_BAS_WS01_SOUND", "BASTION_BAS_WV01_SOUND", "BASTION_BAS_WV02_SOUND", "BLOB_BLO_FT01_SOUND",
    "BLOB_BLO_HT03_SOUND", "BLOB_BLO_HT04_SOUND", "BLOB_BLO_LA01_SOUND", "BLOB_BLO_LD01_SOUND",
    "BLOB_BLO_TA01_SOUND", "BLOB_BLO_TA02_SOUND", "BLOB_BLO_TA03_SOUND", "BLOB_BLO_TA04_SOUND",
    "BLOB_BLO_TA05_SOUND", "BLOB_BLO_TA06_SOUND", "BLOB_BLO_TNT1_SOUND", "BLOB_BLO_TNT2_SOUND",
    "BLOB_BLO_WB01_SOUND", "BLOB_BLO_WB02_SOUND", "BLOB_BLO_WB03_SOUND", "BLOB_BLO_WB04_SOUND",
    "PYRO_STR_BE01_SOUND", "MANHATTAN_STR_BE01_SOUND", "MANHATTAN_STR_BG01_SOUND", "MANHATTAN_STR_BG02_SOUND",
    "MANHATTAN_STR_BG03_SOUND", "MANHATTAN_STR_BR01_SOUND", "MANHATTAN_STR_BR02_SOUND", "MANHATTAN_STR_CM01_SOUND",
    "MANHATTAN_STR_EL01_SOUND", "MANHATTAN_STR_EL02_SOUND", "MANHATTAN_STR_EL03_SOUND", "MANHATTAN_STR_HB01_SOUND",
    "MANHATTAN_STR_MB01_SOUND", "MANHATTAN_STR_RF01_SOUND", "MANHATTAN_STR_SI01_SOUND", "MANHATTAN_STR_SI02_SOUND",
    "MANHATTAN_STR_TB01_SOUND", "MANHATTAN_STR_TB02_SOUND", "SAVAGE_SAV_BN01_SOUND", "SAVAGE_SAV_DF01_SOUND",
    "SAVAGE_SAV_DI01_SOUND", "SAVAGE_SAV_FT01_SOUND", "SAVAGE_SAV_JN01_SOUND", "SAVAGE_SAV_PT01_SOUND",
    "SAVAGE_SAV_RO01_SOUND", "SAVAGE_SAV_SP01_SOUND", "SAVAGE_SAV_TR01_SOUND", "SAVAGE_SAV_TR02_SOUND",
    "SAVAGE_SAV_WA01_SOUND", "SAVAGE_SAV_WA02_SOUND", "SAVAGE_SAV_WF02_SOUND", "SAVAGE_SAV_WF03_SOUND",
    "XMANSION_MAN_BB01_SOUND", "XMANSION_MAN_BB02_SOUND", "XMANSION_MAN_BG01_SOUND", "XMANSION_MAN_CB01_SOUND",
    "XMANSION_MAN_CF01_SOUND", "XMANSION_MAN_CH01_SOUND", "XMANSION_MAN_CL01_SOUND", "XMANSION_MAN_DB01B_SOUND",
    "XMANSION_MAN_EL01_SOUND", "XMANSION_MAN_ES01_SOUND", "XMANSION_MAN_FR01_SOUND", "XMANSION_MAN_GE01_SOUND",
    "XMANSION_MAN_GN01_SOUND", "XMANSION_MAN_SP01_SOUND", "XMANSION_MAN_SP02_SOUND", "XMANSION_MAN_ST01_SOUND",
    "XMANSION_MAN_TB01FF_SOUND", "XMANSION_MAN_VB01_SOUND", "DANGER_DAN_CB01_SOUND", "DANGER_DAN_CH01_SOUND",
    "DANGER_DAN_CH02_SOUND", "DANGER_DAN_CT01_SOUND", "DANGER_DAN_EX01_SOUND", "DANGER_DAN_EX02_SOUND",
    "DANGER_DAN_EX03_SOUND", "DANGER_DAN_EX04_SOUND", "DANGER_DAN_EX05_SOUND", "DANGER_DAN_GF01_SOUND",
    "DANGER_DAN_GF02_SOUND", "DANGER_DAN_GF03_SOUND", "DANGER_DAN_GF04_SOUND", "DANGER_DAN_PL01_SOUND",
    "DANGER_DAN_PL02_SOUND", "DANGER_DAN_PW01_SOUND", "DANGER_DAN_RA01_SOUND", "DANGER_DAN_RI01_SOUND",
    "DANGER_DAN_SH01_SOUND", "DANGER_DAN_SH02_SOUND", "DANGER_DAN_TE01_SOUND", "DANGER_DAN_TE02_SOUND",
    "SPACE_SPC_CB01_SOUND", "SPACE_SPC_CB02_SOUND", "SPACE_SPC_CP01_SOUND", "SPACE_SPC_EL02_SOUND",
    "SPACE_SPC_FD01_SOUND", "SPACE_SPC_GB01_SOUND", "SPACE_SPC_GN01_SOUND", "SPACE_SPC_MO01_SOUND",
    "SPACE_SPC_PF01_SOUND", "MORLOCK_MOR_BR01_SOUND", "MORLOCK_MOR_EL01_SOUND", "MORLOCK_MOR_EL02_SOUND",
    "MORLOCK_MOR_FT01_SOUND", "MORLOCK_MOR_HRN1_SOUND", "MORLOCK_MOR_MH01_SOUND", "MORLOCK_MOR_PH01_SOUND",
    "MORLOCK_MOR_RA01_SOUND", "MORLOCK_MOR_RF01_SOUND", "MORLOCK_MOR_SC01_SOUND", "MORLOCK_MOR_SP01_SOUND",
    "MORLOCK_MOR_ST01_SOUND", "MORLOCK_MOR_TB01_SOUND", "MORLOCK_MOR_TC01_SOUND", "MORLOCK_MOR_TR01_SOUND",
    "MORLOCK_MOR_WA01_SOUND", "MORLOCK_MOR_WT01_SOUND", "MORLOCK_MOR_WT02_SOUND", "CITADEL_CIT_CB01_SOUND",
    "CITADEL_CIT_CP01_SOUND", "CITADEL_CIT_EL01_SOUND", "CITADEL_CIT_EL02_SOUND", "CITADEL_CIT_JN01_SOUND",
    "CITADEL_CIT_LV01_SOUND", "CITADEL_CIT_LV02_SOUND", "CITADEL_CIT_MO01_SOUND", "CITADEL_CIT_PT01_SOUND",
    "CITADEL_CIT_RB01_SOUND", "CITADEL_CIT_RO01_SOUND", "CITADEL_CIT_WD01_SOUND", "EGYPT_APO_LF00_SOUND",
    "EGYPT_TMB_BB01_SOUND", "EGYPT_TMB_BB02_SOUND", "EGYPT_TMB_BF01_SOUND", "EGYPT_TMB_BR01_SOUND",
    "EGYPT_TMB_BR02_SOUND", "EGYPT_TMB_BR04_SOUND", "EGYPT_TMB_DS01_SOUND", "EGYPT_TMB_FR01_SOUND",
    "EGYPT_TMB_FR02_SOUND", "EGYPT_TMB_PL01_SOUND", "EGYPT_TMB_SB01_SOUND", "EGYPT_TMB_SD01_SOUND",
    "EGYPT_TMB_SP01_SOUND", "EGYPT_TMB_TB01_SOUND", "EGYPT_TMB_TP01_SOUND", "EGYPT_TMB_TP02_SOUND",
    "EGYPT_TMB_TP03_SOUND", "BAR_STR_BE01_SOUND"
};
int camera_frame = 0;
int sub_exited_f = 0;
int control_list[4] = { 0, 1, 2, 3 };
int demo_anims_flag = 0;
int step_frame;
int demo_anims_obj;
int Anim_tween_flip;
int Anim_tween_lock;
char stringBuffer[60];
int gTest_cloth_char;
int gTest_cloth_type;

/*
================
Toggle_Debug_Mode

Opens the debug menus when the button of the left stick is the only one pressed, but not while only animations or only an arena are shown. The
release doesn't call it
================
*/
void Toggle_Debug_Mode(int padd)
{
    if (display_character_animations_f || display_arena_f)
    {
        return;
    }

    if (padd == SCE_PADi)
    {
        Menu_Flag = 1;
    }
}

int show_events_menu_f = 0;

char personality_strings[16][30] = {
    "Vengful",
    "Coward",
    "Back stabber"
};

char body_strings[16][20] = {
    "pelvis",
    "right thigh",
    "right calf",
    "right foot",
    "left thigh",
    "left calf",
    "left foot",
    "torso",
    "left bicep",
    "left forearm",
    "left hand",
    "right bicep",
    "right forearm",
    "right hand",
    "head",
    "chain"
};

static char resName[3][20] = {
    "320",
    "512",
    "640"
};

int selection_f = 0;

/*
================
Do_Anim_Triggers

Sets off what belongs to the current frame of the player's animation. i: 0 or 1. The owner of the animation, a character or the shared ones, has a
function for it in object_anim_control
================
*/
void Do_Anim_Triggers(int i)
{
    G_Object_Type *object_p = &G_Objects[i + 1];

    AdjustYOffsets(object_p);

    if (object_anim_control[anim_p_info[object_p->animation_info.current_animation]->owner])
    {
        object_anim_control[anim_p_info[object_p->animation_info.current_animation]->owner](object_p, i);
    }
}

/*
================
GetAnimCharacter

The owner of an animation, as the first index of moves_to_anims and the like: a character, 26 for the animations that all characters share, or an
arena. 36 when no range has it
================
*/
int GetAnimCharacter(int anim)
{
    int val;

    for (val = 0; val < 36; val++)
    {
        if (anim >= absolute_anim_ranges_start[val] && anim < absolute_anim_ranges_end[val])
        {
            break;
        }
    }

    if (anim >= absolute_anim_ranges_start[26] && anim < absolute_anim_ranges_end[26])
    {
        val = 26;
    }

    return val;
}

/*
================
menu_general

One step of every debug menu: reads the pad, moves the chosen line with up and down, and gives in *inc_p what left and right change, -1, 1 or 0. R1
makes it ten times and R2 a hundred times as much, L2 a hundred times in the other direction; with L1 it is 0. paddp and paddp2 take the buttons
with repeat and as they are, and may be NULL. Returns 1 when the menu is to be left: triangle goes back to the main menu, square back to the game
(sub_exited_f). The caller keeps *index_p within its limits
================
*/
int menu_general(int *index_p, int *inc_p, int *paddp, int *paddp2)
{
    int padd2;
    int padd;

    *inc_p = 0;

    UpdatePadInfo();

    padd = joypad_data.pad[0].repeat;

    if (paddp)
    {
        *paddp = padd;
    }

    padd2 = joypad_data.pad[0].raw;

    if (paddp2)
    {
        *paddp2 = padd2;
    }

    if (padd == SCE_PADLup)
    {
        (*index_p)--;
    }
    else if (padd == SCE_PADLdown)
    {
        (*index_p)++;
    }
    else if (padd == SCE_PADRup)
    {
        while (joypad_data.pad[0].raw)
        {
            UpdatePadInfo();
        }

        return 1;
    }
    else if (padd == SCE_PADRleft)
    {
        while (joypad_data.pad[0].raw)
        {
            UpdatePadInfo();
        }

        sub_exited_f = 1;
        return 1;
    }
    else
    {
        if (padd & SCE_PADLright)
        {
            *inc_p = 1;
        }
        else if (padd & SCE_PADLleft)
        {
            *inc_p = -1;
        }
    }

    if (padd2 & SCE_PADL1)
    {
        *inc_p = 0;
    }

    if (padd2 & SCE_PADR1)
    {
        *inc_p *= 10;
    }

    if (padd2 & SCE_PADR2)
    {
        *inc_p *= 100;
    }

    if (padd2 & SCE_PADL2)
    {
        *inc_p *= -100;
    }

    return 0;
}

/*
================
Do_Main_Menu

The main debug menu: cross opens the chosen menu, triangle goes back to the game. The menu that was left last with square is opened again at once.
"Music", "Control" and "AI" have nothing behind them. Always returns 0
================
*/
int Do_Main_Menu()
{
    int padd;
    int y;
    int line;
    static int index = 0;

    tgtStart_Draw();
    tgtEnd_Draw();

    for (;;)
    {
        UpdatePadInfo();

        padd = joypad_data.pad[0].repeat;

        if (padd & SCE_PADRup)
        {
            Menu_Flag = 0;

            while (joypad_data.pad[0].raw)
            {
                UpdatePadInfo();
            }

            return 0;
        }

        if (padd & SCE_PADLup)
        {
            index--;
        }
        else if (padd & SCE_PADLdown)
        {
            index++;
        }

        index = WRAP(index, 0, 16);

        if ((padd & SCE_PADRdown) || sub_exited_f)
        {
            sub_exited_f = 0;

            switch (index)
            {
            case 0:
                show_animations_menu();
                break;
            case 1:
                do_game_variables_menu();
                break;
            case 2:
                do_render_menu();
                break;
            case 3:
                do_character_menu();
                break;
            case 4:
                do_camera_menu();
                break;
            case 5:
                do_arena_light_menu();
                break;
            case 6:
                DoSoundEffectMenu();
                break;
            case 7:
                break;
            case 8:
                DoPhysicsMenu();
                break;
            case 9:
                break;
            case 10:
                do_nav_menu();
                break;
            case 11:
                break;
            case 12:
                jump_menu();
                break;
            case 13:
                particle_menu();
                break;
            case 14:
                Cloth_Hair_Menu();
                break;
            case 15:
                Fog_Menu();
                break;
            case 16:
                if (Menu_New_AI())
                {
                    sub_exited_f = 1;
                }
                break;
            default:
                break;
            }

            if (sub_exited_f == 1)
            {
                Menu_Flag = 0;
                break;
            }
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Main Menu");
        MENU_LINE((stringBuffer, "Show Animations"));
        MENU_LINE((stringBuffer, "Game Variables"));
        MENU_LINE((stringBuffer, "Renderer"));
        MENU_LINE((stringBuffer, "Character"));
        MENU_LINE((stringBuffer, "Camera"));
        MENU_LINE((stringBuffer, "Lighting"));
        MENU_LINE((stringBuffer, "Sound"));
        MENU_LINE((stringBuffer, "Music"));
        MENU_LINE((stringBuffer, "Physics"));
        MENU_LINE((stringBuffer, "Control"));
        MENU_LINE((stringBuffer, "Navigation"));
        MENU_LINE((stringBuffer, "AI"));
        MENU_LINE((stringBuffer, "Jumping"));
        MENU_LINE((stringBuffer, "Particle Editor"));
        MENU_LINE((stringBuffer, "Cloth and Hair"));
        MENU_LINE((stringBuffer, "Fog"));
        MENU_LINE((stringBuffer, "New AI"));

        line++;
        PrintString(40, line * 20 + y, 100, 0, "* - Select     ) - back to game");
        line++;
        PrintString(40, line * 20 + y, 100, 0, "R1,R2 accelerate changes");
        line++;

        PrintString(40, line * 20 + y, 100, 0, "L1 allows movement and rotation");
        line++;
        PrintString(40, line * 20 + y, 100, 0, "L2 turns off text");
        line++;

        tgtEnd_Draw();
    }

    UpdatePadInfo();

    return 0;
}

/*
================
show_animations_menu

Starts showing single animations (move_xz), or stops it
================
*/
void show_animations_menu()
{
    hide_text_f = 0;
    show_events_menu_f = 0;

    G_Flags2.show_animations = 1 - G_Flags2.show_animations;

    if (display_character_animations_f)
    {
        G_Flags2.show_animations = 1;
        Menu_Flag = 0;
    }

    if (G_Flags2.show_animations)
    {
        sub_exited_f = 1;
        G_Flags2.show_animations = -1;
    }
}

char *walk_dir_strings[4] = { "WALK Backward", "WALK Forward", "WALK Left", "WALK Right" };

/*
================
do_nav_menu

The debug menu "Navigation". It lets one choose a character and a direction to walk in, but nothing comes of it
================
*/
void do_nav_menu()
{
    int y;
    int line;
    static int index = 0;
    static int ind_character = 0;
    static int ind_dir = 0;    // BUG: goes up to 4, but walk_dir_strings has only four texts
    int index_max;
    int inc;
    int loopx;    // nothing reads it
    int padd;

    sub_exited_f = 0;
    index_max = 5;
    SetJoystickRepeatDelayAndRate(8, 4);

    for (loopx = 0;; loopx++)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        index = WRAP(index, 0, index_max);

        switch (index)
        {
        case 0:
            ind_character += inc;
            inc = 0;
            ind_character = WRAP(ind_character, 0, 6);
            break;
        case 1:
            ind_dir += inc;
            inc = 0;
            ind_dir = WRAP(ind_dir, 0, 4);
            break;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Character Menu");
        MENU_LINE((stringBuffer, "Character %s", character_text[ind_character]));
        MENU_LINE((stringBuffer, "%s", walk_dir_strings[ind_dir]));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;
        PrintString(16, line * 20 + y, 100, 0, "R1,R2,R1+R2 x10 x100 x1000");
        line++;

        tgtEnd_Draw();
    }
}

/*
================
jump_menu

The debug menu "Jumping": the numbers behind the jumps of one character. Line 0 chooses a player's object, whose character counts
================
*/
void jump_menu()
{
    int y;
    int line;
    static int index = 0;
    static int ind_character = 0;
    int index_max;
    int inc;
    int loopx;    // nothing reads it
    int padd;
    int *Jump_Info_p;
    int type;

    sub_exited_f = 0;
    index_max = 14;
    SetJoystickRepeatDelayAndRate(8, 4);

    for (loopx = 0;; loopx++)
    {
        type = G_Objects[ind_character].character_type;
        Jump_Info_p = &Jump_Info[type].high_y;

        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        index = WRAP(index, 0, index_max);

        if (index == 0)
        {
            ind_character += inc;
            inc = 0;
            ind_character = WRAP(ind_character, 0, 6);
        }
        else if (index < 13)
        {
            Jump_Info_p[index - 1] += inc;
        }
        else if (index == 12)
        {
            // BUG: never reached, so the last line of the menu, 13, can't be changed
            FAST_FALL_TRANSITION_HEIGHT += inc;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Jump Menu");
        MENU_LINE((stringBuffer, "Character %s", character_text[ind_character]));
        MENU_LINE((stringBuffer, "High Jump Y       %d", Jump_Info[type].high_y));
        MENU_LINE((stringBuffer, "High Jump VX      %d", Jump_Info[type].high_vx));
        MENU_LINE((stringBuffer, "High Jump VY      %d", Jump_Info[type].high_vy));
        MENU_LINE((stringBuffer, "High Jump Gravity %d", Jump_Info[type].high_gravity));
        MENU_LINE((stringBuffer, "High Jump Grv fly %d", Jump_Info[type].high_gravity_fly));
        MENU_LINE((stringBuffer, "High Jump Steps   %d", Jump_Info[type].high_steps));
        MENU_LINE((stringBuffer, "Fly time          %d", Jump_Info[type].fly_time));
        MENU_LINE((stringBuffer, "Norm Jump Y       %d", Jump_Info[type].norm_y));
        MENU_LINE((stringBuffer, "Norm Jump VX      %d", Jump_Info[type].norm_vx));
        MENU_LINE((stringBuffer, "Norm Jump VY      %d", Jump_Info[type].norm_vy));
        MENU_LINE((stringBuffer, "Norm Jump Gravity %d", Jump_Info[type].norm_gravity));
        MENU_LINE((stringBuffer, "Norm Jump Steps   %d", Jump_Info[type].norm_steps));
        MENU_LINE((stringBuffer, "FALL_HEIGHT %f", FAST_FALL_TRANSITION_HEIGHT));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;
        PrintString(16, line * 20 + y, 100, 0, "R1,R2,R1+R2 x10 x100 x1000");
        line++;

        tgtEnd_Draw();
    }
}

static char *Test_State_Strings[4] = { "Nothing", "Crouch", "Jump", "Super Jump" };

/*
================
do_character_menu

The debug menu "Character": what controls each fighter, and how the computer plays it. Line 0 chooses the object, 1 to 4, line 1 its pad. Lines 2 to
7 are the members from test_state to aggression, which stand one behind the other. "Personality" can't be changed
================
*/
void do_character_menu()
{
    int y;
    int line;
    static int index = 0;
    static int ind_character = 1;
    int index_max;
    int *flag_p;
    int inc;
    int loopx;    // nothing reads it
    int padd;

    sub_exited_f = 0;
    index_max = 8;

    SetJoystickRepeatDelayAndRate(8, 4);

    for (loopx = 0;; loopx++)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        index = WRAP(index, 0, index_max);

        flag_p = &G_Objects[ind_character].test_state;

        switch (index)
        {
        case 0:
            ind_character += inc;
            inc = 0;
            ind_character = WRAP(ind_character, 1, 4);
            break;
        case 1:
            control_list[ind_character - 1] += inc;
            control_list[ind_character - 1] = WRAP(control_list[ind_character - 1], 0, 3);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            flag_p = &flag_p[index - 2];
            *flag_p += inc;

            if (index == 2)
            {
                *flag_p = WRAP(*flag_p, 0, 3);
            }

            if (index == 3)
            {
                *flag_p = WRAP(*flag_p, 0, 1);
            }
            else if (index == 8)    // never: 8 has a case of its own
            {
                *flag_p = WRAP(*flag_p, 0, 2);
            }
            else
            {
                *flag_p = WRAP(*flag_p, 0, 255);
            }

            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            break;
        default:
            break;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Character Menu");
        MENU_LINE((stringBuffer, "Character :%s ", character_text[G_Objects[ind_character].character_type]));
        MENU_LINE((stringBuffer, "Controller %d", control_list[ind_character - 1]));
        MENU_LINE((stringBuffer, "Test:          %s ", Test_State_Strings[G_Objects[ind_character].test_state]));
        MENU_LINE((stringBuffer, "%s", G_Objects[ind_character].human_f ? "Player" : "Computer"));
        MENU_LINE((stringBuffer, "Difficulty %d", G_Objects[ind_character].difficulty));
        MENU_LINE((stringBuffer, "Intelligence %d", G_Objects[ind_character].intelligence));
        MENU_LINE((stringBuffer, "Learning %d", G_Objects[ind_character].learning));
        MENU_LINE((stringBuffer, "Aggression %d", G_Objects[ind_character].aggression));
        MENU_LINE((stringBuffer, "Personality %s", personality_strings[G_Objects[ind_character].personality]));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;
        PrintString(16, line * 20 + y, 100, 0, "R1,R2,R1+R2 x10 x100 x1000");
        line++;

        tgtEnd_Draw();
    }
}

/*
================
DoSoundEffectMenu

The debug menu "Sound": plays the sounds of the game by number, each at a pitch of its own. A sound plays ten frames after the last change of the
line's value, or at once with cross
================
*/
void DoSoundEffectMenu()
{
    int y;
    int i;
    int line;
    int inc;
    int delay_to_sound = 0;
    static int index = 0;
    static int effect = 0;
    int padd;
    int butt_delay;
    int voiceNum;    // nothing reads it
    static char pitch[654];

    butt_delay = 0;

    for (i = 0; i < 654; i++)
    {
        pitch[i] = 60;
    }

    for (;;)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        pxSoundUpdateSystem();

        index = WRAP(index, 0, 2);
        voiceNum = -1;

        switch (index)
        {
        case 0:
            effect += inc;
            effect = WRAP(effect, 0, 653);
            break;
        case 1:
            pitch[effect] += inc;
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        }

        if (inc)
        {
            delay_to_sound = 0;
        }
        else if (delay_to_sound < 10)
        {
            delay_to_sound++;

            if (delay_to_sound == 10)
            {
                PlayStandardSound(effect, pitch[effect], 50);
            }
        }

        if (butt_delay == 0)
        {
            if (padd & SCE_PADRdown)
            {
                PlayStandardSound(effect, pitch[effect], 50);
                butt_delay = 32;
            }
        }
        else
        {
            butt_delay--;
        }

        index = WRAP(index, 0, 6);

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Sound Effect Menu");
        MENU_LINE((stringBuffer, "Effect: %s", sound_names[effect]));
        MENU_LINE((stringBuffer, "Pitch: %d", pitch[effect]));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;
        PrintString(16, line * 20 + y, 100, 0, "R1,R2,R1+R2 x10 x100 x1000");
        line++;
        line++;

        tgtEnd_Draw();
    }
}

/*
================
DoPhysicsMenu

The debug menu "Physics": limits of the objects that can break, and the radius of the psychic powers
================
*/
void DoPhysicsMenu()
{
    int padd;
    int y;
    int line;
    static int index = 0;
    int inc;

    SetJoystickRepeatDelayAndRate(8, 4);

    for (;;)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        index = WRAP(index, 0, 3);

        switch (index)
        {
        case 0:
            g_Physics_Menu_Info.iImpactVel += inc;
            g_Physics_Menu_Info.iImpactVel = WRAP(g_Physics_Menu_Info.iImpactVel, 0, 1000);
            break;
        case 1:
            g_Physics_Menu_Info.iResetObjects += inc;
            g_Physics_Menu_Info.iResetObjects = WRAP(g_Physics_Menu_Info.iResetObjects, 0, 1);
            break;
        case 2:
            g_Physics_Menu_Info.iMindControlRadius += inc;
            g_Physics_Menu_Info.iMindControlRadius = WRAP(g_Physics_Menu_Info.iMindControlRadius, 0, 1000);
            break;
        case 3:
            g_Physics_Menu_Info.iWallImpactVel += inc;
            g_Physics_Menu_Info.iWallImpactVel = WRAP(g_Physics_Menu_Info.iWallImpactVel, 0, 1000);
            break;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Physics Menu");
        MENU_LINE((stringBuffer, "Breakable Impact Velocity: %d", g_Physics_Menu_Info.iImpactVel));
        MENU_LINE((stringBuffer, "Reset Objects: %d", g_Physics_Menu_Info.iResetObjects));
        MENU_LINE((stringBuffer, "Mind Control Radius: %d", g_Physics_Menu_Info.iMindControlRadius));
        MENU_LINE((stringBuffer, "Wall Impact Velocity: %d", g_Physics_Menu_Info.iWallImpactVel));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;
        PrintString(16, line * 20 + y, 100, 0, "R1,R2,R1+R2 x10 x100 x1000");
        line++;

        tgtEnd_Draw();
    }
}

static char *Nav_Strings[3] = { "DTap Dash to Run", "DTap Dash  DTap/Hold Run", "DTap Run   QJump Dir Dash" };

static char *Block_Strings[3] = { "Back", "Auto", "Non Combo" };

static char *Info_Strings[4] = { "None", "Player One", "Player Two", "Both Players" };

/*
================
do_game_variables_menu

The debug menu "Game Variables", a line for each value of G_Flags2. Each value has its limit in front of it, so line n is at the numbers 2n and 2n +
1. Behind the menu the fighters go on moving. Changing "Arena Loaded" only sets Background_Number
================
*/
void do_game_variables_menu()
{
    int y;
    int line;
    static int index = 0;
    int index_max;
    int *flag_p;
    int inc;
    int padd;

    G_Flags2.background = Background_Number;

    index_max = 16;

    for (;;)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        index = WRAP(index, 0, index_max);

        flag_p = &G_Flags2.n_panel;
        flag_p = &flag_p[index * 2];
        flag_p[1] += inc;

        flag_p[1] = WRAP(flag_p[1], 0, *flag_p);

        // BUG: line 2 is "Block Type" and line 5 "Auto Getup"; neither has to do with what happens here
        if (inc && index == 2)
        {
            G_Objects[4].x = 20.0f;
            G_Objects[2].x = -20.0f;
            G_Objects[4].z = G_Objects[2].z = -400.0f;
        }

        if (inc && index == 5)
        {
            if (G_Flags2.block_disable == 14)
            {
                G_Flags2.block_disable = 0;
            }

            if (G_Flags2.block_disable == 1)
            {
                G_Flags2.block_disable = 15;
            }
        }

        Animate_All();

        Uncollide();

        tgtStart_Draw();

        Draw_AllChars();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Game Variables Menu");
        MENU_LINE((stringBuffer, "Panel:               %s ", G_Flags2.panel ? "Yes" : "No"));
        MENU_LINE((stringBuffer, "Block:               %s ", G_Flags2.block_disable ? "No" : "Yes"));
        MENU_LINE((stringBuffer, "Block Type:          %s ", Block_Strings[G_Flags2.block_type]));
        MENU_LINE((stringBuffer, "Counter Hit:         %s ", G_Flags2.counterhit ? "Yes" : "No"));
        MENU_LINE((stringBuffer, "Attack Distance:     %s ", G_Flags2.attack_distancing ? "Yes" : "No"));
        MENU_LINE((stringBuffer, "Auto Getup     :     %s ", G_Flags2.auto_get_up ? "Yes" : "No"));
        MENU_LINE((stringBuffer, "Forward Lock Angle:  %d ", G_Flags2.forward_lock_angle));
        MENU_LINE((stringBuffer, "Nav:                 %s ", Nav_Strings[G_Flags2.nav]));
        MENU_LINE((stringBuffer, "Turn delay:          %d ", G_Flags2.turn_delay));
        MENU_LINE((stringBuffer, "Show debug:          %d ", G_Flags2.show_debug));
        MENU_LINE((stringBuffer, "Buffer Time:         %d ", G_Flags2.buffer_amount));
        MENU_LINE((stringBuffer, "D-tap1 Press   Time: %d ", G_Flags2.dtap1));
        MENU_LINE((stringBuffer, "D-tap2 Release Time: %d ", G_Flags2.dtap2));
        MENU_LINE((stringBuffer, "Transition Info:     %s ", G_Flags2.transition ? "On" : "Off"));
        MENU_LINE((stringBuffer, "Arena Loaded:        %d ", G_Flags2.background - FIRST_ARENA));
        MENU_LINE((stringBuffer, "Eric Special:        %s ", G_Flags2.eric ? "On" : "Off"));
        MENU_LINE((stringBuffer, "Pad Info:            %s ", Info_Strings[G_Flags2.pad_info]));
        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;

        tgtEnd_Draw();
        Background_Number = G_Flags2.background;
    }
}

char *flag_menu_text[21] = {
    "resolution", "lock", "show_profile", "NoRender", "Only_Render", "Visibility", "UpdateHierarchy",
    "sort_adjust", "TextureStream", "StreamSelective", "anti_alias", "Inc To Cam L", "Inc To Cam mip_log_k", "L",
    "mip_log_k", "tex if z below", "mip if z above", "Alpha Off", "visibility_freeze", "Turbo", "Blur"
};

char *flag_menu_type[21] = {
    "int", "int", "int", "int", "int", "int", "int", "float", "int", "int", "int", "int", "int", "int", "int",
    "int", "int", "int", "int", "int", "int"
};

/*
================
do_render_menu

The debug menu "Renderer", a line for each of the first 16 members of G_Flags; their names and types stand in flag_menu_text and flag_menu_type. The
camera follows the players meanwhile, and a new resolution counts at once
================
*/
void do_render_menu()
{
    char temptxt[80];
    int y;
    int line;
    static int index = 0;
    int index_max;
    int *flag_p;
    int *limit_p;
    static int res[4] = { 320, 512, 640 };
    int old_resolution = G_Flags.resolution;
    int inc;
    int padd;
    int ii;

    index_max = 15;

    for (;;)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        index = WRAP(index, 0, index_max);

        flag_p = &G_Flags.resolution;
        limit_p = &G_Flags_Limits.resolution;

        flag_p[index] += inc;
        flag_p[index] = WRAP(flag_p[index], 0, limit_p[index]);

        Menu_Flag = 0;
        Position_Camera2();
        Menu_Flag = 1;

        if (G_Flags.resolution != old_resolution)
        {
            if (G_Pal_Flag)
            {
                tgtSet_Resolution(res[G_Flags.resolution], 256);
            }
            else
            {
                tgtSet_Resolution(res[G_Flags.resolution], 224);
            }

            old_resolution = G_Flags.resolution;
            tgtInitGraphics();
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "");

        for (ii = 0; ii <= index_max; ii++)
        {
            flag_p = &G_Flags.resolution;

            strcpy(temptxt, flag_menu_text[ii]);

            if (ii == 0)
            {
                sprintf(temptxt + strlen(temptxt), "Resolution: %s", resName[G_Flags.resolution]);
            }
            else if (!strcmp(flag_menu_type[ii], "bool"))
            {
                strcat(temptxt, flag_p[ii] == 0 ? ": NO" : ": YES");
            }
            else if (!strcmp(flag_menu_type[ii], "int"))
            {
                sprintf(temptxt + strlen(temptxt), ": %d ", flag_p[ii]);
            }
            else if (!strcmp(flag_menu_type[ii], "float"))
            {
                float flt;

                flt = ((float *) flag_p)[ii];
                sprintf(temptxt + strlen(temptxt), ": %e ", flt);
            }

            MENU_LINE((stringBuffer, temptxt));
        }

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;

        tgtDraw_Object((tgt_Object_Type *) G_Objects);
        tgtEnd_Draw();
    }
}

/*
================
write_lighting_file

Writes the light of the five parts of an arena to lighting.h on the development host, as start values for a table in C. In front of each value
stands its limit, but always the same one instead of the member's: 3 for the number, 256 for the ambient light, 1000 for the rest. Nothing happens
when the file can't be opened
================
*/
void write_lighting_file(struct_light *lights_p)
{
    int ii;
    int fd = sceOpen("host0:lighting.h", SCE_RDWR | SCE_CREAT);
    char outtext[256];

    if (fd < 0)
    {
        return;
    }

    sprintf(outtext, "/* ver 1.0 */  \n");
    sceWrite(fd, outtext, strlen(outtext));

    for (ii = 0; ii < 5; ii++, lights_p++)
    {
        sprintf(outtext, "{\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* Light %d */\n", ii);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_light_num */   3, \n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* light_num   */  %d, \n", lights_p->light_num);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_ra */   256, \n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* ra   */   %d, \n", lights_p->ra);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_rg */   256, \n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* rg   */   %d, \n", lights_p->ga);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_rb */   256, \n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* rb   */   %d, \n", lights_p->ba);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_x1 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* x1   */   %d, \n", lights_p->x1);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_y1 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* y1   */   %d, \n", lights_p->y1);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_z1 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* z1   */   %d, \n", lights_p->z1);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_r1 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* r1   */   %d, \n", lights_p->r1);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_g1 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* g1   */   %d, \n", lights_p->g1);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_b1 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* b1   */   %d, \n", lights_p->b1);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_x2 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* x2   */   %d, \n", lights_p->x2);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_y2 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* y2   */   %d, \n", lights_p->y2);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_z2 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* z2   */   %d, \n", lights_p->z2);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_r2 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* r2   */   %d, \n", lights_p->r2);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_g2 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* g2   */   %d, \n", lights_p->g2);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_b2 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* b2   */   %d, \n", lights_p->b2);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_x3 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* x3   */   %d, \n", lights_p->x3);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_y3 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* y3   */   %d, \n", lights_p->y3);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_z3 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* z3   */   %d, \n", lights_p->z3);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "/* n_r3 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* r3   */   %d, \n", lights_p->r3);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_g3 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* g3   */   %d, \n", lights_p->g3);
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* n_b3 */   1000,\n");
        sceWrite(fd, outtext, strlen(outtext));
        sprintf(outtext, "/* b3   */   %d, \n", lights_p->b3);
        sceWrite(fd, outtext, strlen(outtext));

        sprintf(outtext, "},\n");
        sceWrite(fd, outtext, strlen(outtext));
    }

    sceClose(fd);
}

/*
================
read_lighting_file

Reads the file of write_lighting_file back into the table, line by line in the same order. An assert tells of a line that doesn't fit
================
*/
void read_lighting_file(struct_light *lights_p)
{
    int fd = sceOpen("host0:lighting.h", SCE_RDONLY);
    int len;
    int ii;
    char *intext_p;

    if (fd < 0)
    {
        return;
    }

    len = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);

    intext_p = MEMORY_ALLOC(HIGH_MEM, len, 2932);
    sceRead(fd, intext_p, len);

    sceClose(fd);

    // each line becomes a text of its own
    for (ii = 0; ii < len; ii++)
    {
        if (intext_p[ii] == '\n')
        {
            intext_p[ii] = '\0';
        }
    }

    intext_p = intext_p + strlen("/* ver 1.0 */  \n");

    for (ii = 0; ii < 5; ii++, lights_p++)
    {
        intext_p = &intext_p[strlen("{") + 1];
        PX_ASSERT(sscanf( intext_p, "/* Light %d */", &temp ) !=0, 2948);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_light_num */  %d,", &lights_p->n_light_num ) !=0, 2949);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* light_num   */  %d,", &lights_p->light_num ) !=0, 2950);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_ra */   %d,", &lights_p->n_ra ) !=0, 2953);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* ra   */   %d,", &lights_p->ra ) !=0, 2954);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_rg */   %d,", &lights_p->n_ga ) !=0, 2955);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* rg   */   %d,", &lights_p->ga ) !=0, 2956);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_rb */   %d,", &lights_p->n_ba ) !=0, 2957);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* rb   */   %d,", &lights_p->ba ) !=0, 2958);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_x1 */   %d,", &lights_p->n_x1 ) !=0, 2961);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* x1   */   %d,", &lights_p->x1 ) !=0, 2962);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_y1 */   %d,", &lights_p->n_y1 ) !=0, 2963);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* y1   */   %d,", &lights_p->y1 ) !=0, 2964);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_z1 */   %d,", &lights_p->n_z1 ) !=0, 2965);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* z1   */   %d,", &lights_p->z1 ) !=0, 2966);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_r1 */   %d,", &lights_p->n_r1 ) !=0, 2968);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* r1   */   %d,", &lights_p->r1 ) !=0, 2969);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_g1 */   %d,", &lights_p->n_g1 ) !=0, 2970);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* g1   */   %d,", &lights_p->g1 ) !=0, 2971);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_b1 */   %d,", &lights_p->n_b1 ) !=0, 2972);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* b1   */   %d,", &lights_p->b1 ) !=0, 2973);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_x2 */    %d,", &lights_p->n_x2 ) !=0, 2978);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* x2   */    %d,", &lights_p->x2 ) !=0, 2979);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_y2 */    %d,", &lights_p->n_y2 ) !=0, 2980);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* y2   */    %d,", &lights_p->y2 ) !=0, 2981);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_z2 */    %d,", &lights_p->n_z2 ) !=0, 2982);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* z2   */    %d,", &lights_p->z2 ) !=0, 2983);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_r2 */    %d,", &lights_p->n_r2 ) !=0, 2985);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* r2   */    %d,", &lights_p->r2 ) !=0, 2986);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_g2 */    %d,", &lights_p->n_g2 ) !=0, 2987);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* g2   */    %d,", &lights_p->g2 ) !=0, 2988);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_b2 */    %d,", &lights_p->n_b2 ) !=0, 2989);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* b2   */    %d,", &lights_p->b2 ) !=0, 2990);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_x3 */    %d,", &lights_p->n_x3 ) !=0, 2996);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* x3   */    %d,", &lights_p->x3 ) !=0, 2997);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_y3 */    %d,", &lights_p->n_y3 ) !=0, 2998);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* y3   */    %d,", &lights_p->y3 ) !=0, 2999);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_z3 */    %d,", &lights_p->n_z3 ) !=0, 3000);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* z3   */    %d,", &lights_p->z3 ) !=0, 3001);
        intext_p = &intext_p[strlen(intext_p) + 1];

        PX_ASSERT(sscanf( intext_p, "/* n_r3 */    %d,", &lights_p->n_r3 ) !=0, 3003);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* r3   */    %d,", &lights_p->r3 ) !=0, 3004);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_g3 */    %d,", &lights_p->n_g3 ) !=0, 3005);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* g3   */    %d,", &lights_p->g3 ) !=0, 3006);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* n_b3 */    %d,", &lights_p->n_b3 ) !=0, 3007);
        intext_p = &intext_p[strlen(intext_p) + 1];
        PX_ASSERT(sscanf( intext_p, "/* b3   */    %d,", &lights_p->b3 ) !=0, 3008);
        intext_p = &intext_p[strlen(intext_p) + 1];

        intext_p = &intext_p[strlen("},") + 1];
    }

    MEMORY_FREE(HIGH_MEM, len, 3014);
}

/*
================
do_arena_light_menu

The debug menu "Lighting": the light of one of the five parts of an arena, while the arena and both fighters are drawn with it. Line 0 chooses the
part, line 1 the light: 0 the ambient one with its colour, 1 to 3 a directional one with its direction and colour. Cross writes the table to a file,
circle reads it back
================
*/
void do_arena_light_menu()
{
    int y;
    int line;
    static int index = 0;
    int ind_light;
    int index_max;
    int *flag_p;
    int inc;
    int loopx;    // nothing reads it
    int padd;

    ind_light = 0;
    index_max = 7;
    ind_light = Background_Sub_Number;
    SetJoystickRepeatDelayAndRate(8, 4);

    for (loopx = 0;; loopx++)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            break;
        }

        if (padd & SCE_PADRdown)
        {
            write_lighting_file(G_Lights);
        }

        if (padd & SCE_PADRright)
        {
            read_lighting_file(G_Lights);
        }

        index = WRAP(index, 0, index_max);

        flag_p = &G_Lights[ind_light].n_light_num;

        switch (index)
        {
        case 0:
            ind_light += inc;
            ind_light = WRAP(ind_light, 0, 4);
            inc = 0;
            break;
        case 1:
            flag_p = &G_Lights[ind_light].n_light_num;
            break;
        default:
            // each value has its limit in front of it: three pairs for the ambient light, and six for each of the others
            if (G_Lights[ind_light].light_num == 0)
            {
                if (index > 4)
                {
                    index = 4;
                }

                flag_p = &flag_p[(index - 1) * 2];
            }
            else
            {
                flag_p += 6;
                flag_p = &flag_p[(G_Lights[ind_light].light_num - 1) * 12];
                flag_p = &flag_p[(index - 1) * 2];
            }
        }

        flag_p[1] += inc;

        if (index == 1 || G_Lights[ind_light].light_num == 0)
        {
            flag_p[1] = WRAP(flag_p[1], 0, *flag_p);
        }
        else if (index > 4)
        {
            flag_p[1] = WRAP(flag_p[1], 0, *flag_p);
        }
        else
        {
            // x, y and z may be negative
            flag_p[1] = WRAP(flag_p[1], -*flag_p, *flag_p);
        }

        G_Objects[1].light_f = 1;
        G_Objects[2].light_f = 1;

        tgtSet_Background_Lighting_On_Characters();

        tgtStart_Draw();

        tgtDraw_Object((tgt_Object_Type *) G_Objects);
        tgtDraw_Object((tgt_Object_Type *) &G_Objects[1]);
        tgtDraw_Object((tgt_Object_Type *) &G_Objects[2]);

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Arena Lighting Menu");
        MENU_LINE((stringBuffer, "Sub area %d", ind_light));
        MENU_LINE((stringBuffer, "Light %d", G_Lights[ind_light].light_num));

        switch (G_Lights[ind_light].light_num)
        {
        case 0:
        {
            MENU_LINE((stringBuffer, "Ambient Red   %d", G_Lights[ind_light].ra));
            MENU_LINE((stringBuffer, "Ambient Green %d", G_Lights[ind_light].ga));
            MENU_LINE((stringBuffer, "Ambient Blue  %d", G_Lights[ind_light].ba));
            line++;
            line++;
            line++;
            break;
        }
        case 1:
        {
            MENU_LINE((stringBuffer, "X1 %d", G_Lights[ind_light].x1));
            MENU_LINE((stringBuffer, "Y1 %d", G_Lights[ind_light].y1));
            MENU_LINE((stringBuffer, "Z1 %d", G_Lights[ind_light].z1));
            MENU_LINE((stringBuffer, "R1 %d", G_Lights[ind_light].r1));
            MENU_LINE((stringBuffer, "G1 %d", G_Lights[ind_light].g1));
            MENU_LINE((stringBuffer, "B1 %d", G_Lights[ind_light].b1));
            break;
        }
        case 2:
        {
            MENU_LINE((stringBuffer, "X2 %d", G_Lights[ind_light].x2));
            MENU_LINE((stringBuffer, "Y2 %d", G_Lights[ind_light].y2));
            MENU_LINE((stringBuffer, "Z2 %d", G_Lights[ind_light].z2));
            MENU_LINE((stringBuffer, "R2 %d", G_Lights[ind_light].r2));
            MENU_LINE((stringBuffer, "G2 %d", G_Lights[ind_light].g2));
            MENU_LINE((stringBuffer, "B2 %d", G_Lights[ind_light].b2));
            break;
        }
        case 3:
        {
            MENU_LINE((stringBuffer, "X3 %d", G_Lights[ind_light].x3));
            MENU_LINE((stringBuffer, "Y3 %d", G_Lights[ind_light].y3));
            MENU_LINE((stringBuffer, "Z3 %d", G_Lights[ind_light].z3));
            MENU_LINE((stringBuffer, "R3 %d", G_Lights[ind_light].r3));
            MENU_LINE((stringBuffer, "G3 %d", G_Lights[ind_light].g3));
            MENU_LINE((stringBuffer, "B3 %d", G_Lights[ind_light].b3));
            break;
        }
        }

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Load     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Save     A - back to Main menu");
        line += 2;
        PrintString(16, line * 20 + y, 100, 0, "R1,R2,R1+R2 x10 x100 x1000");
        line++;

        tgtEnd_Draw();
    }
}

char *Camera_Strings[4] = { "Separation", "Jump", "Super Jump", "Float" };

/*
================
do_camera_menu

The debug menu "Camera": the values of camera_info, by which the camera follows the fighters. Leaving it also sets two distances of G_Flags2, which
it doesn't show
================
*/
void do_camera_menu()
{
    int y;
    int line;
    int inc;
    int G_Cameray = -(int) G_Camera.y;    // nothing reads it
    int padd;
    float f_inc;
    static int index = 0;

    for (;;)
    {
        if (menu_general(&index, &inc, &padd, NULL))
        {
            G_Flags2.opponent_near = 5000;
            G_Flags2.opponent_snap_distance = 500;

            return;
        }

        index = WRAP(index, 0, 7);

        switch (index)
        {
        case 0:
            camera_info.min_dist += inc;
            camera_info.min_dist = camera_info.min_dist < -40000.0f ? -100.0f
                    : (camera_info.min_dist > -100.0f ? -40000.0f : camera_info.min_dist);
            break;
        case 1:
            camera_info.max_dist += inc;
            camera_info.max_dist = camera_info.max_dist < -40000.0f ? -100.0f
                    : (camera_info.max_dist > -100.0f ? -40000.0f : camera_info.max_dist);
            break;
        case 2:
            f_inc = inc;
            camera_info.view_angle += f_inc / 100.0f;
            camera_info.view_angle = camera_info.view_angle < 0.0f ? 6.2831855f
                    : (camera_info.view_angle > 6.2831855f ? 0.0f : camera_info.view_angle);
            break;
        case 3:
            camera_info.move_limit += inc;
            camera_info.move_limit = camera_info.move_limit < 0.0f ? 4096.0f
                    : (camera_info.move_limit > 4096.0f ? 0.0f : camera_info.move_limit);
            break;
        case 4:
            camera_info.height_offset += inc;
            camera_info.height_offset = camera_info.height_offset < -1000000.0f ? 1000000.0f
                    : (camera_info.height_offset > 1000000.0f ? -1000000.0f : camera_info.height_offset);
            break;
        case 5:
            camera_info.focus_height_offset += inc;
            camera_info.focus_height_offset = camera_info.focus_height_offset < -1000000.0f ? 1000000.0f
                    : (camera_info.focus_height_offset > 1000000.0f ? -1000000.0f : camera_info.focus_height_offset);
            break;
        case 6:
            camera_info.yr_step += inc;
            camera_info.yr_step = camera_info.yr_step < 0.0f ? 4096.0f
                    : (camera_info.yr_step > 4096.0f ? 0.0f : camera_info.yr_step);
            break;
        case 7:
            camera_info.yr_limit += inc;
            camera_info.yr_limit = camera_info.yr_limit < 0.0f ? 4096.0f
                    : (camera_info.yr_limit > 4096.0f ? 0.0f : camera_info.yr_limit);
            break;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Camera Menu");
        MENU_LINE((stringBuffer, "Minimum Distance:     %.0f", camera_info.min_dist));
        MENU_LINE((stringBuffer, "Maximum Distance:     %.0f", camera_info.max_dist));
        MENU_LINE((stringBuffer, "View Angle:           %.2f", camera_info.view_angle));
        MENU_LINE((stringBuffer, "Move Limit:           %.0f", camera_info.move_limit));
        MENU_LINE((stringBuffer, "Height Offset:        %.0f", camera_info.height_offset));
        MENU_LINE((stringBuffer, "Focus Height Offset:  %.0f", camera_info.focus_height_offset));
        MENU_LINE((stringBuffer, "Y Rotation Step:      %.0f", camera_info.yr_step));
        MENU_LINE((stringBuffer, "Y Rotation Limit:     %.0f", camera_info.yr_limit));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;

        tgtEnd_Draw();
    }
}

/*
================
Show_Animations

What the main loop calls instead of Update_Animations while single animations are shown
================
*/
void Show_Animations()
{
    static int odd_even;    // nothing reads it

    odd_even++;

    move_xz();
}

char *event_strings[215] = {
    "UNSET_TRIGGER", "ADSR_SOUND_TRIGGER", "AIR_COMBO_STARTER_TRIGGER", "ALTERNATE_NAVIGATION_TRIGGER",
    "ALTERNATE_STANCE_TRIGGER", "ALTERNATE_STANCE_MOVE_TRIGGER", "ARMOR_TRIGGER", "ATTACKER_FREEZE_TRIGGER",
    "BACK_HIT_TRIGGER", "BACKGROUND_TRIGGER", "BLOCK_TRIGGER", "BLOCK_DELAY_TRIGGER", "BLOCK_SHAKE_TRIGGER",
    "BLOCK_SOUND_TRIGGER", "BLOCK_TO_THROW_DELAY_TRIGGER", "BLUR_EFFECT_TRIGGER", "BREAK_OUT_TRIGGER",
    "BUTTON_OUT_OFF_TRIGGER", "BUTTON_OUT_ON_TRIGGER", "CARD_THROW_TRIGGER", "COUNTER_STATE_TRIGGER",
    "COUNTER_ATTACKER_FREEZE_TRIGGER", "COUNTER_OPPONENT_FREEZE_TRIGGER", "COUNTER_UNINTERUPTABLE_TRIGGER",
    "COLLISION_RANGE_TRIGGER", "COLLISION_Y_RANGE_TRIGGER", "COUNTERHITABLE_TRIGGER2", "DAMAGE_MULTIPLIER_TRIGGER",
    "DISABLE_BOUNDARY_TRIGGER", "DIZZY_DAMAGE_TRIGGER", "EFFECTS_SYSTEM_TRIGGER", "EMPATHY_TRIGGER",
    "END_OF_ROUND_FRAME_HOLD_TRIGGER", "FREEZE_MOVE_TRIGGER", "GEN_INTERRUPT_COUNT_TRIGGER",
    "GEN_INTERRUPT_DIST_TRIGGER", "GEN_INTERRUPT_GRAVITY_INIT_TRIGGER", "GEN_INTERRUPT_GRAVITY_STEP_TRIGGER",
    "GEN_INTERRUPT_GRAVITY_MAX_TRIGGER", "GEN_INTERRUPT_HEIGHT_TRIGGER", "GEN_INTERRUPT_HEIGHT_BODGE_TRIGGER",
    "GEN_INTERRUPT_STEPS_TRIGGER", "GEN_ATTACK_ANGLE_TRIGGER", "GEN_ATTACK_ANGLE_REACTION_ONLY_TRIGGER",
    "GEN_DISTANCE_TRIGGER", "GEN_FRAME_SKIP_TRIGGER", "GEN_GET_UP_TRIGGER", "GEN_GRAVITY_TRIGGER",
    "GEN_HITTEE_FREEZE_TRIGGER", "GEN_HITTER_FREEZE_TRIGGER", "GEN_LANDING_TRIGGER",
    "GEN_LINEAR_FRAME_SKIP_TRIGGER", "GEN_LINEAR_OPPONENT_FRAME_SKIP_TRIGGER",
    "GEN_LINEAR_OPPONENT_FRAME_SKIP2_TRIGGER", "GEN_OPPONENT_FRAME_SKIP_TRIGGER", "GEN_POSITION_RELATIVE_TRIGGER",
    "GEN_REACTION_TRIGGER", "GEN_SKIP_POST_ATTACK_TRIGGER", "GEN_SLIDE_TRIGGER", "GEN_SLIDE_STEPS_TRIGGER",
    "GEN_SLIDE_FRICTION_TRIGGER", "GEN_SNAP_TO_FACE_TRIGGER", "GEN_VY_TRIGGER", "GEN_Y_TRIGGER",
    "GEN_FLOAT_RECOVERY_TRIGGER", "GUARD_DAMAGE_TRIGGER", "GUARD_DAMAGE256_TRIGGER", "HAND_TRIGGER",
    "HARD_LINE_TRIGGER", "HARD_LINE_REACTION_TRIGGER", "HEALTH_TRIGGER", "HIDE_OPPONENT_TRIGGER",
    "HIDE_PART_TRIGGER", "HIT_CAMERA_TRIGGER", "NO_ADDED_GRAVITY_TRIGGER", "CAMERA_OFFSET_TRIGGER",
    "HIT_ON_TRIGGER", "HIT_OFF_TRIGGER", "HIT_POWER_TRIGGER", "HIT_POWER256_TRIGGER", "HIT_RANGE_TRIGGER",
    "HIT_RANGE_Y_TRIGGER", "HIT_RANGE_Z_TRIGGER", "HIT_SHAKE_TRIGGER", "HIT_SOUND_TRIGGER", "HIT_SPRITE_TRIGGER",
    "HIT_SPRITE_TYPE_TRIGGER", "HIT_TRANSITION_TRIGGER", "IDLE_BASE_TRIGGER", "IDLE_ALT_TRIGGER",
    "IDLE_LOOP_TRIGGER", "IN_AIR_TRIGGER", "INTERRUPT_WITH_JUMP_TRIGGER", "INTERACTION_TRIGGER",
    "JOY_SHOCK_TRIGGER", "JUMP_TRIGGER", "LAUNCH_TRIGGER", "LINK_TO_TRIGGER", "LANDING_TRIGGER",
    "LINE_OF_SIGHT_TRIGGER", "LOCK_HIT_SPRITE_TO_ATTACK_HEIGHT_TRIGGER", "LOOPED_SOUND_TRIGGER",
    "MAKE_GAME_FASTER_TRIGGER", "NO_DEFAULT_HIT_SPRITE_TRIGGER", "NO_REACTION_COUNTER_TRIGGER",
    "OPPONENT_BREAK_OUT_TRIGGER", "OPPONENT_FREEZE_TRIGGER", "OPPONENT_HIT_SPRITE_TRIGGER", "PARTICLE_HIT_TRIGGER",
    "POSITION_PART_TRIGGER", "RANDOM_SOUND_TRIGGER", "REACTION_ROTATE_TRIGGER", "REVERSE_CONTROLS_TRIGGER",
    "SEX_SOUND_TRIGGER", "SHAKE_TRIGGER", "SHOCK_TRIGGER", "SKIP_TRIGGER", "SKIP_POST_ATTACK_TRIGGER",
    "SKIP_POST_ATTACK_TRIGGER2", "SOUND_TRIGGER", "STD_HARD_HIT_TRIGGER", "STD_RAY_HIT_TRIGGER",
    "STD_REACTION_TWEEN_TRIGGER2", "SUPER_DAMAGE_TRIGGER", "SUPERMETER_TRIGGER", "SUPERMETER256_TRIGGER",
    "SWAP_WEAPON_VISIBILITY_TRIGGER", "THROW_POWER_TRIGGER", "TWEEN_TRIGGER", "UNCOLLIDEABLE_TRIGGER",
    "UNINTERUPTABLE_TRIGGER", "UNINTERRUPTABLE_OVERRIDE_TRIGGER", "UNLINK_TRIGGER", "UNTHROWABLE_TRIGGER",
    "XA_SOUND_TRIGGER", "Y_OFFSET_TRIGGER", "Y_OFFSET_ADJUST_TRIGGER", "CHARACTER_HEIGHT_OFFSET_TRIGGER",
    "SWAP_ANIMATION_TRIGGER", "ZOOM_IN_TRIGGER", "ZOOM_OUT_TRIGGER", "ENTER_FLY_TRIGGER", "EXIT_FLY_TRIGGER",
    "PROJECTILE_SHIELD_TRIGGER", "SUPER_LOCK_TRIGGER", "COMBO_HITS_TRIGGER", "DANGER_TRANSITION_TRIGGER",
    "FRAME_TRANSITION_TRIGGER", "ROTATE_ON_FRAME_TRIGGER", "ROGUE_STOLEN_POWER_TRIGGER", "GROUND_STATE_TRIGGER",
    "TECH_ROLL_TRIGGER", "RISING_ATTACK_TRIGGER", "NO_OPP_WALL_REACT_TRIGGER", "USE_OPPONENT_EFFECT_DATA_TRIGGER",
    "TR_BODY_PART_TRIGGER", "TR_BODY_PART_FLIP_TRIGGER", "TR_OFFSET_X_OUT_TRIGGER", "TR_OFFSET_Y_OUT_TRIGGER",
    "TR_OFFSET_Z_OUT_TRIGGER", "TR_OFFSET_X_INN_TRIGGER", "TR_OFFSET_Y_INN_TRIGGER", "TR_OFFSET_Z_INN_TRIGGER",
    "TR_ON_OFF_TRIGGER", "TR_DECAY_TRIGGER", "TR_TEXTURE_ID_TRIGGER", "TR_TEXTURE_STRETCH_TRIGGER",
    "TR_RGB_OUT_TRIGGER", "TR_RGB_INN_TRIGGER", "PARTICLE_CREATE_TRIGGER", "PARTICLE_START_TRIGGER",
    "PARTICLE_STOP_TRIGGER", "PARTICLE_LINK_TRIGGER", "PARTICLE_KILL_TRIGGER", "PARTICLE_TARGET_TRIGGER",
    "PARTICLE_LABEL_TRIGGER", "PARTICLE_GETLABEL_TRIGGER", "PARTICLE_RESET_TRIGGER", "PARTICLE_DEFAULT_TRIGGER",
    "PARTICLE_LOADCHARACTER_TRIGGER", "PARTICLE_LOADMAP_TRIGGER", "PARTICLE_LOADGLOBAL_TRIGGER",
    "PARTICLE_ATTRIB_TEXTURE_TRIGGER", "PARTICLE_ATTRIB_LIFE_TRIGGER", "PARTICLE_ATTRIB_DELAY_TRIGGER",
    "PARTICLE_ATTRIB_MAX_TRIGGER", "PARTICLE_ATTRIB_MULTIPLE_TRIGGER", "PARTICLE_ATTRIB_STARTSIZE_TRIGGER",
    "PARTICLE_ATTRIB_ENDSIZE_TRIGGER", "PARTICLE_ATTRIB_SPEED_TRIGGER", "PARTICLE_ATTRIB_ROTSPEED_TRIGGER",
    "PARTICLE_ATTRIB_DEVANGLE_TRIGGER", "PARTICLE_ATTRIB_DEVFADE_TRIGGER", "PARTICLE_ATTRIB_DEVORIGIN_TRIGGER",
    "PARTICLE_ATTRIB_DEVSCALE_TRIGGER", "PARTICLE_ATTRIB_DEVSIZE_TRIGGER", "PARTICLE_ATTRIB_DEVSPEED_TRIGGER",
    "PARTICLE_ATTRIB_DEVLIFE_TRIGGER", "PARTICLE_ATTRIB_DEVROT_TRIGGER", "PARTICLE_ATTRIB_COLOR1_TRIGGER",
    "PARTICLE_ATTRIB_COLOR2_TRIGGER", "PARTICLE_ATTRIB_DEVDELAY_TRIGGER", "PARTICLE_ATTRIB_TEXEND_TRIGGER",
    "PARTICLE_ATTRIB_TEXANIM_TRIGGER", "PARTICLE_ATTRIB_FLAGS_TRIGGER", "PARTICLE_ATTRIB_ADDFLAGS_TRIGGER",
    "PARTICLE_ATTRIB_REMOVEFLAGS_TRIGGER", "PARTICLE_ATTRIB_GENFLAGS_TRIGGER",
    "PARTICLE_ATTRIB_ADDGENFLAGS_TRIGGER", "PARTICLE_ATTRIB_REMOVEGENFLAGS_TRIGGER",
    "PARTICLE_ATTRIB_LERPDELAY_TRIGGER", "PARTICLE_ATTRIB_EASEIN_TRIGGER", "PARTICLE_ATTRIB_WEIGHT_TRIGGER",
    "ENVIRONMENT_ELEMENTAL_TRIGGER", "LAST_TRIGGER"
};

/*
================
move_xz

Shows single animations and edits their events, one frame at each call. The first pad works as in a menu; ed_what_ind is the chosen line: 0 the
fighter (c_char, -1 for both), 1 the frame, 2 the animation, 3 the number of the event, 4 its kind, which can't be changed, 5 its frame, from 6 on
the parts of its value, whose number depends on the kind (Print_Debug_Info shows them). Start stops the animation and lets it go on, cross hides the
text, and L1 with the other buttons moves the fighter. The events change only in memory. While display_arena_f is set, only the camera moves; while
display_character_animations_f is set, only the lines 1 and 2 exist
================
*/
void move_xz()
{
    G_Object_Type *object_p;
    int nframes;
    int inc;
    int i;
    int padd0;
    int padd1;
    int event;
    int ev_frame;
    int ev_value;
    int ev_value2 = 0;
    int ev_value3 = 0;

    if (display_arena_f)
    {
        Update_Joysticks(9);

        padd0 = Read_Joystick(0, 9);
        Move_Camera(padd0);
        PrintString(-152, 88, 184, 0, "{/~ - Rotate Arena");
        PrintString(-152, 96, 184, 0, "Left/Right/Up/Down - Move Arena");
        return;
    }

    G_Objects[1].animation_info.animate_f = 2;

    if (G_Flags2.show_animations < 0)
    {
        if (G_Objects[1].animation_info.current_animation < absolute_anim_ranges_start[G_Objects[1].character_type]
                || G_Objects[1].animation_info.current_animation >= absolute_anim_ranges_end[G_Objects[1].character_type])
        {
            c_anim = G_Objects[1].animation_info.current_animation =
                    absolute_anim_ranges_start[G_Objects[1].character_type];
        }
        else
        {
            c_anim = G_Objects[1].animation_info.current_animation;
        }

        G_Objects[1].animation_info.frame = 0;
        c_frame = 0;

        single_step_f = 1;

        G_Flags2.show_animations = 1;
    }

    sub_exited_f = 0;

    if (menu_general_one(&ed_what_ind, &inc, &padd0) && display_character_animations_f == 0)
    {
        G_Flags2.show_animations = 0;

        if (sub_exited_f == 0)
        {
            Menu_Flag = 1;
        }

        while (joypad_data.pad[0].raw)
        {
            UpdatePadInfo();
        }
    }

    padd0 = joypad_data.pad[0].debounced;
    padd1 = joypad_data.pad[0].raw;

    if (padd0 & SCE_PADRdown)
    {
        hide_text_f = 1 - hide_text_f;
    }

    if (c_char < 0)
    {
        if (ed_what_ind < 0)
        {
            ed_what_ind = 0;
        }

        if (ed_what_ind > 1)
        {
            ed_what_ind = 1;
        }

        if (padd0 & SCE_PADstart)
        {
            single_step_f = 0;
        }

        if (!(padd0 & (SCE_PADstart | SCE_PADL1)))
        {
            switch (ed_what_ind)
            {
            case 0:
                c_char += inc;
                if (c_char < 0)
                {
                    c_char = 1;
                }
                else if (c_char > 1)
                {
                    c_char = 0;
                }

                break;
            case 1:
                single_step_f = 1;

                if (inc)
                {
                    Update_Animations();
                }

                if (hide_text_f == 0)
                {
                    PrintString(-152, 96, 84, 0, "Left/Right - Frame advance animations");
                }
                break;
            }
        }

        if (single_step_f == 0)
        {
            Update_Animations();
        }

        return;
    }

    object_p = &G_Objects[c_char + 1];
    nframes = Get_Number_Of_Frames(object_p->animation_info.current_animation);

    if (display_character_animations_f)
    {
        for (i = 0; i < 2; i++)
        {
            if (object_p != &G_Objects[i + 1])
            {
                G_Objects[i + 1].hidden_f = 1;
            }
            else
            {
                G_Objects[i + 1].hidden_f = 0;
            }
        }
    }

    object_p->state = STATE_STANDING;
    set_high_low_state(object_p);

    if (padd0 & SCE_PADstart)
    {
        single_step_f = 1 - single_step_f;
        c_frame = 0;
        object_p->animation_info.tween_f = 0;
    }

    event = event_pointers[c_anim][ed_event_ind].event;
    ev_frame = event_pointers[c_anim][ed_event_ind].frame;
    ev_value = event_pointers[c_anim][ed_event_ind].value;

    if (event == TWEEN_TRIGGER)
    {
        ev_value2 = (ev_value >> 16) & 0xFF;
        ev_value3 = ev_value >> 24;
        ev_value &= 0xFFFF;
        if (ev_value3 == 0)
        {
            ev_value3 = 1;
            event_pointers[c_anim][ed_event_ind].value |= 0x1000000;
        }
    }
    else if (event != COLLISION_RANGE_TRIGGER)
    {
        ev_value2 = (ev_value >> 8) & 0xFF;
        ev_value3 = ev_value >> 16;
        ev_value &= 0xFF;
    }

    if (!(padd1 & SCE_PADL1))
    {
        if (event == UNSET_TRIGGER && ed_what_ind > 4)
        {
            ed_what_ind = 4;
        }

        if (hide_text_f == 0 && display_character_animations_f)
        {
            PrintString(-152, 80, 184, 0, "L1 - Adjust character position");
        }

        switch (ed_what_ind)
        {
        case 0:    // the fighter
            c_char += inc;
            single_step_f = 1;
            c_char = WRAP(c_char, -1, 1);

            if (c_char == -1)
            {
                return;
            }

            object_p = &G_Objects[c_char + 1];
            c_anim = object_p->animation_info.current_animation;

            if (object_p->animation_info.tween_f)
            {
                c_frame = ev_value3 - object_p->animation_info.tween_steps_count;
            }
            else
            {
                c_frame = object_p->animation_info.frame;
            }

            if (hide_text_f == 0 && display_character_animations_f)
            {
                PrintString(-152, 96, 184, 0, "Left/Right - Adjust character number");
            }

            break;
        case 1:    // the frame
            single_step_f = 1;

            if (object_p->animation_info.tween_f)
            {
                object_p->animation_info.tween_steps_count -= inc;
                c_frame = ev_value3 - object_p->animation_info.tween_steps_count;

                object_p->animation_info.tween_current = c_frame * object_p->animation_info.tween_step;
            }
            else
            {
                c_frame += inc;
                if (c_frame < 0)
                {
                    c_frame = nframes - 1;
                }
            }

            step_frame += inc;
            if (c_frame >= nframes)
            {
                if (show_anim_movehips_f)
                {
                    set_to_hip_position(c_char);
                }

                c_frame = 0;

                start_show_animation_throw(object_p->object_number - 1, c_anim, 0, 0);
            }

            if (c_frame < 0)
            {
                c_frame = nframes - 1;
            }

            object_p->animation_info.frame = c_frame;
            if (hide_text_f == 0 && display_character_animations_f)
            {
                if (nframes > 1)
                {
                    PrintString(-152, 88, 184, 0, "Start - Reset frame number");
                    PrintString(-152, 96, 184, 0, "Left/Right - Adjust frame number");
                }
            }

            if (inc)
            {
                for (i = 0; i < 2; i++)
                {
                    Do_Hits(i);
                }
            }

            break;
        case 2:    // the animation
            c_anim = inc_animation(c_anim, inc);

            if (display_character_animations_f)
            {
                if (c_anim < absolute_anim_ranges_start[object_p->character_type])
                {
                    c_anim = absolute_anim_ranges_start[object_p->character_type];
                }

                if (c_anim >= absolute_anim_ranges_end[object_p->character_type])
                {
                    c_anim = absolute_anim_ranges_end[object_p->character_type] - 1;
                }
            }

            nframes = Get_Number_Of_Frames(c_anim);
            ev_frame = WRAP(ev_frame, 0, nframes - 1);

            if (hide_text_f == 0 && display_character_animations_f)
            {
                PrintString(-152, 96, 184, 0, "Left/Right - Adjust animation number");
                if (nframes > 1)
                {
                    if (single_step_f == 0)
                    {
                        PrintString(-152, 88, 184, 0, "Start - Halt Animation");
                    }
                    else
                    {
                        PrintString(-152, 88, 184, 0, "Start - Play Animation");
                    }
                }
            }

            break;
        case 3:    // the number of the event
            if (inc < 0 && ed_event_ind > 0)
            {
                ed_event_ind--;
            }

            if (inc > 0 && event)
            {
                ed_event_ind++;
            }
            break;
        case 4:    // its kind; nothing takes the new value
            if (inc > 100)
            {
                inc = 100;
            }

            if (inc < -100)
            {
                inc = -100;
            }

            break;
        case 5:    // its frame
            ev_frame += inc;
            event_pointers[c_anim][ed_event_ind].frame = ev_frame;
            break;
        case 6:    // the first part of its value, for most kinds the lowest eight bits
            if (event == TWEEN_TRIGGER)
            {
                ev_value = inc_animation(ev_value, inc);
            }
            else
            {
                ev_value += inc;
            }

            if (ev_value < 0)
            {
                ev_value = 0;
            }

            if (event == ZOOM_IN_TRIGGER)    // the steps
            {
                ev_value = (event_pointers[c_anim][ed_event_ind].value >> 14) & 0x3F;
                ev_value += inc;
                ev_value = WRAP(ev_value, 0, 63);
                event_pointers[c_anim][ed_event_ind].value &= ~(0x3F << 14);
                event_pointers[c_anim][ed_event_ind].value |= ev_value << 14;

                break;
            }

            if (event == ZOOM_OUT_TRIGGER)    // the steps
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value += inc;
                ev_value = WRAP(ev_value, 0, nframes - 1 - ev_frame);
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == UNINTERUPTABLE_TRIGGER || event == UNCOLLIDEABLE_TRIGGER || event == UNTHROWABLE_TRIGGER || event == UNLINK_TRIGGER)
            {
                if (ev_value)
                {
                    ev_value = 1;
                }
            }

            if (event == SEX_SOUND_TRIGGER)    // a man's sound
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = (ev_value & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 653);    // BUG: a number above 255 runs over into the next part
                ev_value &= ~0xFF;
                ev_value |= ev_value2;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == HIT_SOUND_TRIGGER || event == LOOPED_SOUND_TRIGGER)    // the sound
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = (ev_value & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 653);    // BUG: a number above 255 runs over into the next part
                ev_value &= ~0xFF;
                ev_value |= ev_value2;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == SOUND_TRIGGER)    // the sound, whose ninth bit is bit 24
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;

                ev_value2 = ((ev_value >> 16) & 0x100) + (ev_value & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 653);
                ev_value &= ~0x10000FF;

                if (ev_value2 > 255)
                {
                    ev_value2 &= 0xFF;
                    ev_value2 |= 0x1000000;
                }

                ev_value |= ev_value2;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == JOY_SHOCK_TRIGGER)    // the weak motor, on or off
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = (((ev_value >> 16) & 0xFF) + inc) & 1;
                ev_value &= ~0xFF0000;
                ev_value |= ev_value2 << 16;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == SHOCK_TRIGGER)    // the part of the body
            {
                ev_value = WRAP(ev_value, 0, 15);
            }

            if (event == GUARD_DAMAGE_TRIGGER)
            {
                break;
            }

            if (event == HIT_SPRITE_TRIGGER)
            {
                ev_value = WRAP(ev_value, 0, 15);
            }

            if (event != TWEEN_TRIGGER)
            {
                event_pointers[c_anim][ed_event_ind].value = (ev_value2 << 8) + ev_value + (ev_value3 << 16);
            }
            else
            {
                event_pointers[c_anim][ed_event_ind].value = (ev_value2 << 16) + ev_value + (ev_value3 << 24);
            }

            break;
        case 7:    // the second part
            if (event == SEX_SOUND_TRIGGER)    // a woman's sound
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = ((ev_value >> 8) & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 653);    // BUG: a number above 255 runs over into the next part
                ev_value &= ~0xFF00;
                ev_value |= ev_value2 << 8;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == HIT_SOUND_TRIGGER || event == SOUND_TRIGGER || event == LOOPED_SOUND_TRIGGER)    // the pitch
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = ((ev_value >> 8) & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 255);
                ev_value &= ~0xFF00;
                ev_value |= ev_value2 << 8;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            if (event == ZOOM_IN_TRIGGER)    // the distance
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value & 0xFF;
                ev_value += inc;
                ev_value = WRAP(ev_value, 0, 255);
                event_pointers[c_anim][ed_event_ind].value &= ~0xFF;
                event_pointers[c_anim][ed_event_ind].value |= ev_value;

                break;
            }

            if (event == JOY_SHOCK_TRIGGER)    // the strong motor
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = (((ev_value >> 8) & 0xFF) + inc) & 0xFF;
                ev_value &= ~0xFF00;
                ev_value |= ev_value2 << 8;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }

            // these have only one part
            if (event == COLLISION_RANGE_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == ZOOM_OUT_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == SKIP_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == HIT_OFF_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == UNINTERUPTABLE_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == UNCOLLIDEABLE_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == UNLINK_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == UNTHROWABLE_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == SHOCK_TRIGGER)
            {
                ed_what_ind--;
            }

            if (event == LINK_TO_TRIGGER)
            {
                // nothing under this test in the release
            }

            if (event == TWEEN_TRIGGER)    // the frame that it leads to
            {
                ev_value2 += inc;
                if (ev_value2 < 0)
                {
                    ev_value2 = 0;
                }

                event_pointers[c_anim][ed_event_ind].value = (ev_value2 << 16) + ev_value + (ev_value3 << 24);
            }
            else
            {
                ev_value2 += inc;

                if (ev_value2 < 0)
                {
                    ev_value2 = 0;
                }

                event_pointers[c_anim][ed_event_ind].value = (ev_value2 << 8) + ev_value + (ev_value3 << 16);
            }
            break;
        case 8:    // the third part. A kind without one leads back to line 0; the same below
            if (event == TWEEN_TRIGGER)    // the steps
            {
                ev_value3 += inc;
                if (ev_value3 < 0)
                {
                    ev_value3 = 0;
                }

                event_pointers[c_anim][ed_event_ind].value = (ev_value2 << 16) + ev_value + (ev_value3 << 24);
            }
            else if (event == LINK_TO_TRIGGER)
            {
                // nothing under this test in the release
            }
            else if (event == ZOOM_IN_TRIGGER)    // the height
            {
                ev_value = (event_pointers[c_anim][ed_event_ind].value >> 8) & 0x3F;
                ev_value += inc;
                ev_value = WRAP(ev_value, 0, 63);
                event_pointers[c_anim][ed_event_ind].value &= ~(0x3F << 8);
                event_pointers[c_anim][ed_event_ind].value |= ev_value << 8;

                break;
            }
            else if (event == SEX_SOUND_TRIGGER)    // the pitch
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = ((ev_value >> 16) & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 255);
                ev_value &= ~0xFF0000;
                ev_value |= ev_value2 << 16;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }
            else if (event == HIT_SOUND_TRIGGER || event == SOUND_TRIGGER || event == LOOPED_SOUND_TRIGGER)    // the volume
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = ((ev_value >> 16) & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 127);
                ev_value &= ~0xFF0000;
                ev_value |= ev_value2 << 16;
                event_pointers[c_anim][ed_event_ind].value = ev_value;
            }
            else if (event == JOY_SHOCK_TRIGGER)    // the time
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = ((ev_value & 0xFF) + inc) & 0xF;
                ev_value &= ~0xFF;
                ev_value |= ev_value2;
                event_pointers[c_anim][ed_event_ind].value = ev_value;

                break;
            }
            else
            {
                ed_what_ind = 0;
            }
            break;
        case 9:    // the fourth part
            if (event == SEX_SOUND_TRIGGER)    // the volume
            {
                ev_value = event_pointers[c_anim][ed_event_ind].value;
                ev_value2 = ((ev_value >> 24) & 0xFF) + inc;
                ev_value2 = WRAP(ev_value2, 0, 127);
                ev_value &= 0xFFFFFF;
                ev_value |= ev_value2 << 24;
                event_pointers[c_anim][ed_event_ind].value = ev_value;
            }
            else if (event == HIT_SOUND_TRIGGER || event == SOUND_TRIGGER || event == LOOPED_SOUND_TRIGGER || event == JOY_SHOCK_TRIGGER)
            {
                ed_what_ind--;
            }
            else if (event == ZOOM_IN_TRIGGER)    // the part of the body
            {
                ev_value = (event_pointers[c_anim][ed_event_ind].value >> 20) & 0xF;
                ev_value += inc;
                ev_value = WRAP(ev_value, 0, 15);
                event_pointers[c_anim][ed_event_ind].value &= ~(0xF << 20);
                event_pointers[c_anim][ed_event_ind].value |= ev_value << 20;

                break;
            }
            else if (event == TWEEN_TRIGGER)    // turned over to the other side
            {
                if (inc)
                {
                    Anim_tween_flip = 1 - Anim_tween_flip;
                }
            }
            else
            {
                ed_what_ind = 0;
            }
            break;
        case 10:    // the fifth part
            if (event == SEX_SOUND_TRIGGER)
            {
                ed_what_ind--;
            }
            else if (event == ZOOM_IN_TRIGGER)    // the height above it
            {
                ev_value = (event_pointers[c_anim][ed_event_ind].value >> 24) & 0x1F;
                ev_value += inc;
                ev_value = WRAP(ev_value, 0, 31);
                event_pointers[c_anim][ed_event_ind].value &= ~(0x1F << 24);
                event_pointers[c_anim][ed_event_ind].value |= ev_value << 24;
                break;
            }
            else if (event == TWEEN_TRIGGER)    // the foot, or another part, that stays where it is; -1 none
            {
                if (inc)
                {
                    Anim_tween_lock += inc;
                }

                Anim_tween_lock = WRAP(Anim_tween_lock, -1, 14);
            }
            else
            {
                ed_what_ind = 0;
            }
            break;
        case 11:
            if (event == ZOOM_IN_TRIGGER)
            {
                ed_what_ind--;
                break;
            }
            else
            {
                ed_what_ind = 0;
            }
            break;
        default:
            ed_what_ind = 0;
            break;
        }

        if (display_character_animations_f)
        {
            if (ed_what_ind <= 0)
            {
                ed_what_ind = 2;
            }

            if (ed_what_ind > 2)
            {
                ed_what_ind = 1;
            }
        }
    }
    else
    {
        if (object_p->combo_anim_f >= 0)
        {
            // nothing under this test in the release
        }

        if (hide_text_f == 0)
        {
            PrintString(40, 350, 184, 0, "( & - Rotate character");
            PrintString(40, 360, 184, 0, "Left/Right/Up/Down - Move character");
        }
    }

    if (object_p->combo_anim_f < 0)
    {
        if (c_anim < 0)
        {
            c_anim = 0;
        }

        if (c_anim != object_p->animation_info.current_animation)
        {
            object_p->animation_info.current_animation = c_anim;
            object_p->animation_info.frame = 0;
        }
    }

    if (event == TWEEN_TRIGGER)
    {
        // plays the event: step_frame counts from the start of the first animation over the tween into the second one, and then begins again
        if (ev_frame == 0)
        {
            ev_frame++;
        }

        if (single_step_f == 0)
        {
            step_frame++;
        }

        if (step_frame < 0)
        {
            step_frame = 0;
        }

        if (step_frame <= ev_frame)
        {
            object_p->animation_info.frame = step_frame;
        }
        else if (step_frame == ev_frame + 1)
        {
            if (ev_value3 == 0)
            {
                ev_value3++;
            }

            object_p->animation_info.tween_start_f = 1;
            object_p->animation_info.tween_to_flip = Anim_tween_flip;
            object_p->animation_info.tween_f = 1;
            object_p->animation_info.tween_steps_count = ev_value3;
            object_p->animation_info.tween_current = 0;

            object_p->animation_info.tween_step = 0x10000 / object_p->animation_info.tween_steps_count;
            object_p->animation_info.tween_to_frame = ev_value2;
            object_p->animation_info.tween_to_animation = ev_value;

            set_foot_lock(object_p, Anim_tween_lock);
        }

        if (step_frame > ev_frame && ev_frame + ev_value3 > step_frame)
        {
            if (step_frame != ev_frame)
            {
                object_p->animation_info.tween_current += object_p->animation_info.tween_step;
                object_p->animation_info.tween_steps_count--;
            }

            c_frame = ev_value3 - object_p->animation_info.tween_steps_count;
            set_foot_lock(object_p, Anim_tween_lock);
        }

        if (ev_frame + ev_value3 <= step_frame)
        {
            if (step_frame == ev_frame + ev_value3 && object_p->animation_info.tween_to_flip)
            {
                object_p->flipped_f = 1 - object_p->flipped_f;
            }

            object_p->animation_info.tween_f = 0;
            object_p->animation_info.current_animation = ev_value;

            object_p->animation_info.frame = ev_value2 + step_frame - ev_frame - ev_value3;

            if (object_p->animation_info.frame >= Get_Number_Of_Frames(object_p->animation_info.current_animation))
            {
                step_frame = 0;
                object_p->hit_sound_count = 0;
                object_p->tween_lock_part = -1;
                object_p->animation_info.current_animation = c_anim;
                object_p->animation_info.frame = 0;
            }
        }
    }
    else if (single_step_f == 0)
    {
        c_frame++;
        if (c_frame >= nframes)
        {
            object_p->hit_sound_count = 0;
            if (show_anim_movehips_f)
            {
                set_to_hip_position(c_char);
            }

            if (show_anim_once_f)
            {
                single_step_f = 1;
                c_frame--;
            }
            else
            {
                c_frame = 0;

                start_show_animation_throw(object_p->object_number - 1, c_anim, 0, 0);
            }
        }

        object_p->animation_info.frame = c_frame;
        update_show_animation_throw(object_p->object_number - 1);
    }

    move_character(padd1, object_p);

    if (event != LINK_TO_TRIGGER || ed_what_ind < 7)
    {
        Move_Camera(padd1);

        Old_Move_Camera(joypad_data.pad[1].raw);
    }

    if (G_Flags2.show_animations >= 0)
    {
        Do_Triggers(c_char);
        Do_Anim_Triggers(c_char);
    }

    if (object_p->animation_info.tween_f)
    {
        c_frame = ev_value3 - object_p->animation_info.tween_steps_count;
    }
    else
    {
        c_frame = G_Objects[c_char + 1].animation_info.frame;
    }
}

/*
================
inc_animation

The number of the animation inc steps away from c_anim, without those that no file has and without those of the effects. Some steps are special:
1000 (R1 and R2) goes to the first animation of the next owner, -1000 to that of the one before, in the order shared animations (26), objects 1 to
4; 100 and -100 go on until one of the first three letters of the name changes
================
*/
int inc_animation(int c_anim, int inc)
{
    char *p1;
    char *p2;
    int ch = 0;       // 0 the shared animations, 1 to 4 the object
    int flag;         // this one doesn't count

    if (inc == 1000)
    {
        if (anim_p_info[c_anim]->owner == 26)
        {
            ch = 1;
        }
        else if (anim_p_info[c_anim]->owner == G_Objects[1].character_type)
        {
            ch = 2;
        }
        else if (anim_p_info[c_anim]->owner == G_Objects[2].character_type)
        {
            ch = 3;
        }

        if (ch == 0 || G_Objects[ch].character_type == -1)
        {
            c_anim = absolute_anim_ranges_start[26];
        }
        else
        {
            c_anim = absolute_anim_ranges_start[G_Objects[ch].character_type];
        }
    }
    else if (inc == -1000)
    {
        if (anim_p_info[c_anim]->owner == 26)
        {
            ch = 4;
        }

        if (anim_p_info[c_anim]->owner == G_Objects[1].character_type)
        {
            ch = 0;
        }
        else if (anim_p_info[c_anim]->owner == G_Objects[2].character_type)
        {
            ch = 1;
        }

        while (ch > 0 && G_Objects[ch].character_type == -1)
        {
            ch--;
        }

        if (ch == 0)
        {
            c_anim = absolute_anim_ranges_start[26];
        }
        else
        {
            c_anim = absolute_anim_ranges_start[G_Objects[ch].character_type];
        }
    }
    else if (inc == 100)
    {
        p1 = Get_Animation_Name(c_anim);

        for (;;)
        {
            c_anim++;

            p2 = Get_Animation_Name(c_anim);

            if (p1[0] != p2[0] || p1[1] != p2[1] || p1[2] != p2[2])
            {
                break;
            }
        }
    }
    else if (inc == -100)
    {
        p1 = Get_Animation_Name(c_anim);

        for (;;)
        {
            c_anim--;

            p2 = Get_Animation_Name(c_anim);

            if (p1[0] != p2[0] || p1[1] != p2[1] || p1[2] != p2[2])
            {
                break;
            }
        }
    }
    else
    {
        c_anim += inc;
    }

    if (c_anim < 0)
    {
        c_anim = GAME_ANIMS_END - 1;
    }

    do
    {
        flag = 0;

        for (ch = 0; ch < 36; ch++)
        {
            if (c_anim >= absolute_fx_anim_start[ch] && c_anim < absolute_anim_ranges_end[ch])
            {
                flag = 1;
            }
        }

        if (!anim_p_info[c_anim])
        {
            flag = 1;
        }

        if (flag)
        {
            if (inc > 0)
            {
                c_anim++;
            }
            else if (inc < 0)
            {
                c_anim--;
            }

            if (c_anim < 0)
            {
                c_anim = GAME_ANIMS_END - 1;
            }

            if (c_anim >= GAME_ANIMS_END)
            {
                c_anim = 0;
            }
        }
    }
    while (flag);

    return c_anim;
}

/*
================
move_character

Moves a fighter by hand: with L1 held, the directions move it as the camera sees them, and circle and square turn it. padd0: the buttons
================
*/
void move_character(int padd0, G_Object_Type *object_p)
{
    int vx;
    int vz;
    int tt;    // nothing reads it
    int x;
    int z;

    vx = vz = 0;

    if (padd0 & SCE_PADL1)
    {
        if ((padd0 & SCE_PADLup) > 0)
        {
            vz = 80;
        }

        if ((padd0 & SCE_PADLdown) > 0)
        {
            vz = -80;
        }

        if ((padd0 & SCE_PADLright) > 0)
        {
            vx = 60;
        }

        if ((padd0 & SCE_PADLleft) > 0)
        {
            vx = -60;
        }

        if (padd0 & SCE_PADRright)
        {
            object_p->yr += 50.0f;
        }
        else if (padd0 & SCE_PADRleft)
        {
            object_p->yr -= 50.0f;
        }
    }

    tt = (int) ((object_p->z + vz) * (object_p->z + vz) + (object_p->x + vx) * (object_p->x + vx));

    x = vx;
    z = vz;

    vx = (rcos(G_Camera.yr) * x + rsin(G_Camera.yr) * z) >> 12;
    vz = (rcos(G_Camera.yr) * z - rsin(G_Camera.yr) * x) >> 12;

    object_p->x += vx;
    object_p->z += vz;
}

/*
================
Print_Debug_Info

Draws the text over the game: show_current_moves when show_debug is on, or, while single animations are shown, the lines that move_xz changes: the
fighter, the frame, the animation, and from line 3 on the chosen event with the parts of its value. Every kind of event packs its value in its own
way. hide_text_f switches all of it off
================
*/
void Print_Debug_Info()
{
    int event;
    int ev_frame;
    int ev_value;
    int ev_value2;
    int ev_value3;
    int sound_value;
    int y;
    int index;
    int line;    // never read
    char temptxt[64];

    if (display_arena_f)
    {
        return;
    }

    if (hide_text_f)
    {
        show_events_menu_f = 0;
        return;
    }

    if (G_Flags2.show_debug && G_Flags2.show_animations == 0)
    {
        show_current_moves();
    }

    if (G_Flags2.show_animations)
    {
        int y2;    // nothing reads it

        index = ed_what_ind;

        event = event_pointers[c_anim][ed_event_ind].event;
        ev_frame = event_pointers[c_anim][ed_event_ind].frame;
        ev_value = event_pointers[c_anim][ed_event_ind].value;

        if (event == TWEEN_TRIGGER)
        {
            ev_value2 = (ev_value >> 16) & 0xFF;
            ev_value3 = ev_value >> 24;
        }
        else
        {
            ev_value2 = (ev_value >> 8) & 0xFF;
            ev_value3 = ev_value >> 16;
            G_Objects[c_char + 1].flipped_f = 0;
            G_Objects[c_char + 1].chain_flip_f = 0;
            G_Objects[c_char + 1].chain_toflip_f = 0;
        }

        y = 60;
        line = 0;

        if (c_char < 0)
        {
            MENU_LINE((stringBuffer, "Char: %s", "All"));
            MENU_LINE((stringBuffer, "Frame %s", "Step"));
        }
        else
        {
            MENU_LINE((stringBuffer, "Char: %s ", character_text[G_Objects[c_char + 1].character_type]));

            if (event == TWEEN_TRIGGER)
            {
                if (G_Objects[c_char + 1].animation_info.tween_f)
                {
                    MENU_LINE((stringBuffer, "Tween: %d of %d", c_frame, ev_value3));
                }
                else
                {
                    if (ev_frame + ev_value3 <= step_frame)
                    {
                        MENU_LINE((stringBuffer, "Frame: %d of %d", ev_value2 + step_frame - ev_frame - ev_value3,
                                    Get_Number_Of_Frames(ev_value & 0xFFFF)));
                    }
                    else
                    {
                        MENU_LINE((stringBuffer, "Frame: %d of %d", c_frame, Get_Number_Of_Frames(c_anim)));
                    }
                }
            }
            else
            {
                MENU_LINE((stringBuffer, "Frame: %d of %d", c_frame, Get_Number_Of_Frames(c_anim)));
            }

            if (G_Objects[c_char + 1].cont_anim_f >= 0)
            {
                strcpy(temptxt, id_list[GetAnimCharacter(c_anim)]);
                strcat(temptxt, "_");
                strcat(temptxt, Get_Animation_Name(c_anim));
                strcat(temptxt, "_anim");
                MENU_LINE((stringBuffer, "Cont: %s", temptxt));
            }
            else if (G_Objects[c_char + 1].combo_anim_f >= 0)
            {
                MENU_LINE((stringBuffer, "Combo: %d", G_Objects[c_char + 1].combo_anim_f));
            }
            else
            {
                if (display_character_animations_f == 0)
                {
                    strcpy(temptxt, id_list[GetAnimCharacter(c_anim)]);
                    strcat(temptxt, "_");
                    strcat(temptxt, Get_Animation_Name(c_anim));
                    strcat(temptxt, "_anim");
                }
                else
                {
                    strcpy(temptxt, Get_Animation_Name(c_anim));
                }

                MENU_LINE((stringBuffer, "Anim: %s", temptxt));
            }

            y2 = y;

            if (index > 2)
            {
                show_events_menu_f = 1;
            }

            if (show_events_menu_f)
            {
                MENU_LINE((stringBuffer, " Event %d", ed_event_ind + 1));
                MENU_LINE((stringBuffer, "  %s", event_strings[event]));

                if (event)
                {
                    if (ev_frame == -1)
                    {
                        MENU_LINE((stringBuffer, "  Frame %s", "???"));
                    }
                    else
                    {
                        MENU_LINE((stringBuffer, "  Frame %d", ev_frame));
                    }
                }

                switch (event)
                {
                case UNSET_TRIGGER:
                    break;
                case UNLINK_TRIGGER:
                    break;
                case UNCOLLIDEABLE_TRIGGER:
                case UNINTERUPTABLE_TRIGGER:
                case UNTHROWABLE_TRIGGER:
                    MENU_LINE((stringBuffer, "  %s", ev_value ? "ON" : "OFF"));
                    break;
                case COLLISION_RANGE_TRIGGER:
                    MENU_LINE((stringBuffer, "  Range %d", ev_value));
                    break;
                case HIT_OFF_TRIGGER:
                    MENU_LINE((stringBuffer, "  Part: %s", body_strings[ev_value & 0xFF]));
                    break;
                case HIT_ON_TRIGGER:
                    MENU_LINE((stringBuffer, "  Part: %s", body_strings[ev_value & 0xFF]));
                    if (ev_value >> 8 != 0)
                    {
                        MENU_LINE((stringBuffer, "  Reaction: %s", Get_Animation_Name(ev_value >> 8)));
                    }
                    else
                    {
                        MENU_LINE((stringBuffer, "  Reaction: general"));
                    }
                    break;
                case HIT_RANGE_TRIGGER:
                case HIT_RANGE_Y_TRIGGER:
                case HIT_RANGE_Z_TRIGGER:
                    MENU_LINE((stringBuffer, "  Range: %d", ev_value));
                    break;
                case HIT_SOUND_TRIGGER:
                    MENU_LINE((stringBuffer, "  %s", sound_names[ev_value & 0xFF]));
                    MENU_LINE((stringBuffer, "  pitch: %d", (ev_value >> 8) & 0xFF));
                    MENU_LINE((stringBuffer, "  volume: %d", ev_value >> 16));
                    break;
                case SKIP_TRIGGER:
                    MENU_LINE((stringBuffer, "  how many %d", ev_value & 0xFF));
                    break;
                case SEX_SOUND_TRIGGER:
                    MENU_LINE((stringBuffer, "  %s (Male)", sound_names[ev_value & 0xFF]));
                    MENU_LINE((stringBuffer, "  %s (Female)", sound_names[(ev_value >> 8) & 0xFF]));
                    MENU_LINE((stringBuffer, "  pitch: %d", (ev_value >> 16) & 0xFF));
                    MENU_LINE((stringBuffer, "  volume: %d", (ev_value >> 24) & 0xFF));
                    break;
                case SOUND_TRIGGER:
                    sound_value = ((ev_value >> 16) & 0x100) + (ev_value & 0xFF);
                    MENU_LINE((stringBuffer, "  %s", sound_names[sound_value]));
                    MENU_LINE((stringBuffer, "  pitch: %d", (ev_value >> 8) & 0xFF));
                    MENU_LINE((stringBuffer, "  volume: %d", (ev_value >> 16) & 0xFF));
                    break;
                case LOOPED_SOUND_TRIGGER:
                    MENU_LINE((stringBuffer, "  %s", sound_names[ev_value & 0xFF]));
                    MENU_LINE((stringBuffer, "  pitch: %d", (ev_value >> 8) & 0xFF));
                    MENU_LINE((stringBuffer, "  volume: %d", ev_value >> 16));
                    break;
                case JUMP_TRIGGER:
                    MENU_LINE((stringBuffer, "  speed: %d", ev_value & 0xFF));
                    MENU_LINE((stringBuffer, "  gravity: %d", ev_value >> 8));
                    break;
                case LINK_TO_TRIGGER:
                    MENU_LINE((stringBuffer, "  Nolonger available %d", ev_value));
                    break;
                case TWEEN_TRIGGER:
                    strcpy(temptxt, id_list[GetAnimCharacter(ev_value & 0xFFFF)]);
                    strcat(temptxt, "_");
                    strcat(temptxt, Get_Animation_Name(ev_value & 0xFFFF));
                    strcat(temptxt, "_anim");
                    MENU_LINE((stringBuffer, "  %s", temptxt));
                    MENU_LINE((stringBuffer, "  Frame: %d", ev_value2));
                    MENU_LINE((stringBuffer, "  Steps: %d", ev_value3));
                    MENU_LINE((stringBuffer, "  Flip:  %s", Anim_tween_flip ? "Yes" : "No"));
                    if (Anim_tween_lock == -1)
                    {
                        MENU_LINE((stringBuffer, "  Lock:  %s", "None"));
                    }
                    else
                    {
                        MENU_LINE((stringBuffer, "  Lock:  %s", body_strings[Anim_tween_lock]));
                    }
                    break;
                case SHAKE_TRIGGER:
                    MENU_LINE((stringBuffer, "  Amount: %d", ev_value & 0xFF));
                    break;
                case HIT_SHAKE_TRIGGER:
                    MENU_LINE((stringBuffer, "  Amount: %d", ev_value & 0xFF));
                    break;
                case BLOCK_SHAKE_TRIGGER:
                    MENU_LINE((stringBuffer, "  Amount: %d", ev_value & 0xFF));
                    break;
                case SHOCK_TRIGGER:
                    MENU_LINE((stringBuffer, "  Part: %s", body_strings[ev_value & 0xFF]));
                    break;
                case HIT_SPRITE_TRIGGER:
                case ZOOM_IN_TRIGGER:
                    ev_value2 = (ev_value >> 14) & 0x3F;
                    sprintf(temptxt, "%d", ev_value2);
                    MENU_LINE((stringBuffer, "  Steps: %s", temptxt));
                    ev_value2 = ev_value & 0xFF;
                    sprintf(temptxt, "%d (%d)", ev_value2, ev_value2 << 5);
                    MENU_LINE((stringBuffer, "  Dist: %s", temptxt));
                    ev_value2 = (ev_value >> 8) & 0x3F;
                    sprintf(temptxt, "%d (%d)", ev_value2, ev_value2 << 5);
                    MENU_LINE((stringBuffer, "  Height: %s", temptxt));
                    ev_value2 = (ev_value >> 20) & 0xF;
                    MENU_LINE((stringBuffer, "  Body Part: %s", body_strings[ev_value2]));
                    ev_value2 = (ev_value >> 24) & 0x1F;
                    sprintf(temptxt, "%d (%d)", ev_value2, ev_value2 << 5);
                    MENU_LINE((stringBuffer, "  Y Adjust: %s", temptxt));
                    break;
                case ZOOM_OUT_TRIGGER:
                    MENU_LINE((stringBuffer, "  Steps: %d", ev_value));
                    break;
                case JOY_SHOCK_TRIGGER:
                    MENU_LINE((stringBuffer, "  Lo Power:  %s", (ev_value >> 16) & 0xFF ? "On" : "Off"));
                    MENU_LINE((stringBuffer, "  Hi Power: %d", (ev_value >> 8) & 0xFF));
                    MENU_LINE((stringBuffer, "  Time: %d", ev_value & 0xFF));
                    break;
                }
            }
        }
    }
    else
    {
        // nothing under this test in the release
    }
}

/*
================
update_show_animation_throw

While a throw is shown: puts the other fighter, if there is one near, into the thrown one's animation at the same frame, at the place that fits.
object: 0 or 1, the fighter whose animation is shown
================
*/
void update_show_animation_throw(int object)
{
    G_Object_Type *object_p = &G_Objects[object + 1];
    G_Object_Type *opp_p;
    int nearest_player;
    int anim = object_p->animation_info.current_animation;
    float nearest_dist;
    int ox;
    int oy;    // nothing reads it
    int oz;

    if (anim != -1)
    {
        if (anim_p_info[anim]->throw_rec_anim)
        {
            {
                int fx;
                int fz;

                fx = rcos(fmodf(object_p->yr + 1024.0f, 4096.0f)) >> 4;
                fz = -rsin(fmodf(object_p->yr + 1024.0f, 4096.0f)) >> 4;

                Find_Nearest_Player(object, fx, fz, &nearest_player, &nearest_dist);
            }

            if (nearest_player != -1)
            {
                opp_p = &G_Objects[nearest_player + 1];
                object_p->current_move = THROW_MOVE;
                opp_p->current_move = RECOIL_MOVE;
                opp_p->animation_info.current_animation = anim_p_info[anim]->throw_rec_anim;

                if (object_p->animation_info.frame < Get_Number_Of_Frames(opp_p->animation_info.current_animation))
                {
                    opp_p->hidden_f = 0;
                    opp_p->x = object_p->x;
                    opp_p->y = object_p->y;
                    opp_p->z = object_p->z;
                    opp_p->yr = object_p->yr;
                    opp_p->animation_info.frame = object_p->animation_info.frame;

                    tgtGet_Frame_Offsets((tgt_Object_Type *) opp_p, object_p->animation_info.current_animation,
                            object_p->animation_info.frame, &ox, &oy, &oz);
                    ox = (rcos(opp_p->yr + 1024.0f) * oz) >> 12;
                    oz = (-rsin(opp_p->yr + 1024.0f) * oz) >> 12;
                    tgtlib_set_to_hip((tgt_Object_Type *) opp_p, -ox, -oz);

                    object_p->uncollideable_f = 1;
                    opp_p->uncollideable_f = 1;

                    AdjustYOffsets(opp_p);
                }
            }
        }
    }
}

/*
================
start_show_animation_throw

Starts an animation for the viewer, tweened over so many steps when tween isn't 0. When it is a throw and another fighter is near, only that fighter
gets an animation, the thrown one's
================
*/
void start_show_animation_throw(int i, int anim, int frame, int tween)
{
    G_Object_Type *object_p = &G_Objects[i + 1];
    int nearest_player;
    float nearest_dist;

    if (anim != -1)
    {
        object_p->current_move = ATTACK_MOVE;

        if (anim_p_info[anim]->throw_rec_anim)
        {
            {
                int fx;
                int fz;

                fx = rcos(fmodf(object_p->yr + 1024.0f, 4096.0f)) >> 4;
                fz = -rsin(fmodf(object_p->yr + 1024.0f, 4096.0f)) >> 4;

                Find_Nearest_Player(i, fx, fz, &nearest_player, &nearest_dist);
            }

            if (nearest_player != -1)
            {
                start_animation(nearest_player, anim_p_info[anim]->throw_rec_anim);
                object_p->tween_to_throw_reaction = 0;
                object_p->uncollideable_f = 1;
                G_Objects[nearest_player + 1].uncollideable_f = 1;

                return;
            }
        }

        if (tween == 0)
        {
            start_animation_at_frame(i, anim, frame);
        }
        else
        {
            start_tween_animation(i, anim, frame, tween);
        }
    }
}

/*
================
menu_general_one

The same as menu_general for a caller that has read the pads already: it doesn't call UpdatePadInfo at first. With L1 held nothing but *paddp
changes, and L2 has no meaning
================
*/
int menu_general_one(int *index_p, int *inc_p, int *paddp)
{
    int padd2;
    int padd;

    *inc_p = 0;

    padd = joypad_data.pad[0].repeat;

    *paddp = padd;

    padd2 = joypad_data.pad[0].raw;

    if (padd2 & SCE_PADL1)
    {
        *inc_p = 0;
        *paddp |= SCE_PADL1;
        return 0;
    }

    if (padd == SCE_PADLup)
    {
        (*index_p)--;
    }
    else if (padd == SCE_PADLdown)
    {
        (*index_p)++;
    }
    else if (padd == SCE_PADRup)
    {
        while (joypad_data.pad[0].raw)
        {
            UpdatePadInfo();
        }

        return 1;
    }
    else if (padd == SCE_PADRleft)
    {
        while (joypad_data.pad[0].raw)
        {
            UpdatePadInfo();
        }

        sub_exited_f = 1;
        return 1;
    }
    else
    {
        if (padd & SCE_PADLright)
        {
            *inc_p = 1;
        }
        else if (padd & SCE_PADLleft)
        {
            *inc_p = -1;
        }
    }

    if (padd2 & SCE_PADR1)
    {
        *inc_p *= 10;
    }

    if (padd2 & SCE_PADR2)
    {
        *inc_p *= 100;
    }

    return 0;
}

/*
================
menu_general_two

menu_general_one with the second pad
================
*/
int menu_general_two(int *index_p, int *inc_p, int *paddp)
{
    int bounced;
    int debounced;

    *inc_p = 0;

    debounced = joypad_data.pad[1].repeat;

    *paddp = debounced;

    bounced = joypad_data.pad[1].raw;

    if (bounced & SCE_PADL1)
    {
        *inc_p = 0;
        *paddp |= SCE_PADL1;
        return 0;
    }

    if (debounced == SCE_PADLup)
    {
        (*index_p)--;
    }
    else if (debounced == SCE_PADLdown)
    {
        (*index_p)++;
    }
    else if (debounced == SCE_PADRup)
    {
        while (joypad_data.pad[1].raw)
        {
            UpdatePadInfo();
        }

        return 1;
    }
    else if (debounced == SCE_PADRleft)
    {
        while (joypad_data.pad[1].raw)
        {
            UpdatePadInfo();
        }

        sub_exited_f = 1;
        return 1;
    }
    else if (debounced & SCE_PADLright)
    {
        *inc_p = 1;
    }
    else if (debounced & SCE_PADLleft)
    {
        *inc_p = -1;
    }

    if (bounced & SCE_PADR1)
    {
        *inc_p *= 10;
    }

    if (bounced & SCE_PADR2)
    {
        *inc_p *= 100;
    }

    return 0;
}

char move_chrs[62][3] = {
    "I ",
    "W ",
    "R ",
    "D ",
    "J ",
    "C ",
    "A ",
    "G ",
    "T ",
    "F ",
    "LA",
    "L ",
    "R ",
    "R1",
    "R2",
    "R3",
    "R4",
    "R5",
    "R6",
    "R7",
    "R8",
    "R9",
    "RA",
    "RC",
    "RC",
    "RC",
    "RC",
    "RC",
    "RC",
    "B ",
    "BP",
    "BP",
    "B ",
    "B ",
    "B ",
    "B ",
    "B ",
    "BJ",
    "D ",
    "C ",
    "K ",
    "TA",
    "JS",
    "TM",
    "CL",
    "CH",
    "BL",
    "SS",
    "K ",
    "SW",
    "D ",
    "L ",
    "JS",
    "JF",
    "L ",
    "JB",
    "JB",
    "JB",
    "IN",
    "F ",
    "F ",
    "F "
};

/*
================
show_current_moves

The debug text for both fighters, one beside the other: buttons, move, frame and animation; what the animation is tweening to; and a letter for each
flag that is set, i uninterruptable, t unthrowable, c uncollideable, e the end of a combo, b and n a stored animation. The number of the frame
stands below
================
*/
void show_current_moves()
{
    int i;
    int move;
    int anim;
    int y_base;
    char buff[20];

    for (i = 0; i < 2; i++)
    {
        y_base = 70;

        move = G_Objects[i + 1].current_move;
        anim = G_Objects[i + 1].animation_info.current_animation;

        sprintf(buff, "%d", G_Objects[i + 1].current_buttons_level);
        PrintString(i * 300 + 40, y_base, 128, 1, buff);

        PrintString(i * 300 + 60, y_base, 128, 1, move_chrs[move]);

        sprintf(buff, "%d", G_Objects[i + 1].animation_info.frame);
        PrintString(i * 300 + 100, y_base, 128, 1, buff);

        PrintString(i * 300 + 140, y_base, 128, 1, Get_Animation_Name(anim));

        y_base += 20;

        if (G_Objects[i + 1].animation_info.tween_f)
        {
            PrintString(i * 300 + 40, y_base, 128, 1, "t");
        }

        if (G_Objects[i + 1].tween_to_throw_reaction)
        {
            PrintString(i * 300 + 60, y_base, 128, 1, "tr");
        }

        if (G_Objects[i + 1].animation_info.tween_to_move)
        {
            PrintString(i * 300 + 60, y_base, 128, 1, "tm");
        }

        anim = G_Objects[i + 1].animation_info.tween_to_animation;
        if (anim && G_Objects[i + 1].animation_info.tween_f)
        {
            PrintString(i * 300 + 140, y_base, 128, 1, Get_Animation_Name(anim));
        }

        anim = G_Objects[i + 1].tween_to_throw_reaction;
        if (anim)
        {
            PrintString(i * 300 + 140, y_base, 128, 1, Get_Animation_Name(anim));
        }

        y_base += 20;

        if (G_Objects[i + 1].uninteruptable_f)
        {
            PrintString(i * 300 + 40, y_base, 128, 1, "i");
        }

        if (G_Objects[i + 1].unthrowable_f)
        {
            PrintString(i * 300 + 60, y_base, 128, 1, "t");
        }

        if (G_Objects[i + 1].uncollideable_f)
        {
            PrintString(i * 300 + 80, y_base, 128, 1, "c");
        }

        if (G_Objects[i + 1].ending_combo_f)
        {
            PrintString(i * 300 + 100, y_base, 128, 1, "e");
        }

        if (G_Objects[i + 1].stored_animation_count)
        {
            PrintString(i * 300 + 120, y_base, 128, 1, "b");
        }

        if (G_Objects[i + 1].stored_animation)
        {
            PrintString(i * 300 + 140, y_base, 128, 1, "n");
        }

        if (G_Objects[i + 1].blocking_count)
        {
            PrintString(i * 300 + 160, y_base, 128, 1, "blk");
        }
    }

    sprintf(buff, "%d", loop);
    PrintString(40, -55, 128, 0, buff);
}

/*
================
disp_ch_anims

The animation viewer for display_character_animations_f: only the first fighter, in the middle, with one of its own animations over and over. Left
and right choose it. The camera moves with the sticks (Move_Camera); up and down, of which the text speaks, do nothing
================
*/
void disp_ch_anims()
{
    static int padd;
    int type;
    static int anim;
    static int old_ch_type;

    G_Flags2.show_animations = 1;
    Update_Joysticks(8);
    padd = Read_Joystick(0, 8);

    if (padd & (SCE_PADLright | SCE_PADLleft))
    {
        do
        {
            Update_Joysticks(8);
        }
        while (padd == Read_Joystick(0, 8));
    }

    type = G_Objects[1].character_type;
    if (type != old_ch_type)
    {
        anim = absolute_anim_ranges_start[type];
        old_ch_type = type;
    }

    G_Objects[2].hidden_f = 1;
    G_Objects[1].x = 0.0f;
    G_Objects[1].y = 0.0f;
    G_Objects[1].z = 0.0f;
    G_Objects[1].yr = -1024.0f;

    if (padd & SCE_PADLright)
    {
        anim++;
    }

    if (padd & SCE_PADLleft)
    {
        anim--;
    }

    if (anim < absolute_anim_ranges_start[type])
    {
        anim = absolute_anim_ranges_start[type];
    }

    if (anim > absolute_anim_ranges_end[type] - 1)
    {
        anim = absolute_anim_ranges_end[type] - 1;
    }

    G_Camera.x = 0.0f;
    G_Camera.y = -500.0f;
    if (G_Camera.z > -1500.0f)
    {
        G_Camera.z = -1500.0f;
    }

    G_Camera.xr = -7.0f;
    G_Camera.yr = 0.0f;
    G_Camera.zr = 0.0f;

    G_Objects[1].animation_info.frame++;

    if (G_Objects[1].animation_info.frame >= Get_Number_Of_Frames(anim))
    {
        G_Objects[1].animation_info.frame = 0;
        G_Objects[1].flipped_f = 0;
    }

    start_animation(0, anim);
    tgtlib_set_to_hip((tgt_Object_Type *) &G_Objects[1], 0, 0);
    PrintStringCentered(0, 70, 100, 0, Get_Animation_Name(anim));
    PrintStringCentered(0, 80, 100, 0, "<> to change animations");
    PrintStringCentered(0, 90, 100, 0, "^# camera pull in and out");
    PrintStringCentered(0, -100, 100, 1, "Animation Viewer");

    G_Objects[2].padd = padd;
    Hide_Panel();
    padd &= SCE_PADLup | SCE_PADLdown;
    Move_Camera(padd);
}

/*
================
Old_Move_Camera

Moves the camera with buttons, in the viewer those of the second pad: the directions along the ground, L1 up and L2 down; circle and square turn it,
R1 and R2 tilt it. Triangle makes it four times faster, cross four times slower. Start turns it towards the point that it is to look at (vx, vy, vz)
================
*/
void Old_Move_Camera(int padd1)
{
    float speed = 100.0f;

    if (padd1 & SCE_PADRup)
    {
        speed *= 4.0f;
    }
    else if (padd1 & SCE_PADRdown)
    {
        speed /= 4.0f;
    }

    if (padd1 & SCE_PADLup)
    {
        G_Camera.z += rcos(G_Camera.yr) * speed / 4096.0f;
        G_Camera.x += rsin(G_Camera.yr) * speed / 4096.0f;
    }
    else if (padd1 & SCE_PADLdown)
    {
        G_Camera.z -= rcos(G_Camera.yr) * speed / 4096.0f;
        G_Camera.x -= rsin(G_Camera.yr) * speed / 4096.0f;
    }

    if (padd1 & SCE_PADLright)
    {
        G_Camera.x += rcos(G_Camera.yr) * speed / 4096.0f;
        G_Camera.z -= rsin(G_Camera.yr) * speed / 4096.0f;
    }
    else if (padd1 & SCE_PADLleft)
    {
        G_Camera.x -= rcos(G_Camera.yr) * speed / 4096.0f;
        G_Camera.z += rsin(G_Camera.yr) * speed / 4096.0f;
    }

    if (padd1 & SCE_PADstart)
    {
        int dx;
        int dy;
        int dz;
        int dd;

        dx = (int) (G_Camera.x - G_Camera.vx);
        dy = (int) (G_Camera.y - G_Camera.vy);
        dz = (int) (G_Camera.z - G_Camera.vz);
        // about the distance along the ground: the longer side and half of the shorter one
        dd = abs(dx) > abs(dz) ? abs(dx) + (abs(dz) >> 1) : abs(dz) + (abs(dx) >> 1);

        G_Camera.xr = ratan2(dy, dd);
        G_Camera.yr = ratan2(dx, dz) + 2048;
        G_Camera.yr = ratan2(dx, dz) + 2048;    // guess: a line copied by mistake
        dz = 0;    // nothing reads it
    }

    if (padd1 & SCE_PADRright)
    {
        G_Camera.yr += 10.0f;

        if (G_Camera.yr > 2047.0f)
        {
            G_Camera.yr -= 4096.0f;
        }
    }
    else if (padd1 & SCE_PADRleft)
    {
        G_Camera.yr -= 10.0f;

        if (G_Camera.yr < -2047.0f)
        {
            G_Camera.yr += 4096.0f;
        }
    }

    if (padd1 & SCE_PADR1)
    {
        G_Camera.xr += 10.0f;

        if (G_Camera.xr > 2047.0f)
        {
            G_Camera.xr -= 4096.0f;
        }
    }
    else if (padd1 & SCE_PADR2)
    {
        G_Camera.xr -= 10.0f;

        if (G_Camera.xr < -2047.0f)
        {
            G_Camera.xr += 4096.0f;
        }
    }

    if (padd1 & SCE_PADL1)
    {
        G_Camera.y -= speed / 4.0f;
    }
    else if (padd1 & SCE_PADL2)
    {
        G_Camera.y += speed / 4.0f;
    }
}

/*
================
Move_Camera

Moves the camera with the sticks of the first pad: the right one turns and tilts it, the left one moves it along the ground, or, with L2 held,
sideways and up and down. Pressing the right stick changes between a view from far above, without the fighters, and one from the front. padd1: the
buttons
================
*/
void Move_Camera(int padd1)
{
    static int debounce;
    float xval;
    float yval;
    PAD_CONTROL_DATA *pad_ptr = joypad_data.pad;

    // 40 units around the middle do nothing; from there on the speed grows with the square
    xval = pad_ptr->R_Analog_X - 128;

    if (xval < 0.0f)
    {
        xval += 40.0f;

        if (xval > 0.0f)
        {
            xval = 0.0f;
        }

        xval *= -xval;
        xval /= 10.0f;
    }
    else
    {
        xval -= 40.0f;

        if (xval < 0.0f)
        {
            xval = 0.0f;
        }

        xval *= xval;
        xval /= 10.0f;
    }

    yval = pad_ptr->R_Analog_Y - 128;

    if (yval < 0.0f)
    {
        yval += 40.0f;

        if (yval > 0.0f)
        {
            yval = 0.0f;
        }

        yval *= -yval;
        yval /= 10.0f;
    }
    else
    {
        yval -= 40.0f;

        if (yval < 0.0f)
        {
            yval = 0.0f;
        }

        yval *= yval;
        yval /= 10.0f;
    }

    G_Camera.xr += yval / 256.0f;

    G_Camera.yr += xval / 32.0f;

    if (G_Camera.yr < -2047.0f)
    {
        G_Camera.yr += 4096.0f;
    }

    if (G_Camera.yr > 2047.0f)
    {
        G_Camera.yr -= 4096.0f;
    }

    xval = pad_ptr->L_Analog_X - 128;

    if (xval < 0.0f)
    {
        xval += 40.0f;

        if (xval > 0.0f)
        {
            xval = 0.0f;
        }

        xval *= -xval;
        xval /= 30.0f;
    }
    else
    {
        xval -= 40.0f;

        if (xval < 0.0f)
        {
            xval = 0.0f;
        }

        xval *= xval;
        xval /= 30.0f;
    }

    yval = pad_ptr->L_Analog_Y - 128;

    if (yval < 0.0f)
    {
        yval += 32.0f;

        if (yval > 0.0f)
        {
            yval = 0.0f;
        }

        yval *= -yval;
        yval /= 60.0f;
    }
    else
    {
        yval -= 32.0f;

        if (yval < 0.0f)
        {
            yval = 0.0f;
        }

        yval *= yval;
        yval /= 60.0f;
    }

    if ((padd1 & SCE_PADj) && debounce > 30)
    {
        debounce = 0;

        if (G_Camera.y > -10000.0f)
        {
            G_Camera.x = 0.0f;
            G_Camera.y = -16000.0f;
            G_Camera.z = 0.0f;

            G_Camera.xr = -1024.0f;
            G_Objects[1].hidden_f = 1;
            G_Objects[2].hidden_f = 1;
        }
        else
        {
            G_Camera.x = 0.0f;
            G_Camera.y = -650.0f;
            G_Camera.z = 0.0f;

            G_Camera.xr = 0.0f;
            G_Camera.yr = -2048.0f;
            G_Objects[1].hidden_f = 0;
            G_Objects[2].hidden_f = 0;
        }
    }

    debounce++;

    if (padd1 & SCE_PADL2)
    {
        G_Camera.y += yval;

        yval = 0.0f;
        G_Camera.x += (rcos(G_Camera.yr) * xval + rsin(G_Camera.yr) * yval) / 4096.0f;
        G_Camera.z += (rcos(G_Camera.yr) * yval - rsin(G_Camera.yr) * xval) / 4096.0f;
    }
    else
    {
        yval = -yval;

        G_Camera.x += (rcos(G_Camera.yr) * xval + rsin(G_Camera.yr) * yval) / 4096.0f;
        G_Camera.z += (rcos(G_Camera.yr) * yval - rsin(G_Camera.yr) * xval) / 4096.0f;
    }

    if (single_step_f == 0)
    {
        CannedCameraControl();
    }
}

/*
================
Cloth_Hair_Menu

The debug menu "Cloth and Hair": how the cloaks and the long hair behave. gTest_cloth_char and gTest_cloth_type say which piece; nothing sets them,
so it is always the first one. The first player's fighter stays in front of the camera, which moves behind the menu
================
*/
void Cloth_Hair_Menu()
{
    int y;
    int line;
    int iInc;
    int iPadd;
    float fInc;
    float cam_dist;
    CLOTH_HAIR *Cloth_params_p = gCloth_Params[gTest_cloth_char][gTest_cloth_type];
    static int index = 0;

    cam_dist = sqrtf((G_Objects[1].x - G_Camera.x) * (G_Objects[1].x - G_Camera.x) + (G_Objects[1].y - G_Camera.y) * (G_Objects[1].y - G_Camera.y)
            + (G_Objects[1].z - G_Camera.z) * (G_Objects[1].z - G_Camera.z));

    for (;;)
    {
        if (menu_general(&index, &iInc, &iPadd, NULL))
        {
            return;
        }

        fInc = iInc / 100.0f;
        index = WRAP(index, 0, 8);

        switch (index)
        {
        case 0:
            Cloth_params_p->iOn += iInc;
            Cloth_params_p->iOn = WRAP(Cloth_params_p->iOn, 0, 1);
            break;
        case 1:
            Cloth_params_p->fElasticity += fInc;
            Cloth_params_p->fElasticity = Cloth_params_p->fElasticity < 0.0f ? 1.0f
                    : (Cloth_params_p->fElasticity > 1.0f ? 0.0f : Cloth_params_p->fElasticity);
            break;
        case 2:
            Cloth_params_p->fFriction += fInc;
            Cloth_params_p->fFriction = Cloth_params_p->fFriction < 0.0f ? 100.0f
                    : (Cloth_params_p->fFriction > 100.0f ? 0.0f : Cloth_params_p->fFriction);
            break;
        case 3:
            Cloth_params_p->fGravity += fInc;
            Cloth_params_p->fGravity = Cloth_params_p->fGravity < 0.0f ? 100.0f
                    : (Cloth_params_p->fGravity > 100.0f ? 0.0f : Cloth_params_p->fGravity);
            break;
        case 4:
            Cloth_params_p->fPlasticity += fInc;
            Cloth_params_p->fPlasticity = Cloth_params_p->fPlasticity < 0.0f ? 1.0f
                    : (Cloth_params_p->fPlasticity > 1.0f ? 0.0f : Cloth_params_p->fPlasticity);
            break;
        case 5:
            Cloth_params_p->fBody_Distance += fInc;
            Cloth_params_p->fBody_Distance = Cloth_params_p->fBody_Distance < 0.0f ? 1000.0f
                    : (Cloth_params_p->fBody_Distance > 1000.0f ? 0.0f : Cloth_params_p->fBody_Distance);
            break;
        case 6:
            Cloth_params_p->fWind += fInc;
            Cloth_params_p->fWind = WRAP(Cloth_params_p->fWind, 0.0f, 1000.0f);
            break;
        case 7:    // in degrees in the menu
            Cloth_params_p->fWindAngle += fInc / 360.0f * 6.2831855f;
            Cloth_params_p->fWindAngle = Cloth_params_p->fWindAngle < -6.2831855f ? 6.2831855f
                    : (Cloth_params_p->fWindAngle > 6.2831855f ? -6.2831855f : Cloth_params_p->fWindAngle);
            break;
        case 8:
            Cloth_params_p->fMomentum += fInc;
            Cloth_params_p->fMomentum = Cloth_params_p->fMomentum < 0.0f ? 1000.0f
                    : (Cloth_params_p->fMomentum > 1000.0f ? 0.0f : Cloth_params_p->fMomentum);
            break;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Cloth Hair Menu");
        MENU_LINE((stringBuffer, "  On:         %s", Cloth_params_p->iOn ? "Yes" : "No"));
        MENU_LINE((stringBuffer, "  Elasticity: %1.2f", Cloth_params_p->fElasticity));
        MENU_LINE((stringBuffer, "  Friction:   %1.2f", Cloth_params_p->fFriction));
        MENU_LINE((stringBuffer, "  Gravity:    %1.2f", Cloth_params_p->fGravity));
        MENU_LINE((stringBuffer, "  Plasticity: %1.2f", Cloth_params_p->fPlasticity));
        MENU_LINE((stringBuffer, "  Body Dist : %1.2f", Cloth_params_p->fBody_Distance));
        MENU_LINE((stringBuffer, "  Wind:       %1.2f", Cloth_params_p->fWind));
        MENU_LINE((stringBuffer, "  WindAngle:  %1.2f", Cloth_params_p->fWindAngle * 360.0f / 6.2831855f));
        MENU_LINE((stringBuffer, "  Momentum:   %1.2f", Cloth_params_p->fMomentum));
        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;

        G_Objects[1].x = G_Camera.x + camera_info.vecFwd[0] * cam_dist;
        G_Objects[1].z = G_Camera.z + camera_info.vecFwd[2] * cam_dist;
        tgtAnimate_Object((tgt_Object_Type *) &G_Objects[1]);

        tgtDraw_Object((tgt_Object_Type *) G_Objects);
        tgtDraw_Object((tgt_Object_Type *) &G_Objects[1]);
        tgtDraw_Object((tgt_Object_Type *) &G_Objects[2]);
        Move_Camera(iPadd);
        tgtEnd_Draw();
    }
}

/*
================
Fog_Menu

The debug menu "Fog": colour, distances and strength of the fog in each part of an arena. The camera moves behind the menu
================
*/
void Fog_Menu()
{
    int y;
    int line;
    int iInc;
    int iPadd;
    int iPad2;
    int fog_area = 0;
    static int index = 0;

    for (;;)
    {
        if (menu_general(&index, &iInc, &iPadd, &iPad2))
        {
            return;
        }

        index = WRAP(index, 0, 7);

        switch (index)
        {
        case 0:
            fog_area += iInc;
            fog_area = WRAP(fog_area, 0, 5);    // BUG: gFog has only five entries, 0 to 4
            break;
        case 1:
            gFog[fog_area].r += iInc;
            gFog[fog_area].r = WRAP(gFog[fog_area].r, 0, 255);
            break;
        case 2:
            gFog[fog_area].g += iInc;
            gFog[fog_area].g = WRAP(gFog[fog_area].g, 0, 255);
            break;
        case 3:
            gFog[fog_area].b += iInc;
            gFog[fog_area].b = WRAP(gFog[fog_area].b, 0, 255);
            break;
        case 4:
            gFog[fog_area].iNear += iInc;
            gFog[fog_area].iNear = WRAP(gFog[fog_area].iNear, 0, 100000);
            break;
        case 5:
            gFog[fog_area].iFar += iInc * 100;
            gFog[fog_area].iFar = WRAP(gFog[fog_area].iFar, 0, 10000000);
            break;
        case 6:
            gFog[fog_area].iMin += iInc;
            gFog[fog_area].iMin = WRAP(gFog[fog_area].iMin, 0, 255);
            break;
        case 7:
            gFog[fog_area].iMax += iInc;
            gFog[fog_area].iMax = WRAP(gFog[fog_area].iMax, 0, 255);
            break;
        }

        tgtStart_Draw();

        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "Fog Menu");
        MENU_LINE((stringBuffer, "  Fog Area: %d", fog_area));
        MENU_LINE((stringBuffer, "  Red:      %d", gFog[fog_area].r));
        MENU_LINE((stringBuffer, "  Green:    %d", gFog[fog_area].g));
        MENU_LINE((stringBuffer, "  Blue:     %d", gFog[fog_area].b));
        MENU_LINE((stringBuffer, "  Start:    %d", gFog[fog_area].iNear));
        MENU_LINE((stringBuffer, "  End:      %d", gFog[fog_area].iFar));
        MENU_LINE((stringBuffer, "  Min:      %d", gFog[fog_area].iMin));
        MENU_LINE((stringBuffer, "  Max:      %d", gFog[fog_area].iMax));

        line++;
        PrintString(16, line * 20 + y, 100, 0, "o - Decrease     O - To Game");
        line++;
        PrintString(16, line * 20 + y, 100, 0, "X - Increase     A - back to Main menu");
        line += 2;

        tgtDraw_Object((tgt_Object_Type *) G_Objects);
        Move_Camera(iPad2);
        tgtEnd_Draw();
    }
}
