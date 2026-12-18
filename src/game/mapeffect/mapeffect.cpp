/*
 * 0x801752C0..0x8017A52C: the course map effects. CreateMapEffect builds the
 * effect for the current cup; each course class fills a parts list with its
 * animated pieces (sounds, texture scrollers, reverb zones, traps) and spawns
 * static particle effects on marker joints. Every member function is defined
 * inline, so the constructors and the virtual methods are emitted as weak
 * copies after the factory, in the order the compiler first needs them; the
 * vtables, typeinfo and RTTI names fall out in the same order.
 * Built with `-sym on` like the original: the inline functions that come
 * from headers (YIState::Update in YIState.h, the course classes' weak
 * members) go to their header's .text after this file's, while the exception
 * table keeps generation order. PartsNode's constructor and Append are
 * defined here, so they stay in this file's .text.
 * Mangled names are bridged in tools/extab_user_renames.json.
 */

#pragma readonly_strings on


#include "game/types/HSD_JObj.h"
struct clNormal3D;

#include "game/types/MoveTexDesc.h"
#include "game/types/ZoneVolume.h"

struct DrawEffect;

extern "C" {
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_gameMode;
extern int g_cupId;
void DebugPrintf(const char *, ...);
HSD_JObj *ResolveJointByName(clNormal3D *, const char *);
void __assert(const char *, int, const char *);
void HSD_JObjSetupMatrixSub(HSD_JObj *);
DrawEffect *DrawEffect_SpawnWithMatrix(int id, float (*mtx)[4]);
void DrawEffect_SetFlagsByte(DrawEffect *, unsigned char);
void SceneFog_Create(void *desc);
void SceneFog_SetType(int mode);
void SceneFog_SetStart(float v);
void SceneFog_SetEnd(float v);
void SceneFog_SetColor(unsigned char r, unsigned char g, unsigned char b);
void SceneFog_Release(void);
void SceneFog_Disable(void);
void SceneFog_Apply(void);
unsigned char SoundMgr_PlaySE(int id);
unsigned char SoundMgr_IsActive(int id);
unsigned char SoundMgr_Stop(int id);
unsigned char SoundMgr_FadeOut(int id, int mode);
void SoundMgr_SetVolume(int id, int vol);
void SoundMgr_SetPan(int id, int pan);
void SoundMgr_SetVolumeScale(int id, float vol);
unsigned char IsRaceStarted(void);
void *GetCourseScene3D(void);
void CObj_GetEyePosition(void *cobj, struct Vec3 *pos);
void ClSound_SetReverb(unsigned char on);
void JObjTranslateDObjs(HSD_JObj *joint, float u, float v);
float LUT_Sin12Bit(float);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
extern const float g_randTable64[];
extern const float g_randTable48[];
}

