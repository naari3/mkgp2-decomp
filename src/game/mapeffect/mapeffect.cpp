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

struct ZoneDesc;

#include "game/types/HSD_JObj.h"
struct clNormal3D;

#include "game/types/MoveTexDesc.h"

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
void CObj_LoadProjMatrix(void *cobj, struct Vec3 *pos);
void ClSound_SetReverb(unsigned char on);
void JObjTranslateDObjs(HSD_JObj *joint, float u, float v);
float LUT_Sin12Bit(float);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
extern const float lbl_80495994[];
extern const float lbl_80495A94[];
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
extern const char lbl_80370CD8[0x1C] = "MR_highway_mr_neon_a_joint";
extern const char lbl_80370CF4[0x1C] = "MR_highway_Amr_neon_n_joint";
extern const char lbl_80370D10[0x1C] = "MR_highway_Amr_neon_r_joint";
extern const MoveTexDesc lbl_80370D2C[4] = {
    {lbl_80370CD8, 0.0f, 0.009999999776482582f},
    {lbl_80370CF4, 0.0f, 0.009999999776482582f},
    {lbl_80370D10, 0.0f, 0.009999999776482582f},
    {0, 0.0f, 0.0f},
};
extern const char lbl_80370D5C[0x1C] = "WC_dcity_wc_neon_na_joint";
extern const char lbl_80370D78[0x1C] = "WC_dcity_wc_neon_nb_joint";
extern const char lbl_80370D94[0x1C] = "WC_dcity_wc_neon_nc_joint";
extern const char lbl_80370DB0[0x1C] = "WC_dcity_wc_neon_ra_joint";
extern const char lbl_80370DCC[0x1C] = "WC_dcity_wc_neon_rb_joint";
extern const char mapeffect_rodata_80370DE8[0x1C] = "WC_dcity_wc_neon_rc_joint";
extern const MoveTexDesc lbl_80370E04[7] = {
    {lbl_80370D5C, 0.0f, 0.014999999664723873f},
    {lbl_80370D78, 0.0f, 0.014999999664723873f},
    {lbl_80370D94, 0.0f, 0.014999999664723873f},
    {lbl_80370DB0, 0.0f, 0.014999999664723873f},
    {lbl_80370DCC, 0.0f, 0.014999999664723873f},
    {mapeffect_rodata_80370DE8, 0.0f, 0.014999999664723873f},
    {0, 0.0f, 0.0f},
};
extern const MoveTexDesc mapeffect_rodata_80370E58[7] = {
    {lbl_80370D5C, 0.0f, 0.014999999664723873f},
    {lbl_80370D78, 0.0f, 0.014999999664723873f},
    {lbl_80370D94, 0.0f, 0.014999999664723873f},
    {lbl_80370DB0, 0.0f, 0.014999999664723873f},
    {lbl_80370DCC, 0.0f, 0.014999999664723873f},
    {mapeffect_rodata_80370DE8, 0.0f, 0.014999999664723873f},
    {0, 0.0f, 0.0f},
};
extern const char lbl_80370EAC[0x20] = "KP_castle_KP_yougan_taki_joint";
extern const char lbl_80370ECC[0x20] = "KP_castle_KP_yougan_yuka_joint";
extern const MoveTexDesc lbl_80370EEC[3] = {
    {lbl_80370EAC, 0.0f, -0.0020000000949949026f},
    {lbl_80370ECC, 0.0f, -0.0010000000474974513f},
    {0, 0.0f, 0.0f},
};
extern const char lbl_80370F10[0x18] = "RB_road_rb_neon_a_joint";
extern const char lbl_80370F28[0x18] = "RB_road_rb_neon_b_joint";
extern const char lbl_80370F40[0x18] = "RB_road_rb_neon_c_joint";
extern const char lbl_80370F58[0x18] = "RB_road_rb_neon_d_joint";
extern const char lbl_80370F70[0x18] = "RB_road_rb_neon_e_joint";
extern const char lbl_80370F88[0x18] = "RB_road_rb_hikari_joint";
extern const char lbl_80370FA0[0x18] = "RB_road_rb_taki_joint";
extern const char lbl_80370FB8[0x18] = "RB_road_rb_mizu_joint";
extern const MoveTexDesc lbl_80370FD0[9] = {
    {lbl_80370F10, 0.0f, 0.009999999776482582f},
    {lbl_80370F28, 0.0f, 0.004999999888241291f},
    {lbl_80370F40, 0.0f, 0.009999999776482582f},
    {lbl_80370F58, 0.0f, 0.009999999776482582f},
    {lbl_80370F70, 0.0005000000237487257f, 0.0003000000142492354f},
    {lbl_80370F88, 0.0006000000284984708f, -0.008999999612569809f},
    {lbl_80370FA0, 0.0f, 0.009999999776482582f},
    {lbl_80370FB8, 0.0f, 0.009999999776482582f},
    {0, 0.0f, 0.0f},
};
extern const MoveTexDesc lbl_8037103C[1] = {
    {0, 0.0f, 0.0f},
};
extern const char lbl_80371048[0x1C] = "DN_stadium_neon_na_joint";
extern const char lbl_80371064[0x20] = "DN_stadium_neon_normal_joint";
extern const char lbl_80371084[0x20] = "DN_stadium_neon_reverse_joint";
extern const MoveTexDesc lbl_803710A4[4] = {
    {lbl_80371048, 0.0f, 0.009999999776482582f},
    {lbl_80371064, 0.0f, 0.004999999888241291f},
    {lbl_80371084, 0.0f, 0.004999999888241291f},
    {0, 0.0f, 0.0f},
};
extern const unsigned int lbl_803710D4[0x1E] = {
    0xC3DC5551, 0x00000000, 0x4500DDD0, 0x4341DDDA, 0x00000000, 0x44E73318,
    0x44172AB3, 0x00000000, 0x44E7EA94, 0x4423F77B, 0x00000000, 0x45358662,
    0x00000004, 0x00000000, 0x00000000, 0x441499AC, 0x00000000, 0x44E7EA9A,
    0x44643BB4, 0x00000000, 0x44E09DE4, 0x44BB6669, 0x00000000, 0x44EFFBA0,
    0x44212233, 0x00000000, 0x45353114, 0x00000004, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_8037114C[0x3C] = {
    0xC59A8AC3, 0x4392091C, 0xC5277021, 0xC59124BF, 0x4392091C, 0xC555F653,
    0xC511B01C, 0x4392091C, 0xC51B8A54, 0xC5247C24, 0x4392091C, 0xC4DA0846,
    0x00000004, 0x00000000, 0x00000000, 0xC5A4C698, 0x4392091C, 0xC4E98ED9,
    0xC59A34E5, 0x4392091C, 0xC529191C, 0xC52E1C73, 0x4392091C, 0xC4E5AC4C,
    0xC5433FDC, 0x4392091C, 0xC47A11D8, 0x00000004, 0x00000000, 0x00000000,
    0xC446C000, 0x00000000, 0xC4210000, 0x43E2CCCD, 0x00000000, 0xC30B3333,
    0x4373999A, 0x00000000, 0x43BDE666, 0xC47B4000, 0x00000000, 0xC2FA0000,
    0x00000001, 0xC0A00000, 0x00000000, 0x43E2CCCD, 0x00000000, 0xC30B3333,
    0x443FC000, 0x00000000, 0xC1500000, 0x440B4000, 0x00000000, 0x43FD0000,
    0x4373999A, 0x00000000, 0x43BDE666, 0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_8037123C[0x3C] = {
    0xC4C5D99B, 0x00000000, 0xC5B53EE6, 0x4281999E, 0x00000000, 0xC5A7377F,
    0xC3BA443B, 0x00000000, 0xC5914879, 0xC4C69DDA, 0x00000000, 0xC591C325,
    0x00000004, 0x00000000, 0x00000000, 0xC4C69558, 0x00000000, 0xC5922332,
    0xC3AEDDE3, 0x00000000, 0xC5917AAA, 0xC3AC88FF, 0x00000000, 0xC5834FE5,
    0xC433C449, 0x00000000, 0xC55FAA7D, 0x00000004, 0x00000000, 0x00000000,
    0x4404C3D4, 0x00000000, 0xC567E1BC, 0x4502AEC5, 0x00000000, 0xC5335967,
    0x4501EA8D, 0x00000000, 0xC508CA79, 0x4381435B, 0x00000000, 0xC548DD7B,
    0x00000004, 0x00000000, 0x00000000, 0x44BF10E1, 0x00000000, 0xC51EF742,
    0x44FAC40C, 0x00000000, 0xC5110A69, 0x44EE2A72, 0x00000000, 0xC4F42E6F,
    0x44B2151D, 0x00000000, 0xC505B50F, 0x00000004, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_8037132C[0x3C] = {
    0x42F50E5D, 0x00000000, 0xC5A49632, 0xC3AA4501, 0x00000000, 0xC590551F,
    0xC4ABF79A, 0x00000000, 0xC5918647, 0xC4AA8022, 0x00000000, 0xC5AFFBB0,
    0x00000004, 0x00000000, 0x00000000, 0xC3A49A44, 0x00000000, 0xC590FB83,
    0xC3C3338D, 0x00000000, 0xC581FA70, 0xC47166CF, 0x00000000, 0xC5478615,
    0xC4F78471, 0x00000000, 0xC592BFD1, 0x00000004, 0x00000000, 0x00000000,
    0x43F2CC4C, 0x00000000, 0xC5659968, 0x44E14426, 0x00000000, 0xC55B2EC1,
    0x4508B103, 0x00000000, 0xC51110E1, 0x435CCBD4, 0x00000000, 0xC549F525,
    0x00000004, 0x00000000, 0x00000000, 0x45262875, 0x00000000, 0xC5284CA2,
    0x454090F1, 0x00000000, 0xC50A9FD9, 0x452B0427, 0x00000000, 0xC4EDDD98,
    0x450A086C, 0x00000000, 0xC50D7978, 0x00000004, 0x00000000, 0x00000000,
};
extern const unsigned int mapeffect_rodata_8037141C[0x1E] = {
    0xC517E5E2, 0x42ADF3A0, 0x43691D98, 0xC517D3FA, 0x42ABE153, 0xC3191FD9,
    0xC44F2268, 0x4293FE2F, 0xC3191F2B, 0xC44F225E, 0x429401CF, 0x43691E49,
    0x00000004, 0x00000000, 0x00000000, 0xC5491A14, 0x43960065, 0xC5D32564,
    0xC52A9A24, 0x43960016, 0xC5BAB927, 0xC550297A, 0x4395FA95, 0xC59F2FC7,
    0xC58C8FAD, 0x439605D0, 0xC5A40718, 0x00000004, 0x00000000, 0x00000000,
};
extern const unsigned int mapeffect_rodata_80371494[0x1E] = {
    0xC517D3FA, 0x00000000, 0xC3191FD9, 0xC4272268, 0x00000000, 0xC3191F2B,
    0xC427225E, 0x00000000, 0x43691E49, 0xC517E5E2, 0x00000000, 0x43691D98,
    0x00000004, 0x00000000, 0x00000000, 0xC56EF3C3, 0x00000000, 0xC5D8B861,
    0xC554FA35, 0x00000000, 0xC5D70E70, 0xC562E97A, 0x00000000, 0xC5A06FC7,
    0xC57CFF5A, 0x00000000, 0xC5A22718, 0x00000004, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_8037150C[0x5A] = {
    0x4481C000, 0x00000000, 0xC4E8C000, 0x44F11333, 0x00000000, 0xC4E8C000,
    0x44F11333, 0x00000000, 0xC47A0000, 0x4481C000, 0x00000000, 0xC47A0000,
    0x00000000, 0x00000000, 0x00000000, 0x44A2C000, 0x00000000, 0xC47D0000,
    0x44F10000, 0x00000000, 0xC47D0000, 0x44F10000, 0x00000000, 0xC30A0000,
    0x44A2C000, 0x00000000, 0xC30A0000, 0x00000000, 0x00000000, 0x00000000,
    0x43330000, 0x00000000, 0xC40F4000, 0x44A4C000, 0x00000000, 0xC40F4000,
    0x44A4C000, 0x00000000, 0xC30A0000, 0x43330000, 0x00000000, 0xC30A0000,
    0x00000000, 0x00000000, 0x00000000, 0x449D4000, 0x00000000, 0x43838000,
    0x450C4000, 0x00000000, 0x43838000, 0x450C4000, 0x00000000, 0x450EA000,
    0x449D4000, 0x00000000, 0x450EA000, 0x00000000, 0x00000000, 0x00000000,
    0xC4A38000, 0x00000000, 0xC4930000, 0xC473C000, 0x00000000, 0xC4930000,
    0xC473C000, 0x00000000, 0x42940000, 0xC4A38000, 0x00000000, 0x42940000,
    0x00000000, 0x00000000, 0x00000000, 0xC3390000, 0x00000000, 0xC4FA2000,
    0x44832000, 0x00000000, 0xC4FA2000, 0x44832000, 0x00000000, 0xC4B80000,
    0xC3390000, 0x00000000, 0xC4B80000, 0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_80371674[0x3C] = {
    0x44CE8000, 0x00000000, 0xC5827800, 0x4539A000, 0x00000000, 0xC58FF800,
    0x4539A000, 0x00000000, 0xC53D4000, 0x45049000, 0x00000000, 0xC5579000,
    0x00000004, 0x00000000, 0x00000000, 0x4501A000, 0x00000000, 0xC4952000,
    0x4533A000, 0x00000000, 0xC4E18000, 0x4541A000, 0x00000000, 0xC4888000,
    0x4530F000, 0x00000000, 0xC40B8000, 0x00000004, 0x00000000, 0x00000000,
    0xC4A38000, 0x00000000, 0xC4930000, 0xC473C000, 0x00000000, 0xC4930000,
    0xC473C000, 0x00000000, 0x42940000, 0xC4A38000, 0x00000000, 0x42940000,
    0x00000000, 0x00000000, 0x00000000, 0xC3390000, 0x00000000, 0xC4FA2000,
    0x44832000, 0x00000000, 0xC4FA2000, 0x44832000, 0x00000000, 0xC4B80000,
    0xC3390000, 0x00000000, 0xC4B80000, 0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_80371764[0x1E] = {
    0x45973000, 0x00000000, 0xC50ED000, 0x45A0A800, 0x00000000, 0xC50ED000,
    0x45A0A800, 0x00000000, 0xC4982000, 0x45973000, 0x00000000, 0xC4982000,
    0x00000000, 0x00000000, 0x00000000, 0x4596F000, 0x00000000, 0x423C0000,
    0x45A40000, 0x00000000, 0x423C0000, 0x45A40000, 0x00000000, 0x44D86000,
    0x4596F000, 0x00000000, 0x44D86000, 0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_803717DC[0x2D] = {
    0x45973000, 0x00000000, 0xC50ED000, 0x45A0A800, 0x00000000, 0xC50ED000,
    0x45A0A800, 0x00000000, 0xC4982000, 0x45973000, 0x00000000, 0xC4982000,
    0x00000000, 0x00000000, 0x00000000, 0x4596F000, 0x00000000, 0x423C0000,
    0x45A40000, 0x00000000, 0x423C0000, 0x45A40000, 0x00000000, 0x44D86000,
    0x4596F000, 0x00000000, 0x44D86000, 0x00000000, 0x00000000, 0x00000000,
    0xC5847000, 0x00000000, 0x45751000, 0xC526D000, 0x00000000, 0x45751000,
    0xC526D000, 0x00000000, 0x45CC5800, 0xC5847000, 0x00000000, 0x45CC5800,
    0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_80371890[0x1E] = {
    0xC5410000, 0x00000000, 0xC63D84CD, 0xC4828666, 0x00000000, 0xC63D84CD,
    0xC4828666, 0x00000000, 0xC5D5E8CD, 0xC5410000, 0x00000000, 0xC5D5E8CD,
    0x00000000, 0x00000000, 0x00000000, 0xC5674000, 0x00000000, 0xC6ABE000,
    0xC4480000, 0x00000000, 0xC6ABE000, 0xC4480000, 0x00000000, 0xC67DAE66,
    0xC5674000, 0x00000000, 0xC67DAE66, 0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_80371908[0x2D] = {
    0xC432D99A, 0x00000000, 0xC642DB33, 0x43B90000, 0x00000000, 0xC642DB33,
    0x43B90000, 0x00000000, 0xC5DDE000, 0xC432D99A, 0x00000000, 0xC5DDE000,
    0x00000000, 0x00000000, 0x00000000, 0xC5DAC000, 0x00000000, 0xC653AC00,
    0xC4FF2CCD, 0x00000000, 0xC653AC00, 0xC4FF2CCD, 0x00000000, 0xC604BACD,
    0xC5DAC000, 0x00000000, 0xC604BACD, 0x00000000, 0x00000000, 0x00000000,
    0xC50D1000, 0x00000000, 0xC5B52C00, 0xC51C64CD, 0x00000000, 0xC5BB9F33,
    0xC591B8CD, 0x00000000, 0xC51CE000, 0xC598B000, 0x00000000, 0xC526B333,
    0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_803719BC[0xF] = {
    0x455AC000, 0x00000000, 0xC5F3C000, 0x4592E800, 0x00000000, 0xC5F3C000,
    0x4592E800, 0x00000000, 0xC5B86000, 0x455AC000, 0x00000000, 0xC5B86000,
    0x00000000, 0x00000000, 0x00000000,
};
extern const unsigned int lbl_803719F8[0xF] = {
    0x4541C000, 0x00000000, 0xC5610000, 0x45866000, 0x00000000, 0xC5610000,
    0x45866000, 0x00000000, 0xC4FA0000, 0x4541C000, 0x00000000, 0xC4FA0000,
    0x00000000, 0x00000000, 0x00000000,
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

#include "game/types/ZoneVolume.h"

#include "game/types/clMapEffectParts.h"

namespace {

struct clReverbCtrl : clMapEffectParts {
    ZoneVolume *vol;

    virtual ~clReverbCtrl();
    virtual void Update();
    virtual void Draw();

    clReverbCtrl(const unsigned int *desc, int n) {
        vol = 0;
        if (desc) {
            vol = new ZoneVolume((const ZoneDesc *)desc, n);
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

#define PART0(sym, size)                                                     \
    struct P_##sym : clMapEffectParts {                                      \
        char pad[size - 4];                                                  \
        P_##sym();                                                           \
    };
#define PART1C(cls, size)                                                    \
    struct cls : clMapEffectParts {                                          \
        char pad[size - 4];                                                  \
        cls(HSD_JObj *);                                                         \
    };
#define PART0C(cls, size)                                                    \
    struct cls : clMapEffectParts {                                          \
        char pad[size - 4];                                                  \
        cls();                                                               \
    };
#define PART1(sym, size)                                                     \
    struct P_##sym : clMapEffectParts {                                      \
        char pad[size - 4];                                                  \
        P_##sym(HSD_JObj *);                                                     \
    };

/* These two take the course model itself, not one of its joints. */
struct clRBShootingStar : clMapEffectParts {
    char pad[0x24 - 4];
    clRBShootingStar(clNormal3D *);
};
struct clRBBubble : clMapEffectParts {
    char pad[0x1C - 4];
    clRBBubble(clNormal3D *);
};
PART1C(clRBSatellite, 0xC)
PART0C(clLavaSplash, 0x2974)
PART1C(clKPSekizou, 0x8)
PART1C(clKPCandle, 0xC)
PART1C(clKPThunder, 0x68)
PART0C(clKPChara, 0x14)
PART0C(clKPTrap, 0x10)
PART0C(clPCGrass, 0x10)
PART0C(clPCFruit, 0xC)
PART0C(clWCYukinko, 0x20)
PART0C(clWCBlossom, 0x24)
PART0C(clWCSnow, 0x34)
PART0C(clPacnflower, 0x20)
PART0C(clDKOstrich, 0x10)
PART0C(clDKBirdB, 0xC)
PART1C(clDKFallSound, 0x10)
PART0(MapWaterEffect_Init, 0x10)
PART0C(clDKRain, 0x18)
PART0C(clMRLightHouse, 0xC)
PART0C(clSea, 0xC)
PART0C(clRipple, 0x10)
PART0C(clMRAirShip, 0x18)
PART0C(clMRPukupuku, 0xC)
PART1C(clDNFlash, 0x1300)
PART1C(clDNStartDino, 0x528)
PART0C(clDNLensflare, 0x14)
PART1C(clDNStartCamera, 0x158)
PART1C(clDNBress, 0x748)

struct clKPBubble : clMapEffectParts {
    clMapEffectParts *link;
    char pad08[0x1C];

    clKPBubble(HSD_JObj *);
};

struct clLensFlare : clMapEffectParts {
    char pad[0x78];

    clLensFlare(const char *file, HSD_JObj *joint, float a, float b);
};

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
    static const unsigned int mapeffect_rodata_80371A34[0x2D] = {
        0xC4B18000, 0x00000000, 0xC52F0000, 0xC4B18000, 0x00000000, 0xC4918000,
        0xC31D0000, 0x00000000, 0xC4918000, 0xC31D0000, 0x00000000, 0xC52F0000,
        0x00000000, 0x00000000, 0x00000000, 0x4417C000, 0x00000000, 0xC544E000,
        0x4417C000, 0x00000000, 0xC4F7A000, 0x4488C000, 0x00000000, 0xC4F7A000,
        0x4488C000, 0x00000000, 0xC544E000, 0x00000000, 0x00000000, 0x00000000,
        0x43490000, 0x00000000, 0x43910000, 0x43490000, 0x00000000, 0x440AC000,
        0x449A6000, 0x00000000, 0x440AC000, 0x449A6000, 0x00000000, 0x43910000,
        0x00000000, 0x00000000, 0x00000000,
    };
    return new ZoneVolume((const ZoneDesc *)mapeffect_rodata_80371A34, 3);
}


inline clMapEffectWCC::clMapEffectWCC(clNormal3D *root, int arg) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(4, 2, new clWCBlossom());
        parts->Add(0, 0, new clMoveTex(root, mapeffect_rodata_80370E58));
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
        parts->Add(0, 0, new clMoveTex(root, lbl_803710A4));
        parts->Add(2, 2, new clDNFlash(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
        parts->Add(4, 2, new clDNStartDino(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
        if (g_gameMode != 2) {
            parts->Add(0x10, 0x24, new clDNLensflare());
            parts->Add(0x20, 2, new clDNStartCamera(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
        }
        if (g_longRoundFlag == 1 && g_cupId != 0x10) {
            parts->Add(1, 2, new clDNBress(ResolveJointByName(root, "DN_stadium_DNA_all_joint")));
            parts->Add(0x10, 2, new P_MapWaterEffect_Init());
            parts->Add(0, 0, new clReverbCtrl(lbl_803719F8, 1));
        } else {
            parts->Add(0, 0, new clReverbCtrl(lbl_803719BC, 1));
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
        parts->Add(0, 0, new clMoveTex(root, lbl_8037103C));
    }
    if (g_longRoundFlag == 1) {
        parts->Add(0, 0, new clReverbCtrl(lbl_80371908, 3));
    } else {
        parts->Add(0, 0, new clReverbCtrl(lbl_80371890, 2));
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
        parts->Add(0, 0, new clMoveTex(root, lbl_80370FD0));
        if (!g_longRoundFlag && g_courseVariantIdx == 2) {
            parts->Add(0, 0, new clReverbCtrl(lbl_803717DC, 3));
        } else {
            parts->Add(0, 0, new clReverbCtrl(lbl_80371764, 2));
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
        parts->Add(0, 0, new clMoveTex(root, lbl_80370EEC));
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(lbl_8037150C, 6));
        } else {
            parts->Add(0, 0, new clReverbCtrl(lbl_80371674, 4));
        }
        a = parts->Find(1);
        b = parts->Find(0x10);
        if (a && b) {
            ((clKPBubble *)b)->link = a;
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
            parts->Add(0, 0, new clReverbCtrl(mapeffect_rodata_8037141C, 2));
        } else {
            parts->Add(8, 1, new clPCFruit());
            parts->Add(0, 0, new clReverbCtrl(mapeffect_rodata_80371494, 2));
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
        parts->Add(0, 0, new clMoveTex(root, lbl_80370E04));
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(lbl_8037123C, 4));
        } else {
            parts->Add(0, 0, new clReverbCtrl(lbl_8037132C, 4));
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
            parts->Add(0, 0, new clReverbCtrl(lbl_8037114C, 4));
        }
        parts->Add(0x10, 2, new P_MapWaterEffect_Init());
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
        parts->Add(0, 0, new clMoveTex(root, lbl_80370D2C));
        parts->Add(0, 0, new clReverbCtrl(lbl_803710D4, 2));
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

        x08 = (int)(1000.0f * lbl_80495994[x0c]) + 60;
        vol = (int)(64.0f * lbl_80495994[x0c]) + 64;
        pan = (int)(127.0f * lbl_80495A94[x10]);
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

        CObj_LoadProjMatrix(GetCourseScene3D(), &pos);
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

        CObj_LoadProjMatrix(GetCourseScene3D(), &pos);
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

            wait = (int)(1000.0f * lbl_80495994[volIdx]) + 60;
            vol = (int)(64.0f * lbl_80495994[volIdx]) + 64;
            pan = (int)(127.0f * lbl_80495A94[panIdx]);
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




