/* imamura/MapAnim.cpp: clMapAnimManager (task buckets of map animations),
 * clMapAnim (key-frame joint tracks) and clMapAnimHSD, with the course track
 * tables. Was JointTracks.cpp + TaskBuckets.cpp. */
#include "game/types/text_word.h"
#include "game/types/clMapAnim.h"
/* --- owned .rodata 0x803E5D38..0x803EEE30 (tools/own_data.py) --- */
extern "C" char lbl_806DBDD8[];
extern "C" const unsigned int JointTracks_rodata_803E5D38[3] = { 0x00000000, 0x00000000, 0x00000000 };
extern "C" const unsigned int kTrk_None[9] = { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
extern "C" const TrackKey kTrk_YIA_booB_a_boo_tx[6] = { { 0, 0, 0.0f }, { 60, 0, -209.85f }, { 120, 0, 0.0f }, { 180, 0, 227.01f }, { 240, 0, 1.87f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_booB_a_boo_ty[6] = { { 0, 0, 0.0f }, { 60, 0, 62.72f }, { 120, 0, 0.0f }, { 180, 0, 62.72f }, { 240, 0, 0.52f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_a_boo[9] = {
    (void *)&kTrk_YIA_booB_a_boo_tx,
    (void *)&kTrk_YIA_booB_a_boo_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_booB_a_ef_a_sx[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_booB_a_ef_a_sz[12] = { { 0, 0, 0.74f }, { 17, 0, 0.68f }, { 32, 0, 0.53f }, { 92, 0, -0.54f }, { 106, 0, -0.68f }, { 120, 0, -0.72f }, { 134, 0, -0.66f }, { 146, 0, -0.54f }, { 213, 0, 0.55f }, { 226, 0, 0.68f }, { 240, 0, 0.74f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_a_ef_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_a_ef_a_sx,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_a_ef_a_sz
};
extern "C" const TrackKey kTrk_YIA_booB_a_ef_b_sx[8] = { { 0, 0, 1.0f }, { 10, 0, 0.99f }, { 99, 0, 0.82f }, { 120, 0, 0.8f }, { 140, 0, 0.82f }, { 222, 0, 0.98f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_booB_a_ef_b_sz[12] = { { 0, 0, -0.75f }, { 17, 0, -0.69f }, { 32, 0, -0.53f }, { 92, 0, 0.54f }, { 106, 0, 0.68f }, { 120, 0, 0.73f }, { 134, 0, 0.67f }, { 146, 0, 0.54f }, { 213, 0, -0.56f }, { 226, 0, -0.69f }, { 240, 0, -0.75f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_a_ef_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_a_ef_b_sx,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_a_ef_b_sz
};
extern "C" const TrackKey kTrk_YIA_booB_a_ga_a_rz[12] = { { 0, 0, -25.0f }, { 12, 0, -23.0f }, { 20, 0, -17.0f }, { 40, 0, 17.0f }, { 48, 0, 23.0f }, { 60, 0, 25.0f }, { 72, 0, 23.0f }, { 80, 0, 17.0f }, { 100, 0, -17.0f }, { 108, 0, -23.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_a_ga_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_a_ga_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E5FF8[] = "YIA_booB_a_boo_joint";
extern "C" const char lbl_803E6010[] = "YIA_booB_a_ef_a_joint";
extern "C" const char lbl_803E6028[] = "YIA_booB_a_ef_b_joint";
extern "C" const char lbl_803E6040[] = "YIA_booB_a_ga_a_joint";
extern "C" const void *const kAnim_YIA_booB_a_Tracks[10] = {
    (void *)&lbl_803E5FF8,
    (void *)&kTrk_YIA_booB_a_boo,
    (void *)&lbl_803E6010,
    (void *)&kTrk_YIA_booB_a_ef_a,
    (void *)&lbl_803E6028,
    (void *)&kTrk_YIA_booB_a_ef_b,
    (void *)&lbl_803E6040,
    (void *)&kTrk_YIA_booB_a_ga_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E6080[] = "YIA_booB_a_ga_joint";
extern "C" const char lbl_803E6094[] = "YIA_booB_a_ga_nullA_joint";
extern "C" const char lbl_803E60B0[] = "YIA_booB_a_ga_nullB_joint";
extern "C" const char lbl_803E60CC[] = "YIA_booB_a_ga_nullC_joint";
extern "C" const char lbl_803E60E8[] = "YIA_booB_a_ga_nullD_joint";
extern "C" const char lbl_803E6104[] = "YIA_booB_a_ga_nullE_joint";
extern "C" const void *const kChildren_YIA_booB_a_ga[7] = {
    (void *)&lbl_803E6080,
    (void *)&lbl_803E6094,
    (void *)&lbl_803E60B0,
    (void *)&lbl_803E60CC,
    (void *)&lbl_803E60E8,
    (void *)&lbl_803E6104,
    (void *)0x0
};
extern "C" const void *const kAnim_YIA_booB_a_Children[4] = {
    (void *)&lbl_803E6080,
    (void *)&kChildren_YIA_booB_a_ga,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_booB_b_t_a_rz[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_b_t_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_b_t_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_booB_b_t_rz[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_b_t[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_b_t_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E61C4[] = "YIA_booB_b_t_a_joint";
extern "C" const char lbl_803E61DC[] = "YIA_booB_b_t_b_joint";
extern "C" const char lbl_803E61F4[] = "YIA_booB_b_t_c_joint";
extern "C" const char lbl_803E620C[] = "YIA_booB_b_t_d_joint";
extern "C" const char lbl_803E6224[] = "YIA_booB_b_t_e_joint";
extern "C" const char lbl_803E623C[] = "YIA_booB_b_t_f_joint";
extern "C" const char lbl_803E6254[] = "YIA_booB_b_t_joint";
extern "C" const char lbl_803E6268[] = "YIA_booB_b_ef_a_joint";
extern "C" const char lbl_803E6280[] = "YIA_booB_b_ef_b_joint";
extern "C" const char lbl_803E6298[] = "YIA_booB_b_ga_a_joint";
extern "C" const void *const kAnim_YIA_booB_b_Tracks[22] = {
    (void *)&lbl_803E61C4,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E61DC,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E61F4,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E620C,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E6224,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E623C,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E6254,
    (void *)&kTrk_YIA_booB_b_t,
    (void *)&lbl_803E6268,
    (void *)&kTrk_YIA_booB_a_ef_a,
    (void *)&lbl_803E6280,
    (void *)&kTrk_YIA_booB_a_ef_b,
    (void *)&lbl_803E6298,
    (void *)&kTrk_YIA_booB_a_ga_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E6308[] = "YIA_booB_b_ga_joint";
extern "C" const char lbl_803E631C[] = "YIA_booB_b_ga_nullA_joint";
extern "C" const char lbl_803E6338[] = "YIA_booB_b_ga_nullB_joint";
extern "C" const char lbl_803E6354[] = "YIA_booB_b_ga_nullC_joint";
extern "C" const char lbl_803E6370[] = "YIA_booB_b_ga_nullD_joint";
extern "C" const char lbl_803E638C[] = "YIA_booB_b_ga_nullE_joint";
extern "C" const char lbl_803E63A8[] = "YIA_booB_b_ga_nullF_joint";
extern "C" const char lbl_803E63C4[] = "YIA_booB_b_ga_nullG_joint";
extern "C" const void *const kChildren_YIA_booB_b_ga[9] = {
    (void *)&lbl_803E6308,
    (void *)&lbl_803E631C,
    (void *)&lbl_803E6338,
    (void *)&lbl_803E6354,
    (void *)&lbl_803E6370,
    (void *)&lbl_803E638C,
    (void *)&lbl_803E63A8,
    (void *)&lbl_803E63C4,
    (void *)0x0
};
extern "C" const void *const kAnim_YIA_booB_b_Children[4] = {
    (void *)&lbl_803E6308,
    (void *)&kChildren_YIA_booB_b_ga,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_booB_c_ef_b_sx[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_booB_c_ef_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_c_ef_b_sx,
    (void *)0x0,
    (void *)&kTrk_YIA_booB_a_ef_a_sz
};
extern "C" const char lbl_803E6478[] = "YIA_booB_c_boo_joint";
extern "C" const char lbl_803E6490[] = "YIA_booB_c_t_a_joint";
extern "C" const char lbl_803E64A8[] = "YIA_booB_c_t_b_joint";
extern "C" const char lbl_803E64C0[] = "YIA_booB_c_t_c_joint";
extern "C" const char lbl_803E64D8[] = "YIA_booB_c_t_d_joint";
extern "C" const char lbl_803E64F0[] = "YIA_booB_c_t_e_joint";
extern "C" const char lbl_803E6508[] = "YIA_booB_c_t_f_joint";
extern "C" const char lbl_803E6520[] = "YIA_booB_c_t_joint";
extern "C" const char lbl_803E6534[] = "YIA_booB_c_ef_a_joint";
extern "C" const char lbl_803E654C[] = "YIA_booB_c_ef_b_joint";
extern "C" const char lbl_803E6564[] = "YIA_booB_c_ga_a_joint";
extern "C" const void *const kAnim_YIA_booB_c_Tracks[24] = {
    (void *)&lbl_803E6478,
    (void *)&kTrk_YIA_booB_a_boo,
    (void *)&lbl_803E6490,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E64A8,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E64C0,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E64D8,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E64F0,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E6508,
    (void *)&kTrk_YIA_booB_b_t_a,
    (void *)&lbl_803E6520,
    (void *)&kTrk_YIA_booB_b_t,
    (void *)&lbl_803E6534,
    (void *)&kTrk_YIA_booB_a_ef_a,
    (void *)&lbl_803E654C,
    (void *)&kTrk_YIA_booB_c_ef_b,
    (void *)&lbl_803E6564,
    (void *)&kTrk_YIA_booB_a_ga_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E65DC[] = "YIA_booB_c_ga_joint";
extern "C" const char lbl_803E65F0[] = "YIA_booB_c_ga_nullA_joint";
extern "C" const char lbl_803E660C[] = "YIA_booB_c_ga_nullB_joint";
extern "C" const char lbl_803E6628[] = "YIA_booB_c_ga_nullC_joint";
extern "C" const char lbl_803E6644[] = "YIA_booB_c_ga_nullD_joint";
extern "C" const char lbl_803E6660[] = "YIA_booB_c_ga_nullE_joint";
extern "C" const char lbl_803E667C[] = "YIA_booB_c_ga_nullF_joint";
extern "C" const char lbl_803E6698[] = "YIA_booB_c_ga_nullG_joint";
extern "C" const char lbl_803E66B4[] = "YIA_booB_c_ga_nullH_joint";
extern "C" const char lbl_803E66D0[] = "YIA_booB_c_ga_nullI_joint";
extern "C" const char lbl_803E66EC[] = "YIA_booB_c_ga_nullJ_joint";
extern "C" const char lbl_803E6708[] = "YIA_booB_c_ga_nullK_joint";
extern "C" const void *const kChildren_YIA_booB_c_ga[13] = {
    (void *)&lbl_803E65DC,
    (void *)&lbl_803E65F0,
    (void *)&lbl_803E660C,
    (void *)&lbl_803E6628,
    (void *)&lbl_803E6644,
    (void *)&lbl_803E6660,
    (void *)&lbl_803E667C,
    (void *)&lbl_803E6698,
    (void *)&lbl_803E66B4,
    (void *)&lbl_803E66D0,
    (void *)&lbl_803E66EC,
    (void *)&lbl_803E6708,
    (void *)0x0
};
extern "C" const void *const kAnim_YIA_booB_c_Children[4] = {
    (void *)&lbl_803E65DC,
    (void *)&kChildren_YIA_booB_c_ga,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_cake_a_ry[3] = { { 0, 0, 50.0f }, { 360, 0, -670.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cake_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_a_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_cake_b_ry[3] = { { 0, 0, 60.0f }, { 360, 0, 780.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cake_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_cake_c_ry[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cake_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_cake_d_ry[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cake_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_cake_e_rz[4] = { { 0, 0, -15.0f }, { 120, 0, 15.0f }, { 240, 0, -15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_cake_e_sy[6] = { { 0, 0, 181.4f }, { 60, 0, 160.0f }, { 120, 0, 181.4f }, { 180, 0, 160.0f }, { 240, 0, 181.4f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cake_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_e_rz,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_e_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_cake_f_rz[4] = { { 0, 0, 15.0f }, { 120, 0, -15.0f }, { 240, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_cake_f_sy[6] = { { 0, 0, 112.81f }, { 60, 0, 105.0f }, { 120, 0, 112.81f }, { 180, 0, 105.0f }, { 240, 0, 112.81f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cake_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_f_rz,
    (void *)0x0,
    (void *)&kTrk_YIA_cake_f_sy,
    (void *)0x0
};
extern "C" const char lbl_803E6940[] = "YIA_cake_a_joint";
extern "C" const char lbl_803E6954[] = "YIA_cake_b_joint";
extern "C" const char lbl_803E6968[] = "YIA_cake_c_joint";
extern "C" const char lbl_803E697C[] = "YIA_cake_d_joint";
extern "C" const char lbl_803E6990[] = "YIA_cake_e_joint";
extern "C" const char lbl_803E69A4[] = "YIA_cake_f_joint";
extern "C" const char lbl_803E69B8[] = "YIA_cake_g_joint";
extern "C" const char lbl_803E69CC[] = "YIA_cake_h_joint";
extern "C" const char lbl_803E69E0[] = "YIA_cake_i_joint";
extern "C" const void *const kAnim_YIA_cake_Tracks[20] = {
    (void *)&lbl_803E6940,
    (void *)&kTrk_YIA_cake_a,
    (void *)&lbl_803E6954,
    (void *)&kTrk_YIA_cake_b,
    (void *)&lbl_803E6968,
    (void *)&kTrk_YIA_cake_c,
    (void *)&lbl_803E697C,
    (void *)&kTrk_YIA_cake_d,
    (void *)&lbl_803E6990,
    (void *)&kTrk_YIA_cake_e,
    (void *)&lbl_803E69A4,
    (void *)&kTrk_YIA_cake_f,
    (void *)&lbl_803E69B8,
    (void *)&kTrk_YIA_cake_c,
    (void *)&lbl_803E69CC,
    (void *)&kTrk_YIA_cake_d,
    (void *)&lbl_803E69E0,
    (void *)&kTrk_YIA_cake_d,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_cakeB_a_rz[12] = { { 0, 0, 10.0f }, { 40, 0, -10.0f }, { 45, 0, -8.0f }, { 50, 0, -10.0f }, { 55, 0, -9.0f }, { 60, 0, -10.0f }, { 100, 0, 10.0f }, { 105, 0, 8.0f }, { 110, 0, 10.0f }, { 115, 0, 9.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_cakeB_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_cakeB_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E6AC8[] = "YIA_cakeB_a_joint";
extern "C" const void *const kAnim_YIA_cakeB_a_Tracks[4] = {
    (void *)&lbl_803E6AC8,
    (void *)&kTrk_YIA_cakeB_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E6AEC[] = "YIA_cakeB_b_joint";
extern "C" const void *const kAnim_YIA_cakeB_b_Tracks[4] = {
    (void *)&lbl_803E6AEC,
    (void *)&kTrk_YIA_cakeB_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_egg_a_mizu_sx[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 1.18f }, { 38, 0, 1.0f }, { 43, 0, 1.1f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_mizu_sy[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 0.72f }, { 38, 0, 1.0f }, { 43, 0, 0.83f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_mizu[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_mizu_sx,
    (void *)&kTrk_YIA_egg_a_mizu_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_ore_sx[6] = { { 0, 0, 1.0f }, { 15, 0, 1.18f }, { 20, 0, 1.0f }, { 25, 0, 1.1f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ore_sy[6] = { { 0, 0, 1.0f }, { 15, 0, 0.72f }, { 20, 0, 1.0f }, { 25, 0, 0.83f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_ore[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ore_sx,
    (void *)&kTrk_YIA_egg_a_ore_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_pink_sx[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 1.18f }, { 61, 0, 1.0f }, { 66, 0, 1.1f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_pink_sy[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 0.72f }, { 61, 0, 1.0f }, { 66, 0, 0.83f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_pink[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_pink_sx,
    (void *)&kTrk_YIA_egg_a_pink_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_aka_sx[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 1.18f }, { 106, 0, 1.0f }, { 111, 0, 1.1f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_aka_sy[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 0.72f }, { 106, 0, 1.0f }, { 111, 0, 0.83f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_aka[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_aka_sx,
    (void *)&kTrk_YIA_egg_a_aka_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_gre_sx[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 1.18f }, { 29, 0, 1.0f }, { 34, 0, 1.1f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_gre_sy[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 0.72f }, { 29, 0, 1.0f }, { 34, 0, 0.83f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_gre[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_gre_sx,
    (void *)&kTrk_YIA_egg_a_gre_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_ao_sx[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 1.18f }, { 57, 0, 1.0f }, { 62, 0, 1.1f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ao_sy[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 0.72f }, { 57, 0, 1.0f }, { 62, 0, 0.83f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_ao[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ao_sx,
    (void *)&kTrk_YIA_egg_a_ao_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_star_sx[8] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 27, 0, 0.82f }, { 32, 0, 0.96f }, { 40, 0, 1.0f }, { 41, 0, 0.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_ya_star[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ya_star_sx,
    (void *)&kTrk_YIA_egg_a_ya_star_sx,
    (void *)&kTrk_YIA_egg_a_ya_star_sx
};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_yoshi_sx[15] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.08f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 0.99f }, { 97, 0, 1.01f }, { 104, 0, 0.99f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_ya_yoshi[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ya_yoshi_sx,
    (void *)&kTrk_YIA_egg_a_ya_yoshi_sx,
    (void *)&kTrk_YIA_egg_a_ya_yoshi_sx
};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_egg_sx[7] = { { 0, 0, 1.0f }, { 10, 0, 1.48f }, { 16, 0, 1.7f }, { 20, 0, 0.63f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ya_egg_sy[7] = { { 0, 0, 1.0f }, { 10, 0, 0.82f }, { 16, 0, 0.77f }, { 20, 0, 1.26f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_ya_egg[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ya_egg_sx,
    (void *)&kTrk_YIA_egg_a_ya_egg_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_egg_a_ya_ao_s_ty[8] = { { 0, 0, 60.0f }, { 20, 0, 60.0f }, { 23, 0, 114.74f }, { 25, 0, 132.14f }, { 29, 0, 138.3f }, { 110, 0, 138.3f }, { 120, 0, 60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_egg_a_ya_ao_s_rz[8] = { { 0, 0, 0.0f }, { 20, 0, 0.0f }, { 23, 0, 0.0f }, { 25, 0, -14.73f }, { 29, 0, -18.72f }, { 110, 0, -18.72f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_a_ya_ao_s[9] = {
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ya_ao_s_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_a_ya_ao_s_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E70B0[] = "YIA_egg_a_mizu_joint";
extern "C" const char lbl_803E70C8[] = "YIA_egg_a_ore_joint";
extern "C" const char lbl_803E70DC[] = "YIA_egg_a_ki_joint";
extern "C" const char lbl_803E70F0[] = "YIA_egg_a_pink_joint";
extern "C" const char lbl_803E7108[] = "YIA_egg_a_aka_joint";
extern "C" const char lbl_803E711C[] = "YIA_egg_a_gre_joint";
extern "C" const char lbl_803E7130[] = "YIA_egg_a_ao_joint";
extern "C" const char lbl_803E7144[] = "YIA_egg_a_ya_star_joint";
extern "C" const char lbl_803E715C[] = "YIA_egg_a_ya_yoshi_joint";
extern "C" const char lbl_803E7178[] = "YIA_egg_a_ya_egg_joint";
extern "C" const char lbl_803E7190[] = "YIA_egg_a_ya_ao_s_joint";
extern "C" const char lbl_803E71A8[] = "YIA_egg_a_yb_star_joint";
extern "C" const char lbl_803E71C0[] = "YIA_egg_a_yb_yoshi_joint";
extern "C" const char lbl_803E71DC[] = "YIA_egg_a_yb_egg_joint";
extern "C" const char lbl_803E71F4[] = "YIA_egg_a_yb_egg_s_joint";
extern "C" const char lbl_803E7210[] = "YIA_egg_a_yc_star_joint";
extern "C" const char lbl_803E7228[] = "YIA_egg_a_yc_yoshi_joint";
extern "C" const char lbl_803E7244[] = "YIA_egg_a_yc_egg_joint";
extern "C" const char lbl_803E725C[] = "YIA_egg_a_yc_s_joint";
extern "C" const char lbl_803E7274[] = "YIA_egg_a_yd_star_joint";
extern "C" const char lbl_803E728C[] = "YIA_egg_a_yd_yoshi_joint";
extern "C" const char lbl_803E72A8[] = "YIA_egg_a_yd_egg_joint";
extern "C" const char lbl_803E72C0[] = "YIA_egg_a_yd_egg_s_joint";
extern "C" const void *const kAnim_YIA_egg_a_Tracks[48] = {
    (void *)&lbl_803E70B0,
    (void *)&kTrk_YIA_egg_a_mizu,
    (void *)&lbl_803E70C8,
    (void *)&kTrk_YIA_egg_a_ore,
    (void *)&lbl_803E70DC,
    (void *)&kTrk_YIA_egg_a_ore,
    (void *)&lbl_803E70F0,
    (void *)&kTrk_YIA_egg_a_pink,
    (void *)&lbl_803E7108,
    (void *)&kTrk_YIA_egg_a_aka,
    (void *)&lbl_803E711C,
    (void *)&kTrk_YIA_egg_a_gre,
    (void *)&lbl_803E7130,
    (void *)&kTrk_YIA_egg_a_ao,
    (void *)&lbl_803E7144,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E715C,
    (void *)&kTrk_YIA_egg_a_ya_yoshi,
    (void *)&lbl_803E7178,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E7190,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E71A8,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E71C0,
    (void *)&kTrk_YIA_egg_a_ya_yoshi,
    (void *)&lbl_803E71DC,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E71F4,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E7210,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E7228,
    (void *)&kTrk_YIA_egg_a_ya_yoshi,
    (void *)&lbl_803E7244,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E725C,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E7274,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E728C,
    (void *)&kTrk_YIA_egg_a_ya_yoshi,
    (void *)&lbl_803E72A8,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E72C0,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_egg_b_la_luigi_sx[13] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.1f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 1.0f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_egg_b_la_luigi[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_egg_b_la_luigi_sx,
    (void *)&kTrk_YIA_egg_b_la_luigi_sx,
    (void *)&kTrk_YIA_egg_b_la_luigi_sx
};
extern "C" const char lbl_803E7428[] = "YIA_egg_b_mizu_joint";
extern "C" const char lbl_803E7440[] = "YIA_egg_b_ore_joint";
extern "C" const char lbl_803E7454[] = "YIA_egg_b_ki_joint";
extern "C" const char lbl_803E7468[] = "YIA_egg_b_pink_joint";
extern "C" const char lbl_803E7480[] = "YIA_egg_b_aka_joint";
extern "C" const char lbl_803E7494[] = "YIA_egg_b_gre_joint";
extern "C" const char lbl_803E74A8[] = "YIA_egg_b_ao_joint";
extern "C" const char lbl_803E74BC[] = "YIA_egg_b_la_star_joint";
extern "C" const char lbl_803E74D4[] = "YIA_egg_b_la_luigi_joint";
extern "C" const char lbl_803E74F0[] = "YIA_egg_b_la_egg_a_joint";
extern "C" const char lbl_803E750C[] = "YIA_egg_b_la_egg_b_joint";
extern "C" const char lbl_803E7528[] = "YIA_egg_b_lb_star_joint";
extern "C" const char lbl_803E7540[] = "YIA_egg_b_lb_luigi_joint";
extern "C" const char lbl_803E755C[] = "YIA_egg_b_lb_egg_a_joint";
extern "C" const char lbl_803E7578[] = "YIA_egg_b_lb_egg_b_joint";
extern "C" const char lbl_803E7594[] = "YIA_egg_b_lc_star_joint";
extern "C" const char lbl_803E75AC[] = "YIA_egg_b_lc_luigi_joint";
extern "C" const char lbl_803E75C8[] = "YIA_egg_b_lc_egg_a_joint";
extern "C" const char lbl_803E75E4[] = "YIA_egg_b_lc_egg_b_joint";
extern "C" const char lbl_803E7600[] = "YIA_egg_b_ma_star_joint";
extern "C" const char lbl_803E7618[] = "YIA_egg_b_ma_mario_joint";
extern "C" const char lbl_803E7634[] = "YIA_egg_b_ma_egg_a_joint";
extern "C" const char lbl_803E7650[] = "YIA_egg_b_ma_egg_b_joint";
extern "C" const char lbl_803E766C[] = "YIA_egg_b_mb_star_joint";
extern "C" const char lbl_803E7684[] = "YIA_egg_b_mb_mario_joint";
extern "C" const char lbl_803E76A0[] = "YIA_egg_b_mb_egg_a_joint";
extern "C" const char lbl_803E76BC[] = "YIA_egg_b_mb_egg_b_joint";
extern "C" const char lbl_803E76D8[] = "YIA_egg_b_mc_star_joint";
extern "C" const char lbl_803E76F0[] = "YIA_egg_b_mc_mario_joint";
extern "C" const char lbl_803E770C[] = "YIA_egg_b_mc_egg_a_joint";
extern "C" const char lbl_803E7728[] = "YIA_egg_b_mc_egg_b_joint";
extern "C" const void *const kAnim_YIA_egg_b_Tracks[64] = {
    (void *)&lbl_803E7428,
    (void *)&kTrk_YIA_egg_a_mizu,
    (void *)&lbl_803E7440,
    (void *)&kTrk_YIA_egg_a_ore,
    (void *)&lbl_803E7454,
    (void *)&kTrk_YIA_egg_a_ore,
    (void *)&lbl_803E7468,
    (void *)&kTrk_YIA_egg_a_pink,
    (void *)&lbl_803E7480,
    (void *)&kTrk_YIA_egg_a_aka,
    (void *)&lbl_803E7494,
    (void *)&kTrk_YIA_egg_a_gre,
    (void *)&lbl_803E74A8,
    (void *)&kTrk_YIA_egg_a_ao,
    (void *)&lbl_803E74BC,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E74D4,
    (void *)&kTrk_YIA_egg_b_la_luigi,
    (void *)&lbl_803E74F0,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E750C,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E7528,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E7540,
    (void *)&kTrk_YIA_egg_b_la_luigi,
    (void *)&lbl_803E755C,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E7578,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E7594,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E75AC,
    (void *)&kTrk_YIA_egg_b_la_luigi,
    (void *)&lbl_803E75C8,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E75E4,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E7600,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E7618,
    (void *)&kTrk_YIA_egg_b_la_luigi,
    (void *)&lbl_803E7634,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E7650,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E766C,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E7684,
    (void *)&kTrk_YIA_egg_b_la_luigi,
    (void *)&lbl_803E76A0,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E76BC,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)&lbl_803E76D8,
    (void *)&kTrk_YIA_egg_a_ya_star,
    (void *)&lbl_803E76F0,
    (void *)&kTrk_YIA_egg_b_la_luigi,
    (void *)&lbl_803E770C,
    (void *)&kTrk_YIA_egg_a_ya_egg,
    (void *)&lbl_803E7728,
    (void *)&kTrk_YIA_egg_a_ya_ao_s,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_eggB_ya_yoshi_rz[14] = { { 0, 0, 8.0f }, { 6, 0, 8.0f }, { 16, 0, 7.0f }, { 26, 0, 5.0f }, { 52, 0, -7.0f }, { 56, 0, -6.0f }, { 60, 0, -7.0f }, { 66, 0, -7.0f }, { 76, 0, -6.0f }, { 86, 0, -4.0f }, { 112, 0, 8.0f }, { 116, 0, 7.0f }, { 120, 0, 8.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_eggB_ya_yoshi[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_eggB_ya_yoshi_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_eggB_ya_te_rz[14] = { { 0, 0, -4.0f }, { 6, 0, -4.0f }, { 16, 0, -3.5f }, { 26, 0, -2.0f }, { 52, 0, 4.0f }, { 56, 0, 3.0f }, { 60, 0, 4.0f }, { 66, 0, 4.0f }, { 76, 0, 3.5f }, { 86, 0, 2.0f }, { 112, 0, -4.0f }, { 116, 0, -3.0f }, { 120, 0, -4.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_eggB_ya_te[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_eggB_ya_te_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E796C[] = "YIA_eggB_ya_yoshi_joint";
extern "C" const char lbl_803E7984[] = "YIA_eggB_ya_te_joint";
extern "C" const void *const kAnim_YIA_eggB_Tracks[6] = {
    (void *)&lbl_803E796C,
    (void *)&kTrk_YIA_eggB_ya_yoshi,
    (void *)&lbl_803E7984,
    (void *)&kTrk_YIA_eggB_ya_te,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E79B4[] = "YIA_eggB_ya_joint";
extern "C" const char lbl_803E79C8[] = "YIA_eggB_ya_null_joint";
extern "C" const void *const kChildren_YIA_eggB_ya[3] = {
    (void *)&lbl_803E79B4,
    (void *)&lbl_803E79C8,
    (void *)0x0
};
extern "C" const void *const kAnim_YIA_eggB_Children[4] = {
    (void *)&lbl_803E79B4,
    (void *)&kChildren_YIA_eggB_ya,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gear_a_rz[4] = { { 0, 0, 0.0f }, { 260, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gear_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gear_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gear_b_rz[5] = { { 0, 0, 0.0f }, { 230, 0, 0.0f }, { 330, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gear_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gear_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gear_c_rz[5] = { { 0, 0, 0.0f }, { 210, 0, 0.0f }, { 310, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gear_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gear_c_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gear_d_rz[5] = { { 0, 0, 0.0f }, { 190, 0, 0.0f }, { 290, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gear_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gear_d_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gear_e_rz[5] = { { 0, 0, 0.0f }, { 170, 0, 0.0f }, { 270, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gear_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gear_e_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gear_f_rz[5] = { { 0, 0, 0.0f }, { 150, 0, 0.0f }, { 250, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gear_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gear_f_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E7BBC[] = "YIA_gear_a_joint";
extern "C" const char lbl_803E7BD0[] = "YIA_gear_b_joint";
extern "C" const char lbl_803E7BE4[] = "YIA_gear_c_joint";
extern "C" const char lbl_803E7BF8[] = "YIA_gear_d_joint";
extern "C" const char lbl_803E7C0C[] = "YIA_gear_e_joint";
extern "C" const char lbl_803E7C20[] = "YIA_gear_f_joint";
extern "C" const void *const kAnim_YIA_gear_Tracks[14] = {
    (void *)&lbl_803E7BBC,
    (void *)&kTrk_YIA_gear_a,
    (void *)&lbl_803E7BD0,
    (void *)&kTrk_YIA_gear_b,
    (void *)&lbl_803E7BE4,
    (void *)&kTrk_YIA_gear_c,
    (void *)&lbl_803E7BF8,
    (void *)&kTrk_YIA_gear_d,
    (void *)&lbl_803E7C0C,
    (void *)&kTrk_YIA_gear_e,
    (void *)&lbl_803E7C20,
    (void *)&kTrk_YIA_gear_f,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_gearB_a_b_rz[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_gearB_a_a_rz[3] = { { 0, 0, 0.0f }, { 720, 0, -360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gearB_a_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gearB_a_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const void *const kTrk_YIA_gearB_a_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gearB_a_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gearB_a_l_sy[4] = { { 0, 0, 100.0f }, { 45, 0, 140.0f }, { 90, 0, 100.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gearB_a_l[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gearB_a_l_sy,
    (void *)0x0
};
extern "C" const char lbl_803E7D28[] = "YIA_gearB_a_a_joint";
extern "C" const char lbl_803E7D3C[] = "YIA_gearB_a_b_joint";
extern "C" const char lbl_803E7D50[] = "YIA_gearB_a_c_joint";
extern "C" const char lbl_803E7D64[] = "YIA_gearB_a_d_joint";
extern "C" const char lbl_803E7D78[] = "YIA_gearB_a_e_joint";
extern "C" const char lbl_803E7D8C[] = "YIA_gearB_a_f_joint";
extern "C" const char lbl_803E7DA0[] = "YIA_gearB_a_g_joint";
extern "C" const char lbl_803E7DB4[] = "YIA_gearB_a_i_joint";
extern "C" const char lbl_803E7DC8[] = "YIA_gearB_a_j_joint";
extern "C" const char lbl_803E7DDC[] = "YIA_gearB_a_k_joint";
extern "C" const char lbl_803E7DF0[] = "YIA_gearB_a_l_joint";
extern "C" const char lbl_803E7E04[] = "YIA_gearB_a_m_joint";
extern "C" const void *const kAnim_YIA_gearB_a_Tracks[26] = {
    (void *)&lbl_803E7D28,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7D3C,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7D50,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7D64,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7D78,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7D8C,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7DA0,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7DB4,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7DC8,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7DDC,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7DF0,
    (void *)&kTrk_YIA_gearB_a_l,
    (void *)&lbl_803E7E04,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E7E80[] = "YIA_gearB_b_a_joint";
extern "C" const char lbl_803E7E94[] = "YIA_gearB_b_b_joint";
extern "C" const char lbl_803E7EA8[] = "YIA_gearB_b_c_joint";
extern "C" const char lbl_803E7EBC[] = "YIA_gearB_b_d_joint";
extern "C" const char lbl_803E7ED0[] = "YIA_gearB_b_e_joint";
extern "C" const char lbl_803E7EE4[] = "YIA_gearB_b_f_joint";
extern "C" const char lbl_803E7EF8[] = "YIA_gearB_b_g_joint";
extern "C" const char lbl_803E7F0C[] = "YIA_gearB_b_h_joint";
extern "C" const char lbl_803E7F20[] = "YIA_gearB_b_i_joint";
extern "C" const char lbl_803E7F34[] = "YIA_gearB_b_j_joint";
extern "C" const char lbl_803E7F48[] = "YIA_gearB_b_k_joint";
extern "C" const char lbl_803E7F5C[] = "YIA_gearB_b_l_joint";
extern "C" const void *const kAnim_YIA_gearB_b_Tracks[26] = {
    (void *)&lbl_803E7E80,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7E94,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7EA8,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7EBC,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7ED0,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7EE4,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7EF8,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7F0C,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7F20,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)&lbl_803E7F34,
    (void *)&kTrk_YIA_gearB_a_b,
    (void *)&lbl_803E7F48,
    (void *)&kTrk_YIA_gearB_a_l,
    (void *)&lbl_803E7F5C,
    (void *)&kTrk_YIA_gearB_a_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_circus_a_yoshi_rz[10] = { { 0, 0, 30.0f }, { 130, 0, -30.0f }, { 135, 0, -28.0f }, { 140, 0, -30.0f }, { 150, 0, -30.0f }, { 280, 0, 30.0f }, { 285, 0, 28.0f }, { 290, 0, 30.0f }, { 300, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_circus_a_yoshi[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_circus_a_yoshi_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_circus_a_balloon_a_rz[12] = { { 0, 0, -20.0f }, { 20, 0, -19.0f }, { 39, 0, -16.0f }, { 110, 0, 15.0f }, { 130, 0, 19.0f }, { 150, 0, 20.0f }, { 170, 0, 19.0f }, { 189, 0, 15.0f }, { 260, 0, -15.0f }, { 280, 0, -19.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_circus_a_balloon_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_circus_a_balloon_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_circus_a_balloon_b_rz[12] = { { 0, 0, 20.0f }, { 20, 0, 19.0f }, { 39, 0, 15.0f }, { 110, 0, -15.0f }, { 130, 0, -19.0f }, { 150, 0, -20.0f }, { 170, 0, -19.0f }, { 189, 0, -16.0f }, { 260, 0, 15.0f }, { 280, 0, 19.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_circus_a_balloon_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_circus_a_balloon_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E8154[] = "YIA_circus_b_yoshi_joint";
extern "C" const char lbl_803E8170[] = "YIA_circus_b_balloon_a_joint";
extern "C" const char lbl_803E8190[] = "YIA_circus_b_balloon_b_joint";
extern "C" const void *const kAnim_YIA_circus_b_Tracks[8] = {
    (void *)&lbl_803E8154,
    (void *)&kTrk_YIA_circus_a_yoshi,
    (void *)&lbl_803E8170,
    (void *)&kTrk_YIA_circus_a_balloon_a,
    (void *)&lbl_803E8190,
    (void *)&kTrk_YIA_circus_a_balloon_b,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E81D0[] = "YIA_circus_a_yoshi_joint";
extern "C" const char lbl_803E81EC[] = "YIA_circus_a_balloon_a_joint";
extern "C" const char lbl_803E820C[] = "YIA_circus_a_balloon_b_joint";
extern "C" const void *const kAnim_YIA_circus_a_Tracks[8] = {
    (void *)&lbl_803E81D0,
    (void *)&kTrk_YIA_circus_a_yoshi,
    (void *)&lbl_803E81EC,
    (void *)&kTrk_YIA_circus_a_balloon_a,
    (void *)&lbl_803E820C,
    (void *)&kTrk_YIA_circus_a_balloon_b,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_b_kanran_rz[3] = { { 0, 0, 0.0f }, { 600, 0, 180.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_b_kanran[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_b_kanran_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_kanran_a_rz[3] = { { 0, 0, 0.0f }, { 600, 0, -180.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_kanran_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_kanran_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E82C4[] = "YIA_b_kanran_joint";
extern "C" const char lbl_803E82D8[] = "YIA_kanran_a_joint";
extern "C" const char lbl_803E82EC[] = "YIA_kanran_b_joint";
extern "C" const char lbl_803E8300[] = "YIA_kanran_c_joint";
extern "C" const char lbl_803E8314[] = "YIA_kanran_d_joint";
extern "C" const char lbl_803E8328[] = "YIA_kanran_e_joint";
extern "C" const char lbl_803E833C[] = "YIA_kanran_f_joint";
extern "C" const char lbl_803E8350[] = "YIA_kanran_g_joint";
extern "C" const char lbl_803E8364[] = "YIA_kanran_h_joint";
extern "C" const char lbl_803E8378[] = "YIA_kanran_i_joint";
extern "C" const char lbl_803E838C[] = "YIA_kanran_j_joint";
extern "C" const char lbl_803E83A0[] = "YIA_kanran_k_joint";
extern "C" const char lbl_803E83B4[] = "YIA_kanran_l_joint";
extern "C" const void *const kAnim_YIA_kanransya_Tracks[28] = {
    (void *)&lbl_803E82C4,
    (void *)&kTrk_YIA_b_kanran,
    (void *)&lbl_803E82D8,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E82EC,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E8300,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E8314,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E8328,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E833C,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E8350,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E8364,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E8378,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E838C,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E83A0,
    (void *)&kTrk_YIA_kanran_a,
    (void *)&lbl_803E83B4,
    (void *)&kTrk_YIA_kanran_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E8438[] = "YIA_kanran_joint";
extern "C" const char lbl_803E844C[] = "YIA_kanran_nullA_joint";
extern "C" const void *const kChildren_YIA_kanran[3] = {
    (void *)&lbl_803E8438,
    (void *)&lbl_803E844C,
    (void *)0x0
};
extern "C" const void *const kAnim_YIA_kanransya_Children[4] = {
    (void *)&lbl_803E8438,
    (void *)&kChildren_YIA_kanran,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_waterfall_c_rx[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_waterfall_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_waterfall_c_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_waterfall_b_ry[3] = { { 0, 0, 0.0f }, { 300, 0, 720.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_waterfall_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_waterfall_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_d_waterfall_a_ty[8] = { { 0, 0, 30.0f }, { 70, 0, 30.0f }, { 86, 0, -117.3f }, { 102, 0, -487.8f }, { 120, 0, -1346.36f }, { 149, 0, -3004.0f }, { 150, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_d_waterfall_a_tz[5] = { { 0, 0, -1150.0f }, { 75, 0, 186.0f }, { 149, 0, 186.0f }, { 150, 0, -1150.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_d_waterfall_a_rx[5] = { { 0, 0, 0.0f }, { 70, 0, 0.0f }, { 140, 0, 40.0f }, { 150, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_d_waterfall_a[9] = {
    (void *)0x0,
    (void *)&kTrk_YIA_d_waterfall_a_ty,
    (void *)&kTrk_YIA_d_waterfall_a_tz,
    (void *)&kTrk_YIA_d_waterfall_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E85B4[] = "YIA_d_waterfall_a_joint";
extern "C" const char lbl_803E85CC[] = "YIA_waterfall_b_joint";
extern "C" const char lbl_803E85E4[] = "YIA_waterfall_c_joint";
extern "C" const char lbl_803E85FC[] = "YIA_waterfall_d_joint";
extern "C" const void *const kAnim_YIA_waterfall_Tracks[10] = {
    (void *)&lbl_803E85B4,
    (void *)&kTrk_YIA_d_waterfall_a,
    (void *)&lbl_803E85CC,
    (void *)&kTrk_YIA_waterfall_b,
    (void *)&lbl_803E85E4,
    (void *)&kTrk_YIA_waterfall_c,
    (void *)&lbl_803E85FC,
    (void *)&kTrk_YIA_waterfall_c,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E863C[] = "YIA_c_waterfall_UV_joint";
extern "C" const TrackKey kTrk_YIA_b_viking_kamome_a_rz[6] = { { 0, 0, -20.0f }, { 75, 0, 20.0f }, { 150, 0, -20.0f }, { 225, 0, 20.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_b_viking_kamome_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_b_viking_kamome_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_b_viking_kamome_b_rz[6] = { { 0, 0, 20.0f }, { 75, 0, -20.0f }, { 150, 0, 20.0f }, { 225, 0, -20.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_b_viking_kamome_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_b_viking_kamome_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_c_viking_nami_tx[4] = { { 0, 0, 23.0f }, { 150, 0, 16.0f }, { 300, 0, 23.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_c_viking_nami[9] = {
    (void *)&kTrk_YIA_c_viking_nami_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_d_viking_nami_tx[4] = { { 0, 0, -8.0f }, { 158, 0, -0.8f }, { 300, 0, -8.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_d_viking_nami[9] = {
    (void *)&kTrk_YIA_d_viking_nami_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_a_viking_rz[16] = { { 0, 0, -60.0f }, { 17, 0, -57.67f }, { 34, 0, -49.88f }, { 48, 0, -37.58f }, { 101, 0, 37.93f }, { 114, 0, 50.49f }, { 131, 0, 57.69f }, { 150, 0, 60.0f }, { 169, 0, 57.32f }, { 185, 0, 49.39f }, { 201, 0, 34.06f }, { 250, 0, -38.2f }, { 263, 0, -50.27f }, { 280, 0, -57.66f }, { 300, 0, -60.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_a_viking[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_a_viking_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E882C[] = "YIA_a_viking_joint";
extern "C" const char lbl_803E8840[] = "YIA_b_viking_kamome_a_joint";
extern "C" const char lbl_803E885C[] = "YIA_b_viking_kamome_b_joint";
extern "C" const char lbl_803E8878[] = "YIA_b_viking_kamome_c_joint";
extern "C" const char lbl_803E8894[] = "YIA_c_viking_nami_joint";
extern "C" const char lbl_803E88AC[] = "YIA_d_viking_nami_joint";
extern "C" const void *const kAnim_YIA_viking_Tracks[14] = {
    (void *)&lbl_803E882C,
    (void *)&kTrk_YIA_a_viking,
    (void *)&lbl_803E8840,
    (void *)&kTrk_YIA_b_viking_kamome_a,
    (void *)&lbl_803E885C,
    (void *)&kTrk_YIA_b_viking_kamome_b,
    (void *)&lbl_803E8878,
    (void *)&kTrk_YIA_b_viking_kamome_a,
    (void *)&lbl_803E8894,
    (void *)&kTrk_YIA_c_viking_nami,
    (void *)&lbl_803E88AC,
    (void *)&kTrk_YIA_d_viking_nami,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_ghost_a_rz[14] = { { 0, 0, 11.74f }, { 30, 0, -11.74f }, { 60, 0, 11.74f }, { 90, 0, -11.74f }, { 120, 0, 11.74f }, { 150, 0, -11.74f }, { 180, 0, 11.74f }, { 210, 0, -11.74f }, { 240, 0, 11.74f }, { 270, 0, -11.74f }, { 300, 0, 11.74f }, { 330, 0, -11.74f }, { 360, 0, 11.74f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_a_sy[4] = { { 0, 0, 1.0f }, { 10, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_a[27] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_a_rz,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_a_sy,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const void *const kTrk_YIA_ghost_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_a_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_c_ry[6] = { { 0, 0, 0.0f }, { 160, 0, 0.0f }, { 180, 0, 180.0f }, { 340, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_c_sy[4] = { { 0, 0, 1.0f }, { 30, 0, 1.3f }, { 60, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_c_tx[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_c[9] = {
    (void *)&kTrk_YIA_ghost_c_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const void *const kTrk_YIA_ghost_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_a_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_e_tx[4] = { { 0, 0, 274.0f }, { 180, 0, -282.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_e[9] = {
    (void *)&kTrk_YIA_ghost_e_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_f_rz[8] = { { 0, 0, 2.39f }, { 60, 0, -14.73f }, { 120, 0, 2.27f }, { 180, 0, -14.45f }, { 240, 0, 2.23f }, { 301, 0, -14.04f }, { 360, 0, 2.39f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_f_rz,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_g_tx[4] = { { 0, 0, 274.0f }, { 180, 0, -340.04f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_g_ty[8] = { { 0, 0, -136.45f }, { 19, 0, -15.0f }, { 160, 0, -15.0f }, { 180, 0, -136.45f }, { 199, 0, -17.0f }, { 339, 0, -14.0f }, { 360, 0, -136.45f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_g[9] = {
    (void *)&kTrk_YIA_ghost_g_tx,
    (void *)&kTrk_YIA_ghost_g_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_h_tx[8] = { { 0, 0, 274.0f }, { 5, 0, 272.0f }, { 175, 0, -346.0f }, { 180, 0, -347.49f }, { 185, 0, -346.0f }, { 355, 0, 275.0f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_h_ty[12] = { { 0, 0, -344.02f }, { 31, 0, -119.0f }, { 64, 0, -155.0f }, { 126, 0, -155.0f }, { 151, 0, -127.0f }, { 180, 0, -371.0f }, { 211, 0, -119.0f }, { 244, 0, -155.0f }, { 306, 0, -155.0f }, { 331, 0, -127.0f }, { 360, 0, -344.02f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_h[9] = {
    (void *)&kTrk_YIA_ghost_h_tx,
    (void *)&kTrk_YIA_ghost_h_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_i_tx[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_i_ty[4] = { { 0, 0, -117.73f }, { 180, 0, -289.82f }, { 360, 0, -117.73f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_i[9] = {
    (void *)&kTrk_YIA_ghost_i_tx,
    (void *)&kTrk_YIA_ghost_i_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_j_ty[8] = { { 0, 0, -556.14f }, { 12, 0, -550.0f }, { 34, 0, -162.0f }, { 168, 0, -114.95f }, { 311, 0, -184.0f }, { 329, 0, -572.0f }, { 360, 0, -556.14f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_j[9] = {
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_j_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_k_tx[4] = { { 0, 0, 274.0f }, { 180, 0, -347.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_k_ty[4] = { { 0, 0, -137.28f }, { 180, 0, 51.71f }, { 360, 0, -137.28f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_k[9] = {
    (void *)&kTrk_YIA_ghost_k_tx,
    (void *)&kTrk_YIA_ghost_k_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_l_tx[6] = { { 0, 0, 135.03f }, { 90, 0, -171.25f }, { 180, 0, 135.03f }, { 270, 0, -171.25f }, { 360, 0, 135.03f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_l_ty[6] = { { 0, 0, -152.36f }, { 90, 0, -77.78f }, { 180, 0, -152.36f }, { 270, 0, -76.71f }, { 360, 0, -152.36f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_l_ry[10] = { { 0, 0, 0.0f }, { 81, 0, 0.0f }, { 91, 0, 180.0f }, { 170, 0, 180.0f }, { 180, 0, 0.0f }, { 261, 0, 0.0f }, { 271, 0, 180.0f }, { 350, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_l_sy[4] = { { 0, 0, 1.0f }, { 15, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_l[9] = {
    (void *)&kTrk_YIA_ghost_l_tx,
    (void *)&kTrk_YIA_ghost_l_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_l_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_l_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_m_tx[4] = { { 0, 0, 156.18f }, { 180, 0, -198.07f }, { 360, 0, 156.18f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_m[9] = {
    (void *)&kTrk_YIA_ghost_m_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_candle_eff_sx[4] = { { 0, 0, 1.0f }, { 13, 0, 1.37f }, { 20, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_candle_eff[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_candle_eff_sx,
    (void *)&kTrk_YIA_ghost_candle_eff_sx,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_ghost_candle_fire_sx[6] = { { 0, 0, 1.0f }, { 13, 0, 0.59f }, { 20, 0, 1.37f }, { 33, 0, 0.75f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_candle_fire_sy[6] = { { 0, 0, 1.0f }, { 13, 0, 2.49f }, { 20, 0, 0.53f }, { 33, 0, 1.79f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_ghost_candle_fire_ry[3] = { { 0, 0, 0.0f }, { 180, 0, 720.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_ghost_candle_fire[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_candle_fire_ry,
    (void *)0x0,
    (void *)&kTrk_YIA_ghost_candle_fire_sx,
    (void *)&kTrk_YIA_ghost_candle_fire_sy,
    (void *)&kTrk_YIA_ghost_candle_fire_sx
};
extern "C" const char lbl_803E9008[] = "YIA_ghost_a_joint";
extern "C" const char lbl_803E901C[] = "YIA_ghost_b_joint";
extern "C" const char lbl_803E9030[] = "YIA_ghost_c_joint";
extern "C" const char lbl_803E9044[] = "YIA_ghost_d_joint";
extern "C" const char lbl_803E9058[] = "YIA_ghost_e_joint";
extern "C" const char lbl_803E906C[] = "YIA_ghost_f_joint";
extern "C" const char lbl_803E9080[] = "YIA_ghost_g_joint";
extern "C" const char lbl_803E9094[] = "YIA_ghost_h_joint";
extern "C" const char lbl_803E90A8[] = "YIA_ghost_i_joint";
extern "C" const char lbl_803E90BC[] = "YIA_ghost_j_joint";
extern "C" const char lbl_803E90D0[] = "YIA_ghost_k_joint";
extern "C" const char lbl_803E90E4[] = "YIA_ghost_l_joint";
extern "C" const char lbl_803E90F8[] = "YIA_ghost_m_joint";
extern "C" const char lbl_803E910C[] = "YIA_ghost_candle_eff_joint";
extern "C" const char lbl_803E9128[] = "YIA_ghost_candle_fire_joint";
extern "C" const void *const kAnim_YIA_ghost_Tracks[32] = {
    (void *)&lbl_803E9008,
    (void *)&kTrk_YIA_ghost_a,
    (void *)&lbl_803E901C,
    (void *)&kTrk_YIA_ghost_b,
    (void *)&lbl_803E9030,
    (void *)&kTrk_YIA_ghost_c,
    (void *)&lbl_803E9044,
    (void *)&kTrk_YIA_ghost_d,
    (void *)&lbl_803E9058,
    (void *)&kTrk_YIA_ghost_e,
    (void *)&lbl_803E906C,
    (void *)&kTrk_YIA_ghost_f,
    (void *)&lbl_803E9080,
    (void *)&kTrk_YIA_ghost_g,
    (void *)&lbl_803E9094,
    (void *)&kTrk_YIA_ghost_h,
    (void *)&lbl_803E90A8,
    (void *)&kTrk_YIA_ghost_i,
    (void *)&lbl_803E90BC,
    (void *)&kTrk_YIA_ghost_j,
    (void *)&lbl_803E90D0,
    (void *)&kTrk_YIA_ghost_k,
    (void *)&lbl_803E90E4,
    (void *)&kTrk_YIA_ghost_l,
    (void *)&lbl_803E90F8,
    (void *)&kTrk_YIA_ghost_m,
    (void *)&lbl_803E910C,
    (void *)&kTrk_YIA_ghost_candle_eff,
    (void *)&lbl_803E9128,
    (void *)&kTrk_YIA_ghost_candle_fire,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803E91C4[] = "YIA_ghost_candle_joint";
extern "C" const char lbl_803E91DC[] = "YIA_ghost_candle_nullA_joint";
extern "C" const char lbl_803E91FC[] = "YIA_ghost_candle_nullB_joint";
extern "C" const char lbl_803E921C[] = "YIA_ghost_candle_nullC_joint";
extern "C" const char lbl_803E923C[] = "YIA_ghost_candle_nullD_joint";
extern "C" const char lbl_803E925C[] = "YIA_ghost_candle_nullE_joint";
extern "C" const char lbl_803E927C[] = "YIA_ghost_candle_nullF_joint";
extern "C" const char lbl_803E929C[] = "YIA_ghost_candle_nullG_joint";
extern "C" const char lbl_803E92BC[] = "YIA_ghost_candle_nullH_joint";
extern "C" const char lbl_803E92DC[] = "YIA_ghost_candle_nullI_joint";
extern "C" const char lbl_803E92FC[] = "YIA_ghost_candle_nullJ_joint";
extern "C" const char lbl_803E931C[] = "YIA_ghost_candle_nullK_joint";
extern "C" const char lbl_803E933C[] = "YIA_ghost_candle_nullL_joint";
extern "C" const char lbl_803E935C[] = "YIA_ghost_candle_nullM_joint";
extern "C" const void *const kChildren_YIA_ghost_candle[15] = {
    (void *)&lbl_803E91C4,
    (void *)&lbl_803E91DC,
    (void *)&lbl_803E91FC,
    (void *)&lbl_803E921C,
    (void *)&lbl_803E923C,
    (void *)&lbl_803E925C,
    (void *)&lbl_803E927C,
    (void *)&lbl_803E929C,
    (void *)&lbl_803E92BC,
    (void *)&lbl_803E92DC,
    (void *)&lbl_803E92FC,
    (void *)&lbl_803E931C,
    (void *)&lbl_803E933C,
    (void *)&lbl_803E935C,
    (void *)0x0
};
extern "C" const char lbl_803E93B8[] = "YIA_ghost_chandelier_joint";
extern "C" const char lbl_803E93D4[] = "YIA_ghost_chandelier_nullA_joint";
extern "C" const char lbl_803E93F8[] = "YIA_ghost_chandelier_nullB_joint";
extern "C" const void *const kChildren_YIA_ghost_chandelier[4] = {
    (void *)&lbl_803E93B8,
    (void *)&lbl_803E93D4,
    (void *)&lbl_803E93F8,
    (void *)0x0
};
extern "C" const void *const kAnim_YIA_ghost_Children[6] = {
    (void *)&lbl_803E91C4,
    (void *)&kChildren_YIA_ghost_candle,
    (void *)&lbl_803E93B8,
    (void *)&kChildren_YIA_ghost_chandelier,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E9444[] = "YIA_a_ghost_UV_joint";
extern "C" const char lbl_803E945C[] = "YIA_ghost_fire_f_joint";
extern "C" const char lbl_803E9474[] = "YIA_ghost_fire_e_joint";
extern "C" const char lbl_803E948C[] = "YIA_ghost_fire_d_joint";
extern "C" const char lbl_803E94A4[] = "YIA_ghost_fire_c_joint";
extern "C" const char lbl_803E94BC[] = "YIA_ghost_fire_b_joint";
extern "C" const char lbl_803E94D4[] = "YIA_ghost_fire_a_joint";
extern "C" const char lbl_803E94EC[] = "YIA_ghost_chandelier_a_joint";
extern "C" const char lbl_803E950C[] = "YIA_ghost_a_a_joint";
extern "C" const char lbl_803E9520[] = "YIA_ghost_a_b_joint";
extern "C" const void *const kAnim_YIA_ghost_Animated[11] = {
    (void *)&lbl_803E9444,
    (void *)&lbl_803E945C,
    (void *)&lbl_803E9474,
    (void *)&lbl_803E948C,
    (void *)&lbl_803E94A4,
    (void *)&lbl_803E94BC,
    (void *)&lbl_803E94D4,
    (void *)&lbl_803E94EC,
    (void *)&lbl_803E950C,
    (void *)&lbl_803E9520,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gondola_a_chara_rx[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gondola_a_chara[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gondola_a_chara_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gondola_a_egg_ry[3] = { { 0, 0, 0.0f }, { 360, 0, 1440.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gondola_a_egg[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gondola_a_egg_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gondola_star_ry[3] = { { 0, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gondola_star[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gondola_star_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_gondola_kasa_ry[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_gondola_kasa[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_gondola_kasa_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E9658[] = "YIA_gondola_a_chara_joint";
extern "C" const char lbl_803E9674[] = "YIA_gondola_b_chara_joint";
extern "C" const char lbl_803E9690[] = "YIA_gondola_c_chara_joint";
extern "C" const char lbl_803E96AC[] = "YIA_gondola_d_chara_joint";
extern "C" const char lbl_803E96C8[] = "YIA_gondola_e_chara_joint";
extern "C" const char lbl_803E96E4[] = "YIA_gondola_f_chara_joint";
extern "C" const char lbl_803E9700[] = "YIA_gondola_g_chara_joint";
extern "C" const char lbl_803E971C[] = "YIA_gondola_h_chara_joint";
extern "C" const char lbl_803E9738[] = "YIA_gondola_i_chara_joint";
extern "C" const char lbl_803E9754[] = "YIA_gondola_j_chara_joint";
extern "C" const char lbl_803E9770[] = "YIA_gondola_k_chara_joint";
extern "C" const char lbl_803E978C[] = "YIA_gondola_l_chara_joint";
extern "C" const char lbl_803E97A8[] = "YIA_gondola_a_egg_joint";
extern "C" const char lbl_803E97C0[] = "YIA_gondola_b_egg_joint";
extern "C" const char lbl_803E97D8[] = "YIA_gondola_c_egg_joint";
extern "C" const char lbl_803E97F0[] = "YIA_gondola_d_egg_joint";
extern "C" const char lbl_803E9808[] = "YIA_gondola_e_egg_joint";
extern "C" const char lbl_803E9820[] = "YIA_gondola_f_egg_joint";
extern "C" const char lbl_803E9838[] = "YIA_gondola_g_egg_joint";
extern "C" const char lbl_803E9850[] = "YIA_gondola_h_egg_joint";
extern "C" const char lbl_803E9868[] = "YIA_gondola_i_egg_joint";
extern "C" const char lbl_803E9880[] = "YIA_gondola_j_egg_joint";
extern "C" const char lbl_803E9898[] = "YIA_gondola_k_egg_joint";
extern "C" const char lbl_803E98B0[] = "YIA_gondola_l_egg_joint";
extern "C" const char lbl_803E98C8[] = "YIA_gondola_star_joint";
extern "C" const char lbl_803E98E0[] = "YIA_gondola_kasa_joint";
extern "C" const void *const kAnim_YIA_gondola_Tracks[54] = {
    (void *)&lbl_803E9658,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E9674,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E9690,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E96AC,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E96C8,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E96E4,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E9700,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E971C,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E9738,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E9754,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E9770,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E978C,
    (void *)&kTrk_YIA_gondola_a_chara,
    (void *)&lbl_803E97A8,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E97C0,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E97D8,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E97F0,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9808,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9820,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9838,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9850,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9868,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9880,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E9898,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E98B0,
    (void *)&kTrk_YIA_gondola_a_egg,
    (void *)&lbl_803E98C8,
    (void *)&kTrk_YIA_gondola_star,
    (void *)&lbl_803E98E0,
    (void *)&kTrk_YIA_gondola_kasa,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_train_a_mini_a_rz[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_mini_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_mini_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_mini_b_rz[4] = { { 0, 0, -5.0f }, { 21, 0, 5.0f }, { 42, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_mini_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_mini_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_a_tx[7] = { { 0, 0, 7.19f }, { 27, 0, 40.0f }, { 28, 0, -0.74f }, { 34, 0, 0.79f }, { 39, 0, 4.01f }, { 42, 0, 7.19f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_smoke_a[9] = {
    (void *)&kTrk_YIA_train_a_smoke_a_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_aa_sx[7] = { { 0, 0, 2.41f }, { 7, 0, 2.89f }, { 27, 0, 2.24f }, { 28, 0, 0.6f }, { 36, 0, 2.03f }, { 42, 0, 2.41f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_smoke_aa[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_smoke_aa_sx,
    (void *)&kTrk_YIA_train_a_smoke_aa_sx,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_b_tx[7] = { { 0, 0, 23.38f }, { 13, 0, 40.0f }, { 14, 0, -2.16f }, { 20, 0, -0.63f }, { 25, 0, 2.59f }, { 42, 0, 23.38f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_smoke_b[9] = {
    (void *)&kTrk_YIA_train_a_smoke_b_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_bb_sx[7] = { { 0, 0, 2.57f }, { 13, 0, 2.24f }, { 14, 0, 0.6f }, { 21, 0, 2.36f }, { 29, 0, 2.89f }, { 42, 0, 2.57f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_smoke_bb[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_smoke_bb_sx,
    (void *)&kTrk_YIA_train_a_smoke_bb_sx,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_c_tx[6] = { { 0, 0, -1.62f }, { 7, 0, -0.08f }, { 12, 0, 3.13f }, { 41, 0, 40.0f }, { 42, 0, -1.62f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_smoke_c[9] = {
    (void *)&kTrk_YIA_train_a_smoke_c_tx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_smoke_cc_sx[6] = { { 0, 0, 0.6f }, { 7, 0, 2.36f }, { 14, 0, 2.89f }, { 41, 0, 2.45f }, { 42, 0, 0.6f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_smoke_cc[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_smoke_cc_sx,
    (void *)&kTrk_YIA_train_a_smoke_cc_sx,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_train_a_rz[4] = { { 0, 0, 0.0f }, { 11, 0, -25.0f }, { 21, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_train_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_train_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_train_b_sy[5] = { { 0, 0, 0.75f }, { 1, 0, 1.1f }, { 13, 0, 0.58f }, { 14, 0, 0.75f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_train_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_train_b_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_train_rz[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a_train[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_train_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_train_a_tx[3] = { { 0, 0, 6059.06f }, { 420, 0, 9551.32f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_train_a_tz[3] = { { 0, 0, 3585.2f }, { 420, 0, -19236.99f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_a[9] = {
    (void *)&kTrk_YIA_train_a_tx,
    (void *)0x0,
    (void *)&kTrk_YIA_train_a_tz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E9D98[] = "YIA_train_a_mini_a_joint";
extern "C" const char lbl_803E9DB4[] = "YIA_train_a_mini_b_joint";
extern "C" const char lbl_803E9DD0[] = "YIA_train_a_smoke_a_joint";
extern "C" const char lbl_803E9DEC[] = "YIA_train_a_smoke_aa_joint";
extern "C" const char lbl_803E9E08[] = "YIA_train_a_smoke_b_joint";
extern "C" const char lbl_803E9E24[] = "YIA_train_a_smoke_bb_joint";
extern "C" const char lbl_803E9E40[] = "YIA_train_a_smoke_c_joint";
extern "C" const char lbl_803E9E5C[] = "YIA_train_a_smoke_cc_joint";
extern "C" const char lbl_803E9E78[] = "YIA_train_a_train_a_joint";
extern "C" const char lbl_803E9E94[] = "YIA_train_a_train_b_joint";
extern "C" const char lbl_803E9EB0[] = "YIA_train_a_train_joint";
extern "C" const char lbl_803E9EC8[] = "YIA_train_a_joint";
extern "C" const void *const kAnim_YIA_train_a_Tracks[26] = {
    (void *)&lbl_803E9D98,
    (void *)&kTrk_YIA_train_a_mini_a,
    (void *)&lbl_803E9DB4,
    (void *)&kTrk_YIA_train_a_mini_b,
    (void *)&lbl_803E9DD0,
    (void *)&kTrk_YIA_train_a_smoke_a,
    (void *)&lbl_803E9DEC,
    (void *)&kTrk_YIA_train_a_smoke_aa,
    (void *)&lbl_803E9E08,
    (void *)&kTrk_YIA_train_a_smoke_b,
    (void *)&lbl_803E9E24,
    (void *)&kTrk_YIA_train_a_smoke_bb,
    (void *)&lbl_803E9E40,
    (void *)&kTrk_YIA_train_a_smoke_c,
    (void *)&lbl_803E9E5C,
    (void *)&kTrk_YIA_train_a_smoke_cc,
    (void *)&lbl_803E9E78,
    (void *)&kTrk_YIA_train_a_train_a,
    (void *)&lbl_803E9E94,
    (void *)&kTrk_YIA_train_a_train_b,
    (void *)&lbl_803E9EB0,
    (void *)&kTrk_YIA_train_a_train,
    (void *)&lbl_803E9EC8,
    (void *)&kTrk_YIA_train_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_train_b_tx[5] = { { 0, 0, 4741.42f }, { 192, 0, -4623.19f }, { 360, 0, -12816.32f }, { 420, 0, -13071.54f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_train_b_tz[5] = { { 0, 0, -23849.24f }, { 182, 0, -22426.24f }, { 311, 0, -15045.97f }, { 420, 0, -5436.3f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_YIA_train_b_ry[5] = { { 0, 0, 8.02f }, { 161, 0, 14.0f }, { 214, 0, 53.89f }, { 420, 0, 88.12f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_train_b[9] = {
    (void *)&kTrk_YIA_train_b_tx,
    (void *)0x0,
    (void *)&kTrk_YIA_train_b_tz,
    (void *)0x0,
    (void *)&kTrk_YIA_train_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803E9FE0[] = "YIA_train_b_mini_a_joint";
extern "C" const char lbl_803E9FFC[] = "YIA_train_b_mini_b_joint";
extern "C" const char lbl_803EA018[] = "YIA_train_b_smoke_a_joint";
extern "C" const char lbl_803EA034[] = "YIA_train_b_smoke_aa_joint";
extern "C" const char lbl_803EA050[] = "YIA_train_b_smoke_b_joint";
extern "C" const char lbl_803EA06C[] = "YIA_train_b_smoke_bb_joint";
extern "C" const char lbl_803EA088[] = "YIA_train_b_smoke_c_joint";
extern "C" const char lbl_803EA0A4[] = "YIA_train_b_smoke_cc_joint";
extern "C" const char lbl_803EA0C0[] = "YIA_train_b_train_a_joint";
extern "C" const char lbl_803EA0DC[] = "YIA_train_b_train_b_joint";
extern "C" const char lbl_803EA0F8[] = "YIA_train_b_train_joint";
extern "C" const char lbl_803EA110[] = "YIA_train_b_joint";
extern "C" const void *const kAnim_YIA_train_b_Tracks[26] = {
    (void *)&lbl_803E9FE0,
    (void *)&kTrk_YIA_train_a_mini_a,
    (void *)&lbl_803E9FFC,
    (void *)&kTrk_YIA_train_a_mini_b,
    (void *)&lbl_803EA018,
    (void *)&kTrk_YIA_train_a_smoke_a,
    (void *)&lbl_803EA034,
    (void *)&kTrk_YIA_train_a_smoke_aa,
    (void *)&lbl_803EA050,
    (void *)&kTrk_YIA_train_a_smoke_b,
    (void *)&lbl_803EA06C,
    (void *)&kTrk_YIA_train_a_smoke_bb,
    (void *)&lbl_803EA088,
    (void *)&kTrk_YIA_train_a_smoke_c,
    (void *)&lbl_803EA0A4,
    (void *)&kTrk_YIA_train_a_smoke_cc,
    (void *)&lbl_803EA0C0,
    (void *)&kTrk_YIA_train_a_train_a,
    (void *)&lbl_803EA0DC,
    (void *)&kTrk_YIA_train_a_train_b,
    (void *)&lbl_803EA0F8,
    (void *)&kTrk_YIA_train_a_train,
    (void *)&lbl_803EA110,
    (void *)&kTrk_YIA_train_b,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_YIA_startB_s_ty[22] = { { 0, 0, 1488.01f }, { 11, 0, 1488.65f }, { 20, 0, 1490.15f }, { 42, 0, 1499.92f }, { 49, 0, 1501.41f }, { 60, 0, 1501.97f }, { 71, 0, 1501.55f }, { 78, 0, 1500.1f }, { 101, 0, 1490.19f }, { 110, 0, 1488.58f }, { 120, 0, 1488.01f }, { 130, 0, 1488.53f }, { 139, 0, 1489.87f }, { 162, 0, 1496.26f }, { 170, 0, 1497.48f }, { 180, 0, 1497.91f }, { 190, 0, 1497.48f }, { 198, 0, 1496.31f }, { 218, 0, 1490.24f }, { 228, 0, 1488.56f }, { 240, 0, 1488.01f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_startB_s[9] = {
    (void *)0x0,
    (void *)&kTrk_YIA_startB_s_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_startB_c_sy[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_startB_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_startB_c_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_startB_b_sy[12] = { { 0, 0, 0.9f }, { 15, 0, 0.9f }, { 30, 0, 0.91f }, { 90, 0, 0.99f }, { 105, 0, 1.0f }, { 120, 0, 1.0f }, { 135, 0, 1.0f }, { 150, 0, 0.99f }, { 210, 0, 0.91f }, { 225, 0, 0.9f }, { 240, 0, 0.9f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_startB_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_startB_b_sy,
    (void *)0x0
};
extern "C" const TrackKey kTrk_YIA_startB_a_sy[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_YIA_startB_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_YIA_startB_a_sy,
    (void *)0x0
};
extern "C" const char lbl_803EA3EC[] = "YIA_startB_a_joint";
extern "C" const char lbl_803EA400[] = "YIA_startB_b_joint";
extern "C" const char lbl_803EA414[] = "YIA_startB_c_joint";
extern "C" const char lbl_803EA428[] = "YIA_startB_s_joint";
extern "C" const void *const kAnim_YIA_startB_Tracks[10] = {
    (void *)&lbl_803EA3EC,
    (void *)&kTrk_YIA_startB_a,
    (void *)&lbl_803EA400,
    (void *)&kTrk_YIA_startB_b,
    (void *)&lbl_803EA414,
    (void *)&kTrk_YIA_startB_c,
    (void *)&lbl_803EA428,
    (void *)&kTrk_YIA_startB_s,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803EA464[] = "YIA_booB_a.dat";
extern "C" const char lbl_803EA474[] = "YIA_booB_b.dat";
extern "C" const char lbl_803EA484[] = "YIA_booB_c.dat";
extern "C" const char lbl_803EA494[] = "YIA_cake.dat";
extern "C" const char lbl_803EA4A4[] = "YIA_cakeB_a.dat";
extern "C" const char lbl_803EA4B4[] = "YIA_cakeB_b.dat";
extern "C" const char lbl_803EA4C4[] = "YIA_circus_a.dat";
extern "C" const char lbl_803EA4D8[] = "YIA_circus_b.dat";
extern "C" const char lbl_803EA4EC[] = "YIA_egg_a.dat";
extern "C" const char lbl_803EA4FC[] = "YIA_egg_b.dat";
extern "C" const char lbl_803EA50C[] = "YIA_eggB.dat";
extern "C" const char lbl_803EA51C[] = "YIA_kanransya.dat";
extern "C" const char lbl_803EA530[] = "YIA_ghost.dat";
extern "C" const char lbl_803EA540[] = "YIA_gear.dat";
extern "C" const char lbl_803EA550[] = "YIA_gearB_a.dat";
extern "C" const char lbl_803EA560[] = "YIA_gearB_b.dat";
extern "C" const char lbl_803EA570[] = "YIA_gondola.dat";
extern "C" const char lbl_803EA580[] = "YIA_startB.dat";
extern "C" const char lbl_803EA590[] = "YIA_train_a.dat";
extern "C" const char lbl_803EA5A0[] = "YIA_train_b.dat";
extern "C" const char lbl_803EA5B0[] = "YIA_viking.dat";
extern "C" const char lbl_803EA5C0[] = "YIA_waterfall.dat";
extern "C" const void *const kMapAnimGroups_YIA[92] = {
    (void *)&lbl_803EA464,
    (void *)&kAnim_YIA_booB_a_Tracks,
    (void *)&kAnim_YIA_booB_a_Children,
    (void *)0x0,
    (void *)&lbl_803EA474,
    (void *)&kAnim_YIA_booB_b_Tracks,
    (void *)&kAnim_YIA_booB_b_Children,
    (void *)0x0,
    (void *)&lbl_803EA484,
    (void *)&kAnim_YIA_booB_c_Tracks,
    (void *)&kAnim_YIA_booB_c_Children,
    (void *)0x0,
    (void *)&lbl_803EA494,
    (void *)&kAnim_YIA_cake_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA4A4,
    (void *)&kAnim_YIA_cakeB_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA4B4,
    (void *)&kAnim_YIA_cakeB_b_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA4C4,
    (void *)&kAnim_YIA_circus_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA4D8,
    (void *)&kAnim_YIA_circus_b_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA4EC,
    (void *)&kAnim_YIA_egg_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA4FC,
    (void *)&kAnim_YIA_egg_b_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA50C,
    (void *)&kAnim_YIA_eggB_Tracks,
    (void *)&kAnim_YIA_eggB_Children,
    (void *)0x0,
    (void *)&lbl_803EA51C,
    (void *)&kAnim_YIA_kanransya_Tracks,
    (void *)&kAnim_YIA_kanransya_Children,
    (void *)0x0,
    (void *)&lbl_803EA530,
    (void *)&kAnim_YIA_ghost_Tracks,
    (void *)&kAnim_YIA_ghost_Children,
    (void *)&kAnim_YIA_ghost_Animated,
    (void *)&lbl_803EA540,
    (void *)&kAnim_YIA_gear_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA550,
    (void *)&kAnim_YIA_gearB_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA560,
    (void *)&kAnim_YIA_gearB_b_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA570,
    (void *)&kAnim_YIA_gondola_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA580,
    (void *)&kAnim_YIA_startB_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA590,
    (void *)&kAnim_YIA_train_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA5A0,
    (void *)&kAnim_YIA_train_b_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA5B0,
    (void *)&kAnim_YIA_viking_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EA5C0,
    (void *)&kAnim_YIA_waterfall_Tracks,
    (void *)0x0,
    (void *)&lbl_806DBDD8,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_airship_a_tx[10] = { { 0, 0, 2502.95f }, { 562, 0, 768.05f }, { 1125, 0, 616.48f }, { 1612, 0, 934.33f }, { 2250, 0, 2502.95f }, { 2737, 0, 4448.04f }, { 3225, 0, 4593.63f }, { 3787, 0, 3681.13f }, { 4500, 0, 2502.95f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_airship_a_ty[10] = { { 0, 0, 325.0f }, { 562, 0, 400.0f }, { 1125, 0, 325.0f }, { 1612, 0, 400.0f }, { 2250, 0, 325.0f }, { 2737, 0, 400.0f }, { 3225, 0, 325.0f }, { 3787, 0, 400.0f }, { 4500, 0, 325.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_airship_a_tz[10] = { { 0, 0, -7607.42f }, { 562, 0, -7386.14f }, { 1125, 0, -4045.66f }, { 1612, 0, -814.21f }, { 2250, 0, -1118.24f }, { 2737, 0, -1991.44f }, { 3225, 0, -4048.16f }, { 3787, 0, -6569.66f }, { 4500, 0, -7607.42f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_airship_a_ry[15] = { { 0, 0, -90.0f }, { 300, 0, -90.0f }, { 562, 0, -39.77f }, { 725, 0, 0.0f }, { 1125, 0, 0.0f }, { 1425, 0, 0.0f }, { 1612, 0, 61.14f }, { 1950, 0, 110.5f }, { 2250, 0, 110.5f }, { 2550, 0, 110.5f }, { 2737, 0, 145.61f }, { 2925, 0, 180.0f }, { 3225, 0, 180.0f }, { 4500, 0, 270.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_airship_a[9] = {
    (void *)&kTrk_DNA_airship_a_tx,
    (void *)&kTrk_DNA_airship_a_ty,
    (void *)&kTrk_DNA_airship_a_tz,
    (void *)0x0,
    (void *)&kTrk_DNA_airship_a_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_a_rz[4] = { { 0, 0, 20.0f }, { 125, 0, -20.0f }, { 250, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_b_rz[3] = { { 0, 0, 0.0f }, { 4500, 0, 27000.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EA950[] = "DNA_airship_a_joint";
extern "C" const char lbl_803EA964[] = "DNA_a_joint";
extern "C" const char lbl_803EA970[] = "DNA_b_joint";
extern "C" const char lbl_803EA97C[] = "DNA_c_joint";
extern "C" const void *const kAnim_DNA_airship_as_Tracks[10] = {
    (void *)&lbl_803EA950,
    (void *)&kTrk_DNA_airship_a,
    (void *)&lbl_803EA964,
    (void *)&kTrk_DNA_a,
    (void *)&lbl_803EA970,
    (void *)&kTrk_DNA_b,
    (void *)&lbl_803EA97C,
    (void *)&kTrk_DNA_b,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_a1_a_rx[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a1_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a1_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a1_b_rx[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a1_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a1_b_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a1_c_rx[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a1_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a1_c_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a1_d_rx[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a1_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a1_d_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a2_a_rx[10] = { { 0, 0, 0.0f }, { 30, 0, 6.0f }, { 60, 0, -20.0f }, { 140, 0, -25.0f }, { 220, 0, -20.0f }, { 240, 0, 0.0f }, { 260, 0, 6.0f }, { 285, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a2_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a2_b_rx[11] = { { 0, 0, 0.0f }, { 30, 0, -8.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, 0.0f }, { 260, 0, 4.0f }, { 280, 0, 4.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a2_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_b_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a2_c_rx[11] = { { 0, 0, 0.0f }, { 30, 0, -6.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, -3.0f }, { 260, 0, 3.0f }, { 280, 0, 3.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a2_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_c_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a2_d_rx[12] = { { 0, 0, 3.0f }, { 30, 0, 0.0f }, { 100, 0, 28.0f }, { 120, 0, 32.0f }, { 140, 0, 16.0f }, { 180, 0, 32.0f }, { 220, 0, 32.0f }, { 270, 0, 0.0f }, { 300, 0, 0.0f }, { 330, 0, 6.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a2_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_d_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a2_e_rx[11] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, 6.0f }, { 120, 0, 35.0f }, { 150, 0, 35.0f }, { 170, 0, 0.0f }, { 190, 0, 32.0f }, { 200, 0, 32.0f }, { 230, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a2_e_ty[8] = { { 0, 0, -3.0f }, { 30, 0, 0.8f }, { 60, 0, -3.0f }, { 240, 0, -3.0f }, { 260, 0, 0.8f }, { 285, 0, -3.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a2_e[9] = {
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_e_ty,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_e_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a2_f_rx[12] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, -40.0f }, { 120, 0, -10.0f }, { 150, 0, -10.0f }, { 170, 0, -36.0f }, { 190, 0, -12.0f }, { 210, 0, -36.0f }, { 220, 0, -36.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a2_f[9] = {
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_e_ty,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a2_f_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a3_a_rx[6] = { { 0, 0, -1.0f }, { 120, 0, 0.0f }, { 180, 0, 3.0f }, { 240, 0, 0.0f }, { 360, 0, -1.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a3_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a3_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a3_b_rx[6] = { { 0, 0, -2.5f }, { 120, 0, 0.0f }, { 180, 0, 9.0f }, { 240, 0, 0.0f }, { 360, 0, -2.5f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a3_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a3_b_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a3_c_rx[6] = { { 0, 0, -7.0f }, { 120, 0, -6.0f }, { 180, 0, -3.0f }, { 240, 0, -6.0f }, { 360, 0, -7.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a3_c_ry[6] = { { 0, 0, 9.0f }, { 120, 0, 16.0f }, { 180, 0, 16.0f }, { 240, 0, 9.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a3_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a3_c_rx,
    (void *)&kTrk_DNA_dino_a3_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a3_d_rx[10] = { { 0, 0, 0.0f }, { 120, 0, 0.0f }, { 180, 0, 25.0f }, { 210, 0, 3.0f }, { 280, 0, 0.0f }, { 300, 0, 9.0f }, { 320, 0, 0.0f }, { 340, 0, 9.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a3_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a3_d_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_al_a_sx[4] = { { 0, 0, 2.2f }, { 60, 0, 1.5f }, { 90, 0, 2.2f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_al_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_al_a_sx,
    (void *)&kTrk_DNA_dino_al_a_sx,
    (void *)0x0
};
extern "C" const char lbl_803EB044[] = "DNA_dino_a1_a_joint";
extern "C" const char lbl_803EB058[] = "DNA_dino_a1_b_joint";
extern "C" const char lbl_803EB06C[] = "DNA_dino_a1_c_joint";
extern "C" const char lbl_803EB080[] = "DNA_dino_a1_d_joint";
extern "C" const char lbl_803EB094[] = "DNA_dino_a2_a_joint";
extern "C" const char lbl_803EB0A8[] = "DNA_dino_a2_b_joint";
extern "C" const char lbl_803EB0BC[] = "DNA_dino_a2_c_joint";
extern "C" const char lbl_803EB0D0[] = "DNA_dino_a2_d_joint";
extern "C" const char lbl_803EB0E4[] = "DNA_dino_a2_e_joint";
extern "C" const char lbl_803EB0F8[] = "DNA_dino_a2_f_joint";
extern "C" const char lbl_803EB10C[] = "DNA_dino_a3_a_joint";
extern "C" const char lbl_803EB120[] = "DNA_dino_a3_b_joint";
extern "C" const char lbl_803EB134[] = "DNA_dino_a3_c_joint";
extern "C" const char lbl_803EB148[] = "DNA_dino_a3_d_joint";
extern "C" const char lbl_803EB15C[] = "DNA_dino_al_a_joint";
extern "C" const char lbl_803EB170[] = "DNA_dino_al_b_joint";
extern "C" const char lbl_803EB184[] = "DNA_dino_al_c_joint";
extern "C" const char lbl_803EB198[] = "DNA_dino_al_d_joint";
extern "C" const char lbl_803EB1AC[] = "DNA_dino_al_e_joint";
extern "C" const char lbl_803EB1C0[] = "DNA_dino_al_f_joint";
extern "C" const char lbl_803EB1D4[] = "DNA_dino_al_g_joint";
extern "C" const char lbl_803EB1E8[] = "DNA_dino_al_h_joint";
extern "C" const void *const kAnim_DNA_dino_al_Tracks[46] = {
    (void *)&lbl_803EB044,
    (void *)&kTrk_DNA_dino_a1_a,
    (void *)&lbl_803EB058,
    (void *)&kTrk_DNA_dino_a1_b,
    (void *)&lbl_803EB06C,
    (void *)&kTrk_DNA_dino_a1_c,
    (void *)&lbl_803EB080,
    (void *)&kTrk_DNA_dino_a1_d,
    (void *)&lbl_803EB094,
    (void *)&kTrk_DNA_dino_a2_a,
    (void *)&lbl_803EB0A8,
    (void *)&kTrk_DNA_dino_a2_b,
    (void *)&lbl_803EB0BC,
    (void *)&kTrk_DNA_dino_a2_c,
    (void *)&lbl_803EB0D0,
    (void *)&kTrk_DNA_dino_a2_d,
    (void *)&lbl_803EB0E4,
    (void *)&kTrk_DNA_dino_a2_e,
    (void *)&lbl_803EB0F8,
    (void *)&kTrk_DNA_dino_a2_f,
    (void *)&lbl_803EB10C,
    (void *)&kTrk_DNA_dino_a3_a,
    (void *)&lbl_803EB120,
    (void *)&kTrk_DNA_dino_a3_b,
    (void *)&lbl_803EB134,
    (void *)&kTrk_DNA_dino_a3_c,
    (void *)&lbl_803EB148,
    (void *)&kTrk_DNA_dino_a3_d,
    (void *)&lbl_803EB15C,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB170,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB184,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB198,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB1AC,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB1C0,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB1D4,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB1E8,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803EB2B4[] = "DNA_dino_alr_a_joint";
extern "C" const char lbl_803EB2CC[] = "DNA_dino_alr_b_joint";
extern "C" const char lbl_803EB2E4[] = "DNA_dino_alr_c_joint";
extern "C" const char lbl_803EB2FC[] = "DNA_dino_alr_d_joint";
extern "C" const void *const kAnim_DNA_dino_alr_Tracks[38] = {
    (void *)&lbl_803EB044,
    (void *)&kTrk_DNA_dino_a1_a,
    (void *)&lbl_803EB058,
    (void *)&kTrk_DNA_dino_a1_b,
    (void *)&lbl_803EB06C,
    (void *)&kTrk_DNA_dino_a1_c,
    (void *)&lbl_803EB080,
    (void *)&kTrk_DNA_dino_a1_d,
    (void *)&lbl_803EB094,
    (void *)&kTrk_DNA_dino_a2_a,
    (void *)&lbl_803EB0A8,
    (void *)&kTrk_DNA_dino_a2_b,
    (void *)&lbl_803EB0BC,
    (void *)&kTrk_DNA_dino_a2_c,
    (void *)&lbl_803EB0D0,
    (void *)&kTrk_DNA_dino_a2_d,
    (void *)&lbl_803EB0E4,
    (void *)&kTrk_DNA_dino_a2_e,
    (void *)&lbl_803EB0F8,
    (void *)&kTrk_DNA_dino_a2_f,
    (void *)&lbl_803EB10C,
    (void *)&kTrk_DNA_dino_a3_a,
    (void *)&lbl_803EB120,
    (void *)&kTrk_DNA_dino_a3_b,
    (void *)&lbl_803EB134,
    (void *)&kTrk_DNA_dino_a3_c,
    (void *)&lbl_803EB148,
    (void *)&kTrk_DNA_dino_a3_d,
    (void *)&lbl_803EB2B4,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB2CC,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB2E4,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)&lbl_803EB2FC,
    (void *)&kTrk_DNA_dino_al_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_a4_a_rx[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a4_a[21] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a4_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x41100000,
    (void *)HALF_WORDS(60, 0),
    (void *)0x0,
    (void *)HALF_WORDS(180, 0),
    (void *)0xC0200000,
    (void *)HALF_WORDS(300, 0),
    (void *)0x0,
    (void *)HALF_WORDS(360, 0),
    (void *)0x41100000,
    (void *)HALF_WORDS(-1, 0),
    (void *)0x0
};
extern "C" const void *const kTrk_DNA_dino_a4_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a4_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a4_c_rx[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a4_c_ry[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a4_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a4_c_rx,
    (void *)&kTrk_DNA_dino_a4_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a4_d_rx[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a4_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a4_d_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a5_a_rx[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a5_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a5_a_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a5_b_rx[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a5_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a5_b_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a5_c_rx[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_a5_c_ry[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a5_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a5_c_rx,
    (void *)&kTrk_DNA_dino_a5_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_a5_d_rx[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a5_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a5_d_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_as_a_sx[4] = { { 0, 0, 4.4f }, { 60, 0, 2.4f }, { 90, 0, 4.4f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_as_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_as_a_sx,
    (void *)&kTrk_DNA_dino_as_a_sx,
    (void *)0x0
};
extern "C" const char lbl_803EB750[] = "DNA_dino_a4_a_joint";
extern "C" const char lbl_803EB764[] = "DNA_dino_a4_b_joint";
extern "C" const char lbl_803EB778[] = "DNA_dino_a4_c_joint";
extern "C" const char lbl_803EB78C[] = "DNA_dino_a4_d_joint";
extern "C" const char lbl_803EB7A0[] = "DNA_dino_a5_a_joint";
extern "C" const char lbl_803EB7B4[] = "DNA_dino_a5_b_joint";
extern "C" const char lbl_803EB7C8[] = "DNA_dino_a5_c_joint";
extern "C" const char lbl_803EB7DC[] = "DNA_dino_a5_d_joint";
extern "C" const char lbl_803EB7F0[] = "DNA_dino_as_a_joint";
extern "C" const char lbl_803EB804[] = "DNA_dino_as_b_joint";
extern "C" const char lbl_803EB818[] = "DNA_dino_as_c_joint";
extern "C" const char lbl_803EB82C[] = "DNA_dino_as_d_joint";
extern "C" const void *const kAnim_DNA_dino_as_Tracks[54] = {
    (void *)&lbl_803EB044,
    (void *)&kTrk_DNA_dino_a1_a,
    (void *)&lbl_803EB058,
    (void *)&kTrk_DNA_dino_a1_b,
    (void *)&lbl_803EB06C,
    (void *)&kTrk_DNA_dino_a1_c,
    (void *)&lbl_803EB080,
    (void *)&kTrk_DNA_dino_a1_d,
    (void *)&lbl_803EB094,
    (void *)&kTrk_DNA_dino_a2_a,
    (void *)&lbl_803EB0A8,
    (void *)&kTrk_DNA_dino_a2_b,
    (void *)&lbl_803EB0BC,
    (void *)&kTrk_DNA_dino_a2_c,
    (void *)&lbl_803EB0D0,
    (void *)&kTrk_DNA_dino_a2_d,
    (void *)&lbl_803EB0E4,
    (void *)&kTrk_DNA_dino_a2_e,
    (void *)&lbl_803EB0F8,
    (void *)&kTrk_DNA_dino_a2_f,
    (void *)&lbl_803EB10C,
    (void *)&kTrk_DNA_dino_a3_a,
    (void *)&lbl_803EB120,
    (void *)&kTrk_DNA_dino_a3_b,
    (void *)&lbl_803EB134,
    (void *)&kTrk_DNA_dino_a3_c,
    (void *)&lbl_803EB148,
    (void *)&kTrk_DNA_dino_a3_d,
    (void *)&lbl_803EB750,
    (void *)&kTrk_DNA_dino_a4_a,
    (void *)&lbl_803EB764,
    (void *)&kTrk_DNA_dino_a4_b,
    (void *)&lbl_803EB778,
    (void *)&kTrk_DNA_dino_a4_c,
    (void *)&lbl_803EB78C,
    (void *)&kTrk_DNA_dino_a4_d,
    (void *)&lbl_803EB7A0,
    (void *)&kTrk_DNA_dino_a5_a,
    (void *)&lbl_803EB7B4,
    (void *)&kTrk_DNA_dino_a5_b,
    (void *)&lbl_803EB7C8,
    (void *)&kTrk_DNA_dino_a5_c,
    (void *)&lbl_803EB7DC,
    (void *)&kTrk_DNA_dino_a5_d,
    (void *)&lbl_803EB7F0,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)&lbl_803EB804,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)&lbl_803EB818,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)&lbl_803EB82C,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_a4_c_ry_2[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, -12.0f }, { 300, 0, -12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_a4_c_2[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_a4_c_rx,
    (void *)&kTrk_DNA_dino_a4_c_ry_2,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EB96C[] = "DNA_dino_asr_a_joint";
extern "C" const char lbl_803EB984[] = "DNA_dino_asr_b_joint";
extern "C" const char lbl_803EB99C[] = "DNA_dino_asr_c_joint";
extern "C" const char lbl_803EB9B4[] = "DNA_dino_asr_d_joint";
extern "C" const void *const kAnim_DNA_dino_asr_Tracks[54] = {
    (void *)&lbl_803EB044,
    (void *)&kTrk_DNA_dino_a1_a,
    (void *)&lbl_803EB058,
    (void *)&kTrk_DNA_dino_a1_b,
    (void *)&lbl_803EB06C,
    (void *)&kTrk_DNA_dino_a1_c,
    (void *)&lbl_803EB080,
    (void *)&kTrk_DNA_dino_a1_d,
    (void *)&lbl_803EB094,
    (void *)&kTrk_DNA_dino_a2_a,
    (void *)&lbl_803EB0A8,
    (void *)&kTrk_DNA_dino_a2_b,
    (void *)&lbl_803EB0BC,
    (void *)&kTrk_DNA_dino_a2_c,
    (void *)&lbl_803EB0D0,
    (void *)&kTrk_DNA_dino_a2_d,
    (void *)&lbl_803EB0E4,
    (void *)&kTrk_DNA_dino_a2_e,
    (void *)&lbl_803EB0F8,
    (void *)&kTrk_DNA_dino_a2_f,
    (void *)&lbl_803EB10C,
    (void *)&kTrk_DNA_dino_a3_a,
    (void *)&lbl_803EB120,
    (void *)&kTrk_DNA_dino_a3_b,
    (void *)&lbl_803EB134,
    (void *)&kTrk_DNA_dino_a3_c,
    (void *)&lbl_803EB148,
    (void *)&kTrk_DNA_dino_a3_d,
    (void *)&lbl_803EB750,
    (void *)&kTrk_DNA_dino_a4_a,
    (void *)&lbl_803EB764,
    (void *)&kTrk_DNA_dino_a4_b,
    (void *)&lbl_803EB778,
    (void *)&kTrk_DNA_dino_a4_c_2,
    (void *)&lbl_803EB78C,
    (void *)&kTrk_DNA_dino_a4_d,
    (void *)&lbl_803EB7A0,
    (void *)&kTrk_DNA_dino_a5_a,
    (void *)&lbl_803EB7B4,
    (void *)&kTrk_DNA_dino_a5_b,
    (void *)&lbl_803EB7C8,
    (void *)&kTrk_DNA_dino_a4_c_2,
    (void *)&lbl_803EB7DC,
    (void *)&kTrk_DNA_dino_a5_d,
    (void *)&lbl_803EB96C,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)&lbl_803EB984,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)&lbl_803EB99C,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)&lbl_803EB9B4,
    (void *)&kTrk_DNA_dino_as_a,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_c_a_tx[37] = { { 0, 0, 4881.12f }, { 60, 0, 4629.21f }, { 120, 0, 4336.29f }, { 180, 0, 4080.42f }, { 240, 0, 3974.32f }, { 300, 0, 3952.59f }, { 360, 0, 3745.03f }, { 420, 0, 3378.43f }, { 480, 0, 2936.68f }, { 540, 0, 2534.54f }, { 600, 0, 2138.3f }, { 660, 0, 1687.48f }, { 720, 0, 1235.7f }, { 780, 0, 799.54f }, { 840, 0, 550.14f }, { 900, 0, 600.9f }, { 960, 0, 1001.71f }, { 1020, 0, 1368.98f }, { 1080, 0, 1588.86f }, { 1140, 0, 1818.83f }, { 1200, 0, 2182.71f }, { 1260, 0, 2589.52f }, { 1320, 0, 3021.02f }, { 1380, 0, 3462.31f }, { 1440, 0, 3857.79f }, { 1500, 0, 4168.74f }, { 1560, 0, 4344.89f }, { 1620, 0, 4343.12f }, { 1680, 0, 4216.3f }, { 1740, 0, 4035.72f }, { 1800, 0, 3920.68f }, { 1860, 0, 4051.59f }, { 1920, 0, 4435.8f }, { 1980, 0, 4838.84f }, { 2040, 0, 4945.42f }, { 2070, 0, 4881.12f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_a_ty[37] = { { 0, 0, 519.07f }, { 60, 0, 600.19f }, { 120, 0, 483.28f }, { 180, 0, 187.21f }, { 240, 0, 140.09f }, { 300, 0, 199.33f }, { 360, 0, 312.23f }, { 420, 0, 411.65f }, { 480, 0, 496.57f }, { 540, 0, 542.78f }, { 600, 0, 544.26f }, { 660, 0, 494.37f }, { 720, 0, 434.78f }, { 780, 0, 442.03f }, { 840, 0, 557.24f }, { 900, 0, 726.05f }, { 960, 0, 779.57f }, { 1020, 0, 681.24f }, { 1080, 0, 491.28f }, { 1140, 0, 229.14f }, { 1200, 0, 152.54f }, { 1260, 0, 241.24f }, { 1320, 0, 364.99f }, { 1380, 0, 466.76f }, { 1440, 0, 522.08f }, { 1500, 0, 548.7f }, { 1560, 0, 564.09f }, { 1620, 0, 576.61f }, { 1680, 0, 585.22f }, { 1740, 0, 589.37f }, { 1800, 0, 590.0f }, { 1860, 0, 590.0f }, { 1920, 0, 590.0f }, { 1980, 0, 589.69f }, { 2040, 0, 559.03f }, { 2070, 0, 519.07f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_a_tz[37] = { { 0, 0, -2858.35f }, { 60, 0, -2490.12f }, { 120, 0, -2154.61f }, { 180, 0, -1788.43f }, { 240, 0, -1347.08f }, { 300, 0, -892.48f }, { 360, 0, -504.8f }, { 420, 0, -249.59f }, { 480, 0, -206.0f }, { 540, 0, -420.82f }, { 600, 0, -653.02f }, { 660, 0, -695.93f }, { 720, 0, -630.66f }, { 780, 0, -736.52f }, { 840, 0, -1094.95f }, { 900, 0, -1507.56f }, { 960, 0, -1658.21f }, { 1020, 0, -1420.48f }, { 1080, 0, -1065.17f }, { 1140, 0, -767.13f }, { 1200, 0, -508.77f }, { 1260, 0, -314.64f }, { 1320, 0, -218.54f }, { 1380, 0, -280.01f }, { 1440, 0, -504.95f }, { 1500, 0, -841.11f }, { 1560, 0, -1262.76f }, { 1620, 0, -1720.68f }, { 1680, 0, -2162.47f }, { 1740, 0, -2586.01f }, { 1800, 0, -3028.8f }, { 1860, 0, -3462.59f }, { 1920, 0, -3688.15f }, { 1980, 0, -3509.52f }, { 2040, 0, -3074.84f }, { 2070, 0, -2858.35f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_a[9] = {
    (void *)&kTrk_DNA_dino_c_a_tx,
    (void *)&kTrk_DNA_dino_c_a_ty,
    (void *)&kTrk_DNA_dino_c_a_tz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_b_ry[19] = { { 0, 0, -25.0f }, { 120, 0, -38.0f }, { 240, 0, -15.0f }, { 360, 0, -41.0f }, { 480, 0, -110.0f }, { 600, 0, -100.0f }, { 720, 0, -90.0f }, { 840, 0, -165.0f }, { 960, 0, -280.0f }, { 1080, 0, -333.0f }, { 1200, 0, -296.0f }, { 1320, 0, -275.0f }, { 1440, 0, -235.0f }, { 1560, 0, -190.0f }, { 1680, 0, -160.0f }, { 1800, 0, -172.0f }, { 1920, 0, -275.0f }, { 2070, 0, -385.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_c_rz[14] = { { 0, 0, 30.0f }, { 120, 0, 5.0f }, { 240, 0, -30.0f }, { 360, 0, 40.0f }, { 480, 0, 40.0f }, { 600, 0, -15.0f }, { 720, 0, 30.0f }, { 960, 0, 45.0f }, { 1080, 0, 0.0f }, { 1320, 0, -30.0f }, { 1680, 0, -25.0f }, { 1800, 0, 45.0f }, { 2070, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_c_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_d_rx[14] = { { 0, 0, 20.0f }, { 240, 0, 3.0f }, { 360, 0, -6.0f }, { 480, 0, 0.0f }, { 600, 0, 6.0f }, { 720, 0, 9.0f }, { 840, 0, -15.0f }, { 960, 0, 6.0f }, { 1080, 0, 40.0f }, { 1260, 0, -3.0f }, { 1380, 0, -3.0f }, { 1560, 0, 0.0f }, { 1840, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_d_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_e_rx[6] = { { 0, 0, -4.84f }, { 10, 0, -5.84f }, { 30, 0, 0.0f }, { 75, 0, 4.88f }, { 90, 0, -4.84f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_e_ry[6] = { { 0, 0, 7.03f }, { 10, 0, 6.23f }, { 30, 0, 8.53f }, { 75, 0, 6.83f }, { 90, 0, 7.03f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_e_rz[6] = { { 0, 0, -34.68f }, { 10, 0, -43.29f }, { 30, 0, 0.0f }, { 75, 0, 35.76f }, { 90, 0, -34.68f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_e_rx,
    (void *)&kTrk_DNA_dino_c_e_ry,
    (void *)&kTrk_DNA_dino_c_e_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_f_ry[6] = { { 0, 0, -7.03f }, { 10, 0, -6.23f }, { 30, 0, -8.53f }, { 75, 0, -6.83f }, { 90, 0, -7.03f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_c_f_rz[6] = { { 0, 0, 34.68f }, { 10, 0, 43.29f }, { 30, 0, 0.0f }, { 75, 0, -35.76f }, { 90, 0, 34.68f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_e_rx,
    (void *)&kTrk_DNA_dino_c_f_ry,
    (void *)&kTrk_DNA_dino_c_f_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_g_rx[5] = { { 0, 0, 4.0f }, { 20, 0, 5.0f }, { 75, 0, -5.0f }, { 90, 0, 4.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_g_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_c_h_rx[5] = { { 0, 0, -9.0f }, { 10, 0, -8.5f }, { 65, 0, 0.0f }, { 75, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_c_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_c_h_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EC1F4[] = "DNA_dino_c_a_joint";
extern "C" const char lbl_803EC208[] = "DNA_dino_c_b_joint";
extern "C" const char lbl_803EC21C[] = "DNA_dino_c_c_joint";
extern "C" const char lbl_803EC230[] = "DNA_dino_c_d_joint";
extern "C" const char lbl_803EC244[] = "DNA_dino_c_e_joint";
extern "C" const char lbl_803EC258[] = "DNA_dino_c_f_joint";
extern "C" const char lbl_803EC26C[] = "DNA_dino_c_g_joint";
extern "C" const char lbl_803EC280[] = "DNA_dino_c_h_joint";
extern "C" const void *const kAnim_DNA_dino_c_Tracks[18] = {
    (void *)&lbl_803EC1F4,
    (void *)&kTrk_DNA_dino_c_a,
    (void *)&lbl_803EC208,
    (void *)&kTrk_DNA_dino_c_b,
    (void *)&lbl_803EC21C,
    (void *)&kTrk_DNA_dino_c_c,
    (void *)&lbl_803EC230,
    (void *)&kTrk_DNA_dino_c_d,
    (void *)&lbl_803EC244,
    (void *)&kTrk_DNA_dino_c_e,
    (void *)&lbl_803EC258,
    (void *)&kTrk_DNA_dino_c_f,
    (void *)&lbl_803EC26C,
    (void *)&kTrk_DNA_dino_c_g,
    (void *)&lbl_803EC280,
    (void *)&kTrk_DNA_dino_c_h,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_d1_a_tx[6] = { { 0, 0, 3466.76f }, { 120, 0, 3410.02f }, { 240, 0, 3392.04f }, { 360, 0, 3449.63f }, { 480, 0, 3466.76f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d1_a_tz[6] = { { 0, 0, -4794.62f }, { 120, 0, -4882.88f }, { 240, 0, -4790.65f }, { 360, 0, -4725.39f }, { 480, 0, -4794.62f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_a[9] = {
    (void *)&kTrk_DNA_dino_d1_a_tx,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_a_tz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_b_ty[6] = { { 0, 0, -5.0f }, { 120, 0, -15.89f }, { 240, 0, -5.0f }, { 360, 0, -15.89f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_b[9] = {
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_b_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_c_rx[6] = { { 0, 0, 33.0f }, { 120, 0, 35.0f }, { 240, 0, 33.0f }, { 360, 0, 35.0f }, { 480, 0, 33.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d1_c_ry[6] = { { 0, 0, 5.0f }, { 120, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_c_rx,
    (void *)&kTrk_DNA_dino_d1_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_d_rx[6] = { { 0, 0, 18.0f }, { 120, 0, 20.0f }, { 240, 0, 18.0f }, { 360, 0, 20.0f }, { 480, 0, 18.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_d_rx,
    (void *)&kTrk_DNA_dino_d1_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_f_rz[6] = { { 0, 0, -5.0f }, { 120, 0, 5.0f }, { 240, 0, 0.0f }, { 360, 0, -5.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_f_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_g_rx[8] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, 15.0f }, { 180, 0, 3.0f }, { 240, 0, 3.0f }, { 330, 0, 15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_g_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_h_rx[6] = { { 0, 0, 40.0f }, { 120, 0, 55.0f }, { 260, 0, 40.0f }, { 360, 0, 55.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_h_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_i_rx[6] = { { 0, 0, -10.0f }, { 120, 0, 0.0f }, { 240, 0, -10.0f }, { 360, 0, 0.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_i[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_i_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_j_rx[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_j[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_j_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_k_rx[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_k[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_k_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_l_rx[6] = { { 0, 0, -20.0f }, { 120, 0, 15.0f }, { 240, 0, -20.0f }, { 360, 0, 5.0f }, { 480, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_l[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_l_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d1_m_rx[6] = { { 0, 0, 15.0f }, { 120, 0, -20.0f }, { 240, 0, 20.0f }, { 360, 0, -30.0f }, { 480, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d1_m[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d1_m_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_a_tx[6] = { { 0, 0, 1998.32f }, { 120, 0, 1931.52f }, { 240, 0, 1902.89f }, { 360, 0, 1980.32f }, { 480, 0, 1998.32f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_a_tz[6] = { { 0, 0, -5454.22f }, { 120, 0, -5497.16f }, { 240, 0, -5382.65f }, { 360, 0, -5351.63f }, { 480, 0, -5454.22f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_a_ry[5] = { { 0, 0, 135.0f }, { 120, 0, 145.0f }, { 360, 0, 125.0f }, { 480, 0, 135.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_a[9] = {
    (void *)&kTrk_DNA_dino_d2_a_tx,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_a_tz,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_a_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_b_ty[6] = { { 0, 0, 0.0f }, { 120, 0, 15.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_b[9] = {
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_b_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_c_rx[5] = { { 0, 0, 40.0f }, { 300, 0, 35.0f }, { 360, 0, 35.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_c_ry[5] = { { 0, 0, -5.0f }, { 300, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_c_rx,
    (void *)&kTrk_DNA_dino_d2_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_d_rx[7] = { { 0, 0, 20.0f }, { 120, 0, 25.0f }, { 180, 0, 25.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_d_ry[5] = { { 0, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_d_rx,
    (void *)&kTrk_DNA_dino_d2_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_e_rx[7] = { { 0, 0, 20.0f }, { 120, 0, 23.0f }, { 180, 0, 23.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_e_rx,
    (void *)&kTrk_DNA_dino_d2_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_f_rx[6] = { { 0, 0, -75.0f }, { 120, 0, -75.0f }, { 240, 0, -55.0f }, { 360, 0, -55.0f }, { 480, 0, -75.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_f_ry[6] = { { 0, 0, -15.0f }, { 120, 0, 10.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { 480, 0, -15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_d2_f_rz[5] = { { 0, 0, 0.0f }, { 240, 0, 20.0f }, { 360, 0, -10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_f_rx,
    (void *)&kTrk_DNA_dino_d2_f_ry,
    (void *)&kTrk_DNA_dino_d2_f_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_g_rx[8] = { { 0, 0, 22.0f }, { 62, 0, 5.0f }, { 120, 0, 22.0f }, { 180, 0, 0.0f }, { 240, 0, 3.0f }, { 420, 0, 0.0f }, { 480, 0, 22.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_g_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_h_rx[6] = { { 0, 0, 55.0f }, { 120, 0, 45.0f }, { 240, 0, 55.0f }, { 360, 0, 40.0f }, { 480, 0, 55.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_h_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_i_rx[6] = { { 0, 0, 0.0f }, { 120, 0, -15.0f }, { 240, 0, 0.0f }, { 360, 0, -15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_i[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_i_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_j_rx[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_j[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_j_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_k_rx[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_k[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_k_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_l_rx[7] = { { 0, 0, 25.0f }, { 30, 0, 30.0f }, { 120, 0, -10.0f }, { 240, 0, 5.0f }, { 390, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_l[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_l_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_d2_m_rx[6] = { { 0, 0, 25.0f }, { 120, 0, -15.0f }, { 240, 0, 10.0f }, { 360, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_d2_m[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_d2_m_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803ECCA0[] = "DNA_dino_d1_a_joint";
extern "C" const char lbl_803ECCB4[] = "DNA_dino_d1_b_joint";
extern "C" const char lbl_803ECCC8[] = "DNA_dino_d1_c_joint";
extern "C" const char lbl_803ECCDC[] = "DNA_dino_d1_d_joint";
extern "C" const char lbl_803ECCF0[] = "DNA_dino_d1_e_joint";
extern "C" const char lbl_803ECD04[] = "DNA_dino_d1_f_joint";
extern "C" const char lbl_803ECD18[] = "DNA_dino_d1_g_joint";
extern "C" const char lbl_803ECD2C[] = "DNA_dino_d1_h_joint";
extern "C" const char lbl_803ECD40[] = "DNA_dino_d1_i_joint";
extern "C" const char lbl_803ECD54[] = "DNA_dino_d1_j_joint";
extern "C" const char lbl_803ECD68[] = "DNA_dino_d1_k_joint";
extern "C" const char lbl_803ECD7C[] = "DNA_dino_d1_l_joint";
extern "C" const char lbl_803ECD90[] = "DNA_dino_d1_m_joint";
extern "C" const char lbl_803ECDA4[] = "DNA_dino_d2_a_joint";
extern "C" const char lbl_803ECDB8[] = "DNA_dino_d2_b_joint";
extern "C" const char lbl_803ECDCC[] = "DNA_dino_d2_c_joint";
extern "C" const char lbl_803ECDE0[] = "DNA_dino_d2_d_joint";
extern "C" const char lbl_803ECDF4[] = "DNA_dino_d2_e_joint";
extern "C" const char lbl_803ECE08[] = "DNA_dino_d2_f_joint";
extern "C" const char lbl_803ECE1C[] = "DNA_dino_d2_g_joint";
extern "C" const char lbl_803ECE30[] = "DNA_dino_d2_h_joint";
extern "C" const char lbl_803ECE44[] = "DNA_dino_d2_i_joint";
extern "C" const char lbl_803ECE58[] = "DNA_dino_d2_j_joint";
extern "C" const char lbl_803ECE6C[] = "DNA_dino_d2_k_joint";
extern "C" const char lbl_803ECE80[] = "DNA_dino_d2_l_joint";
extern "C" const char lbl_803ECE94[] = "DNA_dino_d2_m_joint";
extern "C" const void *const kAnim_DNA_dino_d_Tracks[54] = {
    (void *)&lbl_803ECCA0,
    (void *)&kTrk_DNA_dino_d1_a,
    (void *)&lbl_803ECCB4,
    (void *)&kTrk_DNA_dino_d1_b,
    (void *)&lbl_803ECCC8,
    (void *)&kTrk_DNA_dino_d1_c,
    (void *)&lbl_803ECCDC,
    (void *)&kTrk_DNA_dino_d1_d,
    (void *)&lbl_803ECCF0,
    (void *)&kTrk_DNA_dino_d1_d,
    (void *)&lbl_803ECD04,
    (void *)&kTrk_DNA_dino_d1_f,
    (void *)&lbl_803ECD18,
    (void *)&kTrk_DNA_dino_d1_g,
    (void *)&lbl_803ECD2C,
    (void *)&kTrk_DNA_dino_d1_h,
    (void *)&lbl_803ECD40,
    (void *)&kTrk_DNA_dino_d1_i,
    (void *)&lbl_803ECD54,
    (void *)&kTrk_DNA_dino_d1_j,
    (void *)&lbl_803ECD68,
    (void *)&kTrk_DNA_dino_d1_k,
    (void *)&lbl_803ECD7C,
    (void *)&kTrk_DNA_dino_d1_l,
    (void *)&lbl_803ECD90,
    (void *)&kTrk_DNA_dino_d1_m,
    (void *)&lbl_803ECDA4,
    (void *)&kTrk_DNA_dino_d2_a,
    (void *)&lbl_803ECDB8,
    (void *)&kTrk_DNA_dino_d2_b,
    (void *)&lbl_803ECDCC,
    (void *)&kTrk_DNA_dino_d2_c,
    (void *)&lbl_803ECDE0,
    (void *)&kTrk_DNA_dino_d2_d,
    (void *)&lbl_803ECDF4,
    (void *)&kTrk_DNA_dino_d2_e,
    (void *)&lbl_803ECE08,
    (void *)&kTrk_DNA_dino_d2_f,
    (void *)&lbl_803ECE1C,
    (void *)&kTrk_DNA_dino_d2_g,
    (void *)&lbl_803ECE30,
    (void *)&kTrk_DNA_dino_d2_h,
    (void *)&lbl_803ECE44,
    (void *)&kTrk_DNA_dino_d2_i,
    (void *)&lbl_803ECE58,
    (void *)&kTrk_DNA_dino_d2_j,
    (void *)&lbl_803ECE6C,
    (void *)&kTrk_DNA_dino_d2_k,
    (void *)&lbl_803ECE80,
    (void *)&kTrk_DNA_dino_d2_l,
    (void *)&lbl_803ECE94,
    (void *)&kTrk_DNA_dino_d2_m,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_f_a_rx[6] = { { 0, 0, -70.0f }, { 60, 0, -65.0f }, { 120, 0, -55.0f }, { 360, 0, -72.0f }, { 420, 0, -70.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_a_ry[6] = { { 0, 0, 12.0f }, { 60, 0, 12.0f }, { 120, 0, 20.0f }, { 360, 0, 14.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_a_rz[6] = { { 0, 0, 12.0f }, { 60, 0, 20.0f }, { 120, 0, 15.0f }, { 360, 0, 15.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_a_rx,
    (void *)&kTrk_DNA_dino_f_a_ry,
    (void *)&kTrk_DNA_dino_f_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_b_ry[5] = { { 0, 0, 20.0f }, { 60, 0, 30.0f }, { 360, 0, 25.0f }, { 420, 0, 20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_c_rx[10] = { { 0, 0, 25.0f }, { 60, 0, -10.0f }, { 120, 0, -20.0f }, { 180, 0, -40.0f }, { 210, 0, -45.0f }, { 240, 0, -40.0f }, { 300, 0, -18.0f }, { 360, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_c_ry[9] = { { 0, 0, 40.0f }, { 60, 0, 50.0f }, { 120, 0, 50.0f }, { 180, 0, 60.0f }, { 240, 0, 60.0f }, { 300, 0, 38.0f }, { 360, 0, 45.0f }, { 420, 0, 40.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_c_rx,
    (void *)&kTrk_DNA_dino_f_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_d_ry[6] = { { 0, 0, 15.0f }, { 180, 0, 30.0f }, { 210, 0, 30.0f }, { 360, 0, 20.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_e_rx[9] = { { 0, 0, 15.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { 180, 0, -20.0f }, { 210, 0, -20.0f }, { 300, 0, -8.27f }, { 360, 0, -10.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_e_ry[9] = { { 0, 0, 30.0f }, { 60, 0, 30.0f }, { 120, 0, 25.0f }, { 180, 0, 45.0f }, { 210, 0, 45.0f }, { 300, 0, 30.0f }, { 360, 0, 33.0f }, { 420, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_e_rx,
    (void *)&kTrk_DNA_dino_f_e_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_f_ry[7] = { { 0, 0, 25.0f }, { 120, 0, 20.0f }, { 180, 0, -15.0f }, { 210, 0, -20.0f }, { 300, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_f_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_g_rx[12] = { { 0, 0, -40.0f }, { 60, 0, -18.7f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 285, 0, -24.15f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_g_ry[12] = { { 0, 0, 60.0f }, { 60, 0, -7.66f }, { 120, 0, -3.33f }, { 180, 0, -20.0f }, { 210, 0, -30.0f }, { 225, 0, -28.79f }, { 240, 0, -12.44f }, { 285, 0, 4.76f }, { 300, 0, 10.0f }, { 360, 0, 30.0f }, { 420, 0, 60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_f_g_rz[12] = { { 0, 0, 0.0f }, { 60, 0, 69.12f }, { 120, 0, 52.29f }, { 180, 0, 65.0f }, { 210, 0, 75.0f }, { 225, 0, 76.26f }, { 240, 0, 80.0f }, { 285, 0, 58.48f }, { 300, 0, 50.0f }, { 360, 0, 15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_g_rx,
    (void *)&kTrk_DNA_dino_f_g_ry,
    (void *)&kTrk_DNA_dino_f_g_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_f_h_rx[17] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 3.26f }, { 75, 0, 18.0f }, { 90, 0, 21.35f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_f_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_h_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803ED490[] = "DNA_dino_f_a_joint";
extern "C" const char lbl_803ED4A4[] = "DNA_dino_f_b_joint";
extern "C" const char lbl_803ED4B8[] = "DNA_dino_f_c_joint";
extern "C" const char lbl_803ED4CC[] = "DNA_dino_f_d_joint";
extern "C" const char lbl_803ED4E0[] = "DNA_dino_f_e_joint";
extern "C" const char lbl_803ED4F4[] = "DNA_dino_f_f_joint";
extern "C" const char lbl_803ED508[] = "DNA_dino_f_g_joint";
extern "C" const char lbl_803ED51C[] = "DNA_dino_f_h_joint";
extern "C" const void *const kAnim_DNA_dino_f_Tracks[18] = {
    (void *)&lbl_803ED490,
    (void *)&kTrk_DNA_dino_f_a,
    (void *)&lbl_803ED4A4,
    (void *)&kTrk_DNA_dino_f_b,
    (void *)&lbl_803ED4B8,
    (void *)&kTrk_DNA_dino_f_c,
    (void *)&lbl_803ED4CC,
    (void *)&kTrk_DNA_dino_f_d,
    (void *)&lbl_803ED4E0,
    (void *)&kTrk_DNA_dino_f_e,
    (void *)&lbl_803ED4F4,
    (void *)&kTrk_DNA_dino_f_f,
    (void *)&lbl_803ED508,
    (void *)&kTrk_DNA_dino_f_g,
    (void *)&lbl_803ED51C,
    (void *)&kTrk_DNA_dino_f_h,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_fr_a_ry[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, -8.0f }, { 360, 0, -2.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_fr_a_rz[6] = { { 0, 0, -9.0f }, { 60, 0, -15.0f }, { 120, 0, -12.0f }, { 360, 0, -12.0f }, { 420, 0, -9.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_a_rx,
    (void *)&kTrk_DNA_dino_fr_a_ry,
    (void *)&kTrk_DNA_dino_fr_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_b_ry[5] = { { 0, 0, -20.0f }, { 60, 0, -30.0f }, { 360, 0, -25.0f }, { 420, 0, -20.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_fr_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_c_ry[9] = { { 0, 0, -40.0f }, { 60, 0, -50.0f }, { 120, 0, -50.0f }, { 180, 0, -60.0f }, { 240, 0, -60.0f }, { 300, 0, -38.0f }, { 360, 0, -45.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_c_rx,
    (void *)&kTrk_DNA_dino_fr_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_d_ry[6] = { { 0, 0, -15.0f }, { 180, 0, -30.0f }, { 210, 0, -30.0f }, { 360, 0, -20.0f }, { 420, 0, -15.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_fr_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_e_ry[9] = { { 0, 0, -30.0f }, { 60, 0, -30.0f }, { 120, 0, -25.0f }, { 180, 0, -45.0f }, { 210, 0, -45.0f }, { 300, 0, -30.0f }, { 360, 0, -33.0f }, { 420, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_f_e_rx,
    (void *)&kTrk_DNA_dino_fr_e_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_f_ry[7] = { { 0, 0, -25.0f }, { 120, 0, -20.0f }, { 180, 0, 15.0f }, { 210, 0, 20.0f }, { 300, 0, -20.0f }, { 420, 0, -25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_fr_f_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_g_rx[11] = { { 0, 0, -40.0f }, { 60, 0, -22.71f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_fr_g_ry[10] = { { 0, 0, -60.0f }, { 60, 0, 6.51f }, { 120, 0, -15.0f }, { 180, 0, 20.0f }, { 210, 0, 30.0f }, { 240, 0, 12.44f }, { 300, 0, -10.0f }, { 360, 0, -30.0f }, { 420, 0, -60.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_fr_g_rz[10] = { { 0, 0, 0.0f }, { 60, 0, -61.1f }, { 120, 0, -50.0f }, { 180, 0, -65.0f }, { 210, 0, -75.0f }, { 240, 0, -80.0f }, { 300, 0, -65.47f }, { 360, 0, -15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_fr_g_rx,
    (void *)&kTrk_DNA_dino_fr_g_ry,
    (void *)&kTrk_DNA_dino_fr_g_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_fr_h_rx[16] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 13.0f }, { 75, 0, 18.0f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_fr_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_fr_h_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803ED990[] = "DNA_dino_fr_a_joint";
extern "C" const char lbl_803ED9A4[] = "DNA_dino_fr_b_joint";
extern "C" const char lbl_803ED9B8[] = "DNA_dino_fr_c_joint";
extern "C" const char lbl_803ED9CC[] = "DNA_dino_fr_d_joint";
extern "C" const char lbl_803ED9E0[] = "DNA_dino_fr_e_joint";
extern "C" const char lbl_803ED9F4[] = "DNA_dino_fr_f_joint";
extern "C" const char lbl_803EDA08[] = "DNA_dino_fr_g_joint";
extern "C" const char lbl_803EDA1C[] = "DNA_dino_fr_h_joint";
extern "C" const void *const kAnim_DNA_dino_fr_Tracks[18] = {
    (void *)&lbl_803ED990,
    (void *)&kTrk_DNA_dino_fr_a,
    (void *)&lbl_803ED9A4,
    (void *)&kTrk_DNA_dino_fr_b,
    (void *)&lbl_803ED9B8,
    (void *)&kTrk_DNA_dino_fr_c,
    (void *)&lbl_803ED9CC,
    (void *)&kTrk_DNA_dino_fr_d,
    (void *)&lbl_803ED9E0,
    (void *)&kTrk_DNA_dino_fr_e,
    (void *)&lbl_803ED9F4,
    (void *)&kTrk_DNA_dino_fr_f,
    (void *)&lbl_803EDA08,
    (void *)&kTrk_DNA_dino_fr_g,
    (void *)&lbl_803EDA1C,
    (void *)&kTrk_DNA_dino_fr_h,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_y_ry[3] = { { 0, 0, 0.0f }, { 60, 0, 1080.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_y[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_y_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EDAB4[] = "DNA_y_joint";
extern "C" const char lbl_803EDAC0[] = "DNA_y1_joint";
extern "C" const char lbl_803EDAD0[] = "DNA_y2_joint";
extern "C" const char lbl_803EDAE0[] = "DNA_y3_joint";
extern "C" const void *const kAnim_DNA_Rlamp_a_Tracks[10] = {
    (void *)&lbl_803EDAB4,
    (void *)&kTrk_DNA_y,
    (void *)&lbl_803EDAC0,
    (void *)&kTrk_DNA_y,
    (void *)&lbl_803EDAD0,
    (void *)&kTrk_DNA_y,
    (void *)&lbl_803EDAE0,
    (void *)&kTrk_DNA_y,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_slight_a_a_ry[4] = { { 0, 0, 15.0f }, { 180, 0, 105.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_a_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_b_ry[4] = { { 0, 0, 75.0f }, { 180, 0, -15.0f }, { 360, 0, 75.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_c_ry[4] = { { 0, 0, -165.0f }, { 180, 0, -75.0f }, { 360, 0, -165.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_d_ry[4] = { { 0, 0, -105.0f }, { 180, 0, -200.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_e_ry[4] = { { 0, 0, 15.0f }, { 180, 0, -75.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_e_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_f_ry[4] = { { 0, 0, -105.0f }, { 180, 0, -15.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_f_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_g_ry[4] = { { 0, 0, -155.0f }, { 180, 0, -260.0f }, { 360, 0, -155.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_g_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_slight_a_h_ry[4] = { { 0, 0, 70.0f }, { 180, 0, 165.0f }, { 360, 0, 70.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_slight_a_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_slight_a_h_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EDD38[] = "DNA_slight_a_a_joint";
extern "C" const char lbl_803EDD50[] = "DNA_slight_a_b_joint";
extern "C" const char lbl_803EDD68[] = "DNA_slight_a_c_joint";
extern "C" const char lbl_803EDD80[] = "DNA_slight_a_d_joint";
extern "C" const char lbl_803EDD98[] = "DNA_slight_a_e_joint";
extern "C" const char lbl_803EDDB0[] = "DNA_slight_a_f_joint";
extern "C" const char lbl_803EDDC8[] = "DNA_slight_a_g_joint";
extern "C" const char lbl_803EDDE0[] = "DNA_slight_a_h_joint";
extern "C" const void *const kAnim_DNA_spotlight_a_Tracks[18] = {
    (void *)&lbl_803EDD38,
    (void *)&kTrk_DNA_slight_a_a,
    (void *)&lbl_803EDD50,
    (void *)&kTrk_DNA_slight_a_b,
    (void *)&lbl_803EDD68,
    (void *)&kTrk_DNA_slight_a_c,
    (void *)&lbl_803EDD80,
    (void *)&kTrk_DNA_slight_a_d,
    (void *)&lbl_803EDD98,
    (void *)&kTrk_DNA_slight_a_e,
    (void *)&lbl_803EDDB0,
    (void *)&kTrk_DNA_slight_a_f,
    (void *)&lbl_803EDDC8,
    (void *)&kTrk_DNA_slight_a_g,
    (void *)&lbl_803EDDE0,
    (void *)&kTrk_DNA_slight_a_h,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_e_a_tx[8] = { { 0, 0, 3729.86f }, { 60, 0, 3796.36f }, { 70, 0, 3791.36f }, { 78, 0, 3793.36f }, { 280, 0, 3793.36f }, { 310, 0, 3796.36f }, { 340, 0, 3729.86f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_e_a_tz[8] = { { 0, 0, -2699.58f }, { 60, 0, -2777.63f }, { 70, 0, -2772.63f }, { 78, 0, -2774.62f }, { 280, 0, -2774.63f }, { 310, 0, -2777.63f }, { 340, 0, -2699.58f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_a[9] = {
    (void *)&kTrk_DNA_dino_e_a_tx,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_a_tz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_b_rx[15] = { { 0, 0, 12.0f }, { 30, 0, 12.0f }, { 60, 0, 14.0f }, { 90, 0, 0.0f }, { 110, 0, 0.0f }, { 130, 0, 12.0f }, { 175, 0, 13.0f }, { 220, 0, 12.0f }, { 240, 0, 9.0f }, { 250, 0, 9.0f }, { 270, 0, 11.5f }, { 280, 0, 12.0f }, { 310, 0, 13.5f }, { 340, 0, 12.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_b_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_c_rx[13] = { { 0, 0, 9.0f }, { 30, 0, 9.0f }, { 60, 0, 12.0f }, { 90, 0, 3.0f }, { 110, 0, 3.0f }, { 130, 0, 6.0f }, { 160, 0, 9.0f }, { 220, 0, 6.0f }, { 250, 0, 12.0f }, { 280, 0, 6.0f }, { 310, 0, 12.0f }, { 340, 0, 9.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_e_c_ry[7] = { { 0, 0, 6.0f }, { 130, 0, 6.0f }, { 160, 0, 6.0f }, { 210, 0, 0.0f }, { 240, 0, 0.0f }, { 280, 0, 6.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_c_rx,
    (void *)&kTrk_DNA_dino_e_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_d_rx[14] = { { 0, 0, -23.0f }, { 30, 0, -23.0f }, { 60, 0, -19.0f }, { 90, 0, -26.0f }, { 110, 0, -26.0f }, { 130, 0, -23.0f }, { 160, 0, -30.0f }, { 190, 0, -28.0f }, { 220, 0, -24.0f }, { 250, 0, -20.0f }, { 280, 0, -23.0f }, { 310, 0, -12.0f }, { 340, 0, -23.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_e_d_ry[10] = { { 0, 0, 6.0f }, { 60, 0, 6.0f }, { 110, 0, 18.0f }, { 130, 0, 25.0f }, { 160, 0, 25.0f }, { 210, 0, -6.0f }, { 240, 0, -6.0f }, { 280, 0, 25.0f }, { 310, 0, 6.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_d_rx,
    (void *)&kTrk_DNA_dino_e_d_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_e_rx[13] = { { 0, 0, -30.0f }, { 30, 0, -30.0f }, { 60, 0, -28.5f }, { 90, 0, -40.5f }, { 110, 0, -40.5f }, { 130, 0, -44.5f }, { 150, 0, -44.5f }, { 190, 0, -40.5f }, { 220, 0, -43.0f }, { 250, 0, -38.5f }, { 280, 0, -44.5f }, { 310, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_e_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_f_rx[13] = { { 0, 0, 3.0f }, { 30, 0, 3.0f }, { 60, 0, 0.0f }, { 90, 0, 24.0f }, { 110, 0, 24.0f }, { 130, 0, 32.0f }, { 150, 0, 32.0f }, { 190, 0, 24.0f }, { 220, 0, 29.0f }, { 250, 0, 20.0f }, { 280, 0, 32.0f }, { 310, 0, 3.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_f_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_g_rx[10] = { { 0, 0, -19.0f }, { 40, 0, -19.0f }, { 70, 0, -3.0f }, { 100, 0, -24.0f }, { 130, 0, -19.0f }, { 175, 0, -16.0f }, { 220, 0, -19.0f }, { 250, 0, -8.0f }, { 280, 0, -19.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_g[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_g_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_h_rx[10] = { { 0, 0, -50.0f }, { 40, 0, -50.0f }, { 70, 0, -40.0f }, { 100, 0, -50.0f }, { 130, 0, -50.0f }, { 175, 0, -45.0f }, { 220, 0, -50.0f }, { 250, 0, -53.0f }, { 280, 0, -50.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_h[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_h_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_e_i_rx[8] = { { 0, 0, 0.0f }, { 20, 0, 20.0f }, { 40, 0, 20.0f }, { 60, 0, 0.0f }, { 310, 0, 0.0f }, { 325, 0, -10.0f }, { 340, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_e_i[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_e_i_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EE38C[] = "DNA_dino_e_a_joint";
extern "C" const char lbl_803EE3A0[] = "DNA_dino_e_b_joint";
extern "C" const char lbl_803EE3B4[] = "DNA_dino_e_c_joint";
extern "C" const char lbl_803EE3C8[] = "DNA_dino_e_d_joint";
extern "C" const char lbl_803EE3DC[] = "DNA_dino_e_e_joint";
extern "C" const char lbl_803EE3F0[] = "DNA_dino_e_f_joint";
extern "C" const char lbl_803EE404[] = "DNA_dino_e_g_joint";
extern "C" const char lbl_803EE418[] = "DNA_dino_e_h_joint";
extern "C" const char lbl_803EE42C[] = "DNA_dino_e_i_joint";
extern "C" const void *const kAnim_DNA_dino_e_Tracks[20] = {
    (void *)&lbl_803EE38C,
    (void *)&kTrk_DNA_dino_e_a,
    (void *)&lbl_803EE3A0,
    (void *)&kTrk_DNA_dino_e_b,
    (void *)&lbl_803EE3B4,
    (void *)&kTrk_DNA_dino_e_c,
    (void *)&lbl_803EE3C8,
    (void *)&kTrk_DNA_dino_e_d,
    (void *)&lbl_803EE3DC,
    (void *)&kTrk_DNA_dino_e_e,
    (void *)&lbl_803EE3F0,
    (void *)&kTrk_DNA_dino_e_f,
    (void *)&lbl_803EE404,
    (void *)&kTrk_DNA_dino_e_g,
    (void *)&lbl_803EE418,
    (void *)&kTrk_DNA_dino_e_h,
    (void *)&lbl_803EE42C,
    (void *)&kTrk_DNA_dino_e_i,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_dino_er_a_ty[8] = { { 0, 0, 362.0f }, { 30, 0, 231.0f }, { 45, 0, 241.0f }, { 60, 0, 231.0f }, { 220, 0, 231.0f }, { 240, 0, 226.0f }, { 270, 0, 362.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_er_a[9] = {
    (void *)0x0,
    (void *)&kTrk_DNA_dino_er_a_ty,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_er_b_ry[7] = { { 0, 0, 45.0f }, { 60, 0, 45.0f }, { 100, 0, 48.0f }, { 140, 0, 45.0f }, { 180, 0, 42.0f }, { 220, 0, 45.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_er_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_er_b_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_er_c_rx[11] = { { 0, 0, 30.0f }, { 45, 0, 45.0f }, { 60, 0, 40.0f }, { 100, 0, 38.0f }, { 140, 0, 40.0f }, { 180, 0, 38.0f }, { 220, 0, 40.0f }, { 240, 0, 40.0f }, { 255, 0, 50.0f }, { 270, 0, 30.0f }, { -1, 0, 0.0f } };
extern "C" const TrackKey kTrk_DNA_dino_er_c_ry[7] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 100, 0, 6.0f }, { 140, 0, 0.0f }, { 180, 0, -6.0f }, { 220, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_er_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_er_c_rx,
    (void *)&kTrk_DNA_dino_er_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_er_d_rx[9] = { { 0, 0, -65.0f }, { 45, 0, -60.0f }, { 60, 0, -65.0f }, { 220, 0, -65.0f }, { 230, 0, -70.0f }, { 240, 0, -65.0f }, { 255, 0, -55.0f }, { 270, 0, -65.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_er_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_er_d_rx,
    (void *)&kTrk_DNA_dino_er_c_ry,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_er_e_rx[10] = { { 0, 0, -30.0f }, { 30, 0, -40.0f }, { 45, 0, -37.5f }, { 60, 0, -40.0f }, { 100, 0, -37.5f }, { 140, 0, -40.0f }, { 180, 0, -37.5f }, { 220, 0, -40.0f }, { 240, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_er_e[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_er_e_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_dino_er_f_rx[10] = { { 0, 0, 0.0f }, { 30, 0, 30.0f }, { 45, 0, 15.0f }, { 60, 0, 20.0f }, { 100, 0, 15.0f }, { 140, 0, 20.0f }, { 180, 0, 15.0f }, { 220, 0, 20.0f }, { 240, 0, 0.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_dino_er_f[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_dino_er_f_rx,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EE758[] = "DNA_dino_er_a_joint";
extern "C" const char lbl_803EE76C[] = "DNA_dino_er_b_joint";
extern "C" const char lbl_803EE780[] = "DNA_dino_er_c_joint";
extern "C" const char lbl_803EE794[] = "DNA_dino_er_d_joint";
extern "C" const char lbl_803EE7A8[] = "DNA_dino_er_e_joint";
extern "C" const char lbl_803EE7BC[] = "DNA_dino_er_f_joint";
extern "C" const void *const kAnim_DNA_dino_er_Tracks[14] = {
    (void *)&lbl_803EE758,
    (void *)&kTrk_DNA_dino_er_a,
    (void *)&lbl_803EE76C,
    (void *)&kTrk_DNA_dino_er_b,
    (void *)&lbl_803EE780,
    (void *)&kTrk_DNA_dino_er_c,
    (void *)&lbl_803EE794,
    (void *)&kTrk_DNA_dino_er_d,
    (void *)&lbl_803EE7A8,
    (void *)&kTrk_DNA_dino_er_e,
    (void *)&lbl_803EE7BC,
    (void *)&kTrk_DNA_dino_er_f,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const TrackKey kTrk_DNA_sgate_la_a_rz[4] = { { 0, 0, 10.0f }, { 60, 0, 25.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_sgate_la_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_sgate_la_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_sgate_la_b_rz[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_sgate_la_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_sgate_la_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_sgate_la_c_sx[4] = { { 0, 0, 1.5f }, { 25, 0, 1.0f }, { 40, 0, 1.5f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_sgate_la_c[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_sgate_la_c_sx,
    (void *)&kTrk_DNA_sgate_la_c_sx,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_sgate_la_d_rz[4] = { { 0, 0, -25.0f }, { 60, 0, -20.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_sgate_la_d[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_sgate_la_d_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_sgate_ra_a_rz[4] = { { 0, 0, -10.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_sgate_ra_a[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_sgate_ra_a_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const TrackKey kTrk_DNA_sgate_ra_b_rz[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
extern "C" const void *const kTrk_DNA_sgate_ra_b[9] = {
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&kTrk_DNA_sgate_ra_b_rz,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EE9A0[] = "DNA_sgate_la_a_joint";
extern "C" const char lbl_803EE9B8[] = "DNA_sgate_la_b_joint";
extern "C" const char lbl_803EE9D0[] = "DNA_sgate_la_c_joint";
extern "C" const char lbl_803EE9E8[] = "DNA_sgate_la_d_joint";
extern "C" const char lbl_803EEA00[] = "DNA_sgate_ra_a_joint";
extern "C" const char lbl_803EEA18[] = "DNA_sgate_ra_b_joint";
extern "C" const char lbl_803EEA30[] = "DNA_sgate_ra_c_joint";
extern "C" const char lbl_803EEA48[] = "DNA_sgate_ra_d_joint";
extern "C" const void *const kAnim_DNA_startgate_a_Tracks[18] = {
    (void *)&lbl_803EE9A0,
    (void *)&kTrk_DNA_sgate_la_a,
    (void *)&lbl_803EE9B8,
    (void *)&kTrk_DNA_sgate_la_b,
    (void *)&lbl_803EE9D0,
    (void *)&kTrk_DNA_sgate_la_c,
    (void *)&lbl_803EE9E8,
    (void *)&kTrk_DNA_sgate_la_d,
    (void *)&lbl_803EEA00,
    (void *)&kTrk_DNA_sgate_ra_a,
    (void *)&lbl_803EEA18,
    (void *)&kTrk_DNA_sgate_ra_b,
    (void *)&lbl_803EEA30,
    (void *)&kTrk_DNA_sgate_la_c,
    (void *)&lbl_803EEA48,
    (void *)&kTrk_DNA_sgate_la_d,
    (void *)0x0,
    (void *)&kTrk_None
};
extern "C" const char lbl_803EEAA8[] = "DNA_airship_as.dat";
extern "C" const char lbl_803EEABC[] = "DNA_dino_al.dat";
extern "C" const char lbl_803EEACC[] = "DNA_dino_alr.dat";
extern "C" const char lbl_803EEAE0[] = "DNA_dino_as.dat";
extern "C" const char lbl_803EEAF0[] = "DNA_dino_asr.dat";
extern "C" const char lbl_803EEB04[] = "DNA_dino_c.dat";
extern "C" const char lbl_803EEB14[] = "DNA_dino_d.dat";
extern "C" const char lbl_803EEB24[] = "DNA_dino_f.dat";
extern "C" const char lbl_803EEB34[] = "DNA_dino_fr.dat";
extern "C" const char lbl_803EEB44[] = "DNA_Rlamp_a.dat";
extern "C" const char lbl_803EEB54[] = "DNA_spotlight_a.dat";
extern "C" const void *const kMapAnimGroups_DNA[48] = {
    (void *)&lbl_803EEAA8,
    (void *)&kAnim_DNA_airship_as_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEABC,
    (void *)&kAnim_DNA_dino_al_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEACC,
    (void *)&kAnim_DNA_dino_alr_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEAE0,
    (void *)&kAnim_DNA_dino_as_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEAF0,
    (void *)&kAnim_DNA_dino_asr_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEB04,
    (void *)&kAnim_DNA_dino_c_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEB14,
    (void *)&kAnim_DNA_dino_d_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEB24,
    (void *)&kAnim_DNA_dino_f_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEB34,
    (void *)&kAnim_DNA_dino_fr_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEB44,
    (void *)&kAnim_DNA_Rlamp_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEB54,
    (void *)&kAnim_DNA_spotlight_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_803EEC28[] = "DNA_dino_e.dat";
extern "C" const void *const lbl_803EEC38[16] = {
    (void *)TEXT_WORD('D', 'N', 'A', '_'),
    (void *)TEXT_WORD('d', 'i', 'n', 'o'),
    (void *)TEXT_WORD('_', 'e', 'r', '.'),
    (void *)TEXT_WORD('d', 'a', 't', 0),
    (void *)&lbl_803EEC28,
    (void *)&kAnim_DNA_dino_e_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_803EEC38,
    (void *)&kAnim_DNA_dino_er_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
extern "C" const void *const lbl_803EEC78[13] = {
    (void *)TEXT_WORD('D', 'N', 'A', '_'),
    (void *)TEXT_WORD('s', 't', 'a', 'r'),
    (void *)TEXT_WORD('t', 'g', 'a', 't'),
    (void *)TEXT_WORD('e', '_', 'a', '.'),
    (void *)TEXT_WORD('d', 'a', 't', 0),
    (void *)&lbl_803EEC78,
    (void *)&kAnim_DNA_startgate_a_Tracks,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};

// -inline deferred: functions are emitted in reverse source order.
clMapAnimBase::~clMapAnimBase() {}

clMapAnim::~clMapAnim() {
    for (MatrixChild **it = children.start; it != children.End(); ++it)
        delete *it;

}

static inline float StepTrack(const TrackKey *keys, TrackState *state) {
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
    if (index == 0) previous = keys;
    else previous = &keys[index - 1];
    const TrackKey *next = &keys[index];
    int frame = state->frame++;
    start = previous->frame;
    int elapsed = frame - start;
    if (elapsed == 0) return previous->value;
    return (float)elapsed / (float)(next->frame - start) *
        (next->value - previous->value) + previous->value;
}

static inline void SetTranslation(HSD_JObj *j, float v, int component, int line) {
    if (!j) __assert(lbl_806DBDE4, line, lbl_806DBDEC);
    Transform(j)->translation[component] = v;
    if (!(j->flags & 0x02000000)) DirtyMatrix(j);
}
static inline void SetRotation(HSD_JObj *j, float v, int component, int line) {
    if (!j) __assert(lbl_806DBDE4, line, lbl_806DBDEC);
    if (j->flags & 0x20000) __assert(lbl_806DBDE4, line + 1, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    Transform(j)->rotation[component] = v;
    if (!(j->flags & 0x02000000)) DirtyMatrix(j);
}
static inline void SetScale(HSD_JObj *j, float v, int component, int line) {
    if (!j) __assert(lbl_806DBDE4, line, lbl_806DBDEC);
    Transform(j)->scale[component] = v;
    if (!(j->flags & 0x02000000)) DirtyMatrix(j);
}

void clMapAnim::Update() {
    if (this->tracks->channels[0]) {
        float v = StepTrack(this->tracks->channels[0], &this->state[0]);
        SetTranslation(this->joint, v, 0, 0x3B8);
    }
    if (this->tracks->channels[1]) {
        float v = StepTrack(this->tracks->channels[1], &this->state[1]);
        SetTranslation(this->joint, v, 1, 0x3C6);
    }
    if (this->tracks->channels[2]) {
        float v = StepTrack(this->tracks->channels[2], &this->state[2]);
        SetTranslation(this->joint, v, 2, 0x3D4);
    }
    if (this->tracks->channels[3]) {
        float v = StepTrack(this->tracks->channels[3], &this->state[3]);
        v = lbl_806DBE00 * v;
        SetRotation(this->joint, v, 0, 0x2A4);
    }
    if (this->tracks->channels[4]) {
        float v = StepTrack(this->tracks->channels[4], &this->state[4]);
        v = lbl_806DBE00 * v;
        SetRotation(this->joint, v, 1, 0x2B8);
    }
    if (this->tracks->channels[5]) {
        float v = StepTrack(this->tracks->channels[5], &this->state[5]);
        v = lbl_806DBE00 * v;
        SetRotation(this->joint, v, 2, 0x2CC);
    }
    if (this->tracks->channels[6]) {
        float v = StepTrack(this->tracks->channels[6], &this->state[6]);
        SetScale(this->joint, v, 0, 0x325);
    }
    if (this->tracks->channels[7]) {
        float v = StepTrack(this->tracks->channels[7], &this->state[7]);
        SetScale(this->joint, v, 1, 0x333);
    }
    if (this->tracks->channels[8]) {
        float v = StepTrack(this->tracks->channels[8], &this->state[8]);
        SetScale(this->joint, v, 2, 0x341);
    }
}

void clMapAnim::Draw() {
    if (this->children.count != 0) {
        HSD_JObjClearFlagsAll(this->joint, 0x10);
        for (MatrixChild **it = this->children.start; it != this->children.End(); ++it)
            HSD_JObjDispAll((*it)->joint, 0, 7, 0);
        HSD_JObjSetFlagsAll(this->joint, 0x10);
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
        while (localFrame >= length) localFrame -= length;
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

static inline const TrackKey *GetTrack(const TrackSet *tracks, int channel) {
    return tracks->channels[channel];
}

void clMapAnim::Seek(int frame) {
    SeekTrack(GetTrack(this->tracks, 0), &this->state[0], frame);
    SeekTrack(GetTrack(this->tracks, 1), &this->state[1], frame);
    SeekTrack(GetTrack(this->tracks, 2), &this->state[2], frame);
    SeekTrack(GetTrack(this->tracks, 3), &this->state[3], frame);
    SeekTrack(GetTrack(this->tracks, 4), &this->state[4], frame);
    SeekTrack(GetTrack(this->tracks, 5), &this->state[5], frame);
    SeekTrack(GetTrack(this->tracks, 6), &this->state[6], frame);
    SeekTrack(GetTrack(this->tracks, 7), &this->state[7], frame);
    SeekTrack(GetTrack(this->tracks, 8), &this->state[8], frame);
}

extern "C" {
static void AddTracks(TaskBucket *self, const TrackGroup *entry, int group, void *model);
static void AddAnimated(TaskBucket *self, const char **animated, int group, void *model);
void *clMapAnimManager_Ctor(TaskBucket *self) {
    __construct_array(self, (void *)TaskBucket_Init, (void *)TaskBucket_Dtor, 12, 32);
    return self;
}

void *TaskBucket_Dtor(TaskBucket *self, short destroy) {
    if (self) {
        if (self) {
            if (self) {
                if (self->start) MemoryManager_TimedFree(self->start);
            }
        }
        if (destroy > 0) MemoryManager_TimedFree(self);
    }
    return self;
}

void *clMapAnimManager_Dtor(TaskBucket *self, short destroy) {
    TaskBucket *bucket;
    int i;
    clMapAnimBase **it;
    if (self) {
        i = 0;
        bucket = self;
        do {
            for (it = bucket->start; it != bucket->End(); ++it) delete *it;
            bucket->count = 0;
            ++bucket;
            ++i;
        } while (i < 32);
        __destroy_arr(self, (void *)TaskBucket_Dtor, 12, 32);
        if (destroy > 0) MemoryManager_TimedFree(self);
    }
    return self;
}

int MapAnim_LoadCupGroup(TaskBucket *self, const char *name, int group, void *model) {
    const TrackGroup *groups;
    switch (g_cupId) {
    case 7: case 15: groups = (const TrackGroup *)kMapAnimGroups_YIA; break;
    case 8: case 16: groups = (const TrackGroup *)kMapAnimGroups_DNA; break;
    default: return 0;
    }
    if (!groups) return 0;
    return MapAnim_LoadGroup(self, name, group, model, groups);
}

int MapAnim_LoadGroup(TaskBucket *self, const char *name, int group, void *model,
                const TrackGroup *groups) {
    if (!name) return 0;
    if (!model) return 0;
    if (!groups) return 0;
    const TrackGroup *cursor = groups;
    int index = 0;
    for (; cursor->name; ++cursor, ++index) {
        if (strcmp(cursor->name, name) == 0) {
            DebugPrintf("[ clMapAnimManager ] - imamura/MapAnim.cpp %d\n", 0x164);
            DebugPrintf("  %d : %s\n", group, name);
            AddTracks(self, &groups[index], group, model);
            AddAnimated(self, groups[index].animated, group, model);
            MapAnim_AddInstances(self, groups[index].children, group, model);
            return 1;
        }
    }
    return 0;
}

static void AddTracks(TaskBucket *self, const TrackGroup *entry, int group, void *model) {
    const TrackBinding *cursor;
    const TrackBinding *first;
    first = entry->tracks;
    if (!first) return;
    cursor = first;
    for (; cursor->name; ++cursor) {
        HSD_JObj *joint = ResolveJointByName(model, cursor->name);
        if (!joint) {
            DebugPrintf("  [ Anim Data ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", cursor->name, 0x18E);
            continue;
        }
        clMapAnim *task = new clMapAnim(joint, cursor->tracks);
        Append(&self[group], task);
    }
}

void MapAnim_AddInstances(TaskBucket *self, const ChildBinding *binding, int group, void *model) {
    clMapAnim *owner;
    const char **name;
    const ChildBinding *cursor;
    TaskBucket *bucket;
    if (!binding) return;
    bucket = &self[group];
    cursor = binding;
    for (; cursor->name; ++cursor) {
        HSD_JObj *joint = ResolveJointByName(model, cursor->name);
        if (!joint) {
            DebugPrintf("  [ Instance Original ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", cursor->name, 0x1B1);
            continue;
        }
        clMapAnim *task = new clMapAnim(joint, (const TrackSet *)kTrk_None);
        Append(bucket, task);
        for (name = cursor->children; *name; ++name) {
            HSD_JObj *child = ResolveJointByName(model, *name);
            if (!child) {
                DebugPrintf("  [ Instance ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", *name, 0x1C7);
                continue;
            }
            owner = task;
            MatrixChild *entry = new MatrixChild(owner->joint, child);
            AppendChild(&owner->children, entry);
        }
    }
}

static void AddAnimated(TaskBucket *self, const char **animated, int group, void *model) {
    const char **cursor;
    if (!animated) return;
    cursor = animated;
    for (; *cursor; ++cursor) {
        HSD_JObj *joint = ResolveJointByName(model, *cursor);
        if (!joint) {
            DebugPrintf("  [ Anim HSD Data ] getJoint Error! - joint[ %s ] - imamura/MapAnim.cpp %d\n", *cursor, 0x1ED);
            continue;
        }
        clMapAnimHSD *task = new clMapAnimHSD(joint);
        TaskBucket *bucket = &self[group];
        Append(bucket, task);
    }
}
}

/* clMapAnimManager's group walkers (were TaskBuckets.cpp; generated first,
 * so defined last under -inline deferred). */
extern "C" {
void Update__16clMapAnimManagerFv(TaskBucket *self) {
    clMapAnimBase **it;
    TaskBucket *bucket = self;
    int i = 0;
    do {
        if (bucket->count != 0) {
            for (it = bucket->start; it != bucket->End(); ++it) (*it)->Update();
        }
        ++i;
        ++bucket;
    } while (i < 32);
}
int TaskBucket_UpdateGroup(TaskBucket *self, int group) {
    TaskBucket *bucket = &self[group];
    if (bucket->count == 0) return 0;
    for (clMapAnimBase **it = bucket->start; it != bucket->End(); ++it) (*it)->Update();
    return 1;
}
void TaskBucket_DrawGroup(TaskBucket *self, int group) {
    TaskBucket *bucket = &self[group];
    if (bucket->count != 0) {
        for (clMapAnimBase **it = bucket->start; it != bucket->End(); ++it) (*it)->Draw();
    }
}
void TaskBucket_SeekMapAnims(TaskBucket *self, int group, int value) {
    if (group < 0 || (unsigned int)group >= self[group].count) return;
    TaskBucket *bucket = &self[group];
    for (clMapAnimBase **it = bucket->start; it != bucket->End(); ++it) {
        clMapAnim *p = dynamic_cast<clMapAnim *>(*it);
        if (p) p->Seek(value);
    }
}
}
