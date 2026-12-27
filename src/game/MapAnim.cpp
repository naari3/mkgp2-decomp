/* imamura/MapAnim.cpp: clMapAnimManager (task buckets of map animations),
 * clMapAnim (key-frame joint tracks) and clMapAnimHSD, with the course track
 * tables. Was JointTracks.cpp + TaskBuckets.cpp. */
#include "game/types/text_word.h"
#include "game/clNormal3D.h"
#include "game/GameIds.h"
#include "game/types/clMapAnim.h"
/* --- owned .rodata 0x803E5D38..0x803EEE30 (tools/own_data.py) --- */
extern "C" const unsigned int JointTracks_rodata_803E5D38[3] = { 0x00000000, 0x00000000, 0x00000000 };
extern "C" const TrackSet kTrk_None = {{0, 0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_booB_a_boo_tx[6] = { { 0, 0, 0.0f }, { 60, 0, -209.85f }, { 120, 0, 0.0f }, { 180, 0, 227.01f }, { 240, 0, 1.87f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_booB_a_boo_ty[6] = { { 0, 0, 0.0f }, { 60, 0, 62.72f }, { 120, 0, 0.0f }, { 180, 0, 62.72f }, { 240, 0, 0.52f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_a_boo = {{kTrk_YIA_booB_a_boo_tx, kTrk_YIA_booB_a_boo_ty, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_booB_a_ef_a_sx[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_booB_a_ef_a_sz[12] = { { 0, 0, 0.74f }, { 17, 0, 0.68f }, { 32, 0, 0.53f }, { 92, 0, -0.54f }, { 106, 0, -0.68f }, { 120, 0, -0.72f }, { 134, 0, -0.66f }, { 146, 0, -0.54f }, { 213, 0, 0.55f }, { 226, 0, 0.68f }, { 240, 0, 0.74f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_a_ef_a = {{0, 0, 0, 0, 0, 0, kTrk_YIA_booB_a_ef_a_sx, 0, kTrk_YIA_booB_a_ef_a_sz}};
extern "C" const TrackKey kTrk_YIA_booB_a_ef_b_sx[8] = { { 0, 0, 1.0f }, { 10, 0, 0.99f }, { 99, 0, 0.82f }, { 120, 0, 0.8f }, { 140, 0, 0.82f }, { 222, 0, 0.98f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_booB_a_ef_b_sz[12] = { { 0, 0, -0.75f }, { 17, 0, -0.69f }, { 32, 0, -0.53f }, { 92, 0, 0.54f }, { 106, 0, 0.68f }, { 120, 0, 0.73f }, { 134, 0, 0.67f }, { 146, 0, 0.54f }, { 213, 0, -0.56f }, { 226, 0, -0.69f }, { 240, 0, -0.75f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_a_ef_b = {{0, 0, 0, 0, 0, 0, kTrk_YIA_booB_a_ef_b_sx, 0, kTrk_YIA_booB_a_ef_b_sz}};
extern "C" const TrackKey kTrk_YIA_booB_a_ga_a_rz[12] = { { 0, 0, -25.0f }, { 12, 0, -23.0f }, { 20, 0, -17.0f }, { 40, 0, 17.0f }, { 48, 0, 23.0f }, { 60, 0, 25.0f }, { 72, 0, 23.0f }, { 80, 0, 17.0f }, { 100, 0, -17.0f }, { 108, 0, -23.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_a_ga_a = {{0, 0, 0, 0, 0, kTrk_YIA_booB_a_ga_a_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_booB_a_Tracks[5] = {{"YIA_booB_a_boo_joint", &kTrk_YIA_booB_a_boo}, {"YIA_booB_a_ef_a_joint", &kTrk_YIA_booB_a_ef_a}, {"YIA_booB_a_ef_b_joint", &kTrk_YIA_booB_a_ef_b}, {"YIA_booB_a_ga_a_joint", &kTrk_YIA_booB_a_ga_a}, {0, &kTrk_None}};
extern "C" const char *const kChildren_YIA_booB_a_ga[7] = {"YIA_booB_a_ga_joint", "YIA_booB_a_ga_nullA_joint", "YIA_booB_a_ga_nullB_joint", "YIA_booB_a_ga_nullC_joint", "YIA_booB_a_ga_nullD_joint", "YIA_booB_a_ga_nullE_joint", 0};
extern "C" const ChildBinding kAnim_YIA_booB_a_Children[2] = {{"YIA_booB_a_ga_joint", kChildren_YIA_booB_a_ga}, {0, 0}};
extern "C" const TrackKey kTrk_YIA_booB_b_t_a_rz[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_b_t_a = {{0, 0, 0, 0, 0, kTrk_YIA_booB_b_t_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_booB_b_t_rz[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_b_t = {{0, 0, 0, 0, 0, kTrk_YIA_booB_b_t_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_booB_b_Tracks[11] = {{"YIA_booB_b_t_a_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_b_t_b_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_b_t_c_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_b_t_d_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_b_t_e_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_b_t_f_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_b_t_joint", &kTrk_YIA_booB_b_t}, {"YIA_booB_b_ef_a_joint", &kTrk_YIA_booB_a_ef_a}, {"YIA_booB_b_ef_b_joint", &kTrk_YIA_booB_a_ef_b}, {"YIA_booB_b_ga_a_joint", &kTrk_YIA_booB_a_ga_a}, {0, &kTrk_None}};
extern "C" const char *const kChildren_YIA_booB_b_ga[9] = {"YIA_booB_b_ga_joint", "YIA_booB_b_ga_nullA_joint", "YIA_booB_b_ga_nullB_joint", "YIA_booB_b_ga_nullC_joint", "YIA_booB_b_ga_nullD_joint", "YIA_booB_b_ga_nullE_joint", "YIA_booB_b_ga_nullF_joint", "YIA_booB_b_ga_nullG_joint", 0};
extern "C" const ChildBinding kAnim_YIA_booB_b_Children[2] = {{"YIA_booB_b_ga_joint", kChildren_YIA_booB_b_ga}, {0, 0}};
extern "C" const TrackKey kTrk_YIA_booB_c_ef_b_sx[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_booB_c_ef_b = {{0, 0, 0, 0, 0, 0, kTrk_YIA_booB_c_ef_b_sx, 0, kTrk_YIA_booB_a_ef_a_sz}};
extern "C" const TrackBinding kAnim_YIA_booB_c_Tracks[12] = {{"YIA_booB_c_boo_joint", &kTrk_YIA_booB_a_boo}, {"YIA_booB_c_t_a_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_c_t_b_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_c_t_c_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_c_t_d_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_c_t_e_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_c_t_f_joint", &kTrk_YIA_booB_b_t_a}, {"YIA_booB_c_t_joint", &kTrk_YIA_booB_b_t}, {"YIA_booB_c_ef_a_joint", &kTrk_YIA_booB_a_ef_a}, {"YIA_booB_c_ef_b_joint", &kTrk_YIA_booB_c_ef_b}, {"YIA_booB_c_ga_a_joint", &kTrk_YIA_booB_a_ga_a}, {0, &kTrk_None}};
extern "C" const char *const kChildren_YIA_booB_c_ga[13] = {"YIA_booB_c_ga_joint", "YIA_booB_c_ga_nullA_joint", "YIA_booB_c_ga_nullB_joint", "YIA_booB_c_ga_nullC_joint", "YIA_booB_c_ga_nullD_joint", "YIA_booB_c_ga_nullE_joint", "YIA_booB_c_ga_nullF_joint", "YIA_booB_c_ga_nullG_joint", "YIA_booB_c_ga_nullH_joint", "YIA_booB_c_ga_nullI_joint", "YIA_booB_c_ga_nullJ_joint", "YIA_booB_c_ga_nullK_joint", 0};
extern "C" const ChildBinding kAnim_YIA_booB_c_Children[2] = {{"YIA_booB_c_ga_joint", kChildren_YIA_booB_c_ga}, {0, 0}};
extern "C" const TrackKey kTrk_YIA_cake_a_ry[3] = { { 0, 0, 50.0f }, { 360, 0, -670.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cake_a = {{0, 0, 0, 0, kTrk_YIA_cake_a_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_cake_b_ry[3] = { { 0, 0, 60.0f }, { 360, 0, 780.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cake_b = {{0, 0, 0, 0, kTrk_YIA_cake_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_cake_c_ry[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cake_c = {{0, 0, 0, 0, kTrk_YIA_cake_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_cake_d_ry[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cake_d = {{0, 0, 0, 0, kTrk_YIA_cake_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_cake_e_rz[4] = { { 0, 0, -15.0f }, { 120, 0, 15.0f }, { 240, 0, -15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_cake_e_sy[6] = { { 0, 0, 181.4f }, { 60, 0, 160.0f }, { 120, 0, 181.4f }, { 180, 0, 160.0f }, { 240, 0, 181.4f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cake_e = {{0, 0, 0, 0, 0, kTrk_YIA_cake_e_rz, 0, kTrk_YIA_cake_e_sy, 0}};
extern "C" const TrackKey kTrk_YIA_cake_f_rz[4] = { { 0, 0, 15.0f }, { 120, 0, -15.0f }, { 240, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_cake_f_sy[6] = { { 0, 0, 112.81f }, { 60, 0, 105.0f }, { 120, 0, 112.81f }, { 180, 0, 105.0f }, { 240, 0, 112.81f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cake_f = {{0, 0, 0, 0, 0, kTrk_YIA_cake_f_rz, 0, kTrk_YIA_cake_f_sy, 0}};
extern "C" const TrackBinding kAnim_YIA_cake_Tracks[10] = {{"YIA_cake_a_joint", &kTrk_YIA_cake_a}, {"YIA_cake_b_joint", &kTrk_YIA_cake_b}, {"YIA_cake_c_joint", &kTrk_YIA_cake_c}, {"YIA_cake_d_joint", &kTrk_YIA_cake_d}, {"YIA_cake_e_joint", &kTrk_YIA_cake_e}, {"YIA_cake_f_joint", &kTrk_YIA_cake_f}, {"YIA_cake_g_joint", &kTrk_YIA_cake_c}, {"YIA_cake_h_joint", &kTrk_YIA_cake_d}, {"YIA_cake_i_joint", &kTrk_YIA_cake_d}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_cakeB_a_rz[12] = { { 0, 0, 10.0f }, { 40, 0, -10.0f }, { 45, 0, -8.0f }, { 50, 0, -10.0f }, { 55, 0, -9.0f }, { 60, 0, -10.0f }, { 100, 0, 10.0f }, { 105, 0, 8.0f }, { 110, 0, 10.0f }, { 115, 0, 9.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_cakeB_a = {{0, 0, 0, 0, 0, kTrk_YIA_cakeB_a_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_cakeB_a_Tracks[2] = {{"YIA_cakeB_a_joint", &kTrk_YIA_cakeB_a}, {0, &kTrk_None}};
extern "C" const TrackBinding kAnim_YIA_cakeB_b_Tracks[2] = {{"YIA_cakeB_b_joint", &kTrk_YIA_cakeB_a}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_egg_a_mizu_sx[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 1.18f }, { 38, 0, 1.0f }, { 43, 0, 1.1f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_mizu_sy[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 0.72f }, { 38, 0, 1.0f }, { 43, 0, 0.83f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_mizu = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_mizu_sx, kTrk_YIA_egg_a_mizu_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_ore_sx[6] = { { 0, 0, 1.0f }, { 15, 0, 1.18f }, { 20, 0, 1.0f }, { 25, 0, 1.1f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ore_sy[6] = { { 0, 0, 1.0f }, { 15, 0, 0.72f }, { 20, 0, 1.0f }, { 25, 0, 0.83f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_ore = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_ore_sx, kTrk_YIA_egg_a_ore_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_pink_sx[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 1.18f }, { 61, 0, 1.0f }, { 66, 0, 1.1f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_pink_sy[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 0.72f }, { 61, 0, 1.0f }, { 66, 0, 0.83f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_pink = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_pink_sx, kTrk_YIA_egg_a_pink_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_aka_sx[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 1.18f }, { 106, 0, 1.0f }, { 111, 0, 1.1f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_aka_sy[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 0.72f }, { 106, 0, 1.0f }, { 111, 0, 0.83f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_aka = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_aka_sx, kTrk_YIA_egg_a_aka_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_gre_sx[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 1.18f }, { 29, 0, 1.0f }, { 34, 0, 1.1f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_gre_sy[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 0.72f }, { 29, 0, 1.0f }, { 34, 0, 0.83f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_gre = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_gre_sx, kTrk_YIA_egg_a_gre_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_ao_sx[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 1.18f }, { 57, 0, 1.0f }, { 62, 0, 1.1f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ao_sy[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 0.72f }, { 57, 0, 1.0f }, { 62, 0, 0.83f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_ao = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_ao_sx, kTrk_YIA_egg_a_ao_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_star_sx[8] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 27, 0, 0.82f }, { 32, 0, 0.96f }, { 40, 0, 1.0f }, { 41, 0, 0.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_ya_star = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_ya_star_sx, kTrk_YIA_egg_a_ya_star_sx, kTrk_YIA_egg_a_ya_star_sx}};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_yoshi_sx[15] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.08f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 0.99f }, { 97, 0, 1.01f }, { 104, 0, 0.99f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_ya_yoshi = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_ya_yoshi_sx, kTrk_YIA_egg_a_ya_yoshi_sx, kTrk_YIA_egg_a_ya_yoshi_sx}};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_egg_sx[7] = { { 0, 0, 1.0f }, { 10, 0, 1.48f }, { 16, 0, 1.7f }, { 20, 0, 0.63f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ya_egg_sy[7] = { { 0, 0, 1.0f }, { 10, 0, 0.82f }, { 16, 0, 0.77f }, { 20, 0, 1.26f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_ya_egg = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_a_ya_egg_sx, kTrk_YIA_egg_a_ya_egg_sy, 0}};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_ao_s_ty[8] = { { 0, 0, 60.0f }, { 20, 0, 60.0f }, { 23, 0, 114.74f }, { 25, 0, 132.14f }, { 29, 0, 138.3f }, { 110, 0, 138.3f }, { 120, 0, 60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ya_ao_s_rz[8] = { { 0, 0, 0.0f }, { 20, 0, 0.0f }, { 23, 0, 0.0f }, { 25, 0, -14.73f }, { 29, 0, -18.72f }, { 110, 0, -18.72f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_a_ya_ao_s = {{0, kTrk_YIA_egg_a_ya_ao_s_ty, 0, 0, 0, kTrk_YIA_egg_a_ya_ao_s_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_egg_a_Tracks[24] = {{"YIA_egg_a_mizu_joint", &kTrk_YIA_egg_a_mizu}, {"YIA_egg_a_ore_joint", &kTrk_YIA_egg_a_ore}, {"YIA_egg_a_ki_joint", &kTrk_YIA_egg_a_ore}, {"YIA_egg_a_pink_joint", &kTrk_YIA_egg_a_pink}, {"YIA_egg_a_aka_joint", &kTrk_YIA_egg_a_aka}, {"YIA_egg_a_gre_joint", &kTrk_YIA_egg_a_gre}, {"YIA_egg_a_ao_joint", &kTrk_YIA_egg_a_ao}, {"YIA_egg_a_ya_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_a_ya_yoshi_joint", &kTrk_YIA_egg_a_ya_yoshi}, {"YIA_egg_a_ya_egg_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_a_ya_ao_s_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_a_yb_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_a_yb_yoshi_joint", &kTrk_YIA_egg_a_ya_yoshi}, {"YIA_egg_a_yb_egg_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_a_yb_egg_s_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_a_yc_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_a_yc_yoshi_joint", &kTrk_YIA_egg_a_ya_yoshi}, {"YIA_egg_a_yc_egg_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_a_yc_s_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_a_yd_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_a_yd_yoshi_joint", &kTrk_YIA_egg_a_ya_yoshi}, {"YIA_egg_a_yd_egg_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_a_yd_egg_s_joint", &kTrk_YIA_egg_a_ya_ao_s}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_egg_b_la_luigi_sx[13] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.1f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 1.0f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_egg_b_la_luigi = {{0, 0, 0, 0, 0, 0, kTrk_YIA_egg_b_la_luigi_sx, kTrk_YIA_egg_b_la_luigi_sx, kTrk_YIA_egg_b_la_luigi_sx}};
extern "C" const TrackBinding kAnim_YIA_egg_b_Tracks[32] = {{"YIA_egg_b_mizu_joint", &kTrk_YIA_egg_a_mizu}, {"YIA_egg_b_ore_joint", &kTrk_YIA_egg_a_ore}, {"YIA_egg_b_ki_joint", &kTrk_YIA_egg_a_ore}, {"YIA_egg_b_pink_joint", &kTrk_YIA_egg_a_pink}, {"YIA_egg_b_aka_joint", &kTrk_YIA_egg_a_aka}, {"YIA_egg_b_gre_joint", &kTrk_YIA_egg_a_gre}, {"YIA_egg_b_ao_joint", &kTrk_YIA_egg_a_ao}, {"YIA_egg_b_la_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_b_la_luigi_joint", &kTrk_YIA_egg_b_la_luigi}, {"YIA_egg_b_la_egg_a_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_b_la_egg_b_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_b_lb_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_b_lb_luigi_joint", &kTrk_YIA_egg_b_la_luigi}, {"YIA_egg_b_lb_egg_a_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_b_lb_egg_b_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_b_lc_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_b_lc_luigi_joint", &kTrk_YIA_egg_b_la_luigi}, {"YIA_egg_b_lc_egg_a_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_b_lc_egg_b_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_b_ma_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_b_ma_mario_joint", &kTrk_YIA_egg_b_la_luigi}, {"YIA_egg_b_ma_egg_a_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_b_ma_egg_b_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_b_mb_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_b_mb_mario_joint", &kTrk_YIA_egg_b_la_luigi}, {"YIA_egg_b_mb_egg_a_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_b_mb_egg_b_joint", &kTrk_YIA_egg_a_ya_ao_s}, {"YIA_egg_b_mc_star_joint", &kTrk_YIA_egg_a_ya_star}, {"YIA_egg_b_mc_mario_joint", &kTrk_YIA_egg_b_la_luigi}, {"YIA_egg_b_mc_egg_a_joint", &kTrk_YIA_egg_a_ya_egg}, {"YIA_egg_b_mc_egg_b_joint", &kTrk_YIA_egg_a_ya_ao_s}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_eggB_ya_yoshi_rz[14] = { { 0, 0, 8.0f }, { 6, 0, 8.0f }, { 16, 0, 7.0f }, { 26, 0, 5.0f }, { 52, 0, -7.0f }, { 56, 0, -6.0f }, { 60, 0, -7.0f }, { 66, 0, -7.0f }, { 76, 0, -6.0f }, { 86, 0, -4.0f }, { 112, 0, 8.0f }, { 116, 0, 7.0f }, { 120, 0, 8.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_eggB_ya_yoshi = {{0, 0, 0, 0, 0, kTrk_YIA_eggB_ya_yoshi_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_eggB_ya_te_rz[14] = { { 0, 0, -4.0f }, { 6, 0, -4.0f }, { 16, 0, -3.5f }, { 26, 0, -2.0f }, { 52, 0, 4.0f }, { 56, 0, 3.0f }, { 60, 0, 4.0f }, { 66, 0, 4.0f }, { 76, 0, 3.5f }, { 86, 0, 2.0f }, { 112, 0, -4.0f }, { 116, 0, -3.0f }, { 120, 0, -4.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_eggB_ya_te = {{0, 0, 0, 0, 0, kTrk_YIA_eggB_ya_te_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_eggB_Tracks[3] = {{"YIA_eggB_ya_yoshi_joint", &kTrk_YIA_eggB_ya_yoshi}, {"YIA_eggB_ya_te_joint", &kTrk_YIA_eggB_ya_te}, {0, &kTrk_None}};
extern "C" const char *const kChildren_YIA_eggB_ya[3] = {"YIA_eggB_ya_joint", "YIA_eggB_ya_null_joint", 0};
extern "C" const ChildBinding kAnim_YIA_eggB_Children[2] = {{"YIA_eggB_ya_joint", kChildren_YIA_eggB_ya}, {0, 0}};
extern "C" const TrackKey kTrk_YIA_gear_a_rz[4] = { { 0, 0, 0.0f }, { 260, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gear_a = {{0, 0, 0, 0, 0, kTrk_YIA_gear_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gear_b_rz[5] = { { 0, 0, 0.0f }, { 230, 0, 0.0f }, { 330, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gear_b = {{0, 0, 0, 0, 0, kTrk_YIA_gear_b_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gear_c_rz[5] = { { 0, 0, 0.0f }, { 210, 0, 0.0f }, { 310, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gear_c = {{0, 0, 0, 0, 0, kTrk_YIA_gear_c_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gear_d_rz[5] = { { 0, 0, 0.0f }, { 190, 0, 0.0f }, { 290, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gear_d = {{0, 0, 0, 0, 0, kTrk_YIA_gear_d_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gear_e_rz[5] = { { 0, 0, 0.0f }, { 170, 0, 0.0f }, { 270, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gear_e = {{0, 0, 0, 0, 0, kTrk_YIA_gear_e_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gear_f_rz[5] = { { 0, 0, 0.0f }, { 150, 0, 0.0f }, { 250, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gear_f = {{0, 0, 0, 0, 0, kTrk_YIA_gear_f_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_gear_Tracks[7] = {{"YIA_gear_a_joint", &kTrk_YIA_gear_a}, {"YIA_gear_b_joint", &kTrk_YIA_gear_b}, {"YIA_gear_c_joint", &kTrk_YIA_gear_c}, {"YIA_gear_d_joint", &kTrk_YIA_gear_d}, {"YIA_gear_e_joint", &kTrk_YIA_gear_e}, {"YIA_gear_f_joint", &kTrk_YIA_gear_f}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_gearB_a_b_rz[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_gearB_a_a_rz[3] = { { 0, 0, 0.0f }, { 720, 0, -360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gearB_a_b = {{0, 0, 0, 0, 0, kTrk_YIA_gearB_a_b_rz, 0, 0, 0}};
extern "C" const TrackSet kTrk_YIA_gearB_a_a = {{0, 0, 0, 0, 0, kTrk_YIA_gearB_a_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gearB_a_l_sy[4] = { { 0, 0, 100.0f }, { 45, 0, 140.0f }, { 90, 0, 100.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gearB_a_l = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_gearB_a_l_sy, 0}};
extern "C" const TrackBinding kAnim_YIA_gearB_a_Tracks[13] = {{"YIA_gearB_a_a_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_a_b_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_a_c_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_a_d_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_a_e_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_a_f_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_a_g_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_a_i_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_a_j_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_a_k_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_a_l_joint", &kTrk_YIA_gearB_a_l}, {"YIA_gearB_a_m_joint", &kTrk_YIA_gearB_a_a}, {0, &kTrk_None}};
extern "C" const TrackBinding kAnim_YIA_gearB_b_Tracks[13] = {{"YIA_gearB_b_a_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_b_b_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_b_c_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_b_d_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_b_e_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_b_f_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_b_g_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_b_h_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_b_i_joint", &kTrk_YIA_gearB_a_a}, {"YIA_gearB_b_j_joint", &kTrk_YIA_gearB_a_b}, {"YIA_gearB_b_k_joint", &kTrk_YIA_gearB_a_l}, {"YIA_gearB_b_l_joint", &kTrk_YIA_gearB_a_a}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_circus_a_yoshi_rz[10] = { { 0, 0, 30.0f }, { 130, 0, -30.0f }, { 135, 0, -28.0f }, { 140, 0, -30.0f }, { 150, 0, -30.0f }, { 280, 0, 30.0f }, { 285, 0, 28.0f }, { 290, 0, 30.0f }, { 300, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_circus_a_yoshi = {{0, 0, 0, 0, 0, kTrk_YIA_circus_a_yoshi_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_circus_a_balloon_a_rz[12] = { { 0, 0, -20.0f }, { 20, 0, -19.0f }, { 39, 0, -16.0f }, { 110, 0, 15.0f }, { 130, 0, 19.0f }, { 150, 0, 20.0f }, { 170, 0, 19.0f }, { 189, 0, 15.0f }, { 260, 0, -15.0f }, { 280, 0, -19.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_circus_a_balloon_a = {{0, 0, 0, 0, 0, kTrk_YIA_circus_a_balloon_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_circus_a_balloon_b_rz[12] = { { 0, 0, 20.0f }, { 20, 0, 19.0f }, { 39, 0, 15.0f }, { 110, 0, -15.0f }, { 130, 0, -19.0f }, { 150, 0, -20.0f }, { 170, 0, -19.0f }, { 189, 0, -16.0f }, { 260, 0, 15.0f }, { 280, 0, 19.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_circus_a_balloon_b = {{0, 0, 0, 0, 0, kTrk_YIA_circus_a_balloon_b_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_circus_b_Tracks[4] = {{"YIA_circus_b_yoshi_joint", &kTrk_YIA_circus_a_yoshi}, {"YIA_circus_b_balloon_a_joint", &kTrk_YIA_circus_a_balloon_a}, {"YIA_circus_b_balloon_b_joint", &kTrk_YIA_circus_a_balloon_b}, {0, &kTrk_None}};
extern "C" const TrackBinding kAnim_YIA_circus_a_Tracks[4] = {{"YIA_circus_a_yoshi_joint", &kTrk_YIA_circus_a_yoshi}, {"YIA_circus_a_balloon_a_joint", &kTrk_YIA_circus_a_balloon_a}, {"YIA_circus_a_balloon_b_joint", &kTrk_YIA_circus_a_balloon_b}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_b_kanran_rz[3] = { { 0, 0, 0.0f }, { 600, 0, 180.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_b_kanran = {{0, 0, 0, 0, 0, kTrk_YIA_b_kanran_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_kanran_a_rz[3] = { { 0, 0, 0.0f }, { 600, 0, -180.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_kanran_a = {{0, 0, 0, 0, 0, kTrk_YIA_kanran_a_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_kanransya_Tracks[14] = {{"YIA_b_kanran_joint", &kTrk_YIA_b_kanran}, {"YIA_kanran_a_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_b_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_c_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_d_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_e_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_f_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_g_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_h_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_i_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_j_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_k_joint", &kTrk_YIA_kanran_a}, {"YIA_kanran_l_joint", &kTrk_YIA_kanran_a}, {0, &kTrk_None}};
extern "C" const char *const kChildren_YIA_kanran[3] = {"YIA_kanran_joint", "YIA_kanran_nullA_joint", 0};
extern "C" const ChildBinding kAnim_YIA_kanransya_Children[2] = {{"YIA_kanran_joint", kChildren_YIA_kanran}, {0, 0}};
extern "C" const TrackKey kTrk_YIA_waterfall_c_rx[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_waterfall_c = {{0, 0, 0, kTrk_YIA_waterfall_c_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_waterfall_b_ry[3] = { { 0, 0, 0.0f }, { 300, 0, 720.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_waterfall_b = {{0, 0, 0, 0, kTrk_YIA_waterfall_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_d_waterfall_a_ty[8] = { { 0, 0, 30.0f }, { 70, 0, 30.0f }, { 86, 0, -117.3f }, { 102, 0, -487.8f }, { 120, 0, -1346.36f }, { 149, 0, -3004.0f }, { 150, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_d_waterfall_a_tz[5] = { { 0, 0, -1150.0f }, { 75, 0, 186.0f }, { 149, 0, 186.0f }, { 150, 0, -1150.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_d_waterfall_a_rx[5] = { { 0, 0, 0.0f }, { 70, 0, 0.0f }, { 140, 0, 40.0f }, { 150, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_d_waterfall_a = {{0, kTrk_YIA_d_waterfall_a_ty, kTrk_YIA_d_waterfall_a_tz, kTrk_YIA_d_waterfall_a_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_waterfall_Tracks[5] = {{"YIA_d_waterfall_a_joint", &kTrk_YIA_d_waterfall_a}, {"YIA_waterfall_b_joint", &kTrk_YIA_waterfall_b}, {"YIA_waterfall_c_joint", &kTrk_YIA_waterfall_c}, {"YIA_waterfall_d_joint", &kTrk_YIA_waterfall_c}, {0, &kTrk_None}};
extern "C" const char kMapAnim_waterfallUvJoint[] = "YIA_c_waterfall_UV_joint";
extern "C" const TrackKey kTrk_YIA_b_viking_kamome_a_rz[6] = { { 0, 0, -20.0f }, { 75, 0, 20.0f }, { 150, 0, -20.0f }, { 225, 0, 20.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_b_viking_kamome_a = {{0, 0, 0, 0, 0, kTrk_YIA_b_viking_kamome_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_b_viking_kamome_b_rz[6] = { { 0, 0, 20.0f }, { 75, 0, -20.0f }, { 150, 0, 20.0f }, { 225, 0, -20.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_b_viking_kamome_b = {{0, 0, 0, 0, 0, kTrk_YIA_b_viking_kamome_b_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_c_viking_nami_tx[4] = { { 0, 0, 23.0f }, { 150, 0, 16.0f }, { 300, 0, 23.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_c_viking_nami = {{kTrk_YIA_c_viking_nami_tx, 0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_d_viking_nami_tx[4] = { { 0, 0, -8.0f }, { 158, 0, -0.8f }, { 300, 0, -8.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_d_viking_nami = {{kTrk_YIA_d_viking_nami_tx, 0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_a_viking_rz[16] = { { 0, 0, -60.0f }, { 17, 0, -57.67f }, { 34, 0, -49.88f }, { 48, 0, -37.58f }, { 101, 0, 37.93f }, { 114, 0, 50.49f }, { 131, 0, 57.69f }, { 150, 0, 60.0f }, { 169, 0, 57.32f }, { 185, 0, 49.39f }, { 201, 0, 34.06f }, { 250, 0, -38.2f }, { 263, 0, -50.27f }, { 280, 0, -57.66f }, { 300, 0, -60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_a_viking = {{0, 0, 0, 0, 0, kTrk_YIA_a_viking_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_viking_Tracks[7] = {{"YIA_a_viking_joint", &kTrk_YIA_a_viking}, {"YIA_b_viking_kamome_a_joint", &kTrk_YIA_b_viking_kamome_a}, {"YIA_b_viking_kamome_b_joint", &kTrk_YIA_b_viking_kamome_b}, {"YIA_b_viking_kamome_c_joint", &kTrk_YIA_b_viking_kamome_a}, {"YIA_c_viking_nami_joint", &kTrk_YIA_c_viking_nami}, {"YIA_d_viking_nami_joint", &kTrk_YIA_d_viking_nami}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_ghost_a_rz[14] = { { 0, 0, 11.74f }, { 30, 0, -11.74f }, { 60, 0, 11.74f }, { 90, 0, -11.74f }, { 120, 0, 11.74f }, { 150, 0, -11.74f }, { 180, 0, 11.74f }, { 210, 0, -11.74f }, { 240, 0, 11.74f }, { 270, 0, -11.74f }, { 300, 0, 11.74f }, { 330, 0, -11.74f }, { 360, 0, 11.74f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_a_sy[4] = { { 0, 0, 1.0f }, { 10, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_a[27] = {(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, kTrk_YIA_ghost_a_rz, (void *)0x0, kTrk_YIA_ghost_a_sy, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0};
extern "C" const TrackSet kTrk_YIA_ghost_b = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_ghost_a_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_c_ry[6] = { { 0, 0, 0.0f }, { 160, 0, 0.0f }, { 180, 0, 180.0f }, { 340, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_c_sy[4] = { { 0, 0, 1.0f }, { 30, 0, 1.3f }, { 60, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_c_tx[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_c = {{kTrk_YIA_ghost_c_tx, 0, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackSet kTrk_YIA_ghost_d = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_ghost_a_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_e_tx[4] = { { 0, 0, 274.0f }, { 180, 0, -282.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_e = {{kTrk_YIA_ghost_e_tx, 0, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_f_rz[8] = { { 0, 0, 2.39f }, { 60, 0, -14.73f }, { 120, 0, 2.27f }, { 180, 0, -14.45f }, { 240, 0, 2.23f }, { 301, 0, -14.04f }, { 360, 0, 2.39f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_f = {{0, 0, 0, 0, 0, kTrk_YIA_ghost_f_rz, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_g_tx[4] = { { 0, 0, 274.0f }, { 180, 0, -340.04f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_g_ty[8] = { { 0, 0, -136.45f }, { 19, 0, -15.0f }, { 160, 0, -15.0f }, { 180, 0, -136.45f }, { 199, 0, -17.0f }, { 339, 0, -14.0f }, { 360, 0, -136.45f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_g = {{kTrk_YIA_ghost_g_tx, kTrk_YIA_ghost_g_ty, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_h_tx[8] = { { 0, 0, 274.0f }, { 5, 0, 272.0f }, { 175, 0, -346.0f }, { 180, 0, -347.49f }, { 185, 0, -346.0f }, { 355, 0, 275.0f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_h_ty[12] = { { 0, 0, -344.02f }, { 31, 0, -119.0f }, { 64, 0, -155.0f }, { 126, 0, -155.0f }, { 151, 0, -127.0f }, { 180, 0, -371.0f }, { 211, 0, -119.0f }, { 244, 0, -155.0f }, { 306, 0, -155.0f }, { 331, 0, -127.0f }, { 360, 0, -344.02f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_h = {{kTrk_YIA_ghost_h_tx, kTrk_YIA_ghost_h_ty, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_i_tx[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_i_ty[4] = { { 0, 0, -117.73f }, { 180, 0, -289.82f }, { 360, 0, -117.73f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_i = {{kTrk_YIA_ghost_i_tx, kTrk_YIA_ghost_i_ty, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_j_ty[8] = { { 0, 0, -556.14f }, { 12, 0, -550.0f }, { 34, 0, -162.0f }, { 168, 0, -114.95f }, { 311, 0, -184.0f }, { 329, 0, -572.0f }, { 360, 0, -556.14f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_j = {{0, kTrk_YIA_ghost_j_ty, 0, 0, 0, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_k_tx[4] = { { 0, 0, 274.0f }, { 180, 0, -347.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_k_ty[4] = { { 0, 0, -137.28f }, { 180, 0, 51.71f }, { 360, 0, -137.28f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_k = {{kTrk_YIA_ghost_k_tx, kTrk_YIA_ghost_k_ty, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_l_tx[6] = { { 0, 0, 135.03f }, { 90, 0, -171.25f }, { 180, 0, 135.03f }, { 270, 0, -171.25f }, { 360, 0, 135.03f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_l_ty[6] = { { 0, 0, -152.36f }, { 90, 0, -77.78f }, { 180, 0, -152.36f }, { 270, 0, -76.71f }, { 360, 0, -152.36f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_l_ry[10] = { { 0, 0, 0.0f }, { 81, 0, 0.0f }, { 91, 0, 180.0f }, { 170, 0, 180.0f }, { 180, 0, 0.0f }, { 261, 0, 0.0f }, { 271, 0, 180.0f }, { 350, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_l_sy[4] = { { 0, 0, 1.0f }, { 15, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_l = {{kTrk_YIA_ghost_l_tx, kTrk_YIA_ghost_l_ty, 0, 0, kTrk_YIA_ghost_l_ry, 0, 0, kTrk_YIA_ghost_l_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_m_tx[4] = { { 0, 0, 156.18f }, { 180, 0, -198.07f }, { 360, 0, 156.18f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_m = {{kTrk_YIA_ghost_m_tx, 0, 0, 0, kTrk_YIA_ghost_c_ry, 0, 0, kTrk_YIA_ghost_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_candle_eff_sx[4] = { { 0, 0, 1.0f }, { 13, 0, 1.37f }, { 20, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_candle_eff = {{0, 0, 0, 0, 0, 0, kTrk_YIA_ghost_candle_eff_sx, kTrk_YIA_ghost_candle_eff_sx, 0}};
extern "C" const TrackKey kTrk_YIA_ghost_candle_fire_sx[6] = { { 0, 0, 1.0f }, { 13, 0, 0.59f }, { 20, 0, 1.37f }, { 33, 0, 0.75f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_candle_fire_sy[6] = { { 0, 0, 1.0f }, { 13, 0, 2.49f }, { 20, 0, 0.53f }, { 33, 0, 1.79f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_candle_fire_ry[3] = { { 0, 0, 0.0f }, { 180, 0, 720.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_ghost_candle_fire = {{0, 0, 0, 0, kTrk_YIA_ghost_candle_fire_ry, 0, kTrk_YIA_ghost_candle_fire_sx, kTrk_YIA_ghost_candle_fire_sy, kTrk_YIA_ghost_candle_fire_sx}};
extern "C" const TrackBinding kAnim_YIA_ghost_Tracks[16] = {{"YIA_ghost_a_joint", (const TrackSet *)kTrk_YIA_ghost_a}, {"YIA_ghost_b_joint", &kTrk_YIA_ghost_b}, {"YIA_ghost_c_joint", &kTrk_YIA_ghost_c}, {"YIA_ghost_d_joint", &kTrk_YIA_ghost_d}, {"YIA_ghost_e_joint", &kTrk_YIA_ghost_e}, {"YIA_ghost_f_joint", &kTrk_YIA_ghost_f}, {"YIA_ghost_g_joint", &kTrk_YIA_ghost_g}, {"YIA_ghost_h_joint", &kTrk_YIA_ghost_h}, {"YIA_ghost_i_joint", &kTrk_YIA_ghost_i}, {"YIA_ghost_j_joint", &kTrk_YIA_ghost_j}, {"YIA_ghost_k_joint", &kTrk_YIA_ghost_k}, {"YIA_ghost_l_joint", &kTrk_YIA_ghost_l}, {"YIA_ghost_m_joint", &kTrk_YIA_ghost_m}, {"YIA_ghost_candle_eff_joint", &kTrk_YIA_ghost_candle_eff}, {"YIA_ghost_candle_fire_joint", &kTrk_YIA_ghost_candle_fire}, {0, &kTrk_None}};
extern "C" const char *const kChildren_YIA_ghost_candle[15] = {"YIA_ghost_candle_joint", "YIA_ghost_candle_nullA_joint", "YIA_ghost_candle_nullB_joint", "YIA_ghost_candle_nullC_joint", "YIA_ghost_candle_nullD_joint", "YIA_ghost_candle_nullE_joint", "YIA_ghost_candle_nullF_joint", "YIA_ghost_candle_nullG_joint", "YIA_ghost_candle_nullH_joint", "YIA_ghost_candle_nullI_joint", "YIA_ghost_candle_nullJ_joint", "YIA_ghost_candle_nullK_joint", "YIA_ghost_candle_nullL_joint", "YIA_ghost_candle_nullM_joint", 0};
extern "C" const char *const kChildren_YIA_ghost_chandelier[4] = {"YIA_ghost_chandelier_joint", "YIA_ghost_chandelier_nullA_joint", "YIA_ghost_chandelier_nullB_joint", 0};
extern "C" const ChildBinding kAnim_YIA_ghost_Children[3] = {{"YIA_ghost_candle_joint", kChildren_YIA_ghost_candle}, {"YIA_ghost_chandelier_joint", kChildren_YIA_ghost_chandelier}, {0, 0}};
extern "C" const char *const kAnim_YIA_ghost_Animated[11] = {"YIA_a_ghost_UV_joint", "YIA_ghost_fire_f_joint", "YIA_ghost_fire_e_joint", "YIA_ghost_fire_d_joint", "YIA_ghost_fire_c_joint", "YIA_ghost_fire_b_joint", "YIA_ghost_fire_a_joint", "YIA_ghost_chandelier_a_joint", "YIA_ghost_a_a_joint", "YIA_ghost_a_b_joint", 0};
/* eight bytes, so in .sdata2 */
extern "C" const char *const kAnim_YIA_waterfall_Animated[2] = {kMapAnim_waterfallUvJoint, 0};
extern "C" const TrackKey kTrk_YIA_gondola_a_chara_rx[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gondola_a_chara = {{0, 0, 0, kTrk_YIA_gondola_a_chara_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gondola_a_egg_ry[3] = { { 0, 0, 0.0f }, { 360, 0, 1440.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gondola_a_egg = {{0, 0, 0, 0, kTrk_YIA_gondola_a_egg_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gondola_star_ry[3] = { { 0, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gondola_star = {{0, 0, 0, 0, kTrk_YIA_gondola_star_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_gondola_kasa_ry[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_gondola_kasa = {{0, 0, 0, 0, kTrk_YIA_gondola_kasa_ry, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_gondola_Tracks[27] = {{"YIA_gondola_a_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_b_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_c_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_d_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_e_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_f_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_g_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_h_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_i_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_j_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_k_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_l_chara_joint", &kTrk_YIA_gondola_a_chara}, {"YIA_gondola_a_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_b_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_c_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_d_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_e_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_f_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_g_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_h_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_i_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_j_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_k_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_l_egg_joint", &kTrk_YIA_gondola_a_egg}, {"YIA_gondola_star_joint", &kTrk_YIA_gondola_star}, {"YIA_gondola_kasa_joint", &kTrk_YIA_gondola_kasa}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_train_a_mini_a_rz[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_mini_a = {{0, 0, 0, 0, 0, kTrk_YIA_train_a_mini_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_mini_b_rz[4] = { { 0, 0, -5.0f }, { 21, 0, 5.0f }, { 42, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_mini_b = {{0, 0, 0, 0, 0, kTrk_YIA_train_a_mini_b_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_a_tx[7] = { { 0, 0, 7.19f }, { 27, 0, 40.0f }, { 28, 0, -0.74f }, { 34, 0, 0.79f }, { 39, 0, 4.01f }, { 42, 0, 7.19f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_smoke_a = {{kTrk_YIA_train_a_smoke_a_tx, 0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_aa_sx[7] = { { 0, 0, 2.41f }, { 7, 0, 2.89f }, { 27, 0, 2.24f }, { 28, 0, 0.6f }, { 36, 0, 2.03f }, { 42, 0, 2.41f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_smoke_aa = {{0, 0, 0, 0, 0, 0, kTrk_YIA_train_a_smoke_aa_sx, kTrk_YIA_train_a_smoke_aa_sx, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_b_tx[7] = { { 0, 0, 23.38f }, { 13, 0, 40.0f }, { 14, 0, -2.16f }, { 20, 0, -0.63f }, { 25, 0, 2.59f }, { 42, 0, 23.38f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_smoke_b = {{kTrk_YIA_train_a_smoke_b_tx, 0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_bb_sx[7] = { { 0, 0, 2.57f }, { 13, 0, 2.24f }, { 14, 0, 0.6f }, { 21, 0, 2.36f }, { 29, 0, 2.89f }, { 42, 0, 2.57f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_smoke_bb = {{0, 0, 0, 0, 0, 0, kTrk_YIA_train_a_smoke_bb_sx, kTrk_YIA_train_a_smoke_bb_sx, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_c_tx[6] = { { 0, 0, -1.62f }, { 7, 0, -0.08f }, { 12, 0, 3.13f }, { 41, 0, 40.0f }, { 42, 0, -1.62f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_smoke_c = {{kTrk_YIA_train_a_smoke_c_tx, 0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_cc_sx[6] = { { 0, 0, 0.6f }, { 7, 0, 2.36f }, { 14, 0, 2.89f }, { 41, 0, 2.45f }, { 42, 0, 0.6f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_smoke_cc = {{0, 0, 0, 0, 0, 0, kTrk_YIA_train_a_smoke_cc_sx, kTrk_YIA_train_a_smoke_cc_sx, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_train_a_rz[4] = { { 0, 0, 0.0f }, { 11, 0, -25.0f }, { 21, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_train_a = {{0, 0, 0, 0, 0, kTrk_YIA_train_a_train_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_train_b_sy[5] = { { 0, 0, 0.75f }, { 1, 0, 1.1f }, { 13, 0, 0.58f }, { 14, 0, 0.75f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_train_b = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_train_a_train_b_sy, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_train_rz[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a_train = {{0, 0, 0, 0, 0, kTrk_YIA_train_a_train_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_train_a_tx[3] = { { 0, 0, 6059.06f }, { 420, 0, 9551.32f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_train_a_tz[3] = { { 0, 0, 3585.2f }, { 420, 0, -19236.99f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_a = {{kTrk_YIA_train_a_tx, 0, kTrk_YIA_train_a_tz, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_train_a_Tracks[13] = {{"YIA_train_a_mini_a_joint", &kTrk_YIA_train_a_mini_a}, {"YIA_train_a_mini_b_joint", &kTrk_YIA_train_a_mini_b}, {"YIA_train_a_smoke_a_joint", &kTrk_YIA_train_a_smoke_a}, {"YIA_train_a_smoke_aa_joint", &kTrk_YIA_train_a_smoke_aa}, {"YIA_train_a_smoke_b_joint", &kTrk_YIA_train_a_smoke_b}, {"YIA_train_a_smoke_bb_joint", &kTrk_YIA_train_a_smoke_bb}, {"YIA_train_a_smoke_c_joint", &kTrk_YIA_train_a_smoke_c}, {"YIA_train_a_smoke_cc_joint", &kTrk_YIA_train_a_smoke_cc}, {"YIA_train_a_train_a_joint", &kTrk_YIA_train_a_train_a}, {"YIA_train_a_train_b_joint", &kTrk_YIA_train_a_train_b}, {"YIA_train_a_train_joint", &kTrk_YIA_train_a_train}, {"YIA_train_a_joint", &kTrk_YIA_train_a}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_train_b_tx[5] = { { 0, 0, 4741.42f }, { 192, 0, -4623.19f }, { 360, 0, -12816.32f }, { 420, 0, -13071.54f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_train_b_tz[5] = { { 0, 0, -23849.24f }, { 182, 0, -22426.24f }, { 311, 0, -15045.97f }, { 420, 0, -5436.3f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_train_b_ry[5] = { { 0, 0, 8.02f }, { 161, 0, 14.0f }, { 214, 0, 53.89f }, { 420, 0, 88.12f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_train_b = {{kTrk_YIA_train_b_tx, 0, kTrk_YIA_train_b_tz, 0, kTrk_YIA_train_b_ry, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_YIA_train_b_Tracks[13] = {{"YIA_train_b_mini_a_joint", &kTrk_YIA_train_a_mini_a}, {"YIA_train_b_mini_b_joint", &kTrk_YIA_train_a_mini_b}, {"YIA_train_b_smoke_a_joint", &kTrk_YIA_train_a_smoke_a}, {"YIA_train_b_smoke_aa_joint", &kTrk_YIA_train_a_smoke_aa}, {"YIA_train_b_smoke_b_joint", &kTrk_YIA_train_a_smoke_b}, {"YIA_train_b_smoke_bb_joint", &kTrk_YIA_train_a_smoke_bb}, {"YIA_train_b_smoke_c_joint", &kTrk_YIA_train_a_smoke_c}, {"YIA_train_b_smoke_cc_joint", &kTrk_YIA_train_a_smoke_cc}, {"YIA_train_b_train_a_joint", &kTrk_YIA_train_a_train_a}, {"YIA_train_b_train_b_joint", &kTrk_YIA_train_a_train_b}, {"YIA_train_b_train_joint", &kTrk_YIA_train_a_train}, {"YIA_train_b_joint", &kTrk_YIA_train_b}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_YIA_startB_s_ty[22] = { { 0, 0, 1488.01f }, { 11, 0, 1488.65f }, { 20, 0, 1490.15f }, { 42, 0, 1499.92f }, { 49, 0, 1501.41f }, { 60, 0, 1501.97f }, { 71, 0, 1501.55f }, { 78, 0, 1500.1f }, { 101, 0, 1490.19f }, { 110, 0, 1488.58f }, { 120, 0, 1488.01f }, { 130, 0, 1488.53f }, { 139, 0, 1489.87f }, { 162, 0, 1496.26f }, { 170, 0, 1497.48f }, { 180, 0, 1497.91f }, { 190, 0, 1497.48f }, { 198, 0, 1496.31f }, { 218, 0, 1490.24f }, { 228, 0, 1488.56f }, { 240, 0, 1488.01f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_startB_s = {{0, kTrk_YIA_startB_s_ty, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_YIA_startB_c_sy[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_startB_c = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_startB_c_sy, 0}};
extern "C" const TrackKey kTrk_YIA_startB_b_sy[12] = { { 0, 0, 0.9f }, { 15, 0, 0.9f }, { 30, 0, 0.91f }, { 90, 0, 0.99f }, { 105, 0, 1.0f }, { 120, 0, 1.0f }, { 135, 0, 1.0f }, { 150, 0, 0.99f }, { 210, 0, 0.91f }, { 225, 0, 0.9f }, { 240, 0, 0.9f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_startB_b = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_startB_b_sy, 0}};
extern "C" const TrackKey kTrk_YIA_startB_a_sy[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_YIA_startB_a = {{0, 0, 0, 0, 0, 0, 0, kTrk_YIA_startB_a_sy, 0}};
extern "C" const TrackBinding kAnim_YIA_startB_Tracks[5] = {{"YIA_startB_a_joint", &kTrk_YIA_startB_a}, {"YIA_startB_b_joint", &kTrk_YIA_startB_b}, {"YIA_startB_c_joint", &kTrk_YIA_startB_c}, {"YIA_startB_s_joint", &kTrk_YIA_startB_s}, {0, &kTrk_None}};
extern "C" const TrackGroup kMapAnimGroups_YIA[23] = {{"YIA_booB_a.dat", kAnim_YIA_booB_a_Tracks, kAnim_YIA_booB_a_Children, 0}, {"YIA_booB_b.dat", kAnim_YIA_booB_b_Tracks, kAnim_YIA_booB_b_Children, 0}, {"YIA_booB_c.dat", kAnim_YIA_booB_c_Tracks, kAnim_YIA_booB_c_Children, 0}, {"YIA_cake.dat", kAnim_YIA_cake_Tracks, 0, 0}, {"YIA_cakeB_a.dat", kAnim_YIA_cakeB_a_Tracks, 0, 0}, {"YIA_cakeB_b.dat", kAnim_YIA_cakeB_b_Tracks, 0, 0}, {"YIA_circus_a.dat", kAnim_YIA_circus_a_Tracks, 0, 0}, {"YIA_circus_b.dat", kAnim_YIA_circus_b_Tracks, 0, 0}, {"YIA_egg_a.dat", kAnim_YIA_egg_a_Tracks, 0, 0}, {"YIA_egg_b.dat", kAnim_YIA_egg_b_Tracks, 0, 0}, {"YIA_eggB.dat", kAnim_YIA_eggB_Tracks, kAnim_YIA_eggB_Children, 0}, {"YIA_kanransya.dat", kAnim_YIA_kanransya_Tracks, kAnim_YIA_kanransya_Children, 0}, {"YIA_ghost.dat", kAnim_YIA_ghost_Tracks, kAnim_YIA_ghost_Children, kAnim_YIA_ghost_Animated}, {"YIA_gear.dat", kAnim_YIA_gear_Tracks, 0, 0}, {"YIA_gearB_a.dat", kAnim_YIA_gearB_a_Tracks, 0, 0}, {"YIA_gearB_b.dat", kAnim_YIA_gearB_b_Tracks, 0, 0}, {"YIA_gondola.dat", kAnim_YIA_gondola_Tracks, 0, 0}, {"YIA_startB.dat", kAnim_YIA_startB_Tracks, 0, 0}, {"YIA_train_a.dat", kAnim_YIA_train_a_Tracks, 0, 0}, {"YIA_train_b.dat", kAnim_YIA_train_b_Tracks, 0, 0}, {"YIA_viking.dat", kAnim_YIA_viking_Tracks, 0, 0}, {"YIA_waterfall.dat", kAnim_YIA_waterfall_Tracks, 0, kAnim_YIA_waterfall_Animated}, {0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_airship_a_tx[10] = { { 0, 0, 2502.95f }, { 562, 0, 768.05f }, { 1125, 0, 616.48f }, { 1612, 0, 934.33f }, { 2250, 0, 2502.95f }, { 2737, 0, 4448.04f }, { 3225, 0, 4593.63f }, { 3787, 0, 3681.13f }, { 4500, 0, 2502.95f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_airship_a_ty[10] = { { 0, 0, 325.0f }, { 562, 0, 400.0f }, { 1125, 0, 325.0f }, { 1612, 0, 400.0f }, { 2250, 0, 325.0f }, { 2737, 0, 400.0f }, { 3225, 0, 325.0f }, { 3787, 0, 400.0f }, { 4500, 0, 325.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_airship_a_tz[10] = { { 0, 0, -7607.42f }, { 562, 0, -7386.14f }, { 1125, 0, -4045.66f }, { 1612, 0, -814.21f }, { 2250, 0, -1118.24f }, { 2737, 0, -1991.44f }, { 3225, 0, -4048.16f }, { 3787, 0, -6569.66f }, { 4500, 0, -7607.42f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_airship_a_ry[15] = { { 0, 0, -90.0f }, { 300, 0, -90.0f }, { 562, 0, -39.77f }, { 725, 0, 0.0f }, { 1125, 0, 0.0f }, { 1425, 0, 0.0f }, { 1612, 0, 61.14f }, { 1950, 0, 110.5f }, { 2250, 0, 110.5f }, { 2550, 0, 110.5f }, { 2737, 0, 145.61f }, { 2925, 0, 180.0f }, { 3225, 0, 180.0f }, { 4500, 0, 270.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_airship_a = {{kTrk_DNA_airship_a_tx, kTrk_DNA_airship_a_ty, kTrk_DNA_airship_a_tz, 0, kTrk_DNA_airship_a_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_a_rz[4] = { { 0, 0, 20.0f }, { 125, 0, -20.0f }, { 250, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_a = {{0, 0, 0, 0, 0, kTrk_DNA_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_b_rz[3] = { { 0, 0, 0.0f }, { 4500, 0, 27000.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_b = {{0, 0, 0, 0, 0, kTrk_DNA_b_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_airship_as_Tracks[5] = {{"DNA_airship_a_joint", &kTrk_DNA_airship_a}, {"DNA_a_joint", &kTrk_DNA_a}, {"DNA_b_joint", &kTrk_DNA_b}, {"DNA_c_joint", &kTrk_DNA_b}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_a1_a_rx[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a1_a = {{0, 0, 0, kTrk_DNA_dino_a1_a_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a1_b_rx[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a1_b = {{0, 0, 0, kTrk_DNA_dino_a1_b_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a1_c_rx[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a1_c = {{0, 0, 0, kTrk_DNA_dino_a1_c_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a1_d_rx[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a1_d = {{0, 0, 0, kTrk_DNA_dino_a1_d_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a2_a_rx[10] = { { 0, 0, 0.0f }, { 30, 0, 6.0f }, { 60, 0, -20.0f }, { 140, 0, -25.0f }, { 220, 0, -20.0f }, { 240, 0, 0.0f }, { 260, 0, 6.0f }, { 285, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a2_a = {{0, 0, 0, kTrk_DNA_dino_a2_a_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a2_b_rx[11] = { { 0, 0, 0.0f }, { 30, 0, -8.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, 0.0f }, { 260, 0, 4.0f }, { 280, 0, 4.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a2_b = {{0, 0, 0, kTrk_DNA_dino_a2_b_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a2_c_rx[11] = { { 0, 0, 0.0f }, { 30, 0, -6.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, -3.0f }, { 260, 0, 3.0f }, { 280, 0, 3.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a2_c = {{0, 0, 0, kTrk_DNA_dino_a2_c_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a2_d_rx[12] = { { 0, 0, 3.0f }, { 30, 0, 0.0f }, { 100, 0, 28.0f }, { 120, 0, 32.0f }, { 140, 0, 16.0f }, { 180, 0, 32.0f }, { 220, 0, 32.0f }, { 270, 0, 0.0f }, { 300, 0, 0.0f }, { 330, 0, 6.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a2_d = {{0, 0, 0, kTrk_DNA_dino_a2_d_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a2_e_rx[11] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, 6.0f }, { 120, 0, 35.0f }, { 150, 0, 35.0f }, { 170, 0, 0.0f }, { 190, 0, 32.0f }, { 200, 0, 32.0f }, { 230, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a2_e_ty[8] = { { 0, 0, -3.0f }, { 30, 0, 0.8f }, { 60, 0, -3.0f }, { 240, 0, -3.0f }, { 260, 0, 0.8f }, { 285, 0, -3.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a2_e = {{0, kTrk_DNA_dino_a2_e_ty, 0, kTrk_DNA_dino_a2_e_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a2_f_rx[12] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, -40.0f }, { 120, 0, -10.0f }, { 150, 0, -10.0f }, { 170, 0, -36.0f }, { 190, 0, -12.0f }, { 210, 0, -36.0f }, { 220, 0, -36.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a2_f = {{0, kTrk_DNA_dino_a2_e_ty, 0, kTrk_DNA_dino_a2_f_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a3_a_rx[6] = { { 0, 0, -1.0f }, { 120, 0, 0.0f }, { 180, 0, 3.0f }, { 240, 0, 0.0f }, { 360, 0, -1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a3_a = {{0, 0, 0, kTrk_DNA_dino_a3_a_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a3_b_rx[6] = { { 0, 0, -2.5f }, { 120, 0, 0.0f }, { 180, 0, 9.0f }, { 240, 0, 0.0f }, { 360, 0, -2.5f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a3_b = {{0, 0, 0, kTrk_DNA_dino_a3_b_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a3_c_rx[6] = { { 0, 0, -7.0f }, { 120, 0, -6.0f }, { 180, 0, -3.0f }, { 240, 0, -6.0f }, { 360, 0, -7.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a3_c_ry[6] = { { 0, 0, 9.0f }, { 120, 0, 16.0f }, { 180, 0, 16.0f }, { 240, 0, 9.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a3_c = {{0, 0, 0, kTrk_DNA_dino_a3_c_rx, kTrk_DNA_dino_a3_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a3_d_rx[10] = { { 0, 0, 0.0f }, { 120, 0, 0.0f }, { 180, 0, 25.0f }, { 210, 0, 3.0f }, { 280, 0, 0.0f }, { 300, 0, 9.0f }, { 320, 0, 0.0f }, { 340, 0, 9.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a3_d = {{0, 0, 0, kTrk_DNA_dino_a3_d_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_al_a_sx[4] = { { 0, 0, 2.2f }, { 60, 0, 1.5f }, { 90, 0, 2.2f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_al_a = {{0, 0, 0, 0, 0, 0, kTrk_DNA_dino_al_a_sx, kTrk_DNA_dino_al_a_sx, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_al_Tracks[23] = {{"DNA_dino_a1_a_joint", &kTrk_DNA_dino_a1_a}, {"DNA_dino_a1_b_joint", &kTrk_DNA_dino_a1_b}, {"DNA_dino_a1_c_joint", &kTrk_DNA_dino_a1_c}, {"DNA_dino_a1_d_joint", &kTrk_DNA_dino_a1_d}, {"DNA_dino_a2_a_joint", &kTrk_DNA_dino_a2_a}, {"DNA_dino_a2_b_joint", &kTrk_DNA_dino_a2_b}, {"DNA_dino_a2_c_joint", &kTrk_DNA_dino_a2_c}, {"DNA_dino_a2_d_joint", &kTrk_DNA_dino_a2_d}, {"DNA_dino_a2_e_joint", &kTrk_DNA_dino_a2_e}, {"DNA_dino_a2_f_joint", &kTrk_DNA_dino_a2_f}, {"DNA_dino_a3_a_joint", &kTrk_DNA_dino_a3_a}, {"DNA_dino_a3_b_joint", &kTrk_DNA_dino_a3_b}, {"DNA_dino_a3_c_joint", &kTrk_DNA_dino_a3_c}, {"DNA_dino_a3_d_joint", &kTrk_DNA_dino_a3_d}, {"DNA_dino_al_a_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_b_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_c_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_d_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_e_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_f_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_g_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_al_h_joint", &kTrk_DNA_dino_al_a}, {0, &kTrk_None}};
extern "C" const TrackBinding kAnim_DNA_dino_alr_Tracks[19] = {{"DNA_dino_a1_a_joint", &kTrk_DNA_dino_a1_a}, {"DNA_dino_a1_b_joint", &kTrk_DNA_dino_a1_b}, {"DNA_dino_a1_c_joint", &kTrk_DNA_dino_a1_c}, {"DNA_dino_a1_d_joint", &kTrk_DNA_dino_a1_d}, {"DNA_dino_a2_a_joint", &kTrk_DNA_dino_a2_a}, {"DNA_dino_a2_b_joint", &kTrk_DNA_dino_a2_b}, {"DNA_dino_a2_c_joint", &kTrk_DNA_dino_a2_c}, {"DNA_dino_a2_d_joint", &kTrk_DNA_dino_a2_d}, {"DNA_dino_a2_e_joint", &kTrk_DNA_dino_a2_e}, {"DNA_dino_a2_f_joint", &kTrk_DNA_dino_a2_f}, {"DNA_dino_a3_a_joint", &kTrk_DNA_dino_a3_a}, {"DNA_dino_a3_b_joint", &kTrk_DNA_dino_a3_b}, {"DNA_dino_a3_c_joint", &kTrk_DNA_dino_a3_c}, {"DNA_dino_a3_d_joint", &kTrk_DNA_dino_a3_d}, {"DNA_dino_alr_a_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_alr_b_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_alr_c_joint", &kTrk_DNA_dino_al_a}, {"DNA_dino_alr_d_joint", &kTrk_DNA_dino_al_a}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_a4_a_rx[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a4_a[21] = {(void *)0x0, (void *)0x0, (void *)0x0, kTrk_DNA_dino_a4_a_rx, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x41100000, (void *)HALF_WORDS(60, 0), (void *)0x0, (void *)HALF_WORDS(180, 0), (void *)0xC0200000, (void *)HALF_WORDS(300, 0), (void *)0x0, (void *)HALF_WORDS(360, 0), (void *)0x41100000, (void *)HALF_WORDS(-1, 0), (void *)0x0};
extern "C" const TrackSet kTrk_DNA_dino_a4_b = {{0, 0, 0, kTrk_DNA_dino_a4_a_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a4_c_rx[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a4_c_ry[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a4_c = {{0, 0, 0, kTrk_DNA_dino_a4_c_rx, kTrk_DNA_dino_a4_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a4_d_rx[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a4_d = {{0, 0, 0, kTrk_DNA_dino_a4_d_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a5_a_rx[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a5_a = {{0, 0, 0, kTrk_DNA_dino_a5_a_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a5_b_rx[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a5_b = {{0, 0, 0, kTrk_DNA_dino_a5_b_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a5_c_rx[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a5_c_ry[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a5_c = {{0, 0, 0, kTrk_DNA_dino_a5_c_rx, kTrk_DNA_dino_a5_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_a5_d_rx[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a5_d = {{0, 0, 0, kTrk_DNA_dino_a5_d_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_as_a_sx[4] = { { 0, 0, 4.4f }, { 60, 0, 2.4f }, { 90, 0, 4.4f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_as_a = {{0, 0, 0, 0, 0, 0, kTrk_DNA_dino_as_a_sx, kTrk_DNA_dino_as_a_sx, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_as_Tracks[27] = {{"DNA_dino_a1_a_joint", &kTrk_DNA_dino_a1_a}, {"DNA_dino_a1_b_joint", &kTrk_DNA_dino_a1_b}, {"DNA_dino_a1_c_joint", &kTrk_DNA_dino_a1_c}, {"DNA_dino_a1_d_joint", &kTrk_DNA_dino_a1_d}, {"DNA_dino_a2_a_joint", &kTrk_DNA_dino_a2_a}, {"DNA_dino_a2_b_joint", &kTrk_DNA_dino_a2_b}, {"DNA_dino_a2_c_joint", &kTrk_DNA_dino_a2_c}, {"DNA_dino_a2_d_joint", &kTrk_DNA_dino_a2_d}, {"DNA_dino_a2_e_joint", &kTrk_DNA_dino_a2_e}, {"DNA_dino_a2_f_joint", &kTrk_DNA_dino_a2_f}, {"DNA_dino_a3_a_joint", &kTrk_DNA_dino_a3_a}, {"DNA_dino_a3_b_joint", &kTrk_DNA_dino_a3_b}, {"DNA_dino_a3_c_joint", &kTrk_DNA_dino_a3_c}, {"DNA_dino_a3_d_joint", &kTrk_DNA_dino_a3_d}, {"DNA_dino_a4_a_joint", (const TrackSet *)kTrk_DNA_dino_a4_a}, {"DNA_dino_a4_b_joint", &kTrk_DNA_dino_a4_b}, {"DNA_dino_a4_c_joint", &kTrk_DNA_dino_a4_c}, {"DNA_dino_a4_d_joint", &kTrk_DNA_dino_a4_d}, {"DNA_dino_a5_a_joint", &kTrk_DNA_dino_a5_a}, {"DNA_dino_a5_b_joint", &kTrk_DNA_dino_a5_b}, {"DNA_dino_a5_c_joint", &kTrk_DNA_dino_a5_c}, {"DNA_dino_a5_d_joint", &kTrk_DNA_dino_a5_d}, {"DNA_dino_as_a_joint", &kTrk_DNA_dino_as_a}, {"DNA_dino_as_b_joint", &kTrk_DNA_dino_as_a}, {"DNA_dino_as_c_joint", &kTrk_DNA_dino_as_a}, {"DNA_dino_as_d_joint", &kTrk_DNA_dino_as_a}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_a4_c_ry_2[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, -12.0f }, { 300, 0, -12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_a4_c_2 = {{0, 0, 0, kTrk_DNA_dino_a4_c_rx, kTrk_DNA_dino_a4_c_ry_2, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_asr_Tracks[27] = {{"DNA_dino_a1_a_joint", &kTrk_DNA_dino_a1_a}, {"DNA_dino_a1_b_joint", &kTrk_DNA_dino_a1_b}, {"DNA_dino_a1_c_joint", &kTrk_DNA_dino_a1_c}, {"DNA_dino_a1_d_joint", &kTrk_DNA_dino_a1_d}, {"DNA_dino_a2_a_joint", &kTrk_DNA_dino_a2_a}, {"DNA_dino_a2_b_joint", &kTrk_DNA_dino_a2_b}, {"DNA_dino_a2_c_joint", &kTrk_DNA_dino_a2_c}, {"DNA_dino_a2_d_joint", &kTrk_DNA_dino_a2_d}, {"DNA_dino_a2_e_joint", &kTrk_DNA_dino_a2_e}, {"DNA_dino_a2_f_joint", &kTrk_DNA_dino_a2_f}, {"DNA_dino_a3_a_joint", &kTrk_DNA_dino_a3_a}, {"DNA_dino_a3_b_joint", &kTrk_DNA_dino_a3_b}, {"DNA_dino_a3_c_joint", &kTrk_DNA_dino_a3_c}, {"DNA_dino_a3_d_joint", &kTrk_DNA_dino_a3_d}, {"DNA_dino_a4_a_joint", (const TrackSet *)kTrk_DNA_dino_a4_a}, {"DNA_dino_a4_b_joint", &kTrk_DNA_dino_a4_b}, {"DNA_dino_a4_c_joint", &kTrk_DNA_dino_a4_c_2}, {"DNA_dino_a4_d_joint", &kTrk_DNA_dino_a4_d}, {"DNA_dino_a5_a_joint", &kTrk_DNA_dino_a5_a}, {"DNA_dino_a5_b_joint", &kTrk_DNA_dino_a5_b}, {"DNA_dino_a5_c_joint", &kTrk_DNA_dino_a4_c_2}, {"DNA_dino_a5_d_joint", &kTrk_DNA_dino_a5_d}, {"DNA_dino_asr_a_joint", &kTrk_DNA_dino_as_a}, {"DNA_dino_asr_b_joint", &kTrk_DNA_dino_as_a}, {"DNA_dino_asr_c_joint", &kTrk_DNA_dino_as_a}, {"DNA_dino_asr_d_joint", &kTrk_DNA_dino_as_a}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_c_a_tx[37] = { { 0, 0, 4881.12f }, { 60, 0, 4629.21f }, { 120, 0, 4336.29f }, { 180, 0, 4080.42f }, { 240, 0, 3974.32f }, { 300, 0, 3952.59f }, { 360, 0, 3745.03f }, { 420, 0, 3378.43f }, { 480, 0, 2936.68f }, { 540, 0, 2534.54f }, { 600, 0, 2138.3f }, { 660, 0, 1687.48f }, { 720, 0, 1235.7f }, { 780, 0, 799.54f }, { 840, 0, 550.14f }, { 900, 0, 600.9f }, { 960, 0, 1001.71f }, { 1020, 0, 1368.98f }, { 1080, 0, 1588.86f }, { 1140, 0, 1818.83f }, { 1200, 0, 2182.71f }, { 1260, 0, 2589.52f }, { 1320, 0, 3021.02f }, { 1380, 0, 3462.31f }, { 1440, 0, 3857.79f }, { 1500, 0, 4168.74f }, { 1560, 0, 4344.89f }, { 1620, 0, 4343.12f }, { 1680, 0, 4216.3f }, { 1740, 0, 4035.72f }, { 1800, 0, 3920.68f }, { 1860, 0, 4051.59f }, { 1920, 0, 4435.8f }, { 1980, 0, 4838.84f }, { 2040, 0, 4945.42f }, { 2070, 0, 4881.12f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_a_ty[37] = { { 0, 0, 519.07f }, { 60, 0, 600.19f }, { 120, 0, 483.28f }, { 180, 0, 187.21f }, { 240, 0, 140.09f }, { 300, 0, 199.33f }, { 360, 0, 312.23f }, { 420, 0, 411.65f }, { 480, 0, 496.57f }, { 540, 0, 542.78f }, { 600, 0, 544.26f }, { 660, 0, 494.37f }, { 720, 0, 434.78f }, { 780, 0, 442.03f }, { 840, 0, 557.24f }, { 900, 0, 726.05f }, { 960, 0, 779.57f }, { 1020, 0, 681.24f }, { 1080, 0, 491.28f }, { 1140, 0, 229.14f }, { 1200, 0, 152.54f }, { 1260, 0, 241.24f }, { 1320, 0, 364.99f }, { 1380, 0, 466.76f }, { 1440, 0, 522.08f }, { 1500, 0, 548.7f }, { 1560, 0, 564.09f }, { 1620, 0, 576.61f }, { 1680, 0, 585.22f }, { 1740, 0, 589.37f }, { 1800, 0, 590.0f }, { 1860, 0, 590.0f }, { 1920, 0, 590.0f }, { 1980, 0, 589.69f }, { 2040, 0, 559.03f }, { 2070, 0, 519.07f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_a_tz[37] = { { 0, 0, -2858.35f }, { 60, 0, -2490.12f }, { 120, 0, -2154.61f }, { 180, 0, -1788.43f }, { 240, 0, -1347.08f }, { 300, 0, -892.48f }, { 360, 0, -504.8f }, { 420, 0, -249.59f }, { 480, 0, -206.0f }, { 540, 0, -420.82f }, { 600, 0, -653.02f }, { 660, 0, -695.93f }, { 720, 0, -630.66f }, { 780, 0, -736.52f }, { 840, 0, -1094.95f }, { 900, 0, -1507.56f }, { 960, 0, -1658.21f }, { 1020, 0, -1420.48f }, { 1080, 0, -1065.17f }, { 1140, 0, -767.13f }, { 1200, 0, -508.77f }, { 1260, 0, -314.64f }, { 1320, 0, -218.54f }, { 1380, 0, -280.01f }, { 1440, 0, -504.95f }, { 1500, 0, -841.11f }, { 1560, 0, -1262.76f }, { 1620, 0, -1720.68f }, { 1680, 0, -2162.47f }, { 1740, 0, -2586.01f }, { 1800, 0, -3028.8f }, { 1860, 0, -3462.59f }, { 1920, 0, -3688.15f }, { 1980, 0, -3509.52f }, { 2040, 0, -3074.84f }, { 2070, 0, -2858.35f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_a = {{kTrk_DNA_dino_c_a_tx, kTrk_DNA_dino_c_a_ty, kTrk_DNA_dino_c_a_tz, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_b_ry[19] = { { 0, 0, -25.0f }, { 120, 0, -38.0f }, { 240, 0, -15.0f }, { 360, 0, -41.0f }, { 480, 0, -110.0f }, { 600, 0, -100.0f }, { 720, 0, -90.0f }, { 840, 0, -165.0f }, { 960, 0, -280.0f }, { 1080, 0, -333.0f }, { 1200, 0, -296.0f }, { 1320, 0, -275.0f }, { 1440, 0, -235.0f }, { 1560, 0, -190.0f }, { 1680, 0, -160.0f }, { 1800, 0, -172.0f }, { 1920, 0, -275.0f }, { 2070, 0, -385.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_b = {{0, 0, 0, 0, kTrk_DNA_dino_c_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_c_rz[14] = { { 0, 0, 30.0f }, { 120, 0, 5.0f }, { 240, 0, -30.0f }, { 360, 0, 40.0f }, { 480, 0, 40.0f }, { 600, 0, -15.0f }, { 720, 0, 30.0f }, { 960, 0, 45.0f }, { 1080, 0, 0.0f }, { 1320, 0, -30.0f }, { 1680, 0, -25.0f }, { 1800, 0, 45.0f }, { 2070, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_c = {{0, 0, 0, 0, 0, kTrk_DNA_dino_c_c_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_d_rx[14] = { { 0, 0, 20.0f }, { 240, 0, 3.0f }, { 360, 0, -6.0f }, { 480, 0, 0.0f }, { 600, 0, 6.0f }, { 720, 0, 9.0f }, { 840, 0, -15.0f }, { 960, 0, 6.0f }, { 1080, 0, 40.0f }, { 1260, 0, -3.0f }, { 1380, 0, -3.0f }, { 1560, 0, 0.0f }, { 1840, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_d = {{0, 0, 0, kTrk_DNA_dino_c_d_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_e_rx[6] = { { 0, 0, -4.84f }, { 10, 0, -5.84f }, { 30, 0, 0.0f }, { 75, 0, 4.88f }, { 90, 0, -4.84f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_e_ry[6] = { { 0, 0, 7.03f }, { 10, 0, 6.23f }, { 30, 0, 8.53f }, { 75, 0, 6.83f }, { 90, 0, 7.03f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_e_rz[6] = { { 0, 0, -34.68f }, { 10, 0, -43.29f }, { 30, 0, 0.0f }, { 75, 0, 35.76f }, { 90, 0, -34.68f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_e = {{0, 0, 0, kTrk_DNA_dino_c_e_rx, kTrk_DNA_dino_c_e_ry, kTrk_DNA_dino_c_e_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_f_ry[6] = { { 0, 0, -7.03f }, { 10, 0, -6.23f }, { 30, 0, -8.53f }, { 75, 0, -6.83f }, { 90, 0, -7.03f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_f_rz[6] = { { 0, 0, 34.68f }, { 10, 0, 43.29f }, { 30, 0, 0.0f }, { 75, 0, -35.76f }, { 90, 0, 34.68f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_f = {{0, 0, 0, kTrk_DNA_dino_c_e_rx, kTrk_DNA_dino_c_f_ry, kTrk_DNA_dino_c_f_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_g_rx[5] = { { 0, 0, 4.0f }, { 20, 0, 5.0f }, { 75, 0, -5.0f }, { 90, 0, 4.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_g = {{0, 0, 0, kTrk_DNA_dino_c_g_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_c_h_rx[5] = { { 0, 0, -9.0f }, { 10, 0, -8.5f }, { 65, 0, 0.0f }, { 75, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_c_h = {{0, 0, 0, kTrk_DNA_dino_c_h_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_c_Tracks[9] = {{"DNA_dino_c_a_joint", &kTrk_DNA_dino_c_a}, {"DNA_dino_c_b_joint", &kTrk_DNA_dino_c_b}, {"DNA_dino_c_c_joint", &kTrk_DNA_dino_c_c}, {"DNA_dino_c_d_joint", &kTrk_DNA_dino_c_d}, {"DNA_dino_c_e_joint", &kTrk_DNA_dino_c_e}, {"DNA_dino_c_f_joint", &kTrk_DNA_dino_c_f}, {"DNA_dino_c_g_joint", &kTrk_DNA_dino_c_g}, {"DNA_dino_c_h_joint", &kTrk_DNA_dino_c_h}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_d1_a_tx[6] = { { 0, 0, 3466.76f }, { 120, 0, 3410.02f }, { 240, 0, 3392.04f }, { 360, 0, 3449.63f }, { 480, 0, 3466.76f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d1_a_tz[6] = { { 0, 0, -4794.62f }, { 120, 0, -4882.88f }, { 240, 0, -4790.65f }, { 360, 0, -4725.39f }, { 480, 0, -4794.62f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_a = {{kTrk_DNA_dino_d1_a_tx, 0, kTrk_DNA_dino_d1_a_tz, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_b_ty[6] = { { 0, 0, -5.0f }, { 120, 0, -15.89f }, { 240, 0, -5.0f }, { 360, 0, -15.89f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_b = {{0, kTrk_DNA_dino_d1_b_ty, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_c_rx[6] = { { 0, 0, 33.0f }, { 120, 0, 35.0f }, { 240, 0, 33.0f }, { 360, 0, 35.0f }, { 480, 0, 33.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d1_c_ry[6] = { { 0, 0, 5.0f }, { 120, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_c = {{0, 0, 0, kTrk_DNA_dino_d1_c_rx, kTrk_DNA_dino_d1_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_d_rx[6] = { { 0, 0, 18.0f }, { 120, 0, 20.0f }, { 240, 0, 18.0f }, { 360, 0, 20.0f }, { 480, 0, 18.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_d = {{0, 0, 0, kTrk_DNA_dino_d1_d_rx, kTrk_DNA_dino_d1_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_f_rz[6] = { { 0, 0, -5.0f }, { 120, 0, 5.0f }, { 240, 0, 0.0f }, { 360, 0, -5.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_f = {{0, 0, 0, 0, 0, kTrk_DNA_dino_d1_f_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_g_rx[8] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, 15.0f }, { 180, 0, 3.0f }, { 240, 0, 3.0f }, { 330, 0, 15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_g = {{0, 0, 0, kTrk_DNA_dino_d1_g_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_h_rx[6] = { { 0, 0, 40.0f }, { 120, 0, 55.0f }, { 260, 0, 40.0f }, { 360, 0, 55.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_h = {{0, 0, 0, kTrk_DNA_dino_d1_h_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_i_rx[6] = { { 0, 0, -10.0f }, { 120, 0, 0.0f }, { 240, 0, -10.0f }, { 360, 0, 0.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_i = {{0, 0, 0, kTrk_DNA_dino_d1_i_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_j_rx[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_j = {{0, 0, 0, kTrk_DNA_dino_d1_j_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_k_rx[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_k = {{0, 0, 0, kTrk_DNA_dino_d1_k_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_l_rx[6] = { { 0, 0, -20.0f }, { 120, 0, 15.0f }, { 240, 0, -20.0f }, { 360, 0, 5.0f }, { 480, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_l = {{0, 0, 0, kTrk_DNA_dino_d1_l_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d1_m_rx[6] = { { 0, 0, 15.0f }, { 120, 0, -20.0f }, { 240, 0, 20.0f }, { 360, 0, -30.0f }, { 480, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d1_m = {{0, 0, 0, kTrk_DNA_dino_d1_m_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_a_tx[6] = { { 0, 0, 1998.32f }, { 120, 0, 1931.52f }, { 240, 0, 1902.89f }, { 360, 0, 1980.32f }, { 480, 0, 1998.32f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_a_tz[6] = { { 0, 0, -5454.22f }, { 120, 0, -5497.16f }, { 240, 0, -5382.65f }, { 360, 0, -5351.63f }, { 480, 0, -5454.22f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_a_ry[5] = { { 0, 0, 135.0f }, { 120, 0, 145.0f }, { 360, 0, 125.0f }, { 480, 0, 135.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_a = {{kTrk_DNA_dino_d2_a_tx, 0, kTrk_DNA_dino_d2_a_tz, 0, kTrk_DNA_dino_d2_a_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_b_ty[6] = { { 0, 0, 0.0f }, { 120, 0, 15.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_b = {{0, kTrk_DNA_dino_d2_b_ty, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_c_rx[5] = { { 0, 0, 40.0f }, { 300, 0, 35.0f }, { 360, 0, 35.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_c_ry[5] = { { 0, 0, -5.0f }, { 300, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_c = {{0, 0, 0, kTrk_DNA_dino_d2_c_rx, kTrk_DNA_dino_d2_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_d_rx[7] = { { 0, 0, 20.0f }, { 120, 0, 25.0f }, { 180, 0, 25.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_d_ry[5] = { { 0, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_d = {{0, 0, 0, kTrk_DNA_dino_d2_d_rx, kTrk_DNA_dino_d2_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_e_rx[7] = { { 0, 0, 20.0f }, { 120, 0, 23.0f }, { 180, 0, 23.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_e = {{0, 0, 0, kTrk_DNA_dino_d2_e_rx, kTrk_DNA_dino_d2_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_f_rx[6] = { { 0, 0, -75.0f }, { 120, 0, -75.0f }, { 240, 0, -55.0f }, { 360, 0, -55.0f }, { 480, 0, -75.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_f_ry[6] = { { 0, 0, -15.0f }, { 120, 0, 10.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { 480, 0, -15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_f_rz[5] = { { 0, 0, 0.0f }, { 240, 0, 20.0f }, { 360, 0, -10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_f = {{0, 0, 0, kTrk_DNA_dino_d2_f_rx, kTrk_DNA_dino_d2_f_ry, kTrk_DNA_dino_d2_f_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_g_rx[8] = { { 0, 0, 22.0f }, { 62, 0, 5.0f }, { 120, 0, 22.0f }, { 180, 0, 0.0f }, { 240, 0, 3.0f }, { 420, 0, 0.0f }, { 480, 0, 22.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_g = {{0, 0, 0, kTrk_DNA_dino_d2_g_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_h_rx[6] = { { 0, 0, 55.0f }, { 120, 0, 45.0f }, { 240, 0, 55.0f }, { 360, 0, 40.0f }, { 480, 0, 55.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_h = {{0, 0, 0, kTrk_DNA_dino_d2_h_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_i_rx[6] = { { 0, 0, 0.0f }, { 120, 0, -15.0f }, { 240, 0, 0.0f }, { 360, 0, -15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_i = {{0, 0, 0, kTrk_DNA_dino_d2_i_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_j_rx[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_j = {{0, 0, 0, kTrk_DNA_dino_d2_j_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_k_rx[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_k = {{0, 0, 0, kTrk_DNA_dino_d2_k_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_l_rx[7] = { { 0, 0, 25.0f }, { 30, 0, 30.0f }, { 120, 0, -10.0f }, { 240, 0, 5.0f }, { 390, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_l = {{0, 0, 0, kTrk_DNA_dino_d2_l_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_d2_m_rx[6] = { { 0, 0, 25.0f }, { 120, 0, -15.0f }, { 240, 0, 10.0f }, { 360, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_d2_m = {{0, 0, 0, kTrk_DNA_dino_d2_m_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_d_Tracks[27] = {{"DNA_dino_d1_a_joint", &kTrk_DNA_dino_d1_a}, {"DNA_dino_d1_b_joint", &kTrk_DNA_dino_d1_b}, {"DNA_dino_d1_c_joint", &kTrk_DNA_dino_d1_c}, {"DNA_dino_d1_d_joint", &kTrk_DNA_dino_d1_d}, {"DNA_dino_d1_e_joint", &kTrk_DNA_dino_d1_d}, {"DNA_dino_d1_f_joint", &kTrk_DNA_dino_d1_f}, {"DNA_dino_d1_g_joint", &kTrk_DNA_dino_d1_g}, {"DNA_dino_d1_h_joint", &kTrk_DNA_dino_d1_h}, {"DNA_dino_d1_i_joint", &kTrk_DNA_dino_d1_i}, {"DNA_dino_d1_j_joint", &kTrk_DNA_dino_d1_j}, {"DNA_dino_d1_k_joint", &kTrk_DNA_dino_d1_k}, {"DNA_dino_d1_l_joint", &kTrk_DNA_dino_d1_l}, {"DNA_dino_d1_m_joint", &kTrk_DNA_dino_d1_m}, {"DNA_dino_d2_a_joint", &kTrk_DNA_dino_d2_a}, {"DNA_dino_d2_b_joint", &kTrk_DNA_dino_d2_b}, {"DNA_dino_d2_c_joint", &kTrk_DNA_dino_d2_c}, {"DNA_dino_d2_d_joint", &kTrk_DNA_dino_d2_d}, {"DNA_dino_d2_e_joint", &kTrk_DNA_dino_d2_e}, {"DNA_dino_d2_f_joint", &kTrk_DNA_dino_d2_f}, {"DNA_dino_d2_g_joint", &kTrk_DNA_dino_d2_g}, {"DNA_dino_d2_h_joint", &kTrk_DNA_dino_d2_h}, {"DNA_dino_d2_i_joint", &kTrk_DNA_dino_d2_i}, {"DNA_dino_d2_j_joint", &kTrk_DNA_dino_d2_j}, {"DNA_dino_d2_k_joint", &kTrk_DNA_dino_d2_k}, {"DNA_dino_d2_l_joint", &kTrk_DNA_dino_d2_l}, {"DNA_dino_d2_m_joint", &kTrk_DNA_dino_d2_m}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_f_a_rx[6] = { { 0, 0, -70.0f }, { 60, 0, -65.0f }, { 120, 0, -55.0f }, { 360, 0, -72.0f }, { 420, 0, -70.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_a_ry[6] = { { 0, 0, 12.0f }, { 60, 0, 12.0f }, { 120, 0, 20.0f }, { 360, 0, 14.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_a_rz[6] = { { 0, 0, 12.0f }, { 60, 0, 20.0f }, { 120, 0, 15.0f }, { 360, 0, 15.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_a = {{0, 0, 0, kTrk_DNA_dino_f_a_rx, kTrk_DNA_dino_f_a_ry, kTrk_DNA_dino_f_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_b_ry[5] = { { 0, 0, 20.0f }, { 60, 0, 30.0f }, { 360, 0, 25.0f }, { 420, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_b = {{0, 0, 0, 0, kTrk_DNA_dino_f_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_c_rx[10] = { { 0, 0, 25.0f }, { 60, 0, -10.0f }, { 120, 0, -20.0f }, { 180, 0, -40.0f }, { 210, 0, -45.0f }, { 240, 0, -40.0f }, { 300, 0, -18.0f }, { 360, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_c_ry[9] = { { 0, 0, 40.0f }, { 60, 0, 50.0f }, { 120, 0, 50.0f }, { 180, 0, 60.0f }, { 240, 0, 60.0f }, { 300, 0, 38.0f }, { 360, 0, 45.0f }, { 420, 0, 40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_c = {{0, 0, 0, kTrk_DNA_dino_f_c_rx, kTrk_DNA_dino_f_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_d_ry[6] = { { 0, 0, 15.0f }, { 180, 0, 30.0f }, { 210, 0, 30.0f }, { 360, 0, 20.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_d = {{0, 0, 0, 0, kTrk_DNA_dino_f_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_e_rx[9] = { { 0, 0, 15.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { 180, 0, -20.0f }, { 210, 0, -20.0f }, { 300, 0, -8.27f }, { 360, 0, -10.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_e_ry[9] = { { 0, 0, 30.0f }, { 60, 0, 30.0f }, { 120, 0, 25.0f }, { 180, 0, 45.0f }, { 210, 0, 45.0f }, { 300, 0, 30.0f }, { 360, 0, 33.0f }, { 420, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_e = {{0, 0, 0, kTrk_DNA_dino_f_e_rx, kTrk_DNA_dino_f_e_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_f_ry[7] = { { 0, 0, 25.0f }, { 120, 0, 20.0f }, { 180, 0, -15.0f }, { 210, 0, -20.0f }, { 300, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_f = {{0, 0, 0, 0, kTrk_DNA_dino_f_f_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_g_rx[12] = { { 0, 0, -40.0f }, { 60, 0, -18.7f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 285, 0, -24.15f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_g_ry[12] = { { 0, 0, 60.0f }, { 60, 0, -7.66f }, { 120, 0, -3.33f }, { 180, 0, -20.0f }, { 210, 0, -30.0f }, { 225, 0, -28.79f }, { 240, 0, -12.44f }, { 285, 0, 4.76f }, { 300, 0, 10.0f }, { 360, 0, 30.0f }, { 420, 0, 60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_g_rz[12] = { { 0, 0, 0.0f }, { 60, 0, 69.12f }, { 120, 0, 52.29f }, { 180, 0, 65.0f }, { 210, 0, 75.0f }, { 225, 0, 76.26f }, { 240, 0, 80.0f }, { 285, 0, 58.48f }, { 300, 0, 50.0f }, { 360, 0, 15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_g = {{0, 0, 0, kTrk_DNA_dino_f_g_rx, kTrk_DNA_dino_f_g_ry, kTrk_DNA_dino_f_g_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_f_h_rx[17] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 3.26f }, { 75, 0, 18.0f }, { 90, 0, 21.35f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_f_h = {{0, 0, 0, kTrk_DNA_dino_f_h_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_f_Tracks[9] = {{"DNA_dino_f_a_joint", &kTrk_DNA_dino_f_a}, {"DNA_dino_f_b_joint", &kTrk_DNA_dino_f_b}, {"DNA_dino_f_c_joint", &kTrk_DNA_dino_f_c}, {"DNA_dino_f_d_joint", &kTrk_DNA_dino_f_d}, {"DNA_dino_f_e_joint", &kTrk_DNA_dino_f_e}, {"DNA_dino_f_f_joint", &kTrk_DNA_dino_f_f}, {"DNA_dino_f_g_joint", &kTrk_DNA_dino_f_g}, {"DNA_dino_f_h_joint", &kTrk_DNA_dino_f_h}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_fr_a_ry[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, -8.0f }, { 360, 0, -2.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_fr_a_rz[6] = { { 0, 0, -9.0f }, { 60, 0, -15.0f }, { 120, 0, -12.0f }, { 360, 0, -12.0f }, { 420, 0, -9.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_a = {{0, 0, 0, kTrk_DNA_dino_f_a_rx, kTrk_DNA_dino_fr_a_ry, kTrk_DNA_dino_fr_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_b_ry[5] = { { 0, 0, -20.0f }, { 60, 0, -30.0f }, { 360, 0, -25.0f }, { 420, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_b = {{0, 0, 0, 0, kTrk_DNA_dino_fr_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_c_ry[9] = { { 0, 0, -40.0f }, { 60, 0, -50.0f }, { 120, 0, -50.0f }, { 180, 0, -60.0f }, { 240, 0, -60.0f }, { 300, 0, -38.0f }, { 360, 0, -45.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_c = {{0, 0, 0, kTrk_DNA_dino_f_c_rx, kTrk_DNA_dino_fr_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_d_ry[6] = { { 0, 0, -15.0f }, { 180, 0, -30.0f }, { 210, 0, -30.0f }, { 360, 0, -20.0f }, { 420, 0, -15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_d = {{0, 0, 0, 0, kTrk_DNA_dino_fr_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_e_ry[9] = { { 0, 0, -30.0f }, { 60, 0, -30.0f }, { 120, 0, -25.0f }, { 180, 0, -45.0f }, { 210, 0, -45.0f }, { 300, 0, -30.0f }, { 360, 0, -33.0f }, { 420, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_e = {{0, 0, 0, kTrk_DNA_dino_f_e_rx, kTrk_DNA_dino_fr_e_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_f_ry[7] = { { 0, 0, -25.0f }, { 120, 0, -20.0f }, { 180, 0, 15.0f }, { 210, 0, 20.0f }, { 300, 0, -20.0f }, { 420, 0, -25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_f = {{0, 0, 0, 0, kTrk_DNA_dino_fr_f_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_g_rx[11] = { { 0, 0, -40.0f }, { 60, 0, -22.71f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_fr_g_ry[10] = { { 0, 0, -60.0f }, { 60, 0, 6.51f }, { 120, 0, -15.0f }, { 180, 0, 20.0f }, { 210, 0, 30.0f }, { 240, 0, 12.44f }, { 300, 0, -10.0f }, { 360, 0, -30.0f }, { 420, 0, -60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_fr_g_rz[10] = { { 0, 0, 0.0f }, { 60, 0, -61.1f }, { 120, 0, -50.0f }, { 180, 0, -65.0f }, { 210, 0, -75.0f }, { 240, 0, -80.0f }, { 300, 0, -65.47f }, { 360, 0, -15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_g = {{0, 0, 0, kTrk_DNA_dino_fr_g_rx, kTrk_DNA_dino_fr_g_ry, kTrk_DNA_dino_fr_g_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_fr_h_rx[16] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 13.0f }, { 75, 0, 18.0f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_fr_h = {{0, 0, 0, kTrk_DNA_dino_fr_h_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_fr_Tracks[9] = {{"DNA_dino_fr_a_joint", &kTrk_DNA_dino_fr_a}, {"DNA_dino_fr_b_joint", &kTrk_DNA_dino_fr_b}, {"DNA_dino_fr_c_joint", &kTrk_DNA_dino_fr_c}, {"DNA_dino_fr_d_joint", &kTrk_DNA_dino_fr_d}, {"DNA_dino_fr_e_joint", &kTrk_DNA_dino_fr_e}, {"DNA_dino_fr_f_joint", &kTrk_DNA_dino_fr_f}, {"DNA_dino_fr_g_joint", &kTrk_DNA_dino_fr_g}, {"DNA_dino_fr_h_joint", &kTrk_DNA_dino_fr_h}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_y_ry[3] = { { 0, 0, 0.0f }, { 60, 0, 1080.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_y = {{0, 0, 0, 0, kTrk_DNA_y_ry, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_Rlamp_a_Tracks[5] = {{"DNA_y_joint", &kTrk_DNA_y}, {"DNA_y1_joint", &kTrk_DNA_y}, {"DNA_y2_joint", &kTrk_DNA_y}, {"DNA_y3_joint", &kTrk_DNA_y}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_slight_a_a_ry[4] = { { 0, 0, 15.0f }, { 180, 0, 105.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_a = {{0, 0, 0, 0, kTrk_DNA_slight_a_a_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_b_ry[4] = { { 0, 0, 75.0f }, { 180, 0, -15.0f }, { 360, 0, 75.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_b = {{0, 0, 0, 0, kTrk_DNA_slight_a_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_c_ry[4] = { { 0, 0, -165.0f }, { 180, 0, -75.0f }, { 360, 0, -165.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_c = {{0, 0, 0, 0, kTrk_DNA_slight_a_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_d_ry[4] = { { 0, 0, -105.0f }, { 180, 0, -200.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_d = {{0, 0, 0, 0, kTrk_DNA_slight_a_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_e_ry[4] = { { 0, 0, 15.0f }, { 180, 0, -75.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_e = {{0, 0, 0, 0, kTrk_DNA_slight_a_e_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_f_ry[4] = { { 0, 0, -105.0f }, { 180, 0, -15.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_f = {{0, 0, 0, 0, kTrk_DNA_slight_a_f_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_g_ry[4] = { { 0, 0, -155.0f }, { 180, 0, -260.0f }, { 360, 0, -155.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_g = {{0, 0, 0, 0, kTrk_DNA_slight_a_g_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_slight_a_h_ry[4] = { { 0, 0, 70.0f }, { 180, 0, 165.0f }, { 360, 0, 70.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_slight_a_h = {{0, 0, 0, 0, kTrk_DNA_slight_a_h_ry, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_spotlight_a_Tracks[9] = {{"DNA_slight_a_a_joint", &kTrk_DNA_slight_a_a}, {"DNA_slight_a_b_joint", &kTrk_DNA_slight_a_b}, {"DNA_slight_a_c_joint", &kTrk_DNA_slight_a_c}, {"DNA_slight_a_d_joint", &kTrk_DNA_slight_a_d}, {"DNA_slight_a_e_joint", &kTrk_DNA_slight_a_e}, {"DNA_slight_a_f_joint", &kTrk_DNA_slight_a_f}, {"DNA_slight_a_g_joint", &kTrk_DNA_slight_a_g}, {"DNA_slight_a_h_joint", &kTrk_DNA_slight_a_h}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_e_a_tx[8] = { { 0, 0, 3729.86f }, { 60, 0, 3796.36f }, { 70, 0, 3791.36f }, { 78, 0, 3793.36f }, { 280, 0, 3793.36f }, { 310, 0, 3796.36f }, { 340, 0, 3729.86f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_e_a_tz[8] = { { 0, 0, -2699.58f }, { 60, 0, -2777.63f }, { 70, 0, -2772.63f }, { 78, 0, -2774.62f }, { 280, 0, -2774.63f }, { 310, 0, -2777.63f }, { 340, 0, -2699.58f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_a = {{kTrk_DNA_dino_e_a_tx, 0, kTrk_DNA_dino_e_a_tz, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_b_rx[15] = { { 0, 0, 12.0f }, { 30, 0, 12.0f }, { 60, 0, 14.0f }, { 90, 0, 0.0f }, { 110, 0, 0.0f }, { 130, 0, 12.0f }, { 175, 0, 13.0f }, { 220, 0, 12.0f }, { 240, 0, 9.0f }, { 250, 0, 9.0f }, { 270, 0, 11.5f }, { 280, 0, 12.0f }, { 310, 0, 13.5f }, { 340, 0, 12.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_b = {{0, 0, 0, kTrk_DNA_dino_e_b_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_c_rx[13] = { { 0, 0, 9.0f }, { 30, 0, 9.0f }, { 60, 0, 12.0f }, { 90, 0, 3.0f }, { 110, 0, 3.0f }, { 130, 0, 6.0f }, { 160, 0, 9.0f }, { 220, 0, 6.0f }, { 250, 0, 12.0f }, { 280, 0, 6.0f }, { 310, 0, 12.0f }, { 340, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_e_c_ry[7] = { { 0, 0, 6.0f }, { 130, 0, 6.0f }, { 160, 0, 6.0f }, { 210, 0, 0.0f }, { 240, 0, 0.0f }, { 280, 0, 6.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_c = {{0, 0, 0, kTrk_DNA_dino_e_c_rx, kTrk_DNA_dino_e_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_d_rx[14] = { { 0, 0, -23.0f }, { 30, 0, -23.0f }, { 60, 0, -19.0f }, { 90, 0, -26.0f }, { 110, 0, -26.0f }, { 130, 0, -23.0f }, { 160, 0, -30.0f }, { 190, 0, -28.0f }, { 220, 0, -24.0f }, { 250, 0, -20.0f }, { 280, 0, -23.0f }, { 310, 0, -12.0f }, { 340, 0, -23.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_e_d_ry[10] = { { 0, 0, 6.0f }, { 60, 0, 6.0f }, { 110, 0, 18.0f }, { 130, 0, 25.0f }, { 160, 0, 25.0f }, { 210, 0, -6.0f }, { 240, 0, -6.0f }, { 280, 0, 25.0f }, { 310, 0, 6.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_d = {{0, 0, 0, kTrk_DNA_dino_e_d_rx, kTrk_DNA_dino_e_d_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_e_rx[13] = { { 0, 0, -30.0f }, { 30, 0, -30.0f }, { 60, 0, -28.5f }, { 90, 0, -40.5f }, { 110, 0, -40.5f }, { 130, 0, -44.5f }, { 150, 0, -44.5f }, { 190, 0, -40.5f }, { 220, 0, -43.0f }, { 250, 0, -38.5f }, { 280, 0, -44.5f }, { 310, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_e = {{0, 0, 0, kTrk_DNA_dino_e_e_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_f_rx[13] = { { 0, 0, 3.0f }, { 30, 0, 3.0f }, { 60, 0, 0.0f }, { 90, 0, 24.0f }, { 110, 0, 24.0f }, { 130, 0, 32.0f }, { 150, 0, 32.0f }, { 190, 0, 24.0f }, { 220, 0, 29.0f }, { 250, 0, 20.0f }, { 280, 0, 32.0f }, { 310, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_f = {{0, 0, 0, kTrk_DNA_dino_e_f_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_g_rx[10] = { { 0, 0, -19.0f }, { 40, 0, -19.0f }, { 70, 0, -3.0f }, { 100, 0, -24.0f }, { 130, 0, -19.0f }, { 175, 0, -16.0f }, { 220, 0, -19.0f }, { 250, 0, -8.0f }, { 280, 0, -19.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_g = {{0, 0, 0, kTrk_DNA_dino_e_g_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_h_rx[10] = { { 0, 0, -50.0f }, { 40, 0, -50.0f }, { 70, 0, -40.0f }, { 100, 0, -50.0f }, { 130, 0, -50.0f }, { 175, 0, -45.0f }, { 220, 0, -50.0f }, { 250, 0, -53.0f }, { 280, 0, -50.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_h = {{0, 0, 0, kTrk_DNA_dino_e_h_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_e_i_rx[8] = { { 0, 0, 0.0f }, { 20, 0, 20.0f }, { 40, 0, 20.0f }, { 60, 0, 0.0f }, { 310, 0, 0.0f }, { 325, 0, -10.0f }, { 340, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_e_i = {{0, 0, 0, kTrk_DNA_dino_e_i_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_e_Tracks[10] = {{"DNA_dino_e_a_joint", &kTrk_DNA_dino_e_a}, {"DNA_dino_e_b_joint", &kTrk_DNA_dino_e_b}, {"DNA_dino_e_c_joint", &kTrk_DNA_dino_e_c}, {"DNA_dino_e_d_joint", &kTrk_DNA_dino_e_d}, {"DNA_dino_e_e_joint", &kTrk_DNA_dino_e_e}, {"DNA_dino_e_f_joint", &kTrk_DNA_dino_e_f}, {"DNA_dino_e_g_joint", &kTrk_DNA_dino_e_g}, {"DNA_dino_e_h_joint", &kTrk_DNA_dino_e_h}, {"DNA_dino_e_i_joint", &kTrk_DNA_dino_e_i}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_dino_er_a_ty[8] = { { 0, 0, 362.0f }, { 30, 0, 231.0f }, { 45, 0, 241.0f }, { 60, 0, 231.0f }, { 220, 0, 231.0f }, { 240, 0, 226.0f }, { 270, 0, 362.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_er_a = {{0, kTrk_DNA_dino_er_a_ty, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_er_b_ry[7] = { { 0, 0, 45.0f }, { 60, 0, 45.0f }, { 100, 0, 48.0f }, { 140, 0, 45.0f }, { 180, 0, 42.0f }, { 220, 0, 45.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_er_b = {{0, 0, 0, 0, kTrk_DNA_dino_er_b_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_er_c_rx[11] = { { 0, 0, 30.0f }, { 45, 0, 45.0f }, { 60, 0, 40.0f }, { 100, 0, 38.0f }, { 140, 0, 40.0f }, { 180, 0, 38.0f }, { 220, 0, 40.0f }, { 240, 0, 40.0f }, { 255, 0, 50.0f }, { 270, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_er_c_ry[7] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 100, 0, 6.0f }, { 140, 0, 0.0f }, { 180, 0, -6.0f }, { 220, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_er_c = {{0, 0, 0, kTrk_DNA_dino_er_c_rx, kTrk_DNA_dino_er_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_er_d_rx[9] = { { 0, 0, -65.0f }, { 45, 0, -60.0f }, { 60, 0, -65.0f }, { 220, 0, -65.0f }, { 230, 0, -70.0f }, { 240, 0, -65.0f }, { 255, 0, -55.0f }, { 270, 0, -65.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_er_d = {{0, 0, 0, kTrk_DNA_dino_er_d_rx, kTrk_DNA_dino_er_c_ry, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_er_e_rx[10] = { { 0, 0, -30.0f }, { 30, 0, -40.0f }, { 45, 0, -37.5f }, { 60, 0, -40.0f }, { 100, 0, -37.5f }, { 140, 0, -40.0f }, { 180, 0, -37.5f }, { 220, 0, -40.0f }, { 240, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_er_e = {{0, 0, 0, kTrk_DNA_dino_er_e_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_dino_er_f_rx[10] = { { 0, 0, 0.0f }, { 30, 0, 30.0f }, { 45, 0, 15.0f }, { 60, 0, 20.0f }, { 100, 0, 15.0f }, { 140, 0, 20.0f }, { 180, 0, 15.0f }, { 220, 0, 20.0f }, { 240, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_dino_er_f = {{0, 0, 0, kTrk_DNA_dino_er_f_rx, 0, 0, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_dino_er_Tracks[7] = {{"DNA_dino_er_a_joint", &kTrk_DNA_dino_er_a}, {"DNA_dino_er_b_joint", &kTrk_DNA_dino_er_b}, {"DNA_dino_er_c_joint", &kTrk_DNA_dino_er_c}, {"DNA_dino_er_d_joint", &kTrk_DNA_dino_er_d}, {"DNA_dino_er_e_joint", &kTrk_DNA_dino_er_e}, {"DNA_dino_er_f_joint", &kTrk_DNA_dino_er_f}, {0, &kTrk_None}};
extern "C" const TrackKey kTrk_DNA_sgate_la_a_rz[4] = { { 0, 0, 10.0f }, { 60, 0, 25.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_sgate_la_a = {{0, 0, 0, 0, 0, kTrk_DNA_sgate_la_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_sgate_la_b_rz[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_sgate_la_b = {{0, 0, 0, 0, 0, kTrk_DNA_sgate_la_b_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_sgate_la_c_sx[4] = { { 0, 0, 1.5f }, { 25, 0, 1.0f }, { 40, 0, 1.5f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_sgate_la_c = {{0, 0, 0, 0, 0, 0, kTrk_DNA_sgate_la_c_sx, kTrk_DNA_sgate_la_c_sx, 0}};
extern "C" const TrackKey kTrk_DNA_sgate_la_d_rz[4] = { { 0, 0, -25.0f }, { 60, 0, -20.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_sgate_la_d = {{0, 0, 0, 0, 0, kTrk_DNA_sgate_la_d_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_sgate_ra_a_rz[4] = { { 0, 0, -10.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_sgate_ra_a = {{0, 0, 0, 0, 0, kTrk_DNA_sgate_ra_a_rz, 0, 0, 0}};
extern "C" const TrackKey kTrk_DNA_sgate_ra_b_rz[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackSet kTrk_DNA_sgate_ra_b = {{0, 0, 0, 0, 0, kTrk_DNA_sgate_ra_b_rz, 0, 0, 0}};
extern "C" const TrackBinding kAnim_DNA_startgate_a_Tracks[9] = {{"DNA_sgate_la_a_joint", &kTrk_DNA_sgate_la_a}, {"DNA_sgate_la_b_joint", &kTrk_DNA_sgate_la_b}, {"DNA_sgate_la_c_joint", &kTrk_DNA_sgate_la_c}, {"DNA_sgate_la_d_joint", &kTrk_DNA_sgate_la_d}, {"DNA_sgate_ra_a_joint", &kTrk_DNA_sgate_ra_a}, {"DNA_sgate_ra_b_joint", &kTrk_DNA_sgate_ra_b}, {"DNA_sgate_ra_c_joint", &kTrk_DNA_sgate_la_c}, {"DNA_sgate_ra_d_joint", &kTrk_DNA_sgate_la_d}, {0, &kTrk_None}};
extern "C" const TrackGroup kMapAnimGroups_DNA[12] = {{"DNA_airship_as.dat", kAnim_DNA_airship_as_Tracks, 0, 0}, {"DNA_dino_al.dat", kAnim_DNA_dino_al_Tracks, 0, 0}, {"DNA_dino_alr.dat", kAnim_DNA_dino_alr_Tracks, 0, 0}, {"DNA_dino_as.dat", kAnim_DNA_dino_as_Tracks, 0, 0}, {"DNA_dino_asr.dat", kAnim_DNA_dino_asr_Tracks, 0, 0}, {"DNA_dino_c.dat", kAnim_DNA_dino_c_Tracks, 0, 0}, {"DNA_dino_d.dat", kAnim_DNA_dino_d_Tracks, 0, 0}, {"DNA_dino_f.dat", kAnim_DNA_dino_f_Tracks, 0, 0}, {"DNA_dino_fr.dat", kAnim_DNA_dino_fr_Tracks, 0, 0}, {"DNA_Rlamp_a.dat", kAnim_DNA_Rlamp_a_Tracks, 0, 0}, {"DNA_spotlight_a.dat", kAnim_DNA_spotlight_a_Tracks, 0, 0}, {0, 0, 0, 0}};
extern "C" const void *const kMapAnim_dinoEGroups[16] = {(void *)TEXT_WORD('D', 'N', 'A', '_'), (void *)TEXT_WORD('d', 'i', 'n', 'o'), (void *)TEXT_WORD('_', 'e', 'r', '.'), (void *)TEXT_WORD('d', 'a', 't', 0), "DNA_dino_e.dat", kAnim_DNA_dino_e_Tracks, (void *)0x0, (void *)0x0, kMapAnim_dinoEGroups, kAnim_DNA_dino_er_Tracks, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0};
extern "C" const void *const kMapAnim_startGateGroups[13] = {(void *)TEXT_WORD('D', 'N', 'A', '_'), (void *)TEXT_WORD('s', 't', 'a', 'r'), (void *)TEXT_WORD('t', 'g', 'a', 't'), (void *)TEXT_WORD('e', '_', 'a', '.'), (void *)TEXT_WORD('d', 'a', 't', 0), kMapAnim_startGateGroups, kAnim_DNA_startgate_a_Tracks, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0};

// -inline deferred: functions are emitted in reverse source order.
clMapAnim::~clMapAnim() {
    for (std::vector<MatrixChild *>::iterator it = children.begin(); it != children.end(); ++it) {
        delete *it;
    }
}

static float StepTrack(const TrackKey *keys, TrackState *state);

static inline void SetTranslation(HSD_JObj *j, float v, int component, int line) {
    if (!j) {
        __assert("jobj.h", line, "jobj");
    }
    Transform(j)->translation[component] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) {
        DirtyMatrix(j);
    }
}
static inline void SetRotation(HSD_JObj *j, float v, int component, int line) {
    if (!j) {
        __assert("jobj.h", line, "jobj");
    }
    if (j->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", line + 1, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    Transform(j)->rotation[component] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) {
        DirtyMatrix(j);
    }
}
static inline void SetScale(HSD_JObj *j, float v, int component, int line) {
    if (!j) {
        __assert("jobj.h", line, "jobj");
    }
    Transform(j)->scale[component] = v;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) {
        DirtyMatrix(j);
    }
}

void clMapAnim::Update() {
    if (tracks->channels[0]) {
        float v = StepTrack(tracks->channels[0], &state[0]);
        SetTranslation(joint, v, 0, 0x3B8);
    }
    if (tracks->channels[1]) {
        float v = StepTrack(tracks->channels[1], &state[1]);
        SetTranslation(joint, v, 1, 0x3C6);
    }
    if (tracks->channels[2]) {
        float v = StepTrack(tracks->channels[2], &state[2]);
        SetTranslation(joint, v, 2, 0x3D4);
    }
    if (tracks->channels[3]) {
        float v = StepTrack(tracks->channels[3], &state[3]);
        v = 0.017453292f * v;
        SetRotation(joint, v, 0, 0x2A4);
    }
    if (tracks->channels[4]) {
        float v = StepTrack(tracks->channels[4], &state[4]);
        v = 0.017453292f * v;
        SetRotation(joint, v, 1, 0x2B8);
    }
    if (tracks->channels[5]) {
        float v = StepTrack(tracks->channels[5], &state[5]);
        v = 0.017453292f * v;
        SetRotation(joint, v, 2, 0x2CC);
    }
    if (tracks->channels[6]) {
        float v = StepTrack(tracks->channels[6], &state[6]);
        SetScale(joint, v, 0, 0x325);
    }
    if (tracks->channels[7]) {
        float v = StepTrack(tracks->channels[7], &state[7]);
        SetScale(joint, v, 1, 0x333);
    }
    if (tracks->channels[8]) {
        float v = StepTrack(tracks->channels[8], &state[8]);
        SetScale(joint, v, 2, 0x341);
    }
}

/* An ordinary function after Update: compiled before it (deferred order), so the
 * conversion constant precedes Update's 0.017453292; expanded into Update, and
 * the linker drops the copy. */
static float StepTrack(const TrackKey *keys, TrackState *state) {
    int start;
    if (state->frame > keys[state->key].frame) {
        ++state->key;
        if (keys[state->key].frame == -1) {
            state->key = 1;
            state->frame = 1;
        }
    }
    const TrackKey *previous;
    int index = state->key;
    if (index == 0) {
        previous = keys;
    } else {
        previous = &keys[index - 1];
    }
    const TrackKey *next = &keys[index];
    int frame = state->frame++;
    start = previous->frame;
    int elapsed = frame - start;
    if (elapsed == 0) {
        return previous->value;
    }
    return (float)elapsed / (float)(next->frame - start) * (next->value - previous->value) + previous->value;
}

void clMapAnim::Draw() {
    if (!children.empty()) {
        HSD_JObjClearFlagsAll(joint, JOBJ_HIDDEN);
        for (std::vector<MatrixChild *>::iterator it = children.begin(); it != children.end(); ++it) {
            HSD_JObjDispAll((*it)->joint, 0, 7, 0);
        }
        HSD_JObjSetFlagsAll(joint, JOBJ_HIDDEN);
    }
}

static inline int TrackLength(const TrackKey *keys) {
    const TrackKey *cursor = keys;
    int count = 0;
    int length;
    for (;;) {
        if (cursor->frame == -1) {
            length = keys[count - 1].frame;
            break;
        }
        ++cursor;
        ++count;
    }
    return length;
}

static inline void SeekTrack(const TrackKey *keys, TrackState *state, int frame) {
    if (keys) {
        int i;
        int key = 0;
        int length = TrackLength(keys);
        int localFrame = frame;
        while (localFrame >= length) {
            localFrame -= length;
        }
        i = 0;
        for (; (length = keys->frame) != -1; ++keys, ++i) {
            if (localFrame < length) {
                key = i;
                break;
            }
        }
        state->frame = localFrame;
        state->key = key;
    }
}

static inline const TrackKey *GetTrack(const TrackSet *tracks, int channel) { return tracks->channels[channel]; }

void clMapAnim::Seek(int frame) {
    SeekTrack(GetTrack(tracks, 0), &state[0], frame);
    SeekTrack(GetTrack(tracks, 1), &state[1], frame);
    SeekTrack(GetTrack(tracks, 2), &state[2], frame);
    SeekTrack(GetTrack(tracks, 3), &state[3], frame);
    SeekTrack(GetTrack(tracks, 4), &state[4], frame);
    SeekTrack(GetTrack(tracks, 5), &state[5], frame);
    SeekTrack(GetTrack(tracks, 6), &state[6], frame);
    SeekTrack(GetTrack(tracks, 7), &state[7], frame);
    SeekTrack(GetTrack(tracks, 8), &state[8], frame);
}

clMapAnimManager::clMapAnimManager() {}

clMapAnimManager::~clMapAnimManager() {
    for (int i = 0; i < 32; i++) {
        for (TaskBucket::iterator it = buckets[i].begin(); it != buckets[i].end(); ++it) {
            delete *it;
        }
        buckets[i].clear();
    }
}
extern "C" {
int clMapAnimManager::LoadCupGroup(const char *name, int group, clNormal3D *model) {
    const TrackGroup *groups;
    switch (g_cupId) {
    case CUP_YI:
    case CUP_YI_CHALLENGE:
        groups = kMapAnimGroups_YIA;
        break;
    case CUP_DN:
    case CUP_DN_CHALLENGE:
        groups = kMapAnimGroups_DNA;
        break;
    default:
        return 0;
    }
    if (!groups) {
        return 0;
    }
    return LoadGroup(name, group, model, groups);
}

static void AddTracks(clMapAnimManager *self, const TrackGroup *entry, int group, clNormal3D *model);
static void AddAnimated(clMapAnimManager *self, const char *const *animated, int group, clNormal3D *model);

int clMapAnimManager::LoadGroup(const char *name, int group, clNormal3D *model, const TrackGroup *groups) {
    if (!name) {
        return 0;
    }
    if (!model) {
        return 0;
    }
    if (!groups) {
        return 0;
    }
    const TrackGroup *cursor = groups;
    int index = 0;
    for (; cursor->name; ++cursor, ++index) {
        if (strcmp(cursor->name, name) == 0) {
            DebugPrintf("[ clMapAnimManager ] - imamura/MapAnim.cpp %d\n", 0x164);
            DebugPrintf("  %d : %s\n", group, name);
            AddTracks(this, &groups[index], group, model);
            AddAnimated(this, groups[index].animated, group, model);
            AddInstances(groups[index].children, group, model);
            return 1;
        }
    }
    return 0;
}

static void AddTracks(clMapAnimManager *self, const TrackGroup *entry, int group, clNormal3D *model) {
    const TrackBinding *cursor;
    const TrackBinding *first;
    first = entry->tracks;
    if (!first) {
        return;
    }
    cursor = first;
    for (; cursor->name; ++cursor) {
        HSD_JObj *joint = model->ResolveJointByName(cursor->name);
        if (!joint) {
            DebugPrintf("  [ Anim Data ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", cursor->name,
                        0x18E);
            continue;
        }
        clMapAnim *task = new clMapAnim(joint, cursor->tracks);
        self->buckets[group].push_back(task);
    }
}

void clMapAnimManager::AddInstances(const ChildBinding *binding, int group, clNormal3D *model) {
    clMapAnim *owner;
    const char *const *name;
    const ChildBinding *cursor;
    TaskBucket *bucket;
    if (!binding) {
        return;
    }
    bucket = &buckets[group];
    cursor = binding;
    for (; cursor->name; ++cursor) {
        HSD_JObj *joint = model->ResolveJointByName(cursor->name);
        if (!joint) {
            DebugPrintf("  [ Instance Original ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n",
                        cursor->name, 0x1B1);
            continue;
        }
        clMapAnim *task = new clMapAnim(joint, &kTrk_None);
        bucket->push_back(task);
        for (name = cursor->children; *name; ++name) {
            HSD_JObj *child = model->ResolveJointByName(*name);
            if (!child) {
                DebugPrintf("  [ Instance ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", *name, 0x1C7);
                continue;
            }
            owner = task; /* a second name for task: without it the registers differ */
            MatrixChild *entry = new MatrixChild(owner->joint, child);
            owner->children.push_back(entry);
        }
    }
}

static void AddAnimated(clMapAnimManager *self, const char *const *animated, int group, clNormal3D *model) {
    const char *const *cursor;
    if (!animated) {
        return;
    }
    cursor = animated;
    for (; *cursor; ++cursor) {
        HSD_JObj *joint = model->ResolveJointByName(*cursor);
        if (!joint) {
            DebugPrintf("  [ Anim HSD Data ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", *cursor, 0x1ED);
            continue;
        }
        clMapAnimHSD *task = new clMapAnimHSD(joint);
        TaskBucket *bucket = &self->buckets[group];
        bucket->push_back(task);
    }
}
}

/* clMapAnimManager's group walkers (were TaskBuckets.cpp; generated first,
 * so defined last under -inline deferred). */
void clMapAnimManager::Update() {
    TaskBucket::iterator it;
    TaskBucket *bucket = buckets;
    for (int i = 0; i < 32; i++, bucket++) {
        if (!bucket->empty()) {
            for (it = bucket->begin(); it != bucket->end(); ++it) {
                (*it)->Update();
            }
        }
    }
}
extern "C" {
unsigned char clMapAnimManager::UpdateGroup(int group) {
    TaskBucket *bucket = &buckets[group];
    if (bucket->empty()) {
        return 0;
    }
    for (TaskBucket::iterator it = bucket->begin(); it != bucket->end(); ++it) {
        (*it)->Update();
    }
    return 1;
}
void clMapAnimManager::DrawGroup(int group) {
    TaskBucket *bucket = &buckets[group];
    if (!bucket->empty()) {
        for (TaskBucket::iterator it = bucket->begin(); it != bucket->end(); ++it) {
            (*it)->Draw();
        }
    }
}
void clMapAnimManager::SeekMapAnims(int group, int value) {
    if (group < 0 || (unsigned int)group >= buckets[group].size()) {
        return;
    }
    TaskBucket *bucket = &buckets[group];
    for (TaskBucket::iterator it = bucket->begin(); it != bucket->end(); ++it) {
        clMapAnim *p = dynamic_cast<clMapAnim *>(*it);
        if (p) {
            p->Seek(value);
        }
    }
}
}