extern const unsigned int mapeffect_rodata_80370870[0x102] = {
    0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000,
    0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000,
    0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000,
    0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000,
    0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_80370C78[0x8] = {
    0xC5478B33, 0xC5986F33, 0x44BB6333, 0xC5E3F666, 0xC487CCCD, 0xC65FCACD,
    0xC5B2199A, 0xC6313B9A,
};
extern const unsigned int lbl_80370C98[0x8] = {
    0xC4158000, 0xC5CDE59A, 0x4465F333, 0xC5BA3D9A, 0x440CA000, 0xC657E133,
    0xC4BD2333, 0xC64B6ACD,
};
extern const unsigned int lbl_80370CB8[0x8] = {
    0xC48F6666, 0xC5BF0333, 0xC5201800, 0xC5DC6333, 0xC5BB899A, 0xC50BC000,
    0xC58E7333, 0xC49F099A,
};
static const MoveTexDesc sMoveTexMR[4] = {
    {"MR_highway_mr_neon_a_joint", 0.0f, 0.009999999776482582f},
    {"MR_highway_Amr_neon_n_joint", 0.0f, 0.009999999776482582f},
    {"MR_highway_Amr_neon_r_joint", 0.0f, 0.009999999776482582f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexWC[7] = {
    {"WC_dcity_wc_neon_na_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_nb_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_nc_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_ra_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_rb_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_rc_joint", 0.0f, 0.014999999664723873f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexWCC[7] = {
    {"WC_dcity_wc_neon_na_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_nb_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_nc_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_ra_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_rb_joint", 0.0f, 0.014999999664723873f},
    {"WC_dcity_wc_neon_rc_joint", 0.0f, 0.014999999664723873f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexKP[3] = {
    {"KP_castle_KP_yougan_taki_joint", 0.0f, -0.0020000000949949026f},
    {"KP_castle_KP_yougan_yuka_joint", 0.0f, -0.0010000000474974513f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexRB[9] = {
    {"RB_road_rb_neon_a_joint", 0.0f, 0.009999999776482582f},
    {"RB_road_rb_neon_b_joint", 0.0f, 0.004999999888241291f},
    {"RB_road_rb_neon_c_joint", 0.0f, 0.009999999776482582f},
    {"RB_road_rb_neon_d_joint", 0.0f, 0.009999999776482582f},
    {"RB_road_rb_neon_e_joint", 0.0005000000237487257f, 0.0003000000142492354f},
    {"RB_road_rb_hikari_joint", 0.0006000000284984708f, -0.008999999612569809f},
    {"RB_road_rb_taki_joint", 0.0f, 0.009999999776482582f},
    {"RB_road_rb_mizu_joint", 0.0f, 0.009999999776482582f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexYI[1] = {
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexDN[4] = {
    {"DN_stadium_neon_na_joint", 0.0f, 0.009999999776482582f},
    {"DN_stadium_neon_normal_joint", 0.0f, 0.004999999888241291f},
    {"DN_stadium_neon_reverse_joint", 0.0f, 0.004999999888241291f},
    {0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbMR[2] = {
    {{{-440.66653f, 0.0f, 2061.8633f}, {193.86661f, 0.0f, 1849.5967f}, {604.6672f, 0.0f, 1855.3306f}, {655.8669f, 0.0f, 2904.399f}}, 4, 0.0f, 0.0f},
    {{{594.4011f, 0.0f, 1855.3313f}, {912.93286f, 0.0f, 1796.9341f}, {1499.2003f, 0.0f, 1919.8633f}, {644.53436f, 0.0f, 2899.0674f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbDKLong[4] = {
    {{{-4945.345f, 292.07117f, -2679.008f}, {-4644.5933f, 292.07117f, -3423.3953f}, {-2331.0068f, 292.07117f, -2488.6455f}, {-2631.7588f, 292.07117f, -1744.2585f}}, 4, 0.0f, 0.0f},
    {{{-5272.824f, 292.07117f, -1868.464f}, {-4934.612f, 292.07117f, -2705.5693f}, {-2785.778f, 292.07117f, -1837.3843f}, {-3123.9912f, 292.07117f, -1000.2788f}}, 4, 0.0f, 0.0f},
    {{{-795.0f, 0.0f, -644.0f}, {453.6f, 0.0f, -139.2f}, {243.6f, 0.0f, 379.8f}, {-1005.0f, 0.0f, -125.0f}}, 1, -5.0f, 0.0f},
    {{{453.6f, 0.0f, -139.2f}, {767.0f, 0.0f, -13.0f}, {557.0f, 0.0f, 506.0f}, {243.6f, 0.0f, 379.8f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbWC[4] = {
    {{{-1582.8002f, 0.0f, -5799.8623f}, {64.80003f, 0.0f, -5350.937f}, {-372.53305f, 0.0f, -4649.059f}, {-1588.9329f, 0.0f, -4664.393f}}, 4, 0.0f, 0.0f},
    {{{-1588.667f, 0.0f, -4676.3994f}, {-349.7335f, 0.0f, -4655.333f}, {-345.07028f, 0.0f, -4201.987f}, {-719.06696f, 0.0f, -3578.6555f}}, 4, 0.0f, 0.0f},
    {{{531.0598f, 0.0f, -3710.1084f}, {2090.923f, 0.0f, -2869.5876f}, {2078.6594f, 0.0f, -2188.6545f}, {258.5262f, 0.0f, -3213.8425f}}, 4, 0.0f, 0.0f},
    {{{1528.5275f, 0.0f, -2543.4536f}, {2006.1265f, 0.0f, -2320.6506f}, {1905.3264f, 0.0f, -1953.451f}, {1424.6598f, 0.0f, -2139.3162f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbWCLong[4] = {
    {{{122.52805f, 0.0f, -5266.7744f}, {-340.5391f, 0.0f, -4618.64f}, {-1375.7375f, 0.0f, -4656.7847f}, {-1364.0042f, 0.0f, -5631.461f}}, 4, 0.0f, 0.0f},
    {{{-329.2052f, 0.0f, -4639.439f}, {-390.40274f, 0.0f, -4159.3047f}, {-965.6064f, 0.0f, -3192.3801f}, {-1980.1388f, 0.0f, -4695.977f}}, 4, 0.0f, 0.0f},
    {{{485.59607f, 0.0f, -3673.588f}, {1802.1296f, 0.0f, -3506.922f}, {2187.0632f, 0.0f, -2321.055f}, {220.7962f, 0.0f, -3231.3215f}}, 4, 0.0f, 0.0f},
    {{{2658.5286f, 0.0f, -2692.7896f}, {3081.0588f, 0.0f, -2217.9905f}, {2736.2595f, 0.0f, -1902.9248f}, {2208.5264f, 0.0f, -2263.5918f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbPC[2] = {
    {{{-2430.3677f, 86.97583f, 233.1156f}, {-2429.2485f, 85.94009f, -153.1244f}, {-828.5376f, 73.99645f, -153.12175f}, {-828.537f, 74.00353f, 233.1183f}}, 4, 0.0f, 0.0f},
    {{{-3217.63f, 300.00308f, -6756.674f}, {-2729.6338f, 300.00067f, -5975.144f}, {-3330.5923f, 299.95767f, -5093.972f}, {-4497.9595f, 300.0454f, -5248.8867f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbPCLong[2] = {
    {{{-2429.2485f, 0.0f, -153.1244f}, {-668.5376f, 0.0f, -153.12175f}, {-668.537f, 0.0f, 233.1183f}, {-2430.3677f, 0.0f, 233.1156f}}, 4, 0.0f, 0.0f},
    {{{-3823.235f, 0.0f, -6935.0474f}, {-3407.638f, 0.0f, -6881.8047f}, {-3630.5923f, 0.0f, -5133.972f}, {-4047.9595f, 0.0f, -5188.8867f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbKP[6] = {
    {{{1038.0f, 0.0f, -1862.0f}, {1928.6f, 0.0f, -1862.0f}, {1928.6f, 0.0f, -1000.0f}, {1038.0f, 0.0f, -1000.0f}}, 0, 0.0f, 0.0f},
    {{{1302.0f, 0.0f, -1012.0f}, {1928.0f, 0.0f, -1012.0f}, {1928.0f, 0.0f, -138.0f}, {1302.0f, 0.0f, -138.0f}}, 0, 0.0f, 0.0f},
    {{{179.0f, 0.0f, -573.0f}, {1318.0f, 0.0f, -573.0f}, {1318.0f, 0.0f, -138.0f}, {179.0f, 0.0f, -138.0f}}, 0, 0.0f, 0.0f},
    {{{1258.0f, 0.0f, 263.0f}, {2244.0f, 0.0f, 263.0f}, {2244.0f, 0.0f, 2282.0f}, {1258.0f, 0.0f, 2282.0f}}, 0, 0.0f, 0.0f},
    {{{-1308.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, 74.0f}, {-1308.0f, 0.0f, 74.0f}}, 0, 0.0f, 0.0f},
    {{{-185.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -1472.0f}, {-185.0f, 0.0f, -1472.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbKPLong[4] = {
    {{{1652.0f, 0.0f, -4175.0f}, {2970.0f, 0.0f, -4607.0f}, {2970.0f, 0.0f, -3028.0f}, {2121.0f, 0.0f, -3449.0f}}, 4, 0.0f, 0.0f},
    {{{2074.0f, 0.0f, -1193.0f}, {2874.0f, 0.0f, -1804.0f}, {3098.0f, 0.0f, -1092.0f}, {2831.0f, 0.0f, -558.0f}}, 4, 0.0f, 0.0f},
    {{{-1308.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, 74.0f}, {-1308.0f, 0.0f, 74.0f}}, 0, 0.0f, 0.0f},
    {{{-185.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -1472.0f}, {-185.0f, 0.0f, -1472.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbRB[2] = {
    {{{4838.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -1217.0f}, {4838.0f, 0.0f, -1217.0f}}, 0, 0.0f, 0.0f},
    {{{4830.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 1731.0f}, {4830.0f, 0.0f, 1731.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbRBVariant2[3] = {
    {{{4838.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -1217.0f}, {4838.0f, 0.0f, -1217.0f}}, 0, 0.0f, 0.0f},
    {{{4830.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 1731.0f}, {4830.0f, 0.0f, 1731.0f}}, 0, 0.0f, 0.0f},
    {{{-4238.0f, 0.0f, 3921.0f}, {-2669.0f, 0.0f, 3921.0f}, {-2669.0f, 0.0f, 6539.0f}, {-4238.0f, 0.0f, 6539.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbYI[2] = {
    {{{-3088.0f, 0.0f, -12129.2f}, {-1044.2f, 0.0f, -12129.2f}, {-1044.2f, 0.0f, -6845.1f}, {-3088.0f, 0.0f, -6845.1f}}, 0, 0.0f, 0.0f},
    {{{-3700.0f, 0.0f, -22000.0f}, {-800.0f, 0.0f, -22000.0f}, {-800.0f, 0.0f, -16235.6f}, {-3700.0f, 0.0f, -16235.6f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbYILong[3] = {
    {{{-715.4f, 0.0f, -12470.8f}, {370.0f, 0.0f, -12470.8f}, {370.0f, 0.0f, -7100.0f}, {-715.4f, 0.0f, -7100.0f}}, 0, 0.0f, 0.0f},
    {{{-7000.0f, 0.0f, -13547.0f}, {-2041.4f, 0.0f, -13547.0f}, {-2041.4f, 0.0f, -8494.7f}, {-7000.0f, 0.0f, -8494.7f}}, 0, 0.0f, 0.0f},
    {{{-2257.0f, 0.0f, -5797.5f}, {-2502.3f, 0.0f, -6003.9f}, {-4663.1f, 0.0f, -2510.0f}, {-4886.0f, 0.0f, -2667.2f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbDN[1] = {
    {{{3500.0f, 0.0f, -7800.0f}, {4701.0f, 0.0f, -7800.0f}, {4701.0f, 0.0f, -5900.0f}, {3500.0f, 0.0f, -5900.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbDNLong[1] = {
    {{{3100.0f, 0.0f, -3600.0f}, {4300.0f, 0.0f, -3600.0f}, {4300.0f, 0.0f, -2000.0f}, {3100.0f, 0.0f, -2000.0f}}, 0, 0.0f, 0.0f},
};

static inline unsigned char JObjMtxIsDirty(HSD_JObj *jobj) {
    unsigned char result;

    if (!jobj) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    result = 0;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}

static inline void JObjSetupMatrix(HSD_JObj *jobj) {
    if (!jobj) {
        return;
    }
    if (JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

static inline void JObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj && !JObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void JObjSetRotationY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert("jobj.h", 0x2B8, "jobj");
    }
    if (jobj->flags & 0x20000) {
        __assert("jobj.h", 0x2B9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & 0x2000000)) {
        JObjSetMtxDirty(jobj);
    }
}

static inline void JObjSetScaleX(HSD_JObj *jobj, float x) {
    if (!jobj) {
        __assert("jobj.h", 0x325, "jobj");
    }
    jobj->scale.x = x;
    if (!(jobj->flags & 0x2000000)) {
        JObjSetMtxDirty(jobj);
    }
}

static inline void JObjSetScaleZ(HSD_JObj *jobj, float z) {
    if (!jobj) {
        __assert("jobj.h", 0x341, "jobj");
    }
    jobj->scale.z = z;
    if (!(jobj->flags & 0x2000000)) {
        JObjSetMtxDirty(jobj);
    }
}

static inline float (*JObjGetMtxPtr(HSD_JObj *jobj))[4] {
    if (!jobj) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    JObjSetupMatrix(jobj);
    return jobj->mtx;
}

#include "game/types/Vec3f.h"


#include "game/types/clMapEffectParts.h"

namespace {

struct clReverbCtrl : clMapEffectParts {
    ZoneVolume *vol;

    virtual ~clReverbCtrl();
    virtual void Update();
    virtual void Draw();

    clReverbCtrl(const ZoneSrc *desc, int n) {
        vol = 0;
        if (desc) {
            vol = new ZoneVolume(desc, n);
        }
    }
};

struct clMoveTex : clMapEffectParts {
    const MoveTexDesc *table;
    HSD_JObj **joints;
    int count;

    virtual ~clMoveTex();
    virtual void Update();

    clMoveTex(clNormal3D *root, const MoveTexDesc *t) {
        DebugPrintf(" CreateMapEffect : clMoveTex\n");
        table = t;
        joints = 0;
        count = 0;
        if (table && root) {
            for (;;) {
                if (!table[count].name) {
                    break;
                }
                count++;
            }
            if (count) {
                int i;

                joints = new HSD_JObj *[count];
                for (i = 0; i < count; i++) {
                    joints[i] = ResolveJointByName(root, table[i].name);
                }
            }
        }
    }
};

}

/* The effect classes the factory creates. */
#include "game/types/clRBShootingStar.h"
#include "game/types/clRBBubble.h"
#include "game/types/clRBSatellite.h"
#include "game/types/clLavaSplash.h"
#include "game/types/clKPSekizou.h"
#include "game/types/clKPCandle.h"
#include "game/types/clKPThunder.h"
#include "game/types/clKPChara.h"
#include "game/types/clKPTrap.h"
#include "game/types/clPCGrass.h"
#include "game/types/clPCFruit.h"
#include "game/types/clWCYukinko.h"
#include "game/types/clWCBlossom.h"
#include "game/types/clWCSnow.h"
#include "game/types/clPacnflower.h"
#include "game/types/clDKOstrich.h"
#include "game/types/clDKBirdB.h"
#include "game/types/clDKFallSound.h"
#include "game/types/clWater.h"
#include "game/types/clDKRain.h"
#include "game/types/clMRLightHouse.h"
#include "game/types/clSea.h"
#include "game/types/clRipple.h"
#include "game/types/clMRAirShip.h"
#include "game/types/clMRPukupuku.h"
#include "game/types/clDNFlash.h"
#include "game/types/clDNStartDino.h"
#include "game/types/clDNLensflare.h"
#include "game/types/clDNStartCamera.h"
#include "game/types/clDNBress.h"

#include "game/types/clKPBubble.h"
#include "game/types/clLensFlare.h"

#include "game/types/PartsNode.h"

#include "game/types/PartsList.h"

#include "game/types/PartsCtx.h"

#include "game/types/clMapEffect.h"

#include "game/types/clMapEffectDN.h"

#include "game/types/YIState.h"

#include "game/types/clMapEffectYI.h"

#include "game/types/clMapEffectRB.h"

#include "game/types/clMapEffectKP.h"

#include "game/types/clMapEffectPC.h"

#include "game/types/clMapEffectWC.h"

#include "game/types/clMapEffectDK.h"

#include "game/types/clMapEffectMR.h"

#include "game/types/clMapEffectWCC.h"

#include "game/types/clMapEffectKPC.h"

#include "game/types/clMapEffectPCC.h"

#include "game/types/clMapEffectDKC.h"

inline ZoneVolume *NewKPZone() {
    static const ZoneSrc sKPZones[3] = {
        {{{-1420.0f, 0.0f, -2800.0f}, {-1420.0f, 0.0f, -1164.0f}, {-157.0f, 0.0f, -1164.0f}, {-157.0f, 0.0f, -2800.0f}}, 0, 0.0f, 0.0f},
        {{{607.0f, 0.0f, -3150.0f}, {607.0f, 0.0f, -1981.0f}, {1094.0f, 0.0f, -1981.0f}, {1094.0f, 0.0f, -3150.0f}}, 0, 0.0f, 0.0f},
        {{{201.0f, 0.0f, 290.0f}, {201.0f, 0.0f, 555.0f}, {1235.0f, 0.0f, 555.0f}, {1235.0f, 0.0f, 290.0f}}, 0, 0.0f, 0.0f},
    };
    return new ZoneVolume(sKPZones, 3);
}


inline clMapEffectWCC::clMapEffectWCC(clNormal3D *root, int arg) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(4, 2, new clWCBlossom());
        parts->Add(0, 0, new clMoveTex(root, sMoveTexWCC));
    }
}

inline PartsNode::PartsNode(int kind, int prio, clMapEffectParts *parts) {
    this->kind = kind;
    this->prio = prio;
    this->parts = parts;
    done = 0;
    next = 0;
}

inline int PartsNode::Append(int kind, int prio, clMapEffectParts *parts) {
    if (parts) {
        if (next) {
            next->Append(kind, prio, parts);
        } else {
            next = new PartsNode(kind, prio, parts);
        }
        return 1;
    }
    return 0;
}

inline int PartsList::Add(int kind, int prio, clMapEffectParts *parts) {
    if (!parts) {
        return 0;
    }
    if (head) {
        head->Append(kind, prio, parts);
    } else {
        head = new PartsNode(kind, prio, parts);
    }
    return 1;
}


inline clMapEffectDN::clMapEffectDN(clNormal3D *root, int arg) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(0, 0, new clMoveTex(root, sMoveTexDN));
        parts->Add(2, 2, new clDNFlash(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
        parts->Add(4, 2, new clDNStartDino(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
        if (g_gameMode != 2) {
            parts->Add(0x10, 0x24, new clDNLensflare());
            parts->Add(0x20, 2, new clDNStartCamera(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
        }
        if (g_longRoundFlag == 1 && g_cupId != 0x10) {
            parts->Add(1, 2, new clDNBress(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
            parts->Add(0x10, 2, new clWater());
            parts->Add(0, 0, new clReverbCtrl(sReverbDNLong, 1));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbDN, 1));
        }
    }
    SceneFog_Create(0);
    SceneFog_SetType(2);
    SceneFog_SetStart(1000.0f);
    SceneFog_SetEnd(15000.0f);
    SceneFog_SetColor(0xB9, 0xFF, 0xFF);
}

inline clMapEffectYI::clMapEffectYI(clNormal3D *root, int arg) {
    parts = 0;
    state = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(0, 0, new clMoveTex(root, sMoveTexYI));
    }
    if (g_longRoundFlag == 1) {
        parts->Add(0, 0, new clReverbCtrl(sReverbYILong, 3));
    } else {
        parts->Add(0, 0, new clReverbCtrl(sReverbYI, 2));
    }
    state = new YIState();
}

inline clMapEffectRB::clMapEffectRB(clNormal3D *root, int arg) {
    parts = 0;
    ctx = 0;
    done = 0;
    parts = new PartsList();
    ctx = (PartsCtx *)arg;
    if (parts) {
        parts->Add(1, 1, new clRBShootingStar(root));
        parts->Add(2, 2, new clRBBubble(root));
        parts->Add(4, 0, new clRBSatellite(ResolveJointByName(root, "RB_road_eisei_joint")));
        parts->Add(0, 0, new clMoveTex(root, sMoveTexRB));
        if (!g_longRoundFlag && g_courseVariantIdx == 2) {
            parts->Add(0, 0, new clReverbCtrl(sReverbRBVariant2, 3));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbRB, 2));
        }
    }
}

inline clMapEffectKP::clMapEffectKP(clNormal3D *root, int arg) {
    parts = 0;
    zone = 0;
    x0c = 0.0f;
    x10 = 0;
    x14 = 0.0f;
    x18 = 0;
    x1c = 0;
    x20 = 0;
    x24 = 0.0f;
    x28 = 0.0f;
    x2c = 0;
    parts = new PartsList();
    if (parts) {
        clMapEffectParts *a;
        clMapEffectParts *b;

        parts->Add(1, 2, new clLavaSplash());
        parts->Add(2, 2, new clKPSekizou(ResolveJointByName(root, "KP_castle_KP_sekizou_null_joint")));
        parts->Add(4, 2, new clKPCandle(ResolveJointByName(root, "KP_castle_kp04_candle_joint")));
        parts->Add(8, 0x22, new clKPThunder(ResolveJointByName(root, "KP_castle_kp021_thunder_joint")));
        parts->Add(0x10, 2, new clKPBubble(ResolveJointByName(root, "KP_castle_KP_fb_null_joint")));
        parts->Add(0x20, 2, new clKPChara());
        switch (g_courseVariantIdx) {
        case 0:
            if (g_longRoundFlag) {
                break;
            } else if (g_gameMode) {
                break;
            }
            break;
        case 1:
            parts->Add(0x100, 2, new clKPTrap());
            break;
        case 2:
            if (!g_longRoundFlag) {
                parts->Add(0x100, 2, new clKPTrap());
            } else {
                parts->Add(0x100, 2, new clKPTrap());
            }
            break;
        }
        parts->Add(0, 0, new clMoveTex(root, sMoveTexKP));
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(sReverbKP, 6));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbKPLong, 4));
        }
        a = parts->Find(1);
        b = parts->Find(0x10);
        if (a && b) {
            ((clKPBubble *)b)->splash = (clLavaSplash *)a;
        }
    }
    x10 = ResolveJointByName(root, "KP_castle_kp_frag_joint");
    x1c = ResolveJointByName(root, "KP_castle_kp01_skydome_joint");
    x20 = ResolveJointByName(root, "KP_castle_kp03_skycloud_joint");
    zone = NewKPZone();
    {
        HSD_JObj *j;
        HSD_JObj *p;

        p = ResolveJointByName(root, "KP_castle_Ef_M2_06_isekifire_joint");
        for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
            DrawEffect_SpawnWithMatrix(8, JObjGetMtxPtr(j));
        }
    }
    SceneFog_Create(0);
    SceneFog_SetType(0);
    SceneFog_SetStart(65535.0f);
    SceneFog_SetEnd(65535.0f);
    SceneFog_SetColor(0xFF, 0x7F, 0);
    x0c = 0.0f;
}

inline clMapEffectParts *PartsList::Find(unsigned int kind) {
    return head ? head->Find(kind) : 0;
}

inline clMapEffectParts *PartsNode::Find(unsigned int kind) {
    if (this->kind == kind) {
        return parts;
    }
    return next ? next->Find(kind) : 0;
}

inline clMapEffectPC::clMapEffectPC(clNormal3D *root, int arg) {
    parts = 0;
    ctx = 0;
    parts = new PartsList();
    ctx = (PartsCtx *)arg;
    done = 0;
    if (parts) {
        parts->Add(4, 2, new clPCGrass());
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(sReverbPC, 2));
        } else {
            parts->Add(8, 1, new clPCFruit());
            parts->Add(0, 0, new clReverbCtrl(sReverbPCLong, 2));
        }
    }
}

inline clMapEffectWC::clMapEffectWC(clNormal3D *root, int arg) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(1, 2, new clWCYukinko());
        parts->Add(4, 2, new clWCBlossom());
        if (g_longRoundFlag == 1) {
            parts->Add(2, 4, new clWCSnow());
        }
        parts->Add(0, 0, new clMoveTex(root, sMoveTexWC));
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(sReverbWC, 4));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbWCLong, 4));
        }
    }
}

inline clMapEffectDK::clMapEffectDK(clNormal3D *root, int arg) {
    parts = 0;
    x08 = 0;
    x0c = 0;
    x10 = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        if (!g_longRoundFlag) {
            parts->Add(1, 2, new clPacnflower());
            parts->Add(2, 2, new clDKOstrich());
            parts->Add(4, 2, new clDKBirdB());
        } else {
            parts->Add(0x100, 0, new clDKFallSound(ResolveJointByName(root, "DK_jungle_Ef_M2_02_kiri_joint")));
            parts->Add(0, 0, new clReverbCtrl(sReverbDKLong, 4));
        }
        parts->Add(0x10, 2, new clWater());
        if (g_courseVariantIdx == 1) {
            parts->Add(0x20, 4, new clDKRain());
        }
    }
    switch (g_courseVariantIdx) {
    case 0:
        SceneFog_Create(0);
        SceneFog_SetType(2);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(10000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
        break;
    case 1:
        SceneFog_Create(0);
        SceneFog_SetType(2);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(3000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
        break;
    case 2:
        SceneFog_Create(0);
        SceneFog_SetType(2);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(10000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
        break;
    }
    HSD_JObj *j;
    HSD_JObj *p;

    p = ResolveJointByName(root, "DK_jungle_Ef_M2_02_fire_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SetFlagsByte(DrawEffect_SpawnWithMatrix(8, JObjGetMtxPtr(j)), 0);
    }
    p = ResolveJointByName(root, "DK_jungle_Ef_M2_02_fire_a_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SetFlagsByte(DrawEffect_SpawnWithMatrix(8, JObjGetMtxPtr(j)), 1);
    }
    p = ResolveJointByName(root, "DK_jungle_Ef_M2_02_fire_b_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SetFlagsByte(DrawEffect_SpawnWithMatrix(8, JObjGetMtxPtr(j)), 2);
    }
    p = ResolveJointByName(root, "DK_jungle_Ef_M2_02_kiri_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SpawnWithMatrix(7, JObjGetMtxPtr(j));
    }
    p = ResolveJointByName(root, "DK_jungle_Ef_M2_08_noroshi_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SpawnWithMatrix(10, JObjGetMtxPtr(j));
    }
}

inline clMapEffectMR::clMapEffectMR(clNormal3D *root, int arg) {
    HSD_JObj *j;

    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        switch (g_courseVariantIdx) {
        case 0:
            parts->Add(4, 4, new clLensFlare("halation.dat", ResolveJointByName(root, "MR_highway_sun_joint"), 1.0f, 1.0f));
            break;
        case 1:
            parts->Add(4, 4, new clLensFlare("halation_tw.dat", ResolveJointByName(root, "MR_highway_sun_joint"), 1.0f, 1.0f));
            break;
        case 2:
            parts->Add(0x40, 2, new clMRLightHouse());
            break;
        }
        parts->Add(1, 2, new clSea());
        parts->Add(2, 2, new clRipple());
        parts->Add(0x20, 2, new clMRAirShip());
        if (g_longRoundFlag == 1) {
            parts->Add(8, 2, new clPacnflower());
            parts->Add(0x10, 2, new clMRPukupuku());
        }
        parts->Add(0, 0, new clMoveTex(root, sMoveTexMR));
        parts->Add(0, 0, new clReverbCtrl(sReverbMR, 2));
    }
    j = ResolveJointByName(root, "MR_highway_volcano_joint");
    if (j) {
        DrawEffect_SpawnWithMatrix(0xB, JObjGetMtxPtr(j));
    }
}

inline clMapEffectMR::~clMapEffectMR() {
    if (parts) {
        delete parts;
    }
    if (done) {
        SoundMgr_Stop(0x24);
    }
}

inline PartsList::~PartsList() {
    if (head) {
        delete head;
    }
}

inline PartsNode::~PartsNode() {
    if (next) {
        delete next;
    }
    delete parts;
}

inline void clMapEffectMR::Update() {
    if (parts) {
        parts->Update();
    }
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(0x24);
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(0x24, 1);
        done = 0;
    }
}

inline void PartsList::Update() {
    if (head) {
        head->Update();
    }
}

inline void PartsNode::Update() {
    done = 0;
    if (!(prio & 0x40)) {
        parts->Update();
        done = 1;
    }
    if (next) {
        next->Update();
    }
}

inline void clMapEffectMR::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline void PartsList::Draw(int mask) {
    if (head) {
        head->Draw(mask & 7);
    }
}

inline void PartsNode::Draw(int mask) {
    if (done && (prio & mask)) {
        if (prio & 0x20) {
            SceneFog_Disable();
            parts->Draw();
            SceneFog_Apply();
        } else {
            parts->Draw();
        }
        done = 0;
    }
    if (next) {
        next->Draw(mask);
    }
}

inline clMapEffectDK::~clMapEffectDK() {
    if (parts) {
        delete parts;
    }
    SceneFog_Release();
    if (SoundMgr_IsActive(0x2C)) {
        SoundMgr_Stop(0x2C);
    }
}

inline void clMapEffectDK::Update() {
    if (parts) {
        parts->Update();
    }
    if (x08 > 0) {
        x08--;
    } else if (!SoundMgr_IsActive(0x27)) {
        unsigned char vol;
        int pan;

        x08 = (int)(1000.0f * g_randTable64[x0c]) + 60;
        vol = (int)(64.0f * g_randTable64[x0c]) + 64;
        pan = (int)(127.0f * g_randTable48[x10]);
        SoundMgr_PlaySE(0x27);
        SoundMgr_SetVolume(0x27, vol);
        SoundMgr_SetPan(0x27, pan);
        if (++x0c >= 0x40) {
            x0c = 0;
        }
        if (++x10 >= 0x30) {
            x10 = 0;
        }
    }
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(0x2C);
            done = 1;
        }
    } else if (done == 1) {
        done = SoundMgr_FadeOut(0x2C, 1);
        done = 0;
    }
}

inline void clMapEffectDK::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectWC::~clMapEffectWC() {
    if (parts) {
        delete parts;
    }
    if (SoundMgr_IsActive(0x2E)) {
        SoundMgr_Stop(0x2E);
    }
    if (SoundMgr_IsActive(0x2F)) {
        SoundMgr_Stop(0x2F);
    }
}

inline void clMapEffectWC::Update() {
    if (parts) {
        parts->Update();
    }
    if (g_gameMode == 1) {
        if (!done) {
            done = SoundMgr_PlaySE(0x2F);
        }
    } else if (!done) {
        if (!IsRaceStarted()) {
            done = SoundMgr_PlaySE(0x2E);
        }
    } else if (IsRaceStarted() && SoundMgr_IsActive(0x2E)) {
        SoundMgr_FadeOut(0x2E, 2);
        done = 0;
    }
}

inline void clMapEffectWC::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectPC::~clMapEffectPC() {
    if (parts) {
        delete parts;
    }
    if (SoundMgr_IsActive(0x31)) {
        SoundMgr_Stop(0x31);
    }
    if (SoundMgr_IsActive(0x32)) {
        SoundMgr_Stop(0x32);
    }
}

inline void clMapEffectPC::Update() {
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(0x31);
            done = 1;
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(0x31, 1);
        done = 0;
    }
    if (ctx) {
        if (ctx->mode == 0) {
            if (!SoundMgr_IsActive(0x32)) {
                SoundMgr_PlaySE(0x32);
            }
        } else if (SoundMgr_IsActive(0x32) == 1) {
            SoundMgr_Stop(0x32);
        }
    }
    if (parts) {
        if (ctx) {
            if (ctx->mode == 1) {
                parts->SetHidden(7, 0);
                parts->SetHidden(8, 1);
            } else if (ctx->mode == 0) {
                parts->SetHidden(7, 1);
                parts->SetHidden(8, 0);
            } else {
                parts->SetHidden(0xF, 0);
            }
        }
        parts->Update();
    }
}

inline void PartsList::SetHidden(int mask, unsigned char hide) {
    if (head) {
        head->SetHidden(mask, hide);
    }
}

inline void PartsNode::SetHidden(int mask, unsigned char hide) {
    if (mask & kind) {
        if (hide) {
            if (!(prio & 0x40)) {
                parts->Enable(0);
                prio = prio | 0x40;
            }
        } else if (prio & 0x40) {
            parts->Enable(1);
            prio = prio & ~0x40;
        }
    }
    if (next) {
        next->SetHidden(mask, hide);
    }
}

inline void clMapEffectPC::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectKP::~clMapEffectKP() {
    if (parts) {
        delete parts;
    }
    if (zone) {
        delete zone;
    }
    SceneFog_Release();
    if (x18) {
        SoundMgr_Stop(0x33);
    }
    if (x2c) {
        SoundMgr_Stop(0x36);
    }
}

inline void clMapEffectKP::Update() {
    if (parts) {
        parts->Update();
    }
    if (x10) {
        float s;
        float sx;
        HSD_JObj *j;

        x14 += 30.0f;
        if (x14 >= 360.0f) {
            x14 = 0.0f;
        }
        s = LUT_Sin12Bit(x14);
        sx = 1.0f - 0.2f * (s < 0.0f ? -s : s);
        HSD_JObj *p = x10;
        for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
            JObjSetScaleZ(j, s);
            JObjSetScaleX(j, sx);
        }
    }
    if (x1c) {
        x24 += 0.0008726644446142018f;
        if (x24 >= 6.283184051513672f) {
            x24 -= 6.283184051513672f;
        }
        JObjSetRotationY(x1c, x24);
    }
    if (x20) {
        x28 += 0.0005817763158120215f;
        if (x28 >= 6.283184051513672f) {
            x28 -= 6.283184051513672f;
        }
        JObjSetRotationY(x20, x28);
    }
    if (GetCourseScene3D()) {
        Vec3f pos;

        CObj_GetEyePosition(GetCourseScene3D(), &pos);
        if (zone->Contains(&pos)) {
            x0c += 0.01666666753590107f;
        } else {
            x0c -= 0.01666666753590107f;
        }
        x0c = x0c < 0.0f ? 0.0f : (x0c > 1.0f ? 1.0f : x0c);
        if (x0c > 0.0f) {
            SceneFog_SetType(2);
        } else {
            SceneFog_SetType(0);
        }
        SceneFog_SetStart(3000.0f - 2900.0f * x0c);
        SceneFog_SetEnd(10000.0f - 3000.0f * x0c);
        if (x0c > 0.0f) {
            int vol = (int)(127.0f * x0c);

            if (!x18) {
                x18 = SoundMgr_PlaySE(0x33);
            }
            SoundMgr_SetVolume(0x33, vol);
        } else if (x18) {
            SoundMgr_Stop(0x33);
            x18 = 0;
        }
    }
    if (!IsRaceStarted()) {
        if (!x2c) {
            x2c = SoundMgr_PlaySE(0x36);
            x2c = 1;
        }
    } else if (x2c == 1) {
        x2c = SoundMgr_FadeOut(0x36, 1);
        x2c = 0;
    }
}

inline void clMapEffectKP::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectRB::~clMapEffectRB() {
    if (parts) {
        delete parts;
    }
}

inline void clMapEffectRB::Update() {
    if (parts) {
        if (ctx) {
            if (ctx->mode == 0) {
                parts->SetHidden(5, 0);
                parts->SetHidden(2, 1);
            } else {
                parts->SetHidden(5, 1);
                parts->SetHidden(2, 0);
            }
        }
        parts->Update();
    }
    if (!done) {
        if (!IsRaceStarted()) {
            done = SoundMgr_PlaySE(0x39);
        }
    } else if (IsRaceStarted() && SoundMgr_IsActive(0x39)) {
        SoundMgr_FadeOut(0x39, 2);
        done = 0;
    }
}

inline void clMapEffectRB::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectYI::~clMapEffectYI() {
    if (parts) {
        delete parts;
    }
    if (state) {
        delete state;
    }
}

inline void clMapEffectYI::Update() {
    if (parts) {
        parts->Update();
    }
    if (state) {
        state->Update();
    }
}

inline void clMapEffectYI::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clReverbCtrl::~clReverbCtrl() {
    if (vol) {
        ClSound_SetReverb(0);
        delete vol;
        vol = 0;
    }
}

inline void clReverbCtrl::Update() {
    if (GetCourseScene3D() && vol) {
        Vec3f pos;

        CObj_GetEyePosition(GetCourseScene3D(), &pos);
        ClSound_SetReverb(vol->Contains(&pos));
    }
}

inline void clReverbCtrl::Draw() {
    if (vol) {
        vol->Draw();
    }
}

inline clMapEffectDN::~clMapEffectDN() {
    SceneFog_Release();
    if (parts) {
        delete parts;
    }
    if (done == 1) {
        done = SoundMgr_Stop(0x42);
    }
    if (SoundMgr_IsActive(0x3C) == 1) {
        SoundMgr_Stop(0x3C);
    }
}

inline void clMapEffectDN::Update() {
    if (parts) {
        parts->Update();
    }
    if (!IsRaceStarted()) {
        if (!done) {
            SoundMgr_PlaySE(0x42);
            SoundMgr_SetVolumeScale(0x42, 0.7300000190734863f);
            done = 1;
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(0x42, 1);
        done = 0;
    }
}

inline void clMapEffectDN::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMoveTex::~clMoveTex() {
    if (joints) {
        delete[] joints;
    }
    DebugPrintf(" DeleteMapEffect : clMoveTex\n");
}

inline void clMoveTex::Update() {
    int i;

    for (i = 0; i < count; i++) {
        if (joints[i]) {
            JObjTranslateDObjs(joints[i], table[i].u, table[i].v);
        }
    }
}

inline clMapEffectWCC::~clMapEffectWCC() {
    if (parts) {
        delete parts;
    }
    if (SoundMgr_IsActive(0x2F)) {
        SoundMgr_Stop(0x2F);
    }
}

inline void clMapEffectWCC::Update() {
    if (parts) {
        parts->Update();
    }
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(0x2F);
        }
    } else if (done == 1) {
        done = 0;
        SoundMgr_FadeOut(0x2F, 1);
    }
}

inline void clMapEffectWCC::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectKPC::~clMapEffectKPC() {
    if (done) {
        SoundMgr_Stop(0x36);
    }
}

inline void clMapEffectKPC::Update() {
    if (!IsRaceStarted()) {
        if (!done) {
            SoundMgr_PlaySE(0x36);
            done = 1;
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(0x36, 1);
        done = 0;
    }
}

inline void clMapEffectKPC::Draw(int mask) {
}

inline clMapEffectPCC::~clMapEffectPCC() {
    if (SoundMgr_IsActive(0x32)) {
        SoundMgr_Stop(0x32);
    }
}

inline void clMapEffectPCC::Update() {
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(0x32);
        }
    } else if (done == 1) {
        done = 0;
        SoundMgr_FadeOut(0x32, 1);
    }
}

inline void clMapEffectPCC::Draw(int mask) {
}

inline clMapEffectDKC::~clMapEffectDKC() {
    SceneFog_Release();
    if (done) {
        SoundMgr_Stop(0x2C);
    }
}

inline void clMapEffectDKC::Update() {
    if (!IsRaceStarted()) {
        if (wait > 0) {
            wait--;
        } else if (!SoundMgr_IsActive(0x27)) {
            unsigned char vol;
            int pan;

            wait = (int)(1000.0f * g_randTable64[volIdx]) + 60;
            vol = (int)(64.0f * g_randTable64[volIdx]) + 64;
            pan = (int)(127.0f * g_randTable48[panIdx]);
            SoundMgr_PlaySE(0x27);
            SoundMgr_SetVolume(0x27, vol);
            SoundMgr_SetPan(0x27, pan);
            if (++volIdx >= 0x40) {
                volIdx = 0;
            }
            if (++panIdx >= 0x30) {
                panIdx = 0;
            }
        }
        if (!done) {
            done = SoundMgr_PlaySE(0x2C);
        }
    } else if (done == 1) {
        done = 0;
        SoundMgr_FadeOut(0x2C, 1);
    }
}




extern "C" clMapEffect *clMapEffect_CreateForCup(clNormal3D *root, int arg) {
    if (!root) {
        return 0;
    }
    switch (g_cupId) {
    case 1:
        return new clMapEffectMR(root, arg);
    case 2:
        return new clMapEffectDK(root, arg);
    case 3:
        return new clMapEffectWC(root, arg);
    case 4:
        return new clMapEffectPC(root, arg);
    case 5:
        return new clMapEffectKP(root, arg);
    case 6:
        return new clMapEffectRB(root, arg);
    case 7:
        return new clMapEffectYI(root, arg);
    case 8:
        return new clMapEffectDN(root, arg);
    case 10:
        return new clMapEffectDKC();
    case 11:
        return new clMapEffectWCC(root, arg);
    case 12:
        return new clMapEffectPCC();
    case 13:
        return new clMapEffectKPC();
    case 14:
        return new clMapEffectRB(root, arg);
    case 15:
        return new clMapEffectYI(root, arg);
    case 16:
        return new clMapEffectDN(root, arg);
    }
    return 0;
}

inline void clMapEffectDKC::Draw(int mask) {
}




