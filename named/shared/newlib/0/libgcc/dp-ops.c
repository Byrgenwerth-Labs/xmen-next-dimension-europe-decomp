/* GCC's fine-grained build keeps calls to the pack/unpack unit external.  */
#define FINE_GRAINED_LIBRARIES
#define L_addsub_df
#define L_mul_df
#define L_div_df
#define L_fpcmp_parts_df
#define L_compare_df
#define L_si_to_df
#define L_df_to_si
#define L_df_to_usi
#define L_negate_df
#define L_make_df
#define L_df_to_sf
#include "dp-bit.c"
