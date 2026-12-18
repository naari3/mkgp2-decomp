/* Animation data of the Dino Dino Jungle dinosaur and start gate, the first
 * part of clDNBress's .rodata (0x803C6ED0..0x803D01BC). Included once, by
 * clDNBress.cpp: the constructor reaches its strings off this section's base.
 * The motion tables are the same as clDNStartDino's (that unit has a few more
 * entries), so they carry the same names, here with internal linkage: joint
 * lists k<file>_Joints / _Extra / _Names, per-joint channel tables
 * k<joint>_Tracks and their key arrays k<joint>_Tracks<channel>. The joint and
 * file names are literals in the tables that use them. Names ASSUMED. */
#include "game/types/TrackKey.h"
#include "game/types/DinoMotionFile.h"

extern "C" {
extern char lbl_806DB3E0[]; /* sdata2 */
















































































































































































































/* element type read off the values (all floats), not from code */

const float DNBress_nm3_rodata_803C6ED0[258] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 0.0f
};
const int lbl_803C72D8[9] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0
};
const TrackKey kYIA_booB_a_boo_Tracks0[6] = { { 0, 0, 0.0f }, { 60, 0, -209.85f }, { 120, 0, 0.0f }, { 180, 0, 227.01f }, { 240, 0, 1.87f }, { -1, 0, 0.0f } };
const TrackKey kYIA_booB_a_boo_Tracks1[6] = { { 0, 0, 0.0f }, { 60, 0, 62.72f }, { 120, 0, 0.0f }, { 180, 0, 62.72f }, { 240, 0, 0.52f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_a_boo_Tracks[9] = {kYIA_booB_a_boo_Tracks0, kYIA_booB_a_boo_Tracks1, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_booB_a_ef_a_Tracks6[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_booB_a_ef_a_Tracks8[12] = { { 0, 0, 0.74f }, { 17, 0, 0.68f }, { 32, 0, 0.53f }, { 92, 0, -0.54f }, { 106, 0, -0.68f }, { 120, 0, -0.72f }, { 134, 0, -0.66f }, { 146, 0, -0.54f }, { 213, 0, 0.55f }, { 226, 0, 0.68f }, { 240, 0, 0.74f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_a_ef_a_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_booB_a_ef_a_Tracks6, 0, kYIA_booB_a_ef_a_Tracks8};
const TrackKey kYIA_booB_a_ef_b_Tracks6[8] = { { 0, 0, 1.0f }, { 10, 0, 0.99f }, { 99, 0, 0.82f }, { 120, 0, 0.8f }, { 140, 0, 0.82f }, { 222, 0, 0.98f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_booB_a_ef_b_Tracks8[12] = { { 0, 0, -0.75f }, { 17, 0, -0.69f }, { 32, 0, -0.53f }, { 92, 0, 0.54f }, { 106, 0, 0.68f }, { 120, 0, 0.73f }, { 134, 0, 0.67f }, { 146, 0, 0.54f }, { 213, 0, -0.56f }, { 226, 0, -0.69f }, { 240, 0, -0.75f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_a_ef_b_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_booB_a_ef_b_Tracks6, 0, kYIA_booB_a_ef_b_Tracks8};
const TrackKey kYIA_booB_a_ga_a_Tracks5[12] = { { 0, 0, -25.0f }, { 12, 0, -23.0f }, { 20, 0, -17.0f }, { 40, 0, 17.0f }, { 48, 0, 23.0f }, { 60, 0, 25.0f }, { 72, 0, 23.0f }, { 80, 0, 17.0f }, { 100, 0, -17.0f }, { 108, 0, -23.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_a_ga_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_booB_a_ga_a_Tracks5, 0, 0, 0};
const void *const kYIA_booB_a_Joints[10] = {"YIA_booB_a_boo_joint", kYIA_booB_a_boo_Tracks, "YIA_booB_a_ef_a_joint", kYIA_booB_a_ef_a_Tracks, "YIA_booB_a_ef_b_joint", kYIA_booB_a_ef_b_Tracks, "YIA_booB_a_ga_a_joint", kYIA_booB_a_ga_a_Tracks, 0, lbl_803C72D8};
const void *const kYIA_booB_a_ga_Tracks[7] = {"YIA_booB_a_ga_joint", "YIA_booB_a_ga_nullA_joint", "YIA_booB_a_ga_nullB_joint", "YIA_booB_a_ga_nullC_joint", "YIA_booB_a_ga_nullD_joint", "YIA_booB_a_ga_nullE_joint", 0};
const void *const kYIA_booB_a_Extra[4] = {"YIA_booB_a_ga_joint", kYIA_booB_a_ga_Tracks, 0, 0};
const TrackKey kYIA_booB_b_t_a_Tracks5[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_b_t_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_booB_b_t_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_booB_b_t_Tracks5[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_b_t_Tracks[9] = {0, 0, 0, 0, 0, kYIA_booB_b_t_Tracks5, 0, 0, 0};
const void *const kYIA_booB_b_Joints[22] = {"YIA_booB_b_t_a_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_b_t_b_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_b_t_c_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_b_t_d_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_b_t_e_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_b_t_f_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_b_t_joint", kYIA_booB_b_t_Tracks, "YIA_booB_b_ef_a_joint", kYIA_booB_a_ef_a_Tracks, "YIA_booB_b_ef_b_joint", kYIA_booB_a_ef_b_Tracks, "YIA_booB_b_ga_a_joint", kYIA_booB_a_ga_a_Tracks, 0, lbl_803C72D8};
const void *const kYIA_booB_b_ga_Tracks[9] = {"YIA_booB_b_ga_joint", "YIA_booB_b_ga_nullA_joint", "YIA_booB_b_ga_nullB_joint", "YIA_booB_b_ga_nullC_joint", "YIA_booB_b_ga_nullD_joint", "YIA_booB_b_ga_nullE_joint", "YIA_booB_b_ga_nullF_joint", "YIA_booB_b_ga_nullG_joint", 0};
const void *const kYIA_booB_b_Extra[4] = {"YIA_booB_b_ga_joint", kYIA_booB_b_ga_Tracks, 0, 0};
const TrackKey kYIA_booB_c_ef_b_Tracks6[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_booB_c_ef_b_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_booB_c_ef_b_Tracks6, 0, kYIA_booB_a_ef_a_Tracks8};
const void *const kYIA_booB_c_Joints[24] = {"YIA_booB_c_boo_joint", kYIA_booB_a_boo_Tracks, "YIA_booB_c_t_a_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_c_t_b_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_c_t_c_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_c_t_d_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_c_t_e_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_c_t_f_joint", kYIA_booB_b_t_a_Tracks, "YIA_booB_c_t_joint", kYIA_booB_b_t_Tracks, "YIA_booB_c_ef_a_joint", kYIA_booB_a_ef_a_Tracks, "YIA_booB_c_ef_b_joint", kYIA_booB_c_ef_b_Tracks, "YIA_booB_c_ga_a_joint", kYIA_booB_a_ga_a_Tracks, 0, lbl_803C72D8};
const void *const kYIA_booB_c_ga_Tracks[13] = {"YIA_booB_c_ga_joint", "YIA_booB_c_ga_nullA_joint", "YIA_booB_c_ga_nullB_joint", "YIA_booB_c_ga_nullC_joint", "YIA_booB_c_ga_nullD_joint", "YIA_booB_c_ga_nullE_joint", "YIA_booB_c_ga_nullF_joint", "YIA_booB_c_ga_nullG_joint", "YIA_booB_c_ga_nullH_joint", "YIA_booB_c_ga_nullI_joint", "YIA_booB_c_ga_nullJ_joint", "YIA_booB_c_ga_nullK_joint", 0};
const void *const kYIA_booB_c_Extra[4] = {"YIA_booB_c_ga_joint", kYIA_booB_c_ga_Tracks, 0, 0};
const TrackKey kYIA_cake_a_Tracks4[3] = { { 0, 0, 50.0f }, { 360, 0, -670.0f }, { -1, 0, 0.0f } };
const void *const kYIA_cake_a_Tracks[9] = {0, 0, 0, 0, kYIA_cake_a_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_cake_b_Tracks4[3] = { { 0, 0, 60.0f }, { 360, 0, 780.0f }, { -1, 0, 0.0f } };
const void *const kYIA_cake_b_Tracks[9] = {0, 0, 0, 0, kYIA_cake_b_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_cake_c_Tracks4[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_cake_c_Tracks[9] = {0, 0, 0, 0, kYIA_cake_c_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_cake_d_Tracks4[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_cake_d_Tracks[9] = {0, 0, 0, 0, kYIA_cake_d_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_cake_e_Tracks5[4] = { { 0, 0, -15.0f }, { 120, 0, 15.0f }, { 240, 0, -15.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_cake_e_Tracks7[6] = { { 0, 0, 181.4f }, { 60, 0, 160.0f }, { 120, 0, 181.4f }, { 180, 0, 160.0f }, { 240, 0, 181.4f }, { -1, 0, 0.0f } };
const void *const kYIA_cake_e_Tracks[9] = {0, 0, 0, 0, 0, kYIA_cake_e_Tracks5, 0, kYIA_cake_e_Tracks7, 0};
const TrackKey kYIA_cake_f_Tracks5[4] = { { 0, 0, 15.0f }, { 120, 0, -15.0f }, { 240, 0, 15.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_cake_f_Tracks7[6] = { { 0, 0, 112.81f }, { 60, 0, 105.0f }, { 120, 0, 112.81f }, { 180, 0, 105.0f }, { 240, 0, 112.81f }, { -1, 0, 0.0f } };
const void *const kYIA_cake_f_Tracks[9] = {0, 0, 0, 0, 0, kYIA_cake_f_Tracks5, 0, kYIA_cake_f_Tracks7, 0};
const void *const kYIA_cake_Joints[20] = {"YIA_cake_a_joint", kYIA_cake_a_Tracks, "YIA_cake_b_joint", kYIA_cake_b_Tracks, "YIA_cake_c_joint", kYIA_cake_c_Tracks, "YIA_cake_d_joint", kYIA_cake_d_Tracks, "YIA_cake_e_joint", kYIA_cake_e_Tracks, "YIA_cake_f_joint", kYIA_cake_f_Tracks, "YIA_cake_g_joint", kYIA_cake_c_Tracks, "YIA_cake_h_joint", kYIA_cake_d_Tracks, "YIA_cake_i_joint", kYIA_cake_d_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_cakeB_a_Tracks5[12] = { { 0, 0, 10.0f }, { 40, 0, -10.0f }, { 45, 0, -8.0f }, { 50, 0, -10.0f }, { 55, 0, -9.0f }, { 60, 0, -10.0f }, { 100, 0, 10.0f }, { 105, 0, 8.0f }, { 110, 0, 10.0f }, { 115, 0, 9.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
const void *const kYIA_cakeB_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_cakeB_a_Tracks5, 0, 0, 0};
const void *const kYIA_cakeB_a_Joints[4] = {"YIA_cakeB_a_joint", kYIA_cakeB_a_Tracks, 0, lbl_803C72D8};
const void *const kYIA_cakeB_b_Joints[4] = {"YIA_cakeB_b_joint", kYIA_cakeB_a_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_egg_a_mizu_Tracks6[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 1.18f }, { 38, 0, 1.0f }, { 43, 0, 1.1f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_mizu_Tracks7[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 0.72f }, { 38, 0, 1.0f }, { 43, 0, 0.83f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_mizu_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_mizu_Tracks6, kYIA_egg_a_mizu_Tracks7, 0};
const TrackKey kYIA_egg_a_ore_Tracks6[6] = { { 0, 0, 1.0f }, { 15, 0, 1.18f }, { 20, 0, 1.0f }, { 25, 0, 1.1f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_ore_Tracks7[6] = { { 0, 0, 1.0f }, { 15, 0, 0.72f }, { 20, 0, 1.0f }, { 25, 0, 0.83f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_ore_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_ore_Tracks6, kYIA_egg_a_ore_Tracks7, 0};
const TrackKey kYIA_egg_a_pink_Tracks6[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 1.18f }, { 61, 0, 1.0f }, { 66, 0, 1.1f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_pink_Tracks7[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 0.72f }, { 61, 0, 1.0f }, { 66, 0, 0.83f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_pink_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_pink_Tracks6, kYIA_egg_a_pink_Tracks7, 0};
const TrackKey kYIA_egg_a_aka_Tracks6[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 1.18f }, { 106, 0, 1.0f }, { 111, 0, 1.1f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_aka_Tracks7[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 0.72f }, { 106, 0, 1.0f }, { 111, 0, 0.83f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_aka_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_aka_Tracks6, kYIA_egg_a_aka_Tracks7, 0};
const TrackKey kYIA_egg_a_gre_Tracks6[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 1.18f }, { 29, 0, 1.0f }, { 34, 0, 1.1f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_gre_Tracks7[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 0.72f }, { 29, 0, 1.0f }, { 34, 0, 0.83f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_gre_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_gre_Tracks6, kYIA_egg_a_gre_Tracks7, 0};
const TrackKey kYIA_egg_a_ao_Tracks6[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 1.18f }, { 57, 0, 1.0f }, { 62, 0, 1.1f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_ao_Tracks7[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 0.72f }, { 57, 0, 1.0f }, { 62, 0, 0.83f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_ao_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_ao_Tracks6, kYIA_egg_a_ao_Tracks7, 0};
const TrackKey kYIA_egg_a_ya_star_Tracks6[8] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 27, 0, 0.82f }, { 32, 0, 0.96f }, { 40, 0, 1.0f }, { 41, 0, 0.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_ya_star_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_ya_star_Tracks6, kYIA_egg_a_ya_star_Tracks6, kYIA_egg_a_ya_star_Tracks6};
const TrackKey kYIA_egg_a_ya_yoshi_Tracks6[15] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.08f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 0.99f }, { 97, 0, 1.01f }, { 104, 0, 0.99f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_ya_yoshi_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_ya_yoshi_Tracks6, kYIA_egg_a_ya_yoshi_Tracks6, kYIA_egg_a_ya_yoshi_Tracks6};
const TrackKey kYIA_egg_a_ya_egg_Tracks6[7] = { { 0, 0, 1.0f }, { 10, 0, 1.48f }, { 16, 0, 1.7f }, { 20, 0, 0.63f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_ya_egg_Tracks7[7] = { { 0, 0, 1.0f }, { 10, 0, 0.82f }, { 16, 0, 0.77f }, { 20, 0, 1.26f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_ya_egg_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_a_ya_egg_Tracks6, kYIA_egg_a_ya_egg_Tracks7, 0};
const TrackKey kYIA_egg_a_ya_ao_s_Tracks1[8] = { { 0, 0, 60.0f }, { 20, 0, 60.0f }, { 23, 0, 114.74f }, { 25, 0, 132.14f }, { 29, 0, 138.3f }, { 110, 0, 138.3f }, { 120, 0, 60.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_egg_a_ya_ao_s_Tracks5[8] = { { 0, 0, 0.0f }, { 20, 0, 0.0f }, { 23, 0, 0.0f }, { 25, 0, -14.73f }, { 29, 0, -18.72f }, { 110, 0, -18.72f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_a_ya_ao_s_Tracks[9] = {0, kYIA_egg_a_ya_ao_s_Tracks1, 0, 0, 0, kYIA_egg_a_ya_ao_s_Tracks5, 0, 0, 0};
const void *const kYIA_egg_a_Joints[48] = {"YIA_egg_a_mizu_joint", kYIA_egg_a_mizu_Tracks, "YIA_egg_a_ore_joint", kYIA_egg_a_ore_Tracks, "YIA_egg_a_ki_joint", kYIA_egg_a_ore_Tracks, "YIA_egg_a_pink_joint", kYIA_egg_a_pink_Tracks, "YIA_egg_a_aka_joint", kYIA_egg_a_aka_Tracks, "YIA_egg_a_gre_joint", kYIA_egg_a_gre_Tracks, "YIA_egg_a_ao_joint", kYIA_egg_a_ao_Tracks, "YIA_egg_a_ya_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_a_ya_yoshi_joint", kYIA_egg_a_ya_yoshi_Tracks, "YIA_egg_a_ya_egg_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_a_ya_ao_s_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_a_yb_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_a_yb_yoshi_joint", kYIA_egg_a_ya_yoshi_Tracks, "YIA_egg_a_yb_egg_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_a_yb_egg_s_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_a_yc_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_a_yc_yoshi_joint", kYIA_egg_a_ya_yoshi_Tracks, "YIA_egg_a_yc_egg_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_a_yc_s_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_a_yd_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_a_yd_yoshi_joint", kYIA_egg_a_ya_yoshi_Tracks, "YIA_egg_a_yd_egg_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_a_yd_egg_s_joint", kYIA_egg_a_ya_ao_s_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_egg_b_la_luigi_Tracks6[13] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.1f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 1.0f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kYIA_egg_b_la_luigi_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_egg_b_la_luigi_Tracks6, kYIA_egg_b_la_luigi_Tracks6, kYIA_egg_b_la_luigi_Tracks6};
const void *const kYIA_egg_b_Joints[64] = {"YIA_egg_b_mizu_joint", kYIA_egg_a_mizu_Tracks, "YIA_egg_b_ore_joint", kYIA_egg_a_ore_Tracks, "YIA_egg_b_ki_joint", kYIA_egg_a_ore_Tracks, "YIA_egg_b_pink_joint", kYIA_egg_a_pink_Tracks, "YIA_egg_b_aka_joint", kYIA_egg_a_aka_Tracks, "YIA_egg_b_gre_joint", kYIA_egg_a_gre_Tracks, "YIA_egg_b_ao_joint", kYIA_egg_a_ao_Tracks, "YIA_egg_b_la_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_b_la_luigi_joint", kYIA_egg_b_la_luigi_Tracks, "YIA_egg_b_la_egg_a_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_b_la_egg_b_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_b_lb_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_b_lb_luigi_joint", kYIA_egg_b_la_luigi_Tracks, "YIA_egg_b_lb_egg_a_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_b_lb_egg_b_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_b_lc_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_b_lc_luigi_joint", kYIA_egg_b_la_luigi_Tracks, "YIA_egg_b_lc_egg_a_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_b_lc_egg_b_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_b_ma_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_b_ma_mario_joint", kYIA_egg_b_la_luigi_Tracks, "YIA_egg_b_ma_egg_a_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_b_ma_egg_b_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_b_mb_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_b_mb_mario_joint", kYIA_egg_b_la_luigi_Tracks, "YIA_egg_b_mb_egg_a_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_b_mb_egg_b_joint", kYIA_egg_a_ya_ao_s_Tracks, "YIA_egg_b_mc_star_joint", kYIA_egg_a_ya_star_Tracks, "YIA_egg_b_mc_mario_joint", kYIA_egg_b_la_luigi_Tracks, "YIA_egg_b_mc_egg_a_joint", kYIA_egg_a_ya_egg_Tracks, "YIA_egg_b_mc_egg_b_joint", kYIA_egg_a_ya_ao_s_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_eggB_ya_yoshi_Tracks5[14] = { { 0, 0, 8.0f }, { 6, 0, 8.0f }, { 16, 0, 7.0f }, { 26, 0, 5.0f }, { 52, 0, -7.0f }, { 56, 0, -6.0f }, { 60, 0, -7.0f }, { 66, 0, -7.0f }, { 76, 0, -6.0f }, { 86, 0, -4.0f }, { 112, 0, 8.0f }, { 116, 0, 7.0f }, { 120, 0, 8.0f }, { -1, 0, 0.0f } };
const void *const kYIA_eggB_ya_yoshi_Tracks[9] = {0, 0, 0, 0, 0, kYIA_eggB_ya_yoshi_Tracks5, 0, 0, 0};
const TrackKey kYIA_eggB_ya_te_Tracks5[14] = { { 0, 0, -4.0f }, { 6, 0, -4.0f }, { 16, 0, -3.5f }, { 26, 0, -2.0f }, { 52, 0, 4.0f }, { 56, 0, 3.0f }, { 60, 0, 4.0f }, { 66, 0, 4.0f }, { 76, 0, 3.5f }, { 86, 0, 2.0f }, { 112, 0, -4.0f }, { 116, 0, -3.0f }, { 120, 0, -4.0f }, { -1, 0, 0.0f } };
const void *const kYIA_eggB_ya_te_Tracks[9] = {0, 0, 0, 0, 0, kYIA_eggB_ya_te_Tracks5, 0, 0, 0};
const void *const kYIA_eggB_Joints[6] = {"YIA_eggB_ya_yoshi_joint", kYIA_eggB_ya_yoshi_Tracks, "YIA_eggB_ya_te_joint", kYIA_eggB_ya_te_Tracks, 0, lbl_803C72D8};
const void *const kYIA_eggB_ya_Tracks[3] = {"YIA_eggB_ya_joint", "YIA_eggB_ya_null_joint", 0};
const void *const kYIA_eggB_Extra[4] = {"YIA_eggB_ya_joint", kYIA_eggB_ya_Tracks, 0, 0};
const TrackKey kYIA_gear_a_Tracks5[4] = { { 0, 0, 0.0f }, { 260, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gear_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gear_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_gear_b_Tracks5[5] = { { 0, 0, 0.0f }, { 230, 0, 0.0f }, { 330, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gear_b_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gear_b_Tracks5, 0, 0, 0};
const TrackKey kYIA_gear_c_Tracks5[5] = { { 0, 0, 0.0f }, { 210, 0, 0.0f }, { 310, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gear_c_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gear_c_Tracks5, 0, 0, 0};
const TrackKey kYIA_gear_d_Tracks5[5] = { { 0, 0, 0.0f }, { 190, 0, 0.0f }, { 290, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gear_d_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gear_d_Tracks5, 0, 0, 0};
const TrackKey kYIA_gear_e_Tracks5[5] = { { 0, 0, 0.0f }, { 170, 0, 0.0f }, { 270, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gear_e_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gear_e_Tracks5, 0, 0, 0};
const TrackKey kYIA_gear_f_Tracks5[5] = { { 0, 0, 0.0f }, { 150, 0, 0.0f }, { 250, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gear_f_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gear_f_Tracks5, 0, 0, 0};
const void *const kYIA_gear_Joints[14] = {"YIA_gear_a_joint", kYIA_gear_a_Tracks, "YIA_gear_b_joint", kYIA_gear_b_Tracks, "YIA_gear_c_joint", kYIA_gear_c_Tracks, "YIA_gear_d_joint", kYIA_gear_d_Tracks, "YIA_gear_e_joint", kYIA_gear_e_Tracks, "YIA_gear_f_joint", kYIA_gear_f_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_gearB_a_b_Tracks5[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_gearB_a_a_Tracks5[3] = { { 0, 0, 0.0f }, { 720, 0, -360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gearB_a_b_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gearB_a_b_Tracks5, 0, 0, 0};
const void *const kYIA_gearB_a_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_gearB_a_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_gearB_a_l_Tracks7[4] = { { 0, 0, 100.0f }, { 45, 0, 140.0f }, { 90, 0, 100.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gearB_a_l_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_gearB_a_l_Tracks7, 0};
const void *const kYIA_gearB_a_Joints[26] = {"YIA_gearB_a_a_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_a_b_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_a_c_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_a_d_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_a_e_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_a_f_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_a_g_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_a_i_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_a_j_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_a_k_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_a_l_joint", kYIA_gearB_a_l_Tracks, "YIA_gearB_a_m_joint", kYIA_gearB_a_a_Tracks, 0, lbl_803C72D8};
const void *const kYIA_gearB_b_Joints[26] = {"YIA_gearB_b_a_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_b_b_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_b_c_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_b_d_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_b_e_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_b_f_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_b_g_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_b_h_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_b_i_joint", kYIA_gearB_a_a_Tracks, "YIA_gearB_b_j_joint", kYIA_gearB_a_b_Tracks, "YIA_gearB_b_k_joint", kYIA_gearB_a_l_Tracks, "YIA_gearB_b_l_joint", kYIA_gearB_a_a_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_circus_b_yoshi_Tracks5[10] = { { 0, 0, 30.0f }, { 130, 0, -30.0f }, { 135, 0, -28.0f }, { 140, 0, -30.0f }, { 150, 0, -30.0f }, { 280, 0, 30.0f }, { 285, 0, 28.0f }, { 290, 0, 30.0f }, { 300, 0, 30.0f }, { -1, 0, 0.0f } };
const void *const kYIA_circus_b_yoshi_Tracks[9] = {0, 0, 0, 0, 0, kYIA_circus_b_yoshi_Tracks5, 0, 0, 0};
const TrackKey kYIA_circus_b_balloon_a_Tracks5[12] = { { 0, 0, -20.0f }, { 20, 0, -19.0f }, { 39, 0, -16.0f }, { 110, 0, 15.0f }, { 130, 0, 19.0f }, { 150, 0, 20.0f }, { 170, 0, 19.0f }, { 189, 0, 15.0f }, { 260, 0, -15.0f }, { 280, 0, -19.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
const void *const kYIA_circus_b_balloon_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_circus_b_balloon_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_circus_b_balloon_b_Tracks5[12] = { { 0, 0, 20.0f }, { 20, 0, 19.0f }, { 39, 0, 15.0f }, { 110, 0, -15.0f }, { 130, 0, -19.0f }, { 150, 0, -20.0f }, { 170, 0, -19.0f }, { 189, 0, -16.0f }, { 260, 0, 15.0f }, { 280, 0, 19.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
const void *const kYIA_circus_b_balloon_b_Tracks[9] = {0, 0, 0, 0, 0, kYIA_circus_b_balloon_b_Tracks5, 0, 0, 0};
const void *const kYIA_circus_b_Joints[8] = {"YIA_circus_b_yoshi_joint", kYIA_circus_b_yoshi_Tracks, "YIA_circus_b_balloon_a_joint", kYIA_circus_b_balloon_a_Tracks, "YIA_circus_b_balloon_b_joint", kYIA_circus_b_balloon_b_Tracks, 0, lbl_803C72D8};
const void *const kYIA_circus_a_Joints[8] = {"YIA_circus_a_yoshi_joint", kYIA_circus_b_yoshi_Tracks, "YIA_circus_a_balloon_a_joint", kYIA_circus_b_balloon_a_Tracks, "YIA_circus_a_balloon_b_joint", kYIA_circus_b_balloon_b_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_b_kanran_Tracks5[3] = { { 0, 0, 0.0f }, { 600, 0, 180.0f }, { -1, 0, 0.0f } };
const void *const kYIA_b_kanran_Tracks[9] = {0, 0, 0, 0, 0, kYIA_b_kanran_Tracks5, 0, 0, 0};
const TrackKey kYIA_kanran_a_Tracks5[3] = { { 0, 0, 0.0f }, { 600, 0, -180.0f }, { -1, 0, 0.0f } };
const void *const kYIA_kanran_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_kanran_a_Tracks5, 0, 0, 0};
const void *const kYIA_kanransya_Joints[28] = {"YIA_b_kanran_joint", kYIA_b_kanran_Tracks, "YIA_kanran_a_joint", kYIA_kanran_a_Tracks, "YIA_kanran_b_joint", kYIA_kanran_a_Tracks, "YIA_kanran_c_joint", kYIA_kanran_a_Tracks, "YIA_kanran_d_joint", kYIA_kanran_a_Tracks, "YIA_kanran_e_joint", kYIA_kanran_a_Tracks, "YIA_kanran_f_joint", kYIA_kanran_a_Tracks, "YIA_kanran_g_joint", kYIA_kanran_a_Tracks, "YIA_kanran_h_joint", kYIA_kanran_a_Tracks, "YIA_kanran_i_joint", kYIA_kanran_a_Tracks, "YIA_kanran_j_joint", kYIA_kanran_a_Tracks, "YIA_kanran_k_joint", kYIA_kanran_a_Tracks, "YIA_kanran_l_joint", kYIA_kanran_a_Tracks, 0, lbl_803C72D8};
const void *const kYIA_kanran_Tracks[3] = {"YIA_kanran_joint", "YIA_kanran_nullA_joint", 0};
const void *const kYIA_kanransya_Extra[4] = {"YIA_kanran_joint", kYIA_kanran_Tracks, 0, 0};
const TrackKey kYIA_waterfall_c_Tracks3[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kYIA_waterfall_c_Tracks[9] = {0, 0, 0, kYIA_waterfall_c_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kYIA_waterfall_b_Tracks4[3] = { { 0, 0, 0.0f }, { 300, 0, 720.0f }, { -1, 0, 0.0f } };
const void *const kYIA_waterfall_b_Tracks[9] = {0, 0, 0, 0, kYIA_waterfall_b_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_d_waterfall_a_Tracks1[8] = { { 0, 0, 30.0f }, { 70, 0, 30.0f }, { 86, 0, -117.3f }, { 102, 0, -487.8f }, { 120, 0, -1346.36f }, { 149, 0, -3004.0f }, { 150, 0, 30.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_d_waterfall_a_Tracks2[5] = { { 0, 0, -1150.0f }, { 75, 0, 186.0f }, { 149, 0, 186.0f }, { 150, 0, -1150.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_d_waterfall_a_Tracks3[5] = { { 0, 0, 0.0f }, { 70, 0, 0.0f }, { 140, 0, 40.0f }, { 150, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kYIA_d_waterfall_a_Tracks[9] = {0, kYIA_d_waterfall_a_Tracks1, kYIA_d_waterfall_a_Tracks2, kYIA_d_waterfall_a_Tracks3, 0, 0, 0, 0, 0};
const void *const kYIA_waterfall_Joints[10] = {"YIA_d_waterfall_a_joint", kYIA_d_waterfall_a_Tracks, "YIA_waterfall_b_joint", kYIA_waterfall_b_Tracks, "YIA_waterfall_c_joint", kYIA_waterfall_c_Tracks, "YIA_waterfall_d_joint", kYIA_waterfall_c_Tracks, 0, lbl_803C72D8};
extern const char lbl_803C9BD0[] = "YIA_c_waterfall_UV_joint";
const TrackKey kYIA_b_viking_kamome_a_Tracks5[6] = { { 0, 0, -20.0f }, { 75, 0, 20.0f }, { 150, 0, -20.0f }, { 225, 0, 20.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
const void *const kYIA_b_viking_kamome_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_b_viking_kamome_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_b_viking_kamome_b_Tracks5[6] = { { 0, 0, 20.0f }, { 75, 0, -20.0f }, { 150, 0, 20.0f }, { 225, 0, -20.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
const void *const kYIA_b_viking_kamome_b_Tracks[9] = {0, 0, 0, 0, 0, kYIA_b_viking_kamome_b_Tracks5, 0, 0, 0};
const TrackKey kYIA_c_viking_nami_Tracks0[4] = { { 0, 0, 23.0f }, { 150, 0, 16.0f }, { 300, 0, 23.0f }, { -1, 0, 0.0f } };
const void *const kYIA_c_viking_nami_Tracks[9] = {kYIA_c_viking_nami_Tracks0, 0, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_d_viking_nami_Tracks0[4] = { { 0, 0, -8.0f }, { 158, 0, -0.8f }, { 300, 0, -8.0f }, { -1, 0, 0.0f } };
const void *const kYIA_d_viking_nami_Tracks[9] = {kYIA_d_viking_nami_Tracks0, 0, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_a_viking_Tracks5[16] = { { 0, 0, -60.0f }, { 17, 0, -57.67f }, { 34, 0, -49.88f }, { 48, 0, -37.58f }, { 101, 0, 37.93f }, { 114, 0, 50.49f }, { 131, 0, 57.69f }, { 150, 0, 60.0f }, { 169, 0, 57.32f }, { 185, 0, 49.39f }, { 201, 0, 34.06f }, { 250, 0, -38.2f }, { 263, 0, -50.27f }, { 280, 0, -57.66f }, { 300, 0, -60.0f }, { -1, 0, 0.0f } };
const void *const kYIA_a_viking_Tracks[9] = {0, 0, 0, 0, 0, kYIA_a_viking_Tracks5, 0, 0, 0};
const void *const kYIA_viking_Joints[14] = {"YIA_a_viking_joint", kYIA_a_viking_Tracks, "YIA_b_viking_kamome_a_joint", kYIA_b_viking_kamome_a_Tracks, "YIA_b_viking_kamome_b_joint", kYIA_b_viking_kamome_b_Tracks, "YIA_b_viking_kamome_c_joint", kYIA_b_viking_kamome_a_Tracks, "YIA_c_viking_nami_joint", kYIA_c_viking_nami_Tracks, "YIA_d_viking_nami_joint", kYIA_d_viking_nami_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_ghost_a_Tracks5[14] = { { 0, 0, 11.74f }, { 30, 0, -11.74f }, { 60, 0, 11.74f }, { 90, 0, -11.74f }, { 120, 0, 11.74f }, { 150, 0, -11.74f }, { 180, 0, 11.74f }, { 210, 0, -11.74f }, { 240, 0, 11.74f }, { 270, 0, -11.74f }, { 300, 0, 11.74f }, { 330, 0, -11.74f }, { 360, 0, 11.74f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_b_Tracks7[4] = { { 0, 0, 1.0f }, { 10, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_a_Tracks[27] = {0, 0, 0, 0, 0, kYIA_ghost_a_Tracks5, 0, kYIA_ghost_b_Tracks7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const void *const kYIA_ghost_b_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_ghost_b_Tracks7, 0};
const TrackKey kYIA_ghost_c_Tracks4[6] = { { 0, 0, 0.0f }, { 160, 0, 0.0f }, { 180, 0, 180.0f }, { 340, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_c_Tracks7[4] = { { 0, 0, 1.0f }, { 30, 0, 1.3f }, { 60, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_c_Tracks0[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_c_Tracks[9] = {kYIA_ghost_c_Tracks0, 0, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const void *const kYIA_ghost_d_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_ghost_b_Tracks7, 0};
const TrackKey kYIA_ghost_e_Tracks0[4] = { { 0, 0, 274.0f }, { 180, 0, -282.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_e_Tracks[9] = {kYIA_ghost_e_Tracks0, 0, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_f_Tracks5[8] = { { 0, 0, 2.39f }, { 60, 0, -14.73f }, { 120, 0, 2.27f }, { 180, 0, -14.45f }, { 240, 0, 2.23f }, { 301, 0, -14.04f }, { 360, 0, 2.39f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_f_Tracks[9] = {0, 0, 0, 0, 0, kYIA_ghost_f_Tracks5, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_g_Tracks0[4] = { { 0, 0, 274.0f }, { 180, 0, -340.04f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_g_Tracks1[8] = { { 0, 0, -136.45f }, { 19, 0, -15.0f }, { 160, 0, -15.0f }, { 180, 0, -136.45f }, { 199, 0, -17.0f }, { 339, 0, -14.0f }, { 360, 0, -136.45f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_g_Tracks[9] = {kYIA_ghost_g_Tracks0, kYIA_ghost_g_Tracks1, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_h_Tracks0[8] = { { 0, 0, 274.0f }, { 5, 0, 272.0f }, { 175, 0, -346.0f }, { 180, 0, -347.49f }, { 185, 0, -346.0f }, { 355, 0, 275.0f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_h_Tracks1[12] = { { 0, 0, -344.02f }, { 31, 0, -119.0f }, { 64, 0, -155.0f }, { 126, 0, -155.0f }, { 151, 0, -127.0f }, { 180, 0, -371.0f }, { 211, 0, -119.0f }, { 244, 0, -155.0f }, { 306, 0, -155.0f }, { 331, 0, -127.0f }, { 360, 0, -344.02f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_h_Tracks[9] = {kYIA_ghost_h_Tracks0, kYIA_ghost_h_Tracks1, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_i_Tracks0[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_i_Tracks1[4] = { { 0, 0, -117.73f }, { 180, 0, -289.82f }, { 360, 0, -117.73f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_i_Tracks[9] = {kYIA_ghost_i_Tracks0, kYIA_ghost_i_Tracks1, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_j_Tracks1[8] = { { 0, 0, -556.14f }, { 12, 0, -550.0f }, { 34, 0, -162.0f }, { 168, 0, -114.95f }, { 311, 0, -184.0f }, { 329, 0, -572.0f }, { 360, 0, -556.14f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_j_Tracks[9] = {0, kYIA_ghost_j_Tracks1, 0, 0, 0, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_k_Tracks0[4] = { { 0, 0, 274.0f }, { 180, 0, -347.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_k_Tracks1[4] = { { 0, 0, -137.28f }, { 180, 0, 51.71f }, { 360, 0, -137.28f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_k_Tracks[9] = {kYIA_ghost_k_Tracks0, kYIA_ghost_k_Tracks1, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_l_Tracks0[6] = { { 0, 0, 135.03f }, { 90, 0, -171.25f }, { 180, 0, 135.03f }, { 270, 0, -171.25f }, { 360, 0, 135.03f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_l_Tracks1[6] = { { 0, 0, -152.36f }, { 90, 0, -77.78f }, { 180, 0, -152.36f }, { 270, 0, -76.71f }, { 360, 0, -152.36f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_l_Tracks4[10] = { { 0, 0, 0.0f }, { 81, 0, 0.0f }, { 91, 0, 180.0f }, { 170, 0, 180.0f }, { 180, 0, 0.0f }, { 261, 0, 0.0f }, { 271, 0, 180.0f }, { 350, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_l_Tracks7[4] = { { 0, 0, 1.0f }, { 15, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_l_Tracks[9] = {kYIA_ghost_l_Tracks0, kYIA_ghost_l_Tracks1, 0, 0, kYIA_ghost_l_Tracks4, 0, 0, kYIA_ghost_l_Tracks7, 0};
const TrackKey kYIA_ghost_m_Tracks0[4] = { { 0, 0, 156.18f }, { 180, 0, -198.07f }, { 360, 0, 156.18f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_m_Tracks[9] = {kYIA_ghost_m_Tracks0, 0, 0, 0, kYIA_ghost_c_Tracks4, 0, 0, kYIA_ghost_c_Tracks7, 0};
const TrackKey kYIA_ghost_candle_eff_Tracks6[4] = { { 0, 0, 1.0f }, { 13, 0, 1.37f }, { 20, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_candle_eff_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_ghost_candle_eff_Tracks6, kYIA_ghost_candle_eff_Tracks6, 0};
const TrackKey kYIA_ghost_candle_fire_Tracks6[6] = { { 0, 0, 1.0f }, { 13, 0, 0.59f }, { 20, 0, 1.37f }, { 33, 0, 0.75f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_candle_fire_Tracks7[6] = { { 0, 0, 1.0f }, { 13, 0, 2.49f }, { 20, 0, 0.53f }, { 33, 0, 1.79f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
const TrackKey kYIA_ghost_candle_fire_Tracks4[3] = { { 0, 0, 0.0f }, { 180, 0, 720.0f }, { -1, 0, 0.0f } };
const void *const kYIA_ghost_candle_fire_Tracks[9] = {0, 0, 0, 0, kYIA_ghost_candle_fire_Tracks4, 0, kYIA_ghost_candle_fire_Tracks6, kYIA_ghost_candle_fire_Tracks7, kYIA_ghost_candle_fire_Tracks6};
const void *const kYIA_ghost_Joints[32] = {"YIA_ghost_a_joint", kYIA_ghost_a_Tracks, "YIA_ghost_b_joint", kYIA_ghost_b_Tracks, "YIA_ghost_c_joint", kYIA_ghost_c_Tracks, "YIA_ghost_d_joint", kYIA_ghost_d_Tracks, "YIA_ghost_e_joint", kYIA_ghost_e_Tracks, "YIA_ghost_f_joint", kYIA_ghost_f_Tracks, "YIA_ghost_g_joint", kYIA_ghost_g_Tracks, "YIA_ghost_h_joint", kYIA_ghost_h_Tracks, "YIA_ghost_i_joint", kYIA_ghost_i_Tracks, "YIA_ghost_j_joint", kYIA_ghost_j_Tracks, "YIA_ghost_k_joint", kYIA_ghost_k_Tracks, "YIA_ghost_l_joint", kYIA_ghost_l_Tracks, "YIA_ghost_m_joint", kYIA_ghost_m_Tracks, "YIA_ghost_candle_eff_joint", kYIA_ghost_candle_eff_Tracks, "YIA_ghost_candle_fire_joint", kYIA_ghost_candle_fire_Tracks, 0, lbl_803C72D8};
const void *const kYIA_ghost_candle_Tracks[15] = {"YIA_ghost_candle_joint", "YIA_ghost_candle_nullA_joint", "YIA_ghost_candle_nullB_joint", "YIA_ghost_candle_nullC_joint", "YIA_ghost_candle_nullD_joint", "YIA_ghost_candle_nullE_joint", "YIA_ghost_candle_nullF_joint", "YIA_ghost_candle_nullG_joint", "YIA_ghost_candle_nullH_joint", "YIA_ghost_candle_nullI_joint", "YIA_ghost_candle_nullJ_joint", "YIA_ghost_candle_nullK_joint", "YIA_ghost_candle_nullL_joint", "YIA_ghost_candle_nullM_joint", 0};
const void *const kYIA_ghost_chandelier_Tracks[4] = {"YIA_ghost_chandelier_joint", "YIA_ghost_chandelier_nullA_joint", "YIA_ghost_chandelier_nullB_joint", 0};
const void *const kYIA_ghost_Extra[6] = {"YIA_ghost_candle_joint", kYIA_ghost_candle_Tracks, "YIA_ghost_chandelier_joint", kYIA_ghost_chandelier_Tracks, 0, 0};
const void *const kYIA_ghost_Names[11] = {"YIA_a_ghost_UV_joint", "YIA_ghost_fire_f_joint", "YIA_ghost_fire_e_joint", "YIA_ghost_fire_d_joint", "YIA_ghost_fire_c_joint", "YIA_ghost_fire_b_joint", "YIA_ghost_fire_a_joint", "YIA_ghost_chandelier_a_joint", "YIA_ghost_a_a_joint", "YIA_ghost_a_b_joint", 0};
const TrackKey kYIA_gondola_a_chara_Tracks3[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gondola_a_chara_Tracks[9] = {0, 0, 0, kYIA_gondola_a_chara_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kYIA_gondola_a_egg_Tracks4[3] = { { 0, 0, 0.0f }, { 360, 0, 1440.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gondola_a_egg_Tracks[9] = {0, 0, 0, 0, kYIA_gondola_a_egg_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_gondola_star_Tracks4[3] = { { 0, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gondola_star_Tracks[9] = {0, 0, 0, 0, kYIA_gondola_star_Tracks4, 0, 0, 0, 0};
const TrackKey kYIA_gondola_kasa_Tracks4[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
const void *const kYIA_gondola_kasa_Tracks[9] = {0, 0, 0, 0, kYIA_gondola_kasa_Tracks4, 0, 0, 0, 0};
const void *const kYIA_gondola_Joints[54] = {"YIA_gondola_a_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_b_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_c_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_d_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_e_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_f_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_g_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_h_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_i_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_j_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_k_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_l_chara_joint", kYIA_gondola_a_chara_Tracks, "YIA_gondola_a_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_b_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_c_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_d_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_e_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_f_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_g_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_h_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_i_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_j_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_k_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_l_egg_joint", kYIA_gondola_a_egg_Tracks, "YIA_gondola_star_joint", kYIA_gondola_star_Tracks, "YIA_gondola_kasa_joint", kYIA_gondola_kasa_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_train_a_mini_a_Tracks5[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_mini_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_train_a_mini_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_train_a_mini_b_Tracks5[4] = { { 0, 0, -5.0f }, { 21, 0, 5.0f }, { 42, 0, -5.0f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_mini_b_Tracks[9] = {0, 0, 0, 0, 0, kYIA_train_a_mini_b_Tracks5, 0, 0, 0};
const TrackKey kYIA_train_a_smoke_a_Tracks0[7] = { { 0, 0, 7.19f }, { 27, 0, 40.0f }, { 28, 0, -0.74f }, { 34, 0, 0.79f }, { 39, 0, 4.01f }, { 42, 0, 7.19f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_smoke_a_Tracks[9] = {kYIA_train_a_smoke_a_Tracks0, 0, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_train_a_smoke_aa_Tracks6[7] = { { 0, 0, 2.41f }, { 7, 0, 2.89f }, { 27, 0, 2.24f }, { 28, 0, 0.6f }, { 36, 0, 2.03f }, { 42, 0, 2.41f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_smoke_aa_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_train_a_smoke_aa_Tracks6, kYIA_train_a_smoke_aa_Tracks6, 0};
const TrackKey kYIA_train_a_smoke_b_Tracks0[7] = { { 0, 0, 23.38f }, { 13, 0, 40.0f }, { 14, 0, -2.16f }, { 20, 0, -0.63f }, { 25, 0, 2.59f }, { 42, 0, 23.38f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_smoke_b_Tracks[9] = {kYIA_train_a_smoke_b_Tracks0, 0, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_train_a_smoke_bb_Tracks6[7] = { { 0, 0, 2.57f }, { 13, 0, 2.24f }, { 14, 0, 0.6f }, { 21, 0, 2.36f }, { 29, 0, 2.89f }, { 42, 0, 2.57f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_smoke_bb_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_train_a_smoke_bb_Tracks6, kYIA_train_a_smoke_bb_Tracks6, 0};
const TrackKey kYIA_train_a_smoke_c_Tracks0[6] = { { 0, 0, -1.62f }, { 7, 0, -0.08f }, { 12, 0, 3.13f }, { 41, 0, 40.0f }, { 42, 0, -1.62f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_smoke_c_Tracks[9] = {kYIA_train_a_smoke_c_Tracks0, 0, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_train_a_smoke_cc_Tracks6[6] = { { 0, 0, 0.6f }, { 7, 0, 2.36f }, { 14, 0, 2.89f }, { 41, 0, 2.45f }, { 42, 0, 0.6f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_smoke_cc_Tracks[9] = {0, 0, 0, 0, 0, 0, kYIA_train_a_smoke_cc_Tracks6, kYIA_train_a_smoke_cc_Tracks6, 0};
const TrackKey kYIA_train_a_train_a_Tracks5[4] = { { 0, 0, 0.0f }, { 11, 0, -25.0f }, { 21, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_train_a_Tracks[9] = {0, 0, 0, 0, 0, kYIA_train_a_train_a_Tracks5, 0, 0, 0};
const TrackKey kYIA_train_a_train_b_Tracks7[5] = { { 0, 0, 0.75f }, { 1, 0, 1.1f }, { 13, 0, 0.58f }, { 14, 0, 0.75f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_train_b_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_train_a_train_b_Tracks7, 0};
const TrackKey kYIA_train_a_train_Tracks5[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_train_Tracks[9] = {0, 0, 0, 0, 0, kYIA_train_a_train_Tracks5, 0, 0, 0};
const TrackKey kYIA_train_a_Tracks0[3] = { { 0, 0, 6059.06f }, { 420, 0, 9551.32f }, { -1, 0, 0.0f } };
const TrackKey kYIA_train_a_Tracks2[3] = { { 0, 0, 3585.2f }, { 420, 0, -19236.99f }, { -1, 0, 0.0f } };
const void *const kYIA_train_a_Tracks[9] = {kYIA_train_a_Tracks0, 0, kYIA_train_a_Tracks2, 0, 0, 0, 0, 0, 0};
const void *const kYIA_train_a_Joints[26] = {"YIA_train_a_mini_a_joint", kYIA_train_a_mini_a_Tracks, "YIA_train_a_mini_b_joint", kYIA_train_a_mini_b_Tracks, "YIA_train_a_smoke_a_joint", kYIA_train_a_smoke_a_Tracks, "YIA_train_a_smoke_aa_joint", kYIA_train_a_smoke_aa_Tracks, "YIA_train_a_smoke_b_joint", kYIA_train_a_smoke_b_Tracks, "YIA_train_a_smoke_bb_joint", kYIA_train_a_smoke_bb_Tracks, "YIA_train_a_smoke_c_joint", kYIA_train_a_smoke_c_Tracks, "YIA_train_a_smoke_cc_joint", kYIA_train_a_smoke_cc_Tracks, "YIA_train_a_train_a_joint", kYIA_train_a_train_a_Tracks, "YIA_train_a_train_b_joint", kYIA_train_a_train_b_Tracks, "YIA_train_a_train_joint", kYIA_train_a_train_Tracks, "YIA_train_a_joint", kYIA_train_a_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_train_b_Tracks0[5] = { { 0, 0, 4741.42f }, { 192, 0, -4623.19f }, { 360, 0, -12816.32f }, { 420, 0, -13071.54f }, { -1, 0, 0.0f } };
const TrackKey kYIA_train_b_Tracks2[5] = { { 0, 0, -23849.24f }, { 182, 0, -22426.24f }, { 311, 0, -15045.97f }, { 420, 0, -5436.3f }, { -1, 0, 0.0f } };
const TrackKey kYIA_train_b_Tracks4[5] = { { 0, 0, 8.02f }, { 161, 0, 14.0f }, { 214, 0, 53.89f }, { 420, 0, 88.12f }, { -1, 0, 0.0f } };
const void *const kYIA_train_b_Tracks[9] = {kYIA_train_b_Tracks0, 0, kYIA_train_b_Tracks2, 0, kYIA_train_b_Tracks4, 0, 0, 0, 0};
const void *const kYIA_train_b_Joints[26] = {"YIA_train_b_mini_a_joint", kYIA_train_a_mini_a_Tracks, "YIA_train_b_mini_b_joint", kYIA_train_a_mini_b_Tracks, "YIA_train_b_smoke_a_joint", kYIA_train_a_smoke_a_Tracks, "YIA_train_b_smoke_aa_joint", kYIA_train_a_smoke_aa_Tracks, "YIA_train_b_smoke_b_joint", kYIA_train_a_smoke_b_Tracks, "YIA_train_b_smoke_bb_joint", kYIA_train_a_smoke_bb_Tracks, "YIA_train_b_smoke_c_joint", kYIA_train_a_smoke_c_Tracks, "YIA_train_b_smoke_cc_joint", kYIA_train_a_smoke_cc_Tracks, "YIA_train_b_train_a_joint", kYIA_train_a_train_a_Tracks, "YIA_train_b_train_b_joint", kYIA_train_a_train_b_Tracks, "YIA_train_b_train_joint", kYIA_train_a_train_Tracks, "YIA_train_b_joint", kYIA_train_b_Tracks, 0, lbl_803C72D8};
const TrackKey kYIA_startB_s_Tracks1[22] = { { 0, 0, 1488.01f }, { 11, 0, 1488.65f }, { 20, 0, 1490.15f }, { 42, 0, 1499.92f }, { 49, 0, 1501.41f }, { 60, 0, 1501.97f }, { 71, 0, 1501.55f }, { 78, 0, 1500.1f }, { 101, 0, 1490.19f }, { 110, 0, 1488.58f }, { 120, 0, 1488.01f }, { 130, 0, 1488.53f }, { 139, 0, 1489.87f }, { 162, 0, 1496.26f }, { 170, 0, 1497.48f }, { 180, 0, 1497.91f }, { 190, 0, 1497.48f }, { 198, 0, 1496.31f }, { 218, 0, 1490.24f }, { 228, 0, 1488.56f }, { 240, 0, 1488.01f }, { -1, 0, 0.0f } };
const void *const kYIA_startB_s_Tracks[9] = {0, kYIA_startB_s_Tracks1, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kYIA_startB_c_Tracks7[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_startB_c_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_startB_c_Tracks7, 0};
const TrackKey kYIA_startB_b_Tracks7[12] = { { 0, 0, 0.9f }, { 15, 0, 0.9f }, { 30, 0, 0.91f }, { 90, 0, 0.99f }, { 105, 0, 1.0f }, { 120, 0, 1.0f }, { 135, 0, 1.0f }, { 150, 0, 0.99f }, { 210, 0, 0.91f }, { 225, 0, 0.9f }, { 240, 0, 0.9f }, { -1, 0, 0.0f } };
const void *const kYIA_startB_b_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_startB_b_Tracks7, 0};
const TrackKey kYIA_startB_a_Tracks7[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
const void *const kYIA_startB_a_Tracks[9] = {0, 0, 0, 0, 0, 0, 0, kYIA_startB_a_Tracks7, 0};
const void *const kYIA_startB_Joints[10] = {"YIA_startB_a_joint", kYIA_startB_a_Tracks, "YIA_startB_b_joint", kYIA_startB_b_Tracks, "YIA_startB_c_joint", kYIA_startB_c_Tracks, "YIA_startB_s_joint", kYIA_startB_s_Tracks, 0, lbl_803C72D8};
const DinoMotionFile kDinoMotionFiles[23] = {
    { "YIA_booB_a.dat", kYIA_booB_a_Joints, kYIA_booB_a_Extra, 0 },
    { "YIA_booB_b.dat", kYIA_booB_b_Joints, kYIA_booB_b_Extra, 0 },
    { "YIA_booB_c.dat", kYIA_booB_c_Joints, kYIA_booB_c_Extra, 0 },
    { "YIA_cake.dat", kYIA_cake_Joints, 0, 0 },
    { "YIA_cakeB_a.dat", kYIA_cakeB_a_Joints, 0, 0 },
    { "YIA_cakeB_b.dat", kYIA_cakeB_b_Joints, 0, 0 },
    { "YIA_circus_a.dat", kYIA_circus_a_Joints, 0, 0 },
    { "YIA_circus_b.dat", kYIA_circus_b_Joints, 0, 0 },
    { "YIA_egg_a.dat", kYIA_egg_a_Joints, 0, 0 },
    { "YIA_egg_b.dat", kYIA_egg_b_Joints, 0, 0 },
    { "YIA_eggB.dat", kYIA_eggB_Joints, kYIA_eggB_Extra, 0 },
    { "YIA_kanransya.dat", kYIA_kanransya_Joints, kYIA_kanransya_Extra, 0 },
    { "YIA_ghost.dat", kYIA_ghost_Joints, kYIA_ghost_Extra, kYIA_ghost_Names },
    { "YIA_gear.dat", kYIA_gear_Joints, 0, 0 },
    { "YIA_gearB_a.dat", kYIA_gearB_a_Joints, 0, 0 },
    { "YIA_gearB_b.dat", kYIA_gearB_b_Joints, 0, 0 },
    { "YIA_gondola.dat", kYIA_gondola_Joints, 0, 0 },
    { "YIA_startB.dat", kYIA_startB_Joints, 0, 0 },
    { "YIA_train_a.dat", kYIA_train_a_Joints, 0, 0 },
    { "YIA_train_b.dat", kYIA_train_b_Joints, 0, 0 },
    { "YIA_viking.dat", kYIA_viking_Joints, 0, 0 },
    { "YIA_waterfall.dat", kYIA_waterfall_Joints, 0, lbl_806DB3E0 },
    { 0, 0, 0, 0 }
};
const TrackKey kDNA_airship_a_Tracks0[10] = { { 0, 0, 2502.95f }, { 562, 0, 768.05f }, { 1125, 0, 616.48f }, { 1612, 0, 934.33f }, { 2250, 0, 2502.95f }, { 2737, 0, 4448.04f }, { 3225, 0, 4593.63f }, { 3787, 0, 3681.13f }, { 4500, 0, 2502.95f }, { -1, 0, 0.0f } };
const TrackKey kDNA_airship_a_Tracks1[10] = { { 0, 0, 325.0f }, { 562, 0, 400.0f }, { 1125, 0, 325.0f }, { 1612, 0, 400.0f }, { 2250, 0, 325.0f }, { 2737, 0, 400.0f }, { 3225, 0, 325.0f }, { 3787, 0, 400.0f }, { 4500, 0, 325.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_airship_a_Tracks2[10] = { { 0, 0, -7607.42f }, { 562, 0, -7386.14f }, { 1125, 0, -4045.66f }, { 1612, 0, -814.21f }, { 2250, 0, -1118.24f }, { 2737, 0, -1991.44f }, { 3225, 0, -4048.16f }, { 3787, 0, -6569.66f }, { 4500, 0, -7607.42f }, { -1, 0, 0.0f } };
const TrackKey kDNA_airship_a_Tracks4[15] = { { 0, 0, -90.0f }, { 300, 0, -90.0f }, { 562, 0, -39.77f }, { 725, 0, 0.0f }, { 1125, 0, 0.0f }, { 1425, 0, 0.0f }, { 1612, 0, 61.14f }, { 1950, 0, 110.5f }, { 2250, 0, 110.5f }, { 2550, 0, 110.5f }, { 2737, 0, 145.61f }, { 2925, 0, 180.0f }, { 3225, 0, 180.0f }, { 4500, 0, 270.0f }, { -1, 0, 0.0f } };
const void *const kDNA_airship_a_Tracks[9] = {kDNA_airship_a_Tracks0, kDNA_airship_a_Tracks1, kDNA_airship_a_Tracks2, 0, kDNA_airship_a_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_a_Tracks5[4] = { { 0, 0, 20.0f }, { 125, 0, -20.0f }, { 250, 0, 20.0f }, { -1, 0, 0.0f } };
const void *const kDNA_a_Tracks[9] = {0, 0, 0, 0, 0, kDNA_a_Tracks5, 0, 0, 0};
const TrackKey kDNA_b_Tracks5[3] = { { 0, 0, 0.0f }, { 4500, 0, 27000.0f }, { -1, 0, 0.0f } };
const void *const kDNA_b_Tracks[9] = {0, 0, 0, 0, 0, kDNA_b_Tracks5, 0, 0, 0};
const void *const kDNA_airship_as_Joints[10] = {"DNA_airship_a_joint", kDNA_airship_a_Tracks, "DNA_a_joint", kDNA_a_Tracks, "DNA_b_joint", kDNA_b_Tracks, "DNA_c_joint", kDNA_b_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_a1_a_Tracks3[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a1_a_Tracks[9] = {0, 0, 0, kDNA_dino_a1_a_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a1_b_Tracks3[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a1_b_Tracks[9] = {0, 0, 0, kDNA_dino_a1_b_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a1_c_Tracks3[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a1_c_Tracks[9] = {0, 0, 0, kDNA_dino_a1_c_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a1_d_Tracks3[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a1_d_Tracks[9] = {0, 0, 0, kDNA_dino_a1_d_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a2_a_Tracks3[10] = { { 0, 0, 0.0f }, { 30, 0, 6.0f }, { 60, 0, -20.0f }, { 140, 0, -25.0f }, { 220, 0, -20.0f }, { 240, 0, 0.0f }, { 260, 0, 6.0f }, { 285, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a2_a_Tracks[9] = {0, 0, 0, kDNA_dino_a2_a_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a2_b_Tracks3[11] = { { 0, 0, 0.0f }, { 30, 0, -8.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, 0.0f }, { 260, 0, 4.0f }, { 280, 0, 4.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a2_b_Tracks[9] = {0, 0, 0, kDNA_dino_a2_b_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a2_c_Tracks3[11] = { { 0, 0, 0.0f }, { 30, 0, -6.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, -3.0f }, { 260, 0, 3.0f }, { 280, 0, 3.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a2_c_Tracks[9] = {0, 0, 0, kDNA_dino_a2_c_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a2_d_Tracks3[12] = { { 0, 0, 3.0f }, { 30, 0, 0.0f }, { 100, 0, 28.0f }, { 120, 0, 32.0f }, { 140, 0, 16.0f }, { 180, 0, 32.0f }, { 220, 0, 32.0f }, { 270, 0, 0.0f }, { 300, 0, 0.0f }, { 330, 0, 6.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a2_d_Tracks[9] = {0, 0, 0, kDNA_dino_a2_d_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a2_e_Tracks3[11] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, 6.0f }, { 120, 0, 35.0f }, { 150, 0, 35.0f }, { 170, 0, 0.0f }, { 190, 0, 32.0f }, { 200, 0, 32.0f }, { 230, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_a2_e_Tracks1[8] = { { 0, 0, -3.0f }, { 30, 0, 0.8f }, { 60, 0, -3.0f }, { 240, 0, -3.0f }, { 260, 0, 0.8f }, { 285, 0, -3.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a2_e_Tracks[9] = {0, kDNA_dino_a2_e_Tracks1, 0, kDNA_dino_a2_e_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a2_f_Tracks3[12] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, -40.0f }, { 120, 0, -10.0f }, { 150, 0, -10.0f }, { 170, 0, -36.0f }, { 190, 0, -12.0f }, { 210, 0, -36.0f }, { 220, 0, -36.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a2_f_Tracks[9] = {0, kDNA_dino_a2_e_Tracks1, 0, kDNA_dino_a2_f_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a3_a_Tracks3[6] = { { 0, 0, -1.0f }, { 120, 0, 0.0f }, { 180, 0, 3.0f }, { 240, 0, 0.0f }, { 360, 0, -1.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a3_a_Tracks[9] = {0, 0, 0, kDNA_dino_a3_a_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a3_b_Tracks3[6] = { { 0, 0, -2.5f }, { 120, 0, 0.0f }, { 180, 0, 9.0f }, { 240, 0, 0.0f }, { 360, 0, -2.5f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a3_b_Tracks[9] = {0, 0, 0, kDNA_dino_a3_b_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a3_c_Tracks3[6] = { { 0, 0, -7.0f }, { 120, 0, -6.0f }, { 180, 0, -3.0f }, { 240, 0, -6.0f }, { 360, 0, -7.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_a3_c_Tracks4[6] = { { 0, 0, 9.0f }, { 120, 0, 16.0f }, { 180, 0, 16.0f }, { 240, 0, 9.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a3_c_Tracks[9] = {0, 0, 0, kDNA_dino_a3_c_Tracks3, kDNA_dino_a3_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_a3_d_Tracks3[10] = { { 0, 0, 0.0f }, { 120, 0, 0.0f }, { 180, 0, 25.0f }, { 210, 0, 3.0f }, { 280, 0, 0.0f }, { 300, 0, 9.0f }, { 320, 0, 0.0f }, { 340, 0, 9.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a3_d_Tracks[9] = {0, 0, 0, kDNA_dino_a3_d_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_al_a_Tracks6[4] = { { 0, 0, 2.2f }, { 60, 0, 1.5f }, { 90, 0, 2.2f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_al_a_Tracks[9] = {0, 0, 0, 0, 0, 0, kDNA_dino_al_a_Tracks6, kDNA_dino_al_a_Tracks6, 0};
const void *const kDNA_dino_al_Joints[46] = {"DNA_dino_a1_a_joint", kDNA_dino_a1_a_Tracks, "DNA_dino_a1_b_joint", kDNA_dino_a1_b_Tracks, "DNA_dino_a1_c_joint", kDNA_dino_a1_c_Tracks, "DNA_dino_a1_d_joint", kDNA_dino_a1_d_Tracks, "DNA_dino_a2_a_joint", kDNA_dino_a2_a_Tracks, "DNA_dino_a2_b_joint", kDNA_dino_a2_b_Tracks, "DNA_dino_a2_c_joint", kDNA_dino_a2_c_Tracks, "DNA_dino_a2_d_joint", kDNA_dino_a2_d_Tracks, "DNA_dino_a2_e_joint", kDNA_dino_a2_e_Tracks, "DNA_dino_a2_f_joint", kDNA_dino_a2_f_Tracks, "DNA_dino_a3_a_joint", kDNA_dino_a3_a_Tracks, "DNA_dino_a3_b_joint", kDNA_dino_a3_b_Tracks, "DNA_dino_a3_c_joint", kDNA_dino_a3_c_Tracks, "DNA_dino_a3_d_joint", kDNA_dino_a3_d_Tracks, "DNA_dino_al_a_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_b_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_c_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_d_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_e_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_f_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_g_joint", kDNA_dino_al_a_Tracks, "DNA_dino_al_h_joint", kDNA_dino_al_a_Tracks, 0, lbl_803C72D8};
const void *const kDNA_dino_alr_Joints[38] = {"DNA_dino_a1_a_joint", kDNA_dino_a1_a_Tracks, "DNA_dino_a1_b_joint", kDNA_dino_a1_b_Tracks, "DNA_dino_a1_c_joint", kDNA_dino_a1_c_Tracks, "DNA_dino_a1_d_joint", kDNA_dino_a1_d_Tracks, "DNA_dino_a2_a_joint", kDNA_dino_a2_a_Tracks, "DNA_dino_a2_b_joint", kDNA_dino_a2_b_Tracks, "DNA_dino_a2_c_joint", kDNA_dino_a2_c_Tracks, "DNA_dino_a2_d_joint", kDNA_dino_a2_d_Tracks, "DNA_dino_a2_e_joint", kDNA_dino_a2_e_Tracks, "DNA_dino_a2_f_joint", kDNA_dino_a2_f_Tracks, "DNA_dino_a3_a_joint", kDNA_dino_a3_a_Tracks, "DNA_dino_a3_b_joint", kDNA_dino_a3_b_Tracks, "DNA_dino_a3_c_joint", kDNA_dino_a3_c_Tracks, "DNA_dino_a3_d_joint", kDNA_dino_a3_d_Tracks, "DNA_dino_alr_a_joint", kDNA_dino_al_a_Tracks, "DNA_dino_alr_b_joint", kDNA_dino_al_a_Tracks, "DNA_dino_alr_c_joint", kDNA_dino_al_a_Tracks, "DNA_dino_alr_d_joint", kDNA_dino_al_a_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_a4_a_Tracks3[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a4_a_Tracks[21] = {0, 0, 0, kDNA_dino_a4_a_Tracks3, 0, 0, 0, 0, 0, 0, (const void *)0x41100000, (const void *)0x3C0000, 0, (const void *)0xB40000, (const void *)0xC0200000, (const void *)0x12C0000, 0, (const void *)0x1680000, (const void *)0x41100000, (const void *)0xFFFF0000, 0};
const void *const kDNA_dino_a4_b_Tracks[9] = {0, 0, 0, kDNA_dino_a4_a_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a4_c_Tracks3[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_a4_c_Tracks4[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a4_c_Tracks[9] = {0, 0, 0, kDNA_dino_a4_c_Tracks3, kDNA_dino_a4_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_a4_d_Tracks3[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a4_d_Tracks[9] = {0, 0, 0, kDNA_dino_a4_d_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a5_a_Tracks3[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a5_a_Tracks[9] = {0, 0, 0, kDNA_dino_a5_a_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a5_b_Tracks3[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a5_b_Tracks[9] = {0, 0, 0, kDNA_dino_a5_b_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_a5_c_Tracks3[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_a5_c_Tracks4[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a5_c_Tracks[9] = {0, 0, 0, kDNA_dino_a5_c_Tracks3, kDNA_dino_a5_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_a5_d_Tracks3[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a5_d_Tracks[9] = {0, 0, 0, kDNA_dino_a5_d_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_as_a_Tracks6[4] = { { 0, 0, 4.4f }, { 60, 0, 2.4f }, { 90, 0, 4.4f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_as_a_Tracks[9] = {0, 0, 0, 0, 0, 0, kDNA_dino_as_a_Tracks6, kDNA_dino_as_a_Tracks6, 0};
const void *const kDNA_dino_as_Joints[54] = {"DNA_dino_a1_a_joint", kDNA_dino_a1_a_Tracks, "DNA_dino_a1_b_joint", kDNA_dino_a1_b_Tracks, "DNA_dino_a1_c_joint", kDNA_dino_a1_c_Tracks, "DNA_dino_a1_d_joint", kDNA_dino_a1_d_Tracks, "DNA_dino_a2_a_joint", kDNA_dino_a2_a_Tracks, "DNA_dino_a2_b_joint", kDNA_dino_a2_b_Tracks, "DNA_dino_a2_c_joint", kDNA_dino_a2_c_Tracks, "DNA_dino_a2_d_joint", kDNA_dino_a2_d_Tracks, "DNA_dino_a2_e_joint", kDNA_dino_a2_e_Tracks, "DNA_dino_a2_f_joint", kDNA_dino_a2_f_Tracks, "DNA_dino_a3_a_joint", kDNA_dino_a3_a_Tracks, "DNA_dino_a3_b_joint", kDNA_dino_a3_b_Tracks, "DNA_dino_a3_c_joint", kDNA_dino_a3_c_Tracks, "DNA_dino_a3_d_joint", kDNA_dino_a3_d_Tracks, "DNA_dino_a4_a_joint", kDNA_dino_a4_a_Tracks, "DNA_dino_a4_b_joint", kDNA_dino_a4_b_Tracks, "DNA_dino_a4_c_joint", kDNA_dino_a4_c_Tracks, "DNA_dino_a4_d_joint", kDNA_dino_a4_d_Tracks, "DNA_dino_a5_a_joint", kDNA_dino_a5_a_Tracks, "DNA_dino_a5_b_joint", kDNA_dino_a5_b_Tracks, "DNA_dino_a5_c_joint", kDNA_dino_a5_c_Tracks, "DNA_dino_a5_d_joint", kDNA_dino_a5_d_Tracks, "DNA_dino_as_a_joint", kDNA_dino_as_a_Tracks, "DNA_dino_as_b_joint", kDNA_dino_as_a_Tracks, "DNA_dino_as_c_joint", kDNA_dino_as_a_Tracks, "DNA_dino_as_d_joint", kDNA_dino_as_a_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_a4_c_Tracks24[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, -12.0f }, { 300, 0, -12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_a4_c_Tracks2[9] = {0, 0, 0, kDNA_dino_a4_c_Tracks3, kDNA_dino_a4_c_Tracks24, 0, 0, 0, 0};
const void *const kDNA_dino_asr_Joints[54] = {"DNA_dino_a1_a_joint", kDNA_dino_a1_a_Tracks, "DNA_dino_a1_b_joint", kDNA_dino_a1_b_Tracks, "DNA_dino_a1_c_joint", kDNA_dino_a1_c_Tracks, "DNA_dino_a1_d_joint", kDNA_dino_a1_d_Tracks, "DNA_dino_a2_a_joint", kDNA_dino_a2_a_Tracks, "DNA_dino_a2_b_joint", kDNA_dino_a2_b_Tracks, "DNA_dino_a2_c_joint", kDNA_dino_a2_c_Tracks, "DNA_dino_a2_d_joint", kDNA_dino_a2_d_Tracks, "DNA_dino_a2_e_joint", kDNA_dino_a2_e_Tracks, "DNA_dino_a2_f_joint", kDNA_dino_a2_f_Tracks, "DNA_dino_a3_a_joint", kDNA_dino_a3_a_Tracks, "DNA_dino_a3_b_joint", kDNA_dino_a3_b_Tracks, "DNA_dino_a3_c_joint", kDNA_dino_a3_c_Tracks, "DNA_dino_a3_d_joint", kDNA_dino_a3_d_Tracks, "DNA_dino_a4_a_joint", kDNA_dino_a4_a_Tracks, "DNA_dino_a4_b_joint", kDNA_dino_a4_b_Tracks, "DNA_dino_a4_c_joint", kDNA_dino_a4_c_Tracks2, "DNA_dino_a4_d_joint", kDNA_dino_a4_d_Tracks, "DNA_dino_a5_a_joint", kDNA_dino_a5_a_Tracks, "DNA_dino_a5_b_joint", kDNA_dino_a5_b_Tracks, "DNA_dino_a5_c_joint", kDNA_dino_a4_c_Tracks2, "DNA_dino_a5_d_joint", kDNA_dino_a5_d_Tracks, "DNA_dino_asr_a_joint", kDNA_dino_as_a_Tracks, "DNA_dino_asr_b_joint", kDNA_dino_as_a_Tracks, "DNA_dino_asr_c_joint", kDNA_dino_as_a_Tracks, "DNA_dino_asr_d_joint", kDNA_dino_as_a_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_c_a_Tracks0[37] = { { 0, 0, 4881.12f }, { 60, 0, 4629.21f }, { 120, 0, 4336.29f }, { 180, 0, 4080.42f }, { 240, 0, 3974.32f }, { 300, 0, 3952.59f }, { 360, 0, 3745.03f }, { 420, 0, 3378.43f }, { 480, 0, 2936.68f }, { 540, 0, 2534.54f }, { 600, 0, 2138.3f }, { 660, 0, 1687.48f }, { 720, 0, 1235.7f }, { 780, 0, 799.54f }, { 840, 0, 550.14f }, { 900, 0, 600.9f }, { 960, 0, 1001.71f }, { 1020, 0, 1368.98f }, { 1080, 0, 1588.86f }, { 1140, 0, 1818.83f }, { 1200, 0, 2182.71f }, { 1260, 0, 2589.52f }, { 1320, 0, 3021.02f }, { 1380, 0, 3462.31f }, { 1440, 0, 3857.79f }, { 1500, 0, 4168.74f }, { 1560, 0, 4344.89f }, { 1620, 0, 4343.12f }, { 1680, 0, 4216.3f }, { 1740, 0, 4035.72f }, { 1800, 0, 3920.68f }, { 1860, 0, 4051.59f }, { 1920, 0, 4435.8f }, { 1980, 0, 4838.84f }, { 2040, 0, 4945.42f }, { 2070, 0, 4881.12f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_c_a_Tracks1[37] = { { 0, 0, 519.07f }, { 60, 0, 600.19f }, { 120, 0, 483.28f }, { 180, 0, 187.21f }, { 240, 0, 140.09f }, { 300, 0, 199.33f }, { 360, 0, 312.23f }, { 420, 0, 411.65f }, { 480, 0, 496.57f }, { 540, 0, 542.78f }, { 600, 0, 544.26f }, { 660, 0, 494.37f }, { 720, 0, 434.78f }, { 780, 0, 442.03f }, { 840, 0, 557.24f }, { 900, 0, 726.05f }, { 960, 0, 779.57f }, { 1020, 0, 681.24f }, { 1080, 0, 491.28f }, { 1140, 0, 229.14f }, { 1200, 0, 152.54f }, { 1260, 0, 241.24f }, { 1320, 0, 364.99f }, { 1380, 0, 466.76f }, { 1440, 0, 522.08f }, { 1500, 0, 548.7f }, { 1560, 0, 564.09f }, { 1620, 0, 576.61f }, { 1680, 0, 585.22f }, { 1740, 0, 589.37f }, { 1800, 0, 590.0f }, { 1860, 0, 590.0f }, { 1920, 0, 590.0f }, { 1980, 0, 589.69f }, { 2040, 0, 559.03f }, { 2070, 0, 519.07f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_c_a_Tracks2[37] = { { 0, 0, -2858.35f }, { 60, 0, -2490.12f }, { 120, 0, -2154.61f }, { 180, 0, -1788.43f }, { 240, 0, -1347.08f }, { 300, 0, -892.48f }, { 360, 0, -504.8f }, { 420, 0, -249.59f }, { 480, 0, -206.0f }, { 540, 0, -420.82f }, { 600, 0, -653.02f }, { 660, 0, -695.93f }, { 720, 0, -630.66f }, { 780, 0, -736.52f }, { 840, 0, -1094.95f }, { 900, 0, -1507.56f }, { 960, 0, -1658.21f }, { 1020, 0, -1420.48f }, { 1080, 0, -1065.17f }, { 1140, 0, -767.13f }, { 1200, 0, -508.77f }, { 1260, 0, -314.64f }, { 1320, 0, -218.54f }, { 1380, 0, -280.01f }, { 1440, 0, -504.95f }, { 1500, 0, -841.11f }, { 1560, 0, -1262.76f }, { 1620, 0, -1720.68f }, { 1680, 0, -2162.47f }, { 1740, 0, -2586.01f }, { 1800, 0, -3028.8f }, { 1860, 0, -3462.59f }, { 1920, 0, -3688.15f }, { 1980, 0, -3509.52f }, { 2040, 0, -3074.84f }, { 2070, 0, -2858.35f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_a_Tracks[9] = {kDNA_dino_c_a_Tracks0, kDNA_dino_c_a_Tracks1, kDNA_dino_c_a_Tracks2, 0, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_c_b_Tracks4[19] = { { 0, 0, -25.0f }, { 120, 0, -38.0f }, { 240, 0, -15.0f }, { 360, 0, -41.0f }, { 480, 0, -110.0f }, { 600, 0, -100.0f }, { 720, 0, -90.0f }, { 840, 0, -165.0f }, { 960, 0, -280.0f }, { 1080, 0, -333.0f }, { 1200, 0, -296.0f }, { 1320, 0, -275.0f }, { 1440, 0, -235.0f }, { 1560, 0, -190.0f }, { 1680, 0, -160.0f }, { 1800, 0, -172.0f }, { 1920, 0, -275.0f }, { 2070, 0, -385.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_b_Tracks[9] = {0, 0, 0, 0, kDNA_dino_c_b_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_c_c_Tracks5[14] = { { 0, 0, 30.0f }, { 120, 0, 5.0f }, { 240, 0, -30.0f }, { 360, 0, 40.0f }, { 480, 0, 40.0f }, { 600, 0, -15.0f }, { 720, 0, 30.0f }, { 960, 0, 45.0f }, { 1080, 0, 0.0f }, { 1320, 0, -30.0f }, { 1680, 0, -25.0f }, { 1800, 0, 45.0f }, { 2070, 0, 30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_c_Tracks[9] = {0, 0, 0, 0, 0, kDNA_dino_c_c_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_c_d_Tracks3[14] = { { 0, 0, 20.0f }, { 240, 0, 3.0f }, { 360, 0, -6.0f }, { 480, 0, 0.0f }, { 600, 0, 6.0f }, { 720, 0, 9.0f }, { 840, 0, -15.0f }, { 960, 0, 6.0f }, { 1080, 0, 40.0f }, { 1260, 0, -3.0f }, { 1380, 0, -3.0f }, { 1560, 0, 0.0f }, { 1840, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_d_Tracks[9] = {0, 0, 0, kDNA_dino_c_d_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_c_e_Tracks3[6] = { { 0, 0, -4.84f }, { 10, 0, -5.84f }, { 30, 0, 0.0f }, { 75, 0, 4.88f }, { 90, 0, -4.84f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_c_e_Tracks4[6] = { { 0, 0, 7.03f }, { 10, 0, 6.23f }, { 30, 0, 8.53f }, { 75, 0, 6.83f }, { 90, 0, 7.03f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_c_e_Tracks5[6] = { { 0, 0, -34.68f }, { 10, 0, -43.29f }, { 30, 0, 0.0f }, { 75, 0, 35.76f }, { 90, 0, -34.68f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_e_Tracks[9] = {0, 0, 0, kDNA_dino_c_e_Tracks3, kDNA_dino_c_e_Tracks4, kDNA_dino_c_e_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_c_f_Tracks4[6] = { { 0, 0, -7.03f }, { 10, 0, -6.23f }, { 30, 0, -8.53f }, { 75, 0, -6.83f }, { 90, 0, -7.03f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_c_f_Tracks5[6] = { { 0, 0, 34.68f }, { 10, 0, 43.29f }, { 30, 0, 0.0f }, { 75, 0, -35.76f }, { 90, 0, 34.68f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_f_Tracks[9] = {0, 0, 0, kDNA_dino_c_e_Tracks3, kDNA_dino_c_f_Tracks4, kDNA_dino_c_f_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_c_g_Tracks3[5] = { { 0, 0, 4.0f }, { 20, 0, 5.0f }, { 75, 0, -5.0f }, { 90, 0, 4.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_g_Tracks[9] = {0, 0, 0, kDNA_dino_c_g_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_c_h_Tracks3[5] = { { 0, 0, -9.0f }, { 10, 0, -8.5f }, { 65, 0, 0.0f }, { 75, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_c_h_Tracks[9] = {0, 0, 0, kDNA_dino_c_h_Tracks3, 0, 0, 0, 0, 0};
const void *const kDNA_dino_c_Joints[18] = {"DNA_dino_c_a_joint", kDNA_dino_c_a_Tracks, "DNA_dino_c_b_joint", kDNA_dino_c_b_Tracks, "DNA_dino_c_c_joint", kDNA_dino_c_c_Tracks, "DNA_dino_c_d_joint", kDNA_dino_c_d_Tracks, "DNA_dino_c_e_joint", kDNA_dino_c_e_Tracks, "DNA_dino_c_f_joint", kDNA_dino_c_f_Tracks, "DNA_dino_c_g_joint", kDNA_dino_c_g_Tracks, "DNA_dino_c_h_joint", kDNA_dino_c_h_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_d1_a_Tracks0[6] = { { 0, 0, 3466.76f }, { 120, 0, 3410.02f }, { 240, 0, 3392.04f }, { 360, 0, 3449.63f }, { 480, 0, 3466.76f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d1_a_Tracks2[6] = { { 0, 0, -4794.62f }, { 120, 0, -4882.88f }, { 240, 0, -4790.65f }, { 360, 0, -4725.39f }, { 480, 0, -4794.62f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_a_Tracks[9] = {kDNA_dino_d1_a_Tracks0, 0, kDNA_dino_d1_a_Tracks2, 0, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_b_Tracks1[6] = { { 0, 0, -5.0f }, { 120, 0, -15.89f }, { 240, 0, -5.0f }, { 360, 0, -15.89f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_b_Tracks[9] = {0, kDNA_dino_d1_b_Tracks1, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_c_Tracks3[6] = { { 0, 0, 33.0f }, { 120, 0, 35.0f }, { 240, 0, 33.0f }, { 360, 0, 35.0f }, { 480, 0, 33.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d1_c_Tracks4[6] = { { 0, 0, 5.0f }, { 120, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 5.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_c_Tracks[9] = {0, 0, 0, kDNA_dino_d1_c_Tracks3, kDNA_dino_d1_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_d_Tracks3[6] = { { 0, 0, 18.0f }, { 120, 0, 20.0f }, { 240, 0, 18.0f }, { 360, 0, 20.0f }, { 480, 0, 18.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_d_Tracks[9] = {0, 0, 0, kDNA_dino_d1_d_Tracks3, kDNA_dino_d1_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_f_Tracks5[6] = { { 0, 0, -5.0f }, { 120, 0, 5.0f }, { 240, 0, 0.0f }, { 360, 0, -5.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_f_Tracks[9] = {0, 0, 0, 0, 0, kDNA_dino_d1_f_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_d1_g_Tracks3[8] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, 15.0f }, { 180, 0, 3.0f }, { 240, 0, 3.0f }, { 330, 0, 15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_g_Tracks[9] = {0, 0, 0, kDNA_dino_d1_g_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_h_Tracks3[6] = { { 0, 0, 40.0f }, { 120, 0, 55.0f }, { 260, 0, 40.0f }, { 360, 0, 55.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_h_Tracks[9] = {0, 0, 0, kDNA_dino_d1_h_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_i_Tracks3[6] = { { 0, 0, -10.0f }, { 120, 0, 0.0f }, { 240, 0, -10.0f }, { 360, 0, 0.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_i_Tracks[9] = {0, 0, 0, kDNA_dino_d1_i_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_j_Tracks3[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_j_Tracks[9] = {0, 0, 0, kDNA_dino_d1_j_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_k_Tracks3[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_k_Tracks[9] = {0, 0, 0, kDNA_dino_d1_k_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_l_Tracks3[6] = { { 0, 0, -20.0f }, { 120, 0, 15.0f }, { 240, 0, -20.0f }, { 360, 0, 5.0f }, { 480, 0, -20.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_l_Tracks[9] = {0, 0, 0, kDNA_dino_d1_l_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d1_m_Tracks3[6] = { { 0, 0, 15.0f }, { 120, 0, -20.0f }, { 240, 0, 20.0f }, { 360, 0, -30.0f }, { 480, 0, 15.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d1_m_Tracks[9] = {0, 0, 0, kDNA_dino_d1_m_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_a_Tracks0[6] = { { 0, 0, 1998.32f }, { 120, 0, 1931.52f }, { 240, 0, 1902.89f }, { 360, 0, 1980.32f }, { 480, 0, 1998.32f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d2_a_Tracks2[6] = { { 0, 0, -5454.22f }, { 120, 0, -5497.16f }, { 240, 0, -5382.65f }, { 360, 0, -5351.63f }, { 480, 0, -5454.22f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d2_a_Tracks4[5] = { { 0, 0, 135.0f }, { 120, 0, 145.0f }, { 360, 0, 125.0f }, { 480, 0, 135.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_a_Tracks[9] = {kDNA_dino_d2_a_Tracks0, 0, kDNA_dino_d2_a_Tracks2, 0, kDNA_dino_d2_a_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_b_Tracks1[6] = { { 0, 0, 0.0f }, { 120, 0, 15.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_b_Tracks[9] = {0, kDNA_dino_d2_b_Tracks1, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_c_Tracks3[5] = { { 0, 0, 40.0f }, { 300, 0, 35.0f }, { 360, 0, 35.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d2_c_Tracks4[5] = { { 0, 0, -5.0f }, { 300, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_c_Tracks[9] = {0, 0, 0, kDNA_dino_d2_c_Tracks3, kDNA_dino_d2_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_d_Tracks3[7] = { { 0, 0, 20.0f }, { 120, 0, 25.0f }, { 180, 0, 25.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d2_d_Tracks4[5] = { { 0, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_d_Tracks[9] = {0, 0, 0, kDNA_dino_d2_d_Tracks3, kDNA_dino_d2_d_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_e_Tracks3[7] = { { 0, 0, 20.0f }, { 120, 0, 23.0f }, { 180, 0, 23.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_e_Tracks[9] = {0, 0, 0, kDNA_dino_d2_e_Tracks3, kDNA_dino_d2_d_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_f_Tracks3[6] = { { 0, 0, -75.0f }, { 120, 0, -75.0f }, { 240, 0, -55.0f }, { 360, 0, -55.0f }, { 480, 0, -75.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d2_f_Tracks4[6] = { { 0, 0, -15.0f }, { 120, 0, 10.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { 480, 0, -15.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_d2_f_Tracks5[5] = { { 0, 0, 0.0f }, { 240, 0, 20.0f }, { 360, 0, -10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_f_Tracks[9] = {0, 0, 0, kDNA_dino_d2_f_Tracks3, kDNA_dino_d2_f_Tracks4, kDNA_dino_d2_f_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_d2_g_Tracks3[8] = { { 0, 0, 22.0f }, { 62, 0, 5.0f }, { 120, 0, 22.0f }, { 180, 0, 0.0f }, { 240, 0, 3.0f }, { 420, 0, 0.0f }, { 480, 0, 22.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_g_Tracks[9] = {0, 0, 0, kDNA_dino_d2_g_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_h_Tracks3[6] = { { 0, 0, 55.0f }, { 120, 0, 45.0f }, { 240, 0, 55.0f }, { 360, 0, 40.0f }, { 480, 0, 55.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_h_Tracks[9] = {0, 0, 0, kDNA_dino_d2_h_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_i_Tracks3[6] = { { 0, 0, 0.0f }, { 120, 0, -15.0f }, { 240, 0, 0.0f }, { 360, 0, -15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_i_Tracks[9] = {0, 0, 0, kDNA_dino_d2_i_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_j_Tracks3[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_j_Tracks[9] = {0, 0, 0, kDNA_dino_d2_j_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_k_Tracks3[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_k_Tracks[9] = {0, 0, 0, kDNA_dino_d2_k_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_l_Tracks3[7] = { { 0, 0, 25.0f }, { 30, 0, 30.0f }, { 120, 0, -10.0f }, { 240, 0, 5.0f }, { 390, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_l_Tracks[9] = {0, 0, 0, kDNA_dino_d2_l_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_d2_m_Tracks3[6] = { { 0, 0, 25.0f }, { 120, 0, -15.0f }, { 240, 0, 10.0f }, { 360, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_d2_m_Tracks[9] = {0, 0, 0, kDNA_dino_d2_m_Tracks3, 0, 0, 0, 0, 0};
const void *const kDNA_dino_d_Joints[54] = {"DNA_dino_d1_a_joint", kDNA_dino_d1_a_Tracks, "DNA_dino_d1_b_joint", kDNA_dino_d1_b_Tracks, "DNA_dino_d1_c_joint", kDNA_dino_d1_c_Tracks, "DNA_dino_d1_d_joint", kDNA_dino_d1_d_Tracks, "DNA_dino_d1_e_joint", kDNA_dino_d1_d_Tracks, "DNA_dino_d1_f_joint", kDNA_dino_d1_f_Tracks, "DNA_dino_d1_g_joint", kDNA_dino_d1_g_Tracks, "DNA_dino_d1_h_joint", kDNA_dino_d1_h_Tracks, "DNA_dino_d1_i_joint", kDNA_dino_d1_i_Tracks, "DNA_dino_d1_j_joint", kDNA_dino_d1_j_Tracks, "DNA_dino_d1_k_joint", kDNA_dino_d1_k_Tracks, "DNA_dino_d1_l_joint", kDNA_dino_d1_l_Tracks, "DNA_dino_d1_m_joint", kDNA_dino_d1_m_Tracks, "DNA_dino_d2_a_joint", kDNA_dino_d2_a_Tracks, "DNA_dino_d2_b_joint", kDNA_dino_d2_b_Tracks, "DNA_dino_d2_c_joint", kDNA_dino_d2_c_Tracks, "DNA_dino_d2_d_joint", kDNA_dino_d2_d_Tracks, "DNA_dino_d2_e_joint", kDNA_dino_d2_e_Tracks, "DNA_dino_d2_f_joint", kDNA_dino_d2_f_Tracks, "DNA_dino_d2_g_joint", kDNA_dino_d2_g_Tracks, "DNA_dino_d2_h_joint", kDNA_dino_d2_h_Tracks, "DNA_dino_d2_i_joint", kDNA_dino_d2_i_Tracks, "DNA_dino_d2_j_joint", kDNA_dino_d2_j_Tracks, "DNA_dino_d2_k_joint", kDNA_dino_d2_k_Tracks, "DNA_dino_d2_l_joint", kDNA_dino_d2_l_Tracks, "DNA_dino_d2_m_joint", kDNA_dino_d2_m_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_f_a_Tracks3[6] = { { 0, 0, -70.0f }, { 60, 0, -65.0f }, { 120, 0, -55.0f }, { 360, 0, -72.0f }, { 420, 0, -70.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_f_a_Tracks4[6] = { { 0, 0, 12.0f }, { 60, 0, 12.0f }, { 120, 0, 20.0f }, { 360, 0, 14.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_f_a_Tracks5[6] = { { 0, 0, 12.0f }, { 60, 0, 20.0f }, { 120, 0, 15.0f }, { 360, 0, 15.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_a_Tracks[9] = {0, 0, 0, kDNA_dino_f_a_Tracks3, kDNA_dino_f_a_Tracks4, kDNA_dino_f_a_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_f_b_Tracks4[5] = { { 0, 0, 20.0f }, { 60, 0, 30.0f }, { 360, 0, 25.0f }, { 420, 0, 20.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_b_Tracks[9] = {0, 0, 0, 0, kDNA_dino_f_b_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_f_c_Tracks3[10] = { { 0, 0, 25.0f }, { 60, 0, -10.0f }, { 120, 0, -20.0f }, { 180, 0, -40.0f }, { 210, 0, -45.0f }, { 240, 0, -40.0f }, { 300, 0, -18.0f }, { 360, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_f_c_Tracks4[9] = { { 0, 0, 40.0f }, { 60, 0, 50.0f }, { 120, 0, 50.0f }, { 180, 0, 60.0f }, { 240, 0, 60.0f }, { 300, 0, 38.0f }, { 360, 0, 45.0f }, { 420, 0, 40.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_c_Tracks[9] = {0, 0, 0, kDNA_dino_f_c_Tracks3, kDNA_dino_f_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_f_d_Tracks4[6] = { { 0, 0, 15.0f }, { 180, 0, 30.0f }, { 210, 0, 30.0f }, { 360, 0, 20.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_d_Tracks[9] = {0, 0, 0, 0, kDNA_dino_f_d_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_f_e_Tracks3[9] = { { 0, 0, 15.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { 180, 0, -20.0f }, { 210, 0, -20.0f }, { 300, 0, -8.27f }, { 360, 0, -10.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_f_e_Tracks4[9] = { { 0, 0, 30.0f }, { 60, 0, 30.0f }, { 120, 0, 25.0f }, { 180, 0, 45.0f }, { 210, 0, 45.0f }, { 300, 0, 30.0f }, { 360, 0, 33.0f }, { 420, 0, 30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_e_Tracks[9] = {0, 0, 0, kDNA_dino_f_e_Tracks3, kDNA_dino_f_e_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_f_f_Tracks4[7] = { { 0, 0, 25.0f }, { 120, 0, 20.0f }, { 180, 0, -15.0f }, { 210, 0, -20.0f }, { 300, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_f_Tracks[9] = {0, 0, 0, 0, kDNA_dino_f_f_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_f_g_Tracks3[12] = { { 0, 0, -40.0f }, { 60, 0, -18.7f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 285, 0, -24.15f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_f_g_Tracks4[12] = { { 0, 0, 60.0f }, { 60, 0, -7.66f }, { 120, 0, -3.33f }, { 180, 0, -20.0f }, { 210, 0, -30.0f }, { 225, 0, -28.79f }, { 240, 0, -12.44f }, { 285, 0, 4.76f }, { 300, 0, 10.0f }, { 360, 0, 30.0f }, { 420, 0, 60.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_f_g_Tracks5[12] = { { 0, 0, 0.0f }, { 60, 0, 69.12f }, { 120, 0, 52.29f }, { 180, 0, 65.0f }, { 210, 0, 75.0f }, { 225, 0, 76.26f }, { 240, 0, 80.0f }, { 285, 0, 58.48f }, { 300, 0, 50.0f }, { 360, 0, 15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_g_Tracks[9] = {0, 0, 0, kDNA_dino_f_g_Tracks3, kDNA_dino_f_g_Tracks4, kDNA_dino_f_g_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_f_h_Tracks3[17] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 3.26f }, { 75, 0, 18.0f }, { 90, 0, 21.35f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_f_h_Tracks[9] = {0, 0, 0, kDNA_dino_f_h_Tracks3, 0, 0, 0, 0, 0};
const void *const kDNA_dino_f_Joints[18] = {"DNA_dino_f_a_joint", kDNA_dino_f_a_Tracks, "DNA_dino_f_b_joint", kDNA_dino_f_b_Tracks, "DNA_dino_f_c_joint", kDNA_dino_f_c_Tracks, "DNA_dino_f_d_joint", kDNA_dino_f_d_Tracks, "DNA_dino_f_e_joint", kDNA_dino_f_e_Tracks, "DNA_dino_f_f_joint", kDNA_dino_f_f_Tracks, "DNA_dino_f_g_joint", kDNA_dino_f_g_Tracks, "DNA_dino_f_h_joint", kDNA_dino_f_h_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_fr_a_Tracks4[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, -8.0f }, { 360, 0, -2.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_fr_a_Tracks5[6] = { { 0, 0, -9.0f }, { 60, 0, -15.0f }, { 120, 0, -12.0f }, { 360, 0, -12.0f }, { 420, 0, -9.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_a_Tracks[9] = {0, 0, 0, kDNA_dino_f_a_Tracks3, kDNA_dino_fr_a_Tracks4, kDNA_dino_fr_a_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_fr_b_Tracks4[5] = { { 0, 0, -20.0f }, { 60, 0, -30.0f }, { 360, 0, -25.0f }, { 420, 0, -20.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_b_Tracks[9] = {0, 0, 0, 0, kDNA_dino_fr_b_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_fr_c_Tracks4[9] = { { 0, 0, -40.0f }, { 60, 0, -50.0f }, { 120, 0, -50.0f }, { 180, 0, -60.0f }, { 240, 0, -60.0f }, { 300, 0, -38.0f }, { 360, 0, -45.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_c_Tracks[9] = {0, 0, 0, kDNA_dino_f_c_Tracks3, kDNA_dino_fr_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_fr_d_Tracks4[6] = { { 0, 0, -15.0f }, { 180, 0, -30.0f }, { 210, 0, -30.0f }, { 360, 0, -20.0f }, { 420, 0, -15.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_d_Tracks[9] = {0, 0, 0, 0, kDNA_dino_fr_d_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_fr_e_Tracks4[9] = { { 0, 0, -30.0f }, { 60, 0, -30.0f }, { 120, 0, -25.0f }, { 180, 0, -45.0f }, { 210, 0, -45.0f }, { 300, 0, -30.0f }, { 360, 0, -33.0f }, { 420, 0, -30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_e_Tracks[9] = {0, 0, 0, kDNA_dino_f_e_Tracks3, kDNA_dino_fr_e_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_fr_f_Tracks4[7] = { { 0, 0, -25.0f }, { 120, 0, -20.0f }, { 180, 0, 15.0f }, { 210, 0, 20.0f }, { 300, 0, -20.0f }, { 420, 0, -25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_f_Tracks[9] = {0, 0, 0, 0, kDNA_dino_fr_f_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_fr_g_Tracks3[11] = { { 0, 0, -40.0f }, { 60, 0, -22.71f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_fr_g_Tracks4[10] = { { 0, 0, -60.0f }, { 60, 0, 6.51f }, { 120, 0, -15.0f }, { 180, 0, 20.0f }, { 210, 0, 30.0f }, { 240, 0, 12.44f }, { 300, 0, -10.0f }, { 360, 0, -30.0f }, { 420, 0, -60.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_fr_g_Tracks5[10] = { { 0, 0, 0.0f }, { 60, 0, -61.1f }, { 120, 0, -50.0f }, { 180, 0, -65.0f }, { 210, 0, -75.0f }, { 240, 0, -80.0f }, { 300, 0, -65.47f }, { 360, 0, -15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_g_Tracks[9] = {0, 0, 0, kDNA_dino_fr_g_Tracks3, kDNA_dino_fr_g_Tracks4, kDNA_dino_fr_g_Tracks5, 0, 0, 0};
const TrackKey kDNA_dino_fr_h_Tracks3[16] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 13.0f }, { 75, 0, 18.0f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_fr_h_Tracks[9] = {0, 0, 0, kDNA_dino_fr_h_Tracks3, 0, 0, 0, 0, 0};
const void *const kDNA_dino_fr_Joints[18] = {"DNA_dino_fr_a_joint", kDNA_dino_fr_a_Tracks, "DNA_dino_fr_b_joint", kDNA_dino_fr_b_Tracks, "DNA_dino_fr_c_joint", kDNA_dino_fr_c_Tracks, "DNA_dino_fr_d_joint", kDNA_dino_fr_d_Tracks, "DNA_dino_fr_e_joint", kDNA_dino_fr_e_Tracks, "DNA_dino_fr_f_joint", kDNA_dino_fr_f_Tracks, "DNA_dino_fr_g_joint", kDNA_dino_fr_g_Tracks, "DNA_dino_fr_h_joint", kDNA_dino_fr_h_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_y_Tracks4[3] = { { 0, 0, 0.0f }, { 60, 0, 1080.0f }, { -1, 0, 0.0f } };
const void *const kDNA_y_Tracks[9] = {0, 0, 0, 0, kDNA_y_Tracks4, 0, 0, 0, 0};
const void *const kDNA_Rlamp_a_Joints[10] = {"DNA_y_joint", kDNA_y_Tracks, "DNA_y1_joint", kDNA_y_Tracks, "DNA_y2_joint", kDNA_y_Tracks, "DNA_y3_joint", kDNA_y_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_slight_a_a_Tracks4[4] = { { 0, 0, 15.0f }, { 180, 0, 105.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_a_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_a_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_b_Tracks4[4] = { { 0, 0, 75.0f }, { 180, 0, -15.0f }, { 360, 0, 75.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_b_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_b_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_c_Tracks4[4] = { { 0, 0, -165.0f }, { 180, 0, -75.0f }, { 360, 0, -165.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_c_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_d_Tracks4[4] = { { 0, 0, -105.0f }, { 180, 0, -200.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_d_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_d_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_e_Tracks4[4] = { { 0, 0, 15.0f }, { 180, 0, -75.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_e_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_e_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_f_Tracks4[4] = { { 0, 0, -105.0f }, { 180, 0, -15.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_f_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_f_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_g_Tracks4[4] = { { 0, 0, -155.0f }, { 180, 0, -260.0f }, { 360, 0, -155.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_g_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_g_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_slight_a_h_Tracks4[4] = { { 0, 0, 70.0f }, { 180, 0, 165.0f }, { 360, 0, 70.0f }, { -1, 0, 0.0f } };
const void *const kDNA_slight_a_h_Tracks[9] = {0, 0, 0, 0, kDNA_slight_a_h_Tracks4, 0, 0, 0, 0};
const void *const kDNA_spotlight_a_Joints[18] = {"DNA_slight_a_a_joint", kDNA_slight_a_a_Tracks, "DNA_slight_a_b_joint", kDNA_slight_a_b_Tracks, "DNA_slight_a_c_joint", kDNA_slight_a_c_Tracks, "DNA_slight_a_d_joint", kDNA_slight_a_d_Tracks, "DNA_slight_a_e_joint", kDNA_slight_a_e_Tracks, "DNA_slight_a_f_joint", kDNA_slight_a_f_Tracks, "DNA_slight_a_g_joint", kDNA_slight_a_g_Tracks, "DNA_slight_a_h_joint", kDNA_slight_a_h_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_e_a_Tracks0[8] = { { 0, 0, 3729.86f }, { 60, 0, 3796.36f }, { 70, 0, 3791.36f }, { 78, 0, 3793.36f }, { 280, 0, 3793.36f }, { 310, 0, 3796.36f }, { 340, 0, 3729.86f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_e_a_Tracks2[8] = { { 0, 0, -2699.58f }, { 60, 0, -2777.63f }, { 70, 0, -2772.63f }, { 78, 0, -2774.62f }, { 280, 0, -2774.63f }, { 310, 0, -2777.63f }, { 340, 0, -2699.58f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_a_Tracks[9] = {kDNA_dino_e_a_Tracks0, 0, kDNA_dino_e_a_Tracks2, 0, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_b_Tracks3[15] = { { 0, 0, 12.0f }, { 30, 0, 12.0f }, { 60, 0, 14.0f }, { 90, 0, 0.0f }, { 110, 0, 0.0f }, { 130, 0, 12.0f }, { 175, 0, 13.0f }, { 220, 0, 12.0f }, { 240, 0, 9.0f }, { 250, 0, 9.0f }, { 270, 0, 11.5f }, { 280, 0, 12.0f }, { 310, 0, 13.5f }, { 340, 0, 12.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_b_Tracks[9] = {0, 0, 0, kDNA_dino_e_b_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_c_Tracks3[13] = { { 0, 0, 9.0f }, { 30, 0, 9.0f }, { 60, 0, 12.0f }, { 90, 0, 3.0f }, { 110, 0, 3.0f }, { 130, 0, 6.0f }, { 160, 0, 9.0f }, { 220, 0, 6.0f }, { 250, 0, 12.0f }, { 280, 0, 6.0f }, { 310, 0, 12.0f }, { 340, 0, 9.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_e_c_Tracks4[7] = { { 0, 0, 6.0f }, { 130, 0, 6.0f }, { 160, 0, 6.0f }, { 210, 0, 0.0f }, { 240, 0, 0.0f }, { 280, 0, 6.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_c_Tracks[9] = {0, 0, 0, kDNA_dino_e_c_Tracks3, kDNA_dino_e_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_d_Tracks3[14] = { { 0, 0, -23.0f }, { 30, 0, -23.0f }, { 60, 0, -19.0f }, { 90, 0, -26.0f }, { 110, 0, -26.0f }, { 130, 0, -23.0f }, { 160, 0, -30.0f }, { 190, 0, -28.0f }, { 220, 0, -24.0f }, { 250, 0, -20.0f }, { 280, 0, -23.0f }, { 310, 0, -12.0f }, { 340, 0, -23.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_e_d_Tracks4[10] = { { 0, 0, 6.0f }, { 60, 0, 6.0f }, { 110, 0, 18.0f }, { 130, 0, 25.0f }, { 160, 0, 25.0f }, { 210, 0, -6.0f }, { 240, 0, -6.0f }, { 280, 0, 25.0f }, { 310, 0, 6.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_d_Tracks[9] = {0, 0, 0, kDNA_dino_e_d_Tracks3, kDNA_dino_e_d_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_e_Tracks3[13] = { { 0, 0, -30.0f }, { 30, 0, -30.0f }, { 60, 0, -28.5f }, { 90, 0, -40.5f }, { 110, 0, -40.5f }, { 130, 0, -44.5f }, { 150, 0, -44.5f }, { 190, 0, -40.5f }, { 220, 0, -43.0f }, { 250, 0, -38.5f }, { 280, 0, -44.5f }, { 310, 0, -30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_e_Tracks[9] = {0, 0, 0, kDNA_dino_e_e_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_f_Tracks3[13] = { { 0, 0, 3.0f }, { 30, 0, 3.0f }, { 60, 0, 0.0f }, { 90, 0, 24.0f }, { 110, 0, 24.0f }, { 130, 0, 32.0f }, { 150, 0, 32.0f }, { 190, 0, 24.0f }, { 220, 0, 29.0f }, { 250, 0, 20.0f }, { 280, 0, 32.0f }, { 310, 0, 3.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_f_Tracks[9] = {0, 0, 0, kDNA_dino_e_f_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_g_Tracks3[10] = { { 0, 0, -19.0f }, { 40, 0, -19.0f }, { 70, 0, -3.0f }, { 100, 0, -24.0f }, { 130, 0, -19.0f }, { 175, 0, -16.0f }, { 220, 0, -19.0f }, { 250, 0, -8.0f }, { 280, 0, -19.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_g_Tracks[9] = {0, 0, 0, kDNA_dino_e_g_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_h_Tracks3[10] = { { 0, 0, -50.0f }, { 40, 0, -50.0f }, { 70, 0, -40.0f }, { 100, 0, -50.0f }, { 130, 0, -50.0f }, { 175, 0, -45.0f }, { 220, 0, -50.0f }, { 250, 0, -53.0f }, { 280, 0, -50.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_h_Tracks[9] = {0, 0, 0, kDNA_dino_e_h_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_e_i_Tracks3[8] = { { 0, 0, 0.0f }, { 20, 0, 20.0f }, { 40, 0, 20.0f }, { 60, 0, 0.0f }, { 310, 0, 0.0f }, { 325, 0, -10.0f }, { 340, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_e_i_Tracks[9] = {0, 0, 0, kDNA_dino_e_i_Tracks3, 0, 0, 0, 0, 0};
const void *const kDNA_dino_e_Joints[20] = {"DNA_dino_e_a_joint", kDNA_dino_e_a_Tracks, "DNA_dino_e_b_joint", kDNA_dino_e_b_Tracks, "DNA_dino_e_c_joint", kDNA_dino_e_c_Tracks, "DNA_dino_e_d_joint", kDNA_dino_e_d_Tracks, "DNA_dino_e_e_joint", kDNA_dino_e_e_Tracks, "DNA_dino_e_f_joint", kDNA_dino_e_f_Tracks, "DNA_dino_e_g_joint", kDNA_dino_e_g_Tracks, "DNA_dino_e_h_joint", kDNA_dino_e_h_Tracks, "DNA_dino_e_i_joint", kDNA_dino_e_i_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_dino_er_a_Tracks1[8] = { { 0, 0, 362.0f }, { 30, 0, 231.0f }, { 45, 0, 241.0f }, { 60, 0, 231.0f }, { 220, 0, 231.0f }, { 240, 0, 226.0f }, { 270, 0, 362.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_er_a_Tracks[9] = {0, kDNA_dino_er_a_Tracks1, 0, 0, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_er_b_Tracks4[7] = { { 0, 0, 45.0f }, { 60, 0, 45.0f }, { 100, 0, 48.0f }, { 140, 0, 45.0f }, { 180, 0, 42.0f }, { 220, 0, 45.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_er_b_Tracks[9] = {0, 0, 0, 0, kDNA_dino_er_b_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_er_c_Tracks3[11] = { { 0, 0, 30.0f }, { 45, 0, 45.0f }, { 60, 0, 40.0f }, { 100, 0, 38.0f }, { 140, 0, 40.0f }, { 180, 0, 38.0f }, { 220, 0, 40.0f }, { 240, 0, 40.0f }, { 255, 0, 50.0f }, { 270, 0, 30.0f }, { -1, 0, 0.0f } };
const TrackKey kDNA_dino_er_c_Tracks4[7] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 100, 0, 6.0f }, { 140, 0, 0.0f }, { 180, 0, -6.0f }, { 220, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_er_c_Tracks[9] = {0, 0, 0, kDNA_dino_er_c_Tracks3, kDNA_dino_er_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_er_d_Tracks3[9] = { { 0, 0, -65.0f }, { 45, 0, -60.0f }, { 60, 0, -65.0f }, { 220, 0, -65.0f }, { 230, 0, -70.0f }, { 240, 0, -65.0f }, { 255, 0, -55.0f }, { 270, 0, -65.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_er_d_Tracks[9] = {0, 0, 0, kDNA_dino_er_d_Tracks3, kDNA_dino_er_c_Tracks4, 0, 0, 0, 0};
const TrackKey kDNA_dino_er_e_Tracks3[10] = { { 0, 0, -30.0f }, { 30, 0, -40.0f }, { 45, 0, -37.5f }, { 60, 0, -40.0f }, { 100, 0, -37.5f }, { 140, 0, -40.0f }, { 180, 0, -37.5f }, { 220, 0, -40.0f }, { 240, 0, -30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_er_e_Tracks[9] = {0, 0, 0, kDNA_dino_er_e_Tracks3, 0, 0, 0, 0, 0};
const TrackKey kDNA_dino_er_f_Tracks3[10] = { { 0, 0, 0.0f }, { 30, 0, 30.0f }, { 45, 0, 15.0f }, { 60, 0, 20.0f }, { 100, 0, 15.0f }, { 140, 0, 20.0f }, { 180, 0, 15.0f }, { 220, 0, 20.0f }, { 240, 0, 0.0f }, { -1, 0, 0.0f } };
const void *const kDNA_dino_er_f_Tracks[9] = {0, 0, 0, kDNA_dino_er_f_Tracks3, 0, 0, 0, 0, 0};
const void *const kDNA_dino_er_Joints[14] = {"DNA_dino_er_a_joint", kDNA_dino_er_a_Tracks, "DNA_dino_er_b_joint", kDNA_dino_er_b_Tracks, "DNA_dino_er_c_joint", kDNA_dino_er_c_Tracks, "DNA_dino_er_d_joint", kDNA_dino_er_d_Tracks, "DNA_dino_er_e_joint", kDNA_dino_er_e_Tracks, "DNA_dino_er_f_joint", kDNA_dino_er_f_Tracks, 0, lbl_803C72D8};
const TrackKey kDNA_sgate_la_a_Tracks5[4] = { { 0, 0, 10.0f }, { 60, 0, 25.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_sgate_la_a_Tracks[9] = {0, 0, 0, 0, 0, kDNA_sgate_la_a_Tracks5, 0, 0, 0};
const TrackKey kDNA_sgate_la_b_Tracks5[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_sgate_la_b_Tracks[9] = {0, 0, 0, 0, 0, kDNA_sgate_la_b_Tracks5, 0, 0, 0};
const TrackKey kDNA_sgate_la_c_Tracks6[4] = { { 0, 0, 1.5f }, { 25, 0, 1.0f }, { 40, 0, 1.5f }, { -1, 0, 0.0f } };
const void *const kDNA_sgate_la_c_Tracks[9] = {0, 0, 0, 0, 0, 0, kDNA_sgate_la_c_Tracks6, kDNA_sgate_la_c_Tracks6, 0};
const TrackKey kDNA_sgate_la_d_Tracks5[4] = { { 0, 0, -25.0f }, { 60, 0, -20.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
const void *const kDNA_sgate_la_d_Tracks[9] = {0, 0, 0, 0, 0, kDNA_sgate_la_d_Tracks5, 0, 0, 0};
const TrackKey kDNA_sgate_ra_a_Tracks5[4] = { { 0, 0, -10.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { -1, 0, 0.0f } };
const void *const kDNA_sgate_ra_a_Tracks[9] = {0, 0, 0, 0, 0, kDNA_sgate_ra_a_Tracks5, 0, 0, 0};
const TrackKey kDNA_sgate_ra_b_Tracks5[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
const void *const kDNA_sgate_ra_b_Tracks[9] = {0, 0, 0, 0, 0, kDNA_sgate_ra_b_Tracks5, 0, 0, 0};
const void *const kDNA_startgate_a_Joints[18] = {"DNA_sgate_la_a_joint", kDNA_sgate_la_a_Tracks, "DNA_sgate_la_b_joint", kDNA_sgate_la_b_Tracks, "DNA_sgate_la_c_joint", kDNA_sgate_la_c_Tracks, "DNA_sgate_la_d_joint", kDNA_sgate_la_d_Tracks, "DNA_sgate_ra_a_joint", kDNA_sgate_ra_a_Tracks, "DNA_sgate_ra_b_joint", kDNA_sgate_ra_b_Tracks, "DNA_sgate_ra_c_joint", kDNA_sgate_la_c_Tracks, "DNA_sgate_ra_d_joint", kDNA_sgate_la_d_Tracks, 0, lbl_803C72D8};
const DinoMotionFile kDinoMotionFilesDNA[12] = {
    { "DNA_airship_as.dat", kDNA_airship_as_Joints, 0, 0 },
    { "DNA_dino_al.dat", kDNA_dino_al_Joints, 0, 0 },
    { "DNA_dino_alr.dat", kDNA_dino_alr_Joints, 0, 0 },
    { "DNA_dino_as.dat", kDNA_dino_as_Joints, 0, 0 },
    { "DNA_dino_asr.dat", kDNA_dino_asr_Joints, 0, 0 },
    { "DNA_dino_c.dat", kDNA_dino_c_Joints, 0, 0 },
    { "DNA_dino_d.dat", kDNA_dino_d_Joints, 0, 0 },
    { "DNA_dino_f.dat", kDNA_dino_f_Joints, 0, 0 },
    { "DNA_dino_fr.dat", kDNA_dino_fr_Joints, 0, 0 },
    { "DNA_Rlamp_a.dat", kDNA_Rlamp_a_Joints, 0, 0 },
    { "DNA_spotlight_a.dat", kDNA_spotlight_a_Joints, 0, 0 },
    { 0, 0, 0, 0 }
};
}
