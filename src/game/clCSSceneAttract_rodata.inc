#include "game/types/text_word.h"
/* .rodata 0x80363D30..0x803678D8, owned by game/clCSSceneAttract.cpp.
 * Generated from the DOL; objects are in link order. Pointer slots are
 * struct fields so the relocations survive. */
/* generated from pool_split3.s */
struct DemoPhase {
    float time;
    unsigned int id;
};
struct DemoScriptEntry {
    const void *data;
    unsigned int id;
    unsigned int type;
};
struct Vec3R {
    float x, y, z;
};
struct RaceKartDescR {
    unsigned int character;
    const void *joint;
    unsigned char enabled;
    unsigned char f9;
};
/* Most of these are reached only through pool offsets in the asm
 * functions, so keep the linker from stripping them. */
#pragma push
#pragma force_active on
extern "C" {
extern const unsigned int clCSSceneAttract_rodata_80363D30[309] = {
    0x00000000, 0x00000000, 0xC3960000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F333333, 0x3F666666,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB,
    0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB,
    0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB,
    0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB,
    0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000,
    0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB,
    0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB,
    0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB,
    0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB,
    0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB,
    0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB,
    0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000,
    0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB,
    0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB,
    0x00000060, 0x000000FF, 0x00000000, 0x000000C8, 0x00000040, 0x00000000,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000000, 0x00000000,
};
/* The attract demo's model, camera and light files, by cut. */
extern const char *const g_attractModelFiles[29] = {
    "s01.dat",
    "s02.dat",
    "s03.dat",
    "s04.dat",
    "s05.dat",
    "s06.dat",
    "s07.dat",
    "s08.dat",
    "s09.dat",
    "s10.dat",
    "dk_01.dat",
    "dk_02.dat",
    "dk_03.dat",
    "AT_demo_cut1.dat",
    "AT_demo_cut2.dat",
    "AT_demo_cut3.dat",
    "AT_demo_cut4.dat",
    "AT_demo_cut5.dat",
    "AT_demo_cut6.dat",
    "AT_demo_cut7.dat",
    "AT_demo_cut8.dat",
    "AT_demo_cut10.dat",
    "AT_demo_cut11.dat",
    "AT_demo_cut13.dat",
    "AT_demo_cut14.dat",
    "AT_demo_cut15_1.dat",
    "AT_demo_cut15_2.dat",
    "AT_demo_cut16.dat",
    "AT_demo_cut17.dat",
};
extern const char lbl_803643DC[] = "at_sp_sales01.tpl";
extern const char lbl_803643F0[] = "at_sp_sales05.tpl";
extern const char lbl_80364404[] = "at_sp_sales06.tpl";
extern const char lbl_80364418[] = "at_sp_tech01.tpl";
extern const char lbl_8036442C[] = "at_sp_namcam.tpl";
extern const char lbl_80364440[] = "e_at_sp_sales01.tpl";
extern const char lbl_80364454[] = "e_at_sp_sales02.tpl";
extern const char lbl_80364468[] = "e_at_sp_item.tpl";
extern const char lbl_8036447C[] = "e_at_sp_comment.tpl";
extern const char lbl_80364490[] = "e_at_sp_comment2.tpl";
extern const char lbl_803644A8[] = "e_at_sp_tech01.tpl";
extern const char lbl_803644BC[] = "e_at_sp_namcam.tpl";
static const SprEntry g_attractSprites[80] = {
    {0x0, 0.0f, 0.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 96.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 288.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 384.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 192.0f, 96.0f, 96.0f},
    {0x0, 96.0f, 192.0f, 1.6e+02f, 96.0f},
    {0x0, 256.0f, 192.0f, 96.0f, 96.0f},
    {0x0, 352.0f, 192.0f, 1.6e+02f, 96.0f},
    {0x1, 0.0f, 0.0f, 334.0f, 142.0f},
    {0x1, 0.0f, 309.0f, 267.0f, 151.0f},
    {0x1, 0.0f, 142.0f, 267.0f, 167.0f},
    {0x1, 351.0f, 0.0f, 137.0f, 252.0f},
    {0x2, 0.0f, 0.0f, 512.0f, 64.0f},
    {0x2, 0.0f, 64.0f, 512.0f, 143.0f},
    {0x2, 0.0f, 215.0f, 372.0f, 73.0f},
    {0x2, 0.0f, 297.0f, 362.0f, 84.0f},
    {0x2, 512.0f, 64.0f, 163.0f, 246.0f},
    {0x2, 676.0f, 64.0f, 163.0f, 246.0f},
    {0x2, 840.0f, 64.0f, 163.0f, 246.0f},
    {0x2, 2.0f, 388.0f, 574.0f, 56.0f},
    {0x3, 0.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 70.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 140.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 210.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 280.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 350.0f, 0.0f, 1.6e+02f, 54.0f},
    {0x3, 0.0f, 64.0f, 236.0f, 54.0f},
    {0x3, 244.0f, 64.0f, 216.0f, 54.0f},
    {0x3, 0.0f, 120.0f, 45.0f, 97.0f},
    {0x3, 60.0f, 136.0f, 32.0f, 81.0f},
    {0x3, 101.0f, 136.0f, 4e+01f, 81.0f},
    {0x3, 160.5f, 120.0f, 85.0f, 85.0f},
    {0x3, 468.0f, 68.0f, 4e+01f, 4e+01f},
    {0x3, 262.0f, 121.0f, 213.0f, 48.0f},
    {0x3, 262.0f, 172.0f, 213.0f, 48.0f},
    {0x4, 650.0f, 38.0f, 41.0f, 474.0f},
    {0x4, 650.0f, 0.0f, 2.4e+02f, 32.0f},
    {0x4, 0.0f, 0.0f, 6.4e+02f, 4.8e+02f},
    {0x5, 0.0f, 0.0f, 512.0f, 128.0f},
    {0x5, 0.0f, 128.0f, 512.0f, 128.0f},
    {0x5, 0.0f, 256.0f, 176.0f, 128.0f},
    {0x5, 207.0f, 256.0f, 161.0f, 128.0f},
    {0x5, 0.0f, 384.0f, 244.0f, 128.0f},
    {0x6, 0.0f, 0.0f, 512.0f, 128.0f},
    {0x6, 0.0f, 128.0f, 512.0f, 128.0f},
    {0x6, 0.0f, 256.0f, 176.0f, 128.0f},
    {0x6, 207.0f, 256.0f, 161.0f, 128.0f},
    {0x6, 0.0f, 384.0f, 244.0f, 128.0f},
    {0x9, 0.0f, 0.0f, 512.0f, 64.0f},
    {0x7, 0.0f, 343.0f, 328.0f, 139.0f},
    {0x7, 0.0f, 181.0f, 263.0f, 149.0f},
    {0x7, 0.0f, 0.0f, 262.0f, 165.0f},
    {0x7, 285.0f, 0.0f, 135.0f, 264.0f},
    {0x8, 0.0f, 0.0f, 165.0f, 64.0f},
    {0x8, 167.0f, 0.0f, 128.0f, 64.0f},
    {0x8, 299.0f, 0.0f, 97.0f, 64.0f},
    {0x8, 399.0f, 0.0f, 112.0f, 64.0f},
    {0x8, 0.0f, 64.0f, 71.0f, 64.0f},
    {0x8, 76.0f, 64.0f, 177.0f, 64.0f},
    {0x8, 256.0f, 64.0f, 217.0f, 64.0f},
    {0x8, 0.0f, 128.0f, 275.0f, 64.0f},
    {0x8, 0.0f, 192.0f, 293.0f, 64.0f},
    {0xA, 0.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 70.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 140.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 210.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 280.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 0.0f, 64.0f, 187.0f, 54.0f},
    {0xA, 352.0f, 0.0f, 1.6e+02f, 54.0f},
    {0xA, 244.0f, 64.0f, 216.0f, 54.0f},
    {0xA, 0.0f, 120.0f, 45.0f, 97.0f},
    {0xA, 60.0f, 136.0f, 32.0f, 81.0f},
    {0xA, 101.0f, 136.0f, 4e+01f, 81.0f},
    {0xA, 160.0f, 120.0f, 85.0f, 85.0f},
    {0xA, 468.0f, 68.0f, 4e+01f, 4e+01f},
    {0xA, 244.0f, 206.0f, 268.0f, 48.0f},
    {0xA, 296.0f, 131.0f, 215.0f, 3e+01f},
    {0xB, 896.0f, 0.0f, 64.0f, 512.0f},
    {0xB, 650.0f, 0.0f, 2.4e+02f, 32.0f},
    {0xB, 0.0f, 0.0f, 6.4e+02f, 4.8e+02f},
};
static const unsigned int g_opDemoCharacters[6] = {
    0x00000000, 0x00000003, 0x00000004, 0x00000002, 0x0000000A, 0x00000008,
};
extern const char lbl_80364B28[] = "op_demo_mario_joint";
extern const char lbl_80364B3C[] = "op_demo_peach_joint";
extern const char lbl_80364B50[] = "op_demo_koopa_joint";
extern const char lbl_80364B64[] = "op_demo_wario_joint";
extern const char lbl_80364B78[] = "op_demo_monster_joint";
extern const char lbl_80364B90[] = "op_demo_pacman_joint";
extern const char lbl_80364BA8[] = "DK_demo_donkey_null_joint";
extern const char sdata_806CF750_rodata_80364BC4[] = "DK_demo_mario_null_joint";
static const CourseItemEvent kDemoItemEvents[7] = {
    {695.0f, 2, 50, 1}, {719.0f, 2, 50, 0}, {750.0f, 3, 57, 1}, {779.0f, 3, 57, 0},
    {800.0f, 4, 8, 1}, {839.0f, 4, 8, 0}, {-1.0f, -1, -1, 0},
};
static const float clCSSceneAttract_rodata_80364C50[30] = {
    240.0f, 1152.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    438.0f, -1086.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80364CC8[30] = {
    240.0f, 2176.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    438.0f, -62.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80364D40[50] = {
    440.0f, 118.0f, 240.0f, 2.2f, 2.2f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    444.0f, 125.2f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    495.0f, 208.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    508.0f, -80.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80364E08[50] = {
    440.0f, 540.0f, 240.0f, 2.2f, 2.2f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    444.0f, 532.1f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    495.0f, 445.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    508.0f, 770.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80364ED0[50] = {
    440.0f, 142.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    460.0f, 142.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    495.0f, 142.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    505.0f, -90.0f, 78.0f, 0.9f, 0.9f, -0.9075712f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80364F98[50] = {
    450.0f, 294.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    470.0f, 294.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    495.0f, 294.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    505.0f, 308.0f, -82.0f, 0.9f, 0.9f, -0.36651915f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365060[50] = {
    460.0f, 476.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    480.0f, 476.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    495.0f, 476.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    505.0f, 702.0f, -1.0f, 0.9f, 0.9f, 1.2740903f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365128[50] = {
    540.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    569.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    629.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    659.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803651F0[50] = {
    540.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    569.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    629.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    659.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803652B8[50] = {
    660.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    668.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    670.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    719.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365380[50] = {
    660.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    668.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    670.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    682.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365448[50] = {
    720.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    728.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    730.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    779.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365510[50] = {
    720.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    728.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    730.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    742.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803655D8[50] = {
    780.0f, -180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    788.0f, 108.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    790.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    839.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803656A0[50] = {
    780.0f, -180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    788.0f, 108.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    790.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    802.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365768[50] = {
    840.0f, -180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f,
    848.0f, 108.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f,
    850.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f,
    899.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365830[50] = {
    840.0f, -180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 0.0f,
    848.0f, 108.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f,
    850.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f,
    862.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803658F8[50] = {
    900.0f, 320.0f, 126.0f, 1.3f, 1.3f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    915.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1070.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1079.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803659C0[60] = {
    973.0f, 151.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    983.0f, 151.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    988.0f, 151.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    993.0f, 151.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1079.0f, 151.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365AB0[60] = {
    978.0f, 297.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    988.0f, 297.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    993.0f, 297.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    998.0f, 297.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1079.0f, 297.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365BA0[60] = {
    983.0f, 409.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    993.0f, 409.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    998.0f, 409.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1003.0f, 409.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1079.0f, 409.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365C90[60] = {
    988.0f, 513.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    998.0f, 513.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1003.0f, 513.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1008.0f, 513.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1079.0f, 513.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365D80[40] = {
    1080.0f, 317.0f, 244.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1110.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1379.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365E20[50] = {
    1109.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    1110.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1140.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1170.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365EE8[30] = {
    1080.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1379.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365F60[30] = {
    1080.0f, 320.0f, 76.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1379.0f, 320.0f, 76.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80365FD8[120] = {
    1158.0f, 734.0f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1163.0f, 504.0f, 286.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1171.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1176.0f, 136.0f, 360.0f, 1.0f, 1.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1181.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1235.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1240.0f, 136.0f, 360.0f, 1.0f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1245.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1320.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1328.0f, 152.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1340.0f, -414.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803661B8[120] = {
    1179.0f, 866.0f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1184.0f, 630.0f, 286.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1192.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1197.0f, 252.0f, 360.0f, 1.0f, 1.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1202.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1235.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1240.0f, 252.0f, 360.0f, 1.0f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1245.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1320.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1328.0f, 268.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1340.0f, -298.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80366398[120] = {
    1199.0f, 916.0f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1204.0f, 732.0f, 286.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1212.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1217.0f, 438.0f, 360.0f, 1.0f, 1.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1222.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1235.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1240.0f, 438.0f, 360.0f, 1.0f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1245.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1320.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1328.0f, 454.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1340.0f, -112.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80366578[50] = {
    1380.0f, -292.0f, 212.0f, 1.8f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1390.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1529.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1539.0f, 800.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_80366640[40] = {
    1400.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    1404.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1415.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803666E0[50] = {
    1389.0f, 966.0f, 284.0f, 1.8f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1399.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1529.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1539.0f, -180.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const float clCSSceneAttract_rodata_803667A8[40] = {
    1400.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    1404.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1415.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const DemoScriptEntry kSprTracksEnCard[27] = {
    {clCSSceneAttract_rodata_80364C50, 0x00000000, 0x00000000},
    {clCSSceneAttract_rodata_80364C50, 0x00000002, 0x00000001},
    {clCSSceneAttract_rodata_80364CC8, 0x00000001, 0x00000000},
    {clCSSceneAttract_rodata_80364CC8, 0x00000003, 0x00000001},
    {clCSSceneAttract_rodata_80364D40, 0x00000004, 0x00000000},
    {clCSSceneAttract_rodata_80364D40, 0x00000006, 0x00000001},
    {clCSSceneAttract_rodata_80364E08, 0x00000005, 0x00000000},
    {clCSSceneAttract_rodata_80364E08, 0x00000007, 0x00000001},
    {clCSSceneAttract_rodata_80365128, 0x0000000C, 0x00000000},
    {clCSSceneAttract_rodata_803652B8, 0x0000000A, 0x00000000},
    {clCSSceneAttract_rodata_80365380, 0x0000000A, 0x00000003},
    {clCSSceneAttract_rodata_80365448, 0x00000009, 0x00000000},
    {clCSSceneAttract_rodata_80365510, 0x00000009, 0x00000003},
    {clCSSceneAttract_rodata_803655D8, 0x00000008, 0x00000000},
    {clCSSceneAttract_rodata_803656A0, 0x00000008, 0x00000003},
    {clCSSceneAttract_rodata_80365768, 0x0000000B, 0x00000000},
    {clCSSceneAttract_rodata_80365830, 0x0000000B, 0x00000003},
    {clCSSceneAttract_rodata_803658F8, 0x0000000D, 0x00000000},
    {clCSSceneAttract_rodata_80365EE8, 0x00000010, 0x00000000},
    {clCSSceneAttract_rodata_80365F60, 0x00000013, 0x00000000},
    {clCSSceneAttract_rodata_80365D80, 0x00000011, 0x00000000},
    {clCSSceneAttract_rodata_80365E20, 0x00000012, 0x00000001},
    {clCSSceneAttract_rodata_80366578, 0x0000000E, 0x00000000},
    {clCSSceneAttract_rodata_80366640, 0x0000000E, 0x00000003},
    {clCSSceneAttract_rodata_803666E0, 0x0000000F, 0x00000000},
    {clCSSceneAttract_rodata_803667A8, 0x0000000F, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const DemoScriptEntry kSprTracksEnNoCard[18] = {
    {clCSSceneAttract_rodata_80364C50, 0x00000000, 0x00000000},
    {clCSSceneAttract_rodata_80364C50, 0x00000002, 0x00000001},
    {clCSSceneAttract_rodata_80364CC8, 0x00000001, 0x00000000},
    {clCSSceneAttract_rodata_80364CC8, 0x00000003, 0x00000001},
    {clCSSceneAttract_rodata_80364D40, 0x00000004, 0x00000000},
    {clCSSceneAttract_rodata_80364D40, 0x00000006, 0x00000001},
    {clCSSceneAttract_rodata_80364E08, 0x00000005, 0x00000000},
    {clCSSceneAttract_rodata_80364E08, 0x00000007, 0x00000001},
    {clCSSceneAttract_rodata_80365128, 0x0000000C, 0x00000000},
    {clCSSceneAttract_rodata_803652B8, 0x0000000A, 0x00000000},
    {clCSSceneAttract_rodata_80365380, 0x0000000A, 0x00000003},
    {clCSSceneAttract_rodata_80365448, 0x00000009, 0x00000000},
    {clCSSceneAttract_rodata_80365510, 0x00000009, 0x00000003},
    {clCSSceneAttract_rodata_803655D8, 0x00000008, 0x00000000},
    {clCSSceneAttract_rodata_803656A0, 0x00000008, 0x00000003},
    {clCSSceneAttract_rodata_80365768, 0x0000000B, 0x00000000},
    {clCSSceneAttract_rodata_80365830, 0x0000000B, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const DemoScriptEntry kSprTracksJpCard[31] = {
    {clCSSceneAttract_rodata_80364C50, 0x00000026, 0x00000000},
    {clCSSceneAttract_rodata_80364C50, 0x0000002B, 0x00000001},
    {clCSSceneAttract_rodata_80364CC8, 0x00000027, 0x00000000},
    {clCSSceneAttract_rodata_80364CC8, 0x0000002C, 0x00000001},
    {clCSSceneAttract_rodata_80364ED0, 0x00000028, 0x00000000},
    {clCSSceneAttract_rodata_80364ED0, 0x0000002D, 0x00000001},
    {clCSSceneAttract_rodata_80364F98, 0x00000029, 0x00000000},
    {clCSSceneAttract_rodata_80364F98, 0x0000002E, 0x00000001},
    {clCSSceneAttract_rodata_80365060, 0x0000002A, 0x00000000},
    {clCSSceneAttract_rodata_80365060, 0x0000002F, 0x00000001},
    {clCSSceneAttract_rodata_803651F0, 0x00000030, 0x00000000},
    {clCSSceneAttract_rodata_803652B8, 0x00000033, 0x00000000},
    {clCSSceneAttract_rodata_80365380, 0x00000033, 0x00000003},
    {clCSSceneAttract_rodata_80365448, 0x00000032, 0x00000000},
    {clCSSceneAttract_rodata_80365510, 0x00000032, 0x00000003},
    {clCSSceneAttract_rodata_803655D8, 0x00000031, 0x00000000},
    {clCSSceneAttract_rodata_803656A0, 0x00000031, 0x00000003},
    {clCSSceneAttract_rodata_80365768, 0x00000034, 0x00000000},
    {clCSSceneAttract_rodata_80365830, 0x00000034, 0x00000003},
    {clCSSceneAttract_rodata_803659C0, 0x00000035, 0x00000000},
    {clCSSceneAttract_rodata_80365AB0, 0x00000036, 0x00000000},
    {clCSSceneAttract_rodata_80365BA0, 0x00000037, 0x00000000},
    {clCSSceneAttract_rodata_80365C90, 0x00000038, 0x00000000},
    {clCSSceneAttract_rodata_80365FD8, 0x00000039, 0x00000000},
    {clCSSceneAttract_rodata_803661B8, 0x0000003A, 0x00000000},
    {clCSSceneAttract_rodata_80366398, 0x0000003B, 0x00000000},
    {clCSSceneAttract_rodata_80366578, 0x0000003C, 0x00000000},
    {clCSSceneAttract_rodata_80366640, 0x0000003C, 0x00000003},
    {clCSSceneAttract_rodata_803666E0, 0x0000003D, 0x00000000},
    {clCSSceneAttract_rodata_803667A8, 0x0000003D, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const DemoScriptEntry kSprTracksJpNoCard[30] = {
    {clCSSceneAttract_rodata_80364C50, 0x00000026, 0x00000000},
    {clCSSceneAttract_rodata_80364C50, 0x0000002B, 0x00000001},
    {clCSSceneAttract_rodata_80364CC8, 0x00000027, 0x00000000},
    {clCSSceneAttract_rodata_80364CC8, 0x0000002C, 0x00000001},
    {clCSSceneAttract_rodata_80364ED0, 0x00000028, 0x00000000},
    {clCSSceneAttract_rodata_80364ED0, 0x0000002D, 0x00000001},
    {clCSSceneAttract_rodata_80364F98, 0x00000029, 0x00000000},
    {clCSSceneAttract_rodata_80364F98, 0x0000002E, 0x00000001},
    {clCSSceneAttract_rodata_80365060, 0x0000002A, 0x00000000},
    {clCSSceneAttract_rodata_80365060, 0x0000002F, 0x00000001},
    {clCSSceneAttract_rodata_803652B8, 0x00000033, 0x00000000},
    {clCSSceneAttract_rodata_80365380, 0x00000033, 0x00000003},
    {clCSSceneAttract_rodata_80365448, 0x00000032, 0x00000000},
    {clCSSceneAttract_rodata_80365510, 0x00000032, 0x00000003},
    {clCSSceneAttract_rodata_803655D8, 0x00000031, 0x00000000},
    {clCSSceneAttract_rodata_803656A0, 0x00000031, 0x00000003},
    {clCSSceneAttract_rodata_80365768, 0x00000034, 0x00000000},
    {clCSSceneAttract_rodata_80365830, 0x00000034, 0x00000003},
    {clCSSceneAttract_rodata_803659C0, 0x00000035, 0x00000000},
    {clCSSceneAttract_rodata_80365AB0, 0x00000036, 0x00000000},
    {clCSSceneAttract_rodata_80365BA0, 0x00000037, 0x00000000},
    {clCSSceneAttract_rodata_80365C90, 0x00000038, 0x00000000},
    {clCSSceneAttract_rodata_80365FD8, 0x00000039, 0x00000000},
    {clCSSceneAttract_rodata_803661B8, 0x0000003A, 0x00000000},
    {clCSSceneAttract_rodata_80366398, 0x0000003B, 0x00000000},
    {clCSSceneAttract_rodata_80366578, 0x0000003C, 0x00000000},
    {clCSSceneAttract_rodata_80366640, 0x0000003C, 0x00000003},
    {clCSSceneAttract_rodata_803666E0, 0x0000003D, 0x00000000},
    {clCSSceneAttract_rodata_803667A8, 0x0000003D, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const unsigned int kCoinSoundTable[40] = {
    0xC2807454, 0x00000000, 0xBFC2233A, 0x00000000, 0xC241E666, 0x00000000, 0xC186F41F, 0x00000000, 0xC200FAE1, 0x00000000, 0xBFC2233A, 0x00000000, 0xC178999A, 0x00000000, 0xC186F41F, 0x00000000, 0x3E5BF488, 0x00000000, 0xBFC2233A, 0x00000000, 0x41838EBF, 0x00000000, 0xC186F41F, 0x00000000, 0x420A629C, 0x00000000, 0xBFC2233A, 0x00000000, 0x424964F7, 0x00000000, 0xC186F41F, 0x00000000, 0x42852831, 0x00000000, 0xBFC2233A, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
};
static const Vec3f kTitleCamEye = { 0.0f, 0.0f, 1.0f };
static const Vec3f kTitleCamUp = { 0.0f, 1.0f, 0.0f };
static const Vec3f kTitleCamTarget = { 0.0f, 0.0f, 0.0f };
static const Vec3f kNintendoCamEye = { 0.0f, 0.0f, 1.0f };
static const Vec3f kNintendoCamUp = { 0.0f, 1.0f, 0.0f };
static const Vec3f kNintendoCamTarget = { 0.0f, 0.0f, 0.0f };
static const Vec3f kNamcoCamEye = { 0.0f, 0.0f, 1.0f };
static const Vec3f kNamcoCamUp = { 0.0f, 1.0f, 0.0f };
static const Vec3f kNamcoCamTarget = { 0.0f, 0.0f, 0.0f };
static const float kPairPositions[10] = {
    20.0f, 30.0f, 320.0f, 40.0f, 560.0f, 20.0f, 10.0f, 440.0f, 580.0f, 450.0f,
};
static const float kPairStartTimes[5] = {
    6.0f, 8.0f, 10.0f, 5.0f, 7.0f,
};
static const DemoPhase g_salesCameraKeys[10] = {
    {200.0f, 0},
    {100.0f, 1},
    {120.0f, 2},
    {60.0f, 3},
    {60.0f, 4},
    {60.0f, 5},
    {240.0f, 6},
    {300.0f, 7},
    {180.0f, 8},
    {240.0f, 9},
};
static const char lbl_80366ED8[] = "DN_stadium_short_a.dat";
/* the characters of the two demo karts */
static const int kDemoKartCharas[2] = {6, 0};
/* the logo quad's width and height */
static const float kLogoSize[2] = {269.0f, 16.0f};
/* the logo quads' material colour (white; the alpha is the fade) */
static const GXColorB kNintendoLogoColor = {0xFF, 0xFF, 0xFF, 0};
static const GXColorB kNamcoLogoColor = {0xFF, 0xFF, 0xFF, 0};
static const PairPos kPairPos = {320.0f, -50.0f};
/* two frame clear colours, RGB */
static const unsigned char kClearColors[8] = {0, 0, 0, 255, 255, 255, 0, 0};
static const CourseModeInfo g_salesPages[21] = {
    {0x1, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut0"},
    {0x78, 0xD, 1, 0, {0, 0}, 0x0, 0x0, "cut1"},
    {0x78, 0xE, 1, 0, {0, 0}, 0x0, 0x0, "cut2"},
    {0x78, 0xF, 1, 0, {0, 0}, 0x0, 0x0, "cut3"},
    {0xF0, 0x10, 1, 1, {0, 0}, 0xF0, 0x0, "cut4"},
    {0x78, 0x11, 1, 1, {0, 0}, 0x0, 0x0, "cut5"},
    {0xB4, 0x12, 1, 1, {0, 0}, 0xB4, 0x0, "cut6"},
    {0xF0, 0x13, 1, 1, {0, 0}, 0xAF, 0x0, "cut7"},
    {0xD2, 0x14, 1, 1, {0, 0}, 0xB4, 0x0, "cut8"},
    {0x59, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut9"},
    {0x3C, 0x15, 0, 0, {0, 0}, 0x0, 0x1, "cut10"},
    {0x78, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut11"},
    {0xB4, 0x16, 0, 0, {0, 0}, 0x0, 0x1, "cut12"},
    {0x78, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut13"},
    {0x78, 0x17, 1, 1, {0, 0}, 0x0, 0x0, "cut14"},
    {0xB4, 0x18, 1, 1, {0, 0}, 0x0, 0x0, "cut15"},
    {0x5A, 0x19, 1, 1, {0, 0}, 0x0, 0x0, "cut16"},
    {0x96, 0x1A, 1, 1, {0, 0}, 0x0, 0x0, "cut17"},
    {0xF0, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut18"},
    {0xF0, 0x1B, 1, 1, {0, 0}, 0xF0, 0x0, "cut19"},
    {0xBE, 0x1C, 0, 0, {0, 0}, 0x0, 0x0, "cut20"},
};
static const RaceKartDescR g_salesKarts[11] = {
    {0x00000000, "chara_mario_null_joint", 1, 1},
    {0x00000003, "chara_peach_null_joint", 1, 1},
    {0x00000006, "chara_donkey_null_joint", 1, 1},
    {0x00000008, "chara_pacman_null_joint", 1, 1},
    {0x0000000A, "chara_monster_null_joint", 1, 1},
    {0x00000007, "chara_yoshi_null_joint", 1, 0},
    {0x00000002, "chara_wario_null_joint", 0, 1},
    {0x00000001, "chara_luigi_null_joint", 0, 1},
    {0x00000005, "chara_kinopio_null_joint", 0, 1},
    {0x0000000C, "chara_mamechi_null_joint", 0, 1},
    {0x0000000B, "chara_waluigi_null_joint", 0, 1},
};
static const int g_salesSpriteIds[48] = {
    0x000000D3, 0x00000139, 0x000000D4, 0x000000D7, 0x000000D8, 0x000000D6, 0x000000D1, 0x000000CF, 0x000000CE, 0x0000012D, 0x000000D0, 0x0000012C, 0x0000012E, 0x0000012F, 0x00000130, 0x000000D2, 0x00000131, 0x00000132, 0x00000133, 0x00000134, 0x00000135, 0x00000136, 0x00000137, 0x00000138, 0x000000D3, 0x00000139, 0x000000D4, 0x000000D7, 0x000000D8, 0x000000D6, 0x000000D1, 0x000000CF, 0x000000CE, 0x0000012D, 0x000000D0, 0x0000012C, 0x0000012E, 0x0000012F, 0x00000130, 0x000000D2, 0x00000131, 0x00000132, 0x00000133, 0x00000134, 0x00000135, 0x00000136, 0x00000137, 0x00000138,
};
static const Vec3R kSales2ZeroPos = {0.0f, 0.0f, 0.0f};
static const Vec3R kSales2CamEye = {0.0f, 0.0f, -1.0f};
static const Vec3R kSales2CamTarget = {0.0f, 0.0f, 0.0f};
static inline TextPanelIds TextPanelSpriteIds() {
    TextPanelIds ids = {{316, 314, 218, 217}};
    return ids;
}
static const unsigned int lbl_80367378[48] = {
    0x43D90000, 0x42180000, 0x44028000, 0x42340000, 0x43DF0000, 0x42180000,
    0x43F70000, 0x42240000, 0x43D90000, 0x42180000, 0x44028000, 0x42340000,
    0x43D98000, 0x42140000, 0x44098000, 0x424C0000, 0x43D90000, 0x42180000,
    0x44028000, 0x42340000, 0x43DD8000, 0x42140000, 0x4409C000, 0x42300000,
    0x43DB0000, 0x42280000, 0x440D4000, 0x42400000, 0x43D98000, 0x42200000,
    0x43F08000, 0x42300000, 0x43DB0000, 0x42300000, 0x440C0000, 0x423C0000,
    0x43DA0000, 0x42240000, 0x4408C000, 0x42380000, 0x43DA8000, 0x42200000,
    0x440F0000, 0x42380000, 0x43DA0000, 0x42240000, 0x440CC000, 0x42380000,
};
extern const char lbl_80367438[] = "NINTENDO";
extern const char lbl_80367444[] = "PLAYDEMOSALES2";
extern const char lbl_80367454[] = "NINTENDO_LOGO";
extern const char lbl_80367464[] = "BNG_NAME";
extern const char lbl_80367470[] = "NAMCO_LOGO";
extern const char lbl_8036747C[] = "BNG_LOGO";
extern const AttractStep g_attractStatusEntries[12] = {
    {11, 0, 0},
    {10, 0, 0},
    {13, 0, 0},
    {12, 0, 0},
    {9, 0, 1},
    {5, 180, 1},
    {3, 0, 1},
    {5, 180, 1},
    {8, 0, 1},
    {14, 0, 1},
    {6, 600, 1},
    {16, 0, 0},
};
/* lbl_80367518: clCSSceneAttract (RTTI name, emitted by the compiler) */
/* lbl_8036752C: clSceneInterface (RTTI name, emitted by the compiler) */
/* lbl_80367768: clCSPartsTitle (RTTI name, emitted by the compiler) */
/* lbl_80367778: clCSSceneAttract::clTaskInterface (RTTI name, emitted by the compiler) */
/* lbl_8036779C: clCSPartsRanking (RTTI name, emitted by the compiler) */
/* lbl_803677E4: clCSPartsNamco (RTTI name, emitted by the compiler) */
/* lbl_803677F4: clCSPartsNintendo (RTTI name, emitted by the compiler) */
/* sdata_806CF750_rodata_80367808: teSingleton<clMenuInput>, clMenuInput (RTTI name, emitted by the compiler) */
/* sdata_806CF750_rodata_80367830: clCSPartsSales, clACamera (RTTI name, emitted by the compiler) */
/* lbl_8036784C: clCamera (RTTI name, emitted by the compiler) */
/* lbl_80367858: clCSPartsKart (RTTI name, emitted by the compiler) */
/* lbl_80367868: clItemBoxResponder (RTTI name, emitted by the compiler) */
/* lbl_8036787C: clCSPartsExplain (RTTI name, emitted by the compiler) */
/* lbl_80367890: clCSPartsNamcam (RTTI name, emitted by the compiler) */
/* lbl_803678A0: clCSPartsNamcam2 (RTTI name, emitted by the compiler) */
/* lbl_803678B4: clCSPartsRogo2 (RTTI name, emitted by the compiler) */
/* lbl_803678C4: clCSPartsSales2 (RTTI name, emitted by the compiler) */
}
#pragma pop
