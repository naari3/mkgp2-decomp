#include "game/FlowCardCheckPages_private.h"

static int kDateGrp0[] = {0x151};
static int kDateGrp1[] = {0x152};
static int kDateGrp2a[] = {0x166};
static int kDateGrp3a[] = {0x163};
static int kDateGrp2b[] = {0x165};
static int kDateGrp3b[] = {0x164};
static int kDateGrp4[] = {0x162};
static int kDateGrp5[] = {0x161};
static int kItemGrp0[] = {0x151};
static int kItemGrp1[] = {0x153};
static int kItemGrp2[] = {0x17};
static int kItemGrp3[] = {0x15};
static int kItemGrp4[] = {0x16};
static int kCharaGrp0[] = {0x151};
static int kCharaGrp1[] = {0x153};
static int kCharaGrp2[] = {0x17};
static int kCharaGrp3[] = {0x15};
static int kCharaGrp4[] = {0x16};
static int kCharaGrp5[] = {0x15F};
static int kCharaGrp6[] = {0x15E};
static int kCharaGrp7[] = {0x15E};
static int kCharaGrp8[] = {0x15E};
static int kCharaGrp9[] = {0x15E};
static int kCharaGrp10[] = {0x15E};
static int kGPGrp0[] = {0x151};
static int kGPGrp1[] = {0x15D};
static int kGPGrp2[] = {0x158};
static int kGPGrp3[] = {0x15C};
static int kGPGrp4[] = {0x156};
static int kGPGrp5[] = {0x155};
static int kGPGrp6[] = {0x159};
static int kGPGrp7[] = {0x157};
static int kGPGrp8a[] = {0x15B};
static int kGPGrp8b[] = {0x15A};
static int kBattleGrp0[] = {0x151};
static int kBattleGrp1[] = {0x154};
static int kBattleGrp2[] = {0x18};

extern "C" const Vec2 lbl_806DB780;
extern "C" const float lbl_806DB7A0;
extern "C" const float lbl_806DB7AC;
extern "C" const char lbl_806DB7F8[4];
extern "C" const char lbl_806DB818[5];
extern "C" const char lbl_806DB788[];
extern "C" const char lbl_806DB790[];
extern "C" const char lbl_806DB798[];
/* Text resource of each card check page kind (the first .data of the file). */
extern "C" const char *FlowCardCheck_nm2_data_804EE3A8[3] = {
    lbl_806DB788, lbl_806DB790, lbl_806DB798
};
#define kCCNames FlowCardCheck_nm2_data_804EE3A8

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct kPageTables_Pool {
    int i_000[45];
    float f_0B4;
    char s_0B8[12];
    int i_0C4;
    float f_0C8;
    char s_0CC[8];
    float f_0D4[4];
    char s_0E4[8];
    char s_0EC[8];
    float f_0F4;
    int i_0F8[2];
    float f_100;
    char s_104[8];
    float f_10C[4];
    char s_11C[8];
    char s_124[8];
    float f_12C;
    int i_130[2];
    float f_138;
    char s_13C[8];
    float f_144[4];
    char s_154[8];
    char s_15C[8];
    float f_164;
    int i_168[2];
    float f_170;
    char s_174[8];
    float f_17C[4];
    char s_18C[8];
    char s_194[8];
    float f_19C;
    int i_1A0[2];
    float f_1A8;
    char s_1AC[8];
    float f_1B4[4];
    char s_1C4[8];
    char s_1CC[8];
    float f_1D4;
    int i_1D8[2];
    float f_1E0;
    char s_1E4[8];
    float f_1EC[4];
    char s_1FC[8];
    char s_204[8];
    float f_20C;
    int i_210[2];
    float f_218;
    char s_21C[8];
    float f_224[4];
    char s_234[8];
    char s_23C[8];
    float f_244;
    int i_248[2];
    float f_250;
    char s_254[8];
    float f_25C[4];
    char s_26C[8];
    char s_274[8];
    float f_27C;
    int i_280[2];
    float f_288;
    char s_28C[8];
    float f_294[4];
    char s_2A4[8];
    char s_2AC[8];
    float f_2B4;
    int i_2B8[2];
    float f_2C0;
    char s_2C4[8];
    float f_2CC[4];
    char s_2DC[8];
    char s_2E4[8];
    float f_2EC;
    int i_2F0[2];
    float f_2F8;
    char s_2FC[8];
    float f_304[4];
    char s_314[8];
    char s_31C[8];
    float f_324;
    int i_328[2];
    float f_330;
    char s_334[8];
    float f_33C[4];
    char s_34C[8];
    char s_354[8];
    float f_35C;
    int i_360[2];
    float f_368[12];
    int i_398[2];
    float f_3A0[12];
    int i_3D0[2];
    float f_3D8[12];
    int i_408[2];
    float f_410[12];
    int i_440[2];
    float f_448[12];
    int i_478[2];
    float f_480[12];
} kPageTables_Pool;
static const kPageTables_Pool kPageTables = {
    { 0, 0, 0, 96, 255, 0, 200, 64, 0, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255, 0, 96, 255 },
    1.0f,
    "?333?fff",
    0,
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    500.0f,
    "B\205UVDz",
    { 66.66667f, 2000.0f, 66.66667f, 3000.0f },
    "B\205UVEz",
    "B\205UVE\234@",
    66.66667f,
    { 0, 0 },
    { 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    { 0, 0 },
    { 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    { 0, 0 },
    { 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    { 0, 0 },
    { 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    { 0, 0 },
    { 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    { 0, 0 },
    { 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f }
};
static const int kCards[5][12] = {{0x00000006, 0x00000002, 0x00000001, 0x00000000, 0x00000007, 0x00000003, 0x0000000B, 0x00000008, 0x0000000A, 0x00000009, 0x0000000D, 0x0000000C}, {0x00000004, 0x00000005, 0x0000002A, 0x0000000F, 0x0000001E, 0x0000000E, 0x00000016, 0x00000017, 0x0000002C, 0x0000001B, 0x0000002B, 0x0000003B}, {0x00000026, 0x00000028, 0x00000027, 0x0000003A, 0x00000025, 0x00000010, 0x00000029, 0x0000002D, 0x00000013, 0x00000019, 0x0000001D, 0x00000014}, {0x00000018, 0x0000001F, 0x00000023, 0x00000022, 0x00000021, 0x00000012, 0x0000001C, 0x00000020, 0x00000015, 0x00000024, 0x0000001A, 0x00000011}, {0x0000002E, 0x00000036, 0x00000030, 0x00000032, 0x00000035, 0x00000039, 0x00000037, 0x00000038, 0x00000031, 0x00000034, 0x0000002F, 0x00000033}};
static const Vec2 kDateTabA[6] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {339.0f, 286.0f}, {452.0f, 285.0f}, {339.0f, 378.0f}, {452.0f, 378.0f}};
static const Vec2 kDateTextPos[12] = {{398.0f, 100.0f}, {34.0f, 100.0f}, {82.0f, 178.0f}, {82.0f, 274.0f}, {82.0f, 369.0f}, {294.0f, 178.0f}, {455.0f, 104.0f}, {78.0f, 146.0f}, {78.0f, 242.0f}, {78.0f, 337.0f}, {290.0f, 146.0f}, {448.0f, 335.0f}};
static const Vec2 kItemGrpPos[7] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {34.0f, 164.0f}, {600.0f, 164.0f}, {86.0f, 154.0f}, {86.0f, 154.0f}, {86.0f, 154.0f}};
static const Vec2 kItemTextPos[8] = {{398.0f, 100.0f}, {33.0f, 99.0f}, {455.0f, 104.0f}, {203.0f, 103.0f}, {125.0f, 328.0f}, {325.0f, 332.0f}, {325.0f, 354.0f}, {325.0f, 376.0f}};
static const float kItemX[12] = {86.0f, 128.0f, 170.0f, 212.0f, 254.0f, 296.0f, 338.0f, 380.0f, 422.0f, 464.0f, 506.0f, 548.0f};
static const float kItemY[5] = {154.0f, 185.0f, 216.0f, 247.0f, 278.0f};
static const Vec2 kCharaGrpPos[11] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {173.0f, 146.0f}, {471.0f, 146.0f}, {173.0f, 208.0f}, {471.0f, 208.0f}, {173.0f, 271.0f}, {471.0f, 271.0f}, {-640.0f, -480.0f}, {-640.0f, -480.0f}, {-640.0f, -480.0f}};
static const Vec2 kCharaTextPos[8] = {{398.0f, 100.0f}, {33.0f, 99.0f}, {455.0f, 104.0f}, {296.0f, 103.0f}, {125.0f, 328.0f}, {325.0f, 332.0f}, {325.0f, 354.0f}, {325.0f, 376.0f}};
static const int kCharaTabA[2][6][2] = {{{0x00001D23, 0x00001D24}, {0x00001D27, 0x00001ECD}, {0x00001D2F, 0x00001ECD}, {0x00001D2C, 0x00001ECD}, {0x00001D2D, 0x00001ECD}, {0x00001D26, 0x00001ECD}}, {{0x00001D2E, 0x00001ECD}, {0x00001D28, 0x00001ECD}, {0x00001D25, 0x00001D2B}, {0x00001D29, 0x00001ECD}, {0x00001D2A, 0x00001ECD}, {0x00001ECD, 0x00001ECD}}};
static const int kCharaGroups[2][6] = {{0x00000000, 0x00000003, 0x00000004, 0x00000005, 0x00000002, 0x0000000B}, {0x00000006, 0x00000007, 0x00000008, 0x0000000A, 0x0000000C, 0xFFFFFFFF}};
static const float kCharaY[3] = {146.0f, 208.0f, 271.0f};
static const int kCharaParams[5] = {0x000013B9, 0x000013BA, 0x000013BB, 0x000013BC, 0x000013BD};
static const Vec2 kGPGrpPos[9] = {{320.0f, 250.0f}, {176.0f, 160.0f}, {465.0f, 160.0f}, {176.0f, 228.0f}, {465.0f, 228.0f}, {176.0f, 296.0f}, {465.0f, 296.0f}, {176.0f, 364.0f}, {465.0f, 364.0f}};
static const Vec2 kGPTextPos[4] = {{398.0f, 100.0f}, {32.0f, 99.0f}, {230.0f, 99.0f}, {455.0f, 104.0f}};
static const Vec2 kGPHandlePos[2] = {{320.0f, 250.0f}, {40.0f, 102.0f}};
static const int kGPRankParams[4][2] = {{0x15D7, 0x2467}, {0x15D8, 0x2469}, {0x15D9, 0x246B}, {0x15DA, 0x246D}};
static const int kGPCupAnim[8] = {0x15DB, 0x15DD, 0x15DF, 0x15E1, 0x15E3, 0x15E5, 0x15E7, 0x15E9};
static const int kGPCupIds[8] = {7, 1, 8, 2, 3, 4, 5, 6};
static const Vec2 kBattleGrpPos[3] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {-640.0f, -240.0f}};
static const Vec2 kBattleTextPos[7] = {{398.0f, 100.0f}, {33.0f, 99.0f}, {54.0f, 380.0f}, {213.0f, 380.0f}, {366.0f, 380.0f}, {512.0f, 380.0f}, {455.0f, 104.0f}};

#define kDateGrpPos kDateTabA
#define kCharaFrames kCharaTabA

static inline int CardRes(PlayerData *pd, int i) {
    return Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(pd, kCards[i / 12][i % 12]), 0);
}

#include "game/SpriteAnimTraversal_private.h"

extern "C" unsigned char SpriteAnim_Sample(Sprite *s, int key, SpriteAnimSample *out);

inline void clFlowCCItem::PositionSelection() {
    float x = kItemX[cursorColumn];
    float y = kItemY[cursorRow];
    { Sprite *sprite = *grp[4]; sprite->x = x; sprite->y = y; }
    { Sprite *sprite = *grp[5]; sprite->x = x; sprite->y = y; }
    { Sprite *sprite = *grp[6]; sprite->x = x; sprite->y = y; }
    SpriteHandle_SetPos(handle, lbl_806DB834, y);
}

static inline void ProcessItemInput(clFlowCCItem *page) {
    int delta = input_state()->dir;
    page->Select(delta);
    if (delta != 0) UiSE_CursorMove();
}

static inline void SetCharaGroupFrame(Sprite **group, const int &which, int index) {
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x1D23, kCharaFrames[which][index][0]);
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x1D24, kCharaFrames[which][index][1]);
}

static inline void SetSpecialCharaCards(Sprite **group, int res) {
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x13B9, res);
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x13BA, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x13BB, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x13BC, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(group, 0x13BD, 0x1ECD);
}

static inline void ResolveCharaCardResource(int &res, PlayerData *pd, int id, int j) {
    res = 0x1422;
    int unlocked = ItemUnlock_Get(id, j + 1);
    if (pd->unlockFlags[unlocked] == 1) res = (short)Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(pd, unlocked), 0);
}

static inline void SetCharaGroupForPlayer(Sprite ***groups, int slot, const int &which, int index, PlayerData *pd) {
    int id = kCharaGroups[which][index];
    Sprite **group = groups[slot];
    unsigned char special = (which == 1 && index == 5) || id < 0;
    if (!special) {
        int res;
        for (int j = 0; j < 5; j++) {
            ResolveCharaCardResource(res, pd, id, j);
            SpriteAnimParamBlock_SetAnimParamCached(group, kCharaParams[j], res);
        }
    } else {
        int res = 0x1422;
        if (pd->unlockFlags[ItemUnlock_Get(0, 0)] == 1) res = 0x140A;
        SetSpecialCharaCards(group, res);
    }
    SetCharaGroupFrame(group, which, index);
}

static inline void SetCharaGroup(Sprite ***groups, int slot, const int &which, int index) {
    PlayerData *pd = &g_playerData;
    SetCharaGroupForPlayer(groups, slot, which, index, pd);
}

static inline void SetPageCharaGroup(clFlowCCCharaItem *page, int index) {
    int id = kCharaGroups[page->which][index];
    Sprite **group = page->grp[index + 2];
    unsigned char special = (page->which == 1 && index == 5) || id < 0;
    PlayerData *pd = &g_playerData;
    if (!special) {
        int res;
        for (int j = 0; j < 5; j++) {
            ResolveCharaCardResource(res, pd, id, j);
            SpriteAnimParamBlock_SetAnimParamCached(group, kCharaParams[j], res);
        }
    } else {
        int res = 0x1422;
        if (pd->unlockFlags[ItemUnlock_Get(0, 0)] == 1) res = 0x140A;
        SetSpecialCharaCards(group, res);
    }
    SetCharaGroupFrame(group, page->which, index);
}

static inline int CharaCardCount(int which) {
    int max = 30;
    if (kCharaGroups[which][5] == -1) max = 26;
    return max;
}

static inline void PositionOffsetText(TextMgr *text, const Vec2 &position, float offset, float slide) {
    float x = offset + position.x;
    TexMgr_SetPos(text, x + slide, position.y);
}


clFlowCCDate::clFlowCCDate() : datePage(1), dateMode(1), leverLatched(0), flashTimer(0), indicator(0) {
    int i;
    indicator = new clIndicator(0x75, 0x4A, 0x1875, 0x1875, 6);
    SpritePairOwner_SetFrontPos(indicator, lbl_806DB85C, lbl_806DB860);
    SpritePairOwner_SetBackPos(indicator, lbl_806DB85C, lbl_806DB864);
    SpritePairOwner_SetFrontHandlePos(indicator, lbl_806DB868, lbl_806DB86C);
    SpritePairOwner_SetBackHandlePos(indicator, lbl_806DB868, lbl_806DB870);
    SpritePairOwner_Reset(indicator);
    SpritePairOwner_FadeIn(indicator);
    grp[0] = 0; grp[1] = 0; grp[2] = 0;
    grp[3] = 0; grp[4] = 0; grp[5] = 0;
    PlayerData *pd = &g_playerData;
    datePage = pd->camera;
    dateMode = pd->live;
    SpriteGroup_CreateOrInit(&grp[0], kDateGrp0, 0, kDateGrpPos[0].x, kDateGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kDateGrp1, 0, kDateGrpPos[1].x, kDateGrpPos[1].y);
    if (datePage == 1) {
        SpriteGroup_CreateOrInit(&grp[2], kDateGrp2a, 0, kDateGrpPos[2].x, kDateGrpPos[2].y);
        SpriteGroup_CreateOrInit(&grp[3], kDateGrp3a, 0, kDateGrpPos[3].x, kDateGrpPos[3].y);
    } else {
        SpriteGroup_CreateOrInit(&grp[2], kDateGrp2b, 0, kDateGrpPos[2].x, kDateGrpPos[2].y);
        SpriteGroup_CreateOrInit(&grp[3], kDateGrp3b, 0, kDateGrpPos[3].x, kDateGrpPos[3].y);
    }
    SpriteGroup_CreateOrInit(&grp[4], kDateGrp4, 0, kDateGrpPos[4].x, kDateGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kDateGrp5, 0, kDateGrpPos[5].x, kDateGrpPos[5].y);
    if (dateMode == 1) {
        SpriteAnimParamBlock_SetAnimParamCached(grp[5], 0x15F9, 0x15F7);
        SpriteAnimParamBlock_SetAnimParamCached(grp[5], 0x15D2, 0x1ECD);
    } else {
        SpriteAnimParamBlock_SetAnimParamCached(grp[4], 0x15F8, 0x15F6);
        SpriteAnimParamBlock_SetAnimParamCached(grp[4], 0x15D2, 0x1ECD);
    }
    for (i = 0; i < 12; i++) text[i] = new TextMgr();
    text[0]->visible = 1; text[1]->visible = 1; text[2]->visible = 1;
    text[3]->visible = 1; text[4]->visible = 1; text[5]->visible = 1;
    text[6]->visible = 0; text[7]->visible = 0; text[8]->visible = 0;
    text[9]->visible = 0; text[10]->visible = 0; text[11]->visible = 0;
    TexMgr_SetTexture(text[0], lbl_806DB87C);
    TexMgr_SetTexture(text[1], GetTextureByIdAndLang(0x76, -1));
    TexMgr_SetTextureW(text[2], pd);
    TexMgr_SetTexture(text[3], GetTextureByIdAndLang(0x77, -1), pd->playsLeft);
    TexMgr_SetTexture(text[4], GetTextureByIdAndLang(0x78, -1), GetCoinMilage(pd));
    TexMgr_SetTexture(text[5], get_title_name_global(SINGLETON_INSTANCE(g_rankLog)));
    TexMgr_SetTexture(text[6], GetTextureByIdAndLang(0x79, -1));
    TexMgr_SetTexture(text[7], GetTextureByIdAndLang(0x7A, -1));
    TexMgr_SetTexture(text[8], GetTextureByIdAndLang(0x7B, -1));
    TexMgr_SetTexture(text[9], GetTextureByIdAndLang(0x7C, -1));
    TexMgr_SetTexture(text[10], GetTextureByIdAndLang(0x7D, -1));
    TexMgr_SetTexture(text[11], GetTextureByIdAndLang(0x4B, -1));
    text[0]->scale = -6.0f;
    text[6]->scale = -1.0f;
    text[11]->scale = !isJapanese() ? -1.0f : lbl_806DB880;
    for (int i = 0; i < 12; i++) TexMgr_SetPos(text[i], kDateTextPos[i].x, kDateTextPos[i].y);
    if (isJapanese()) {
        TexMgr_SetPos(text[0], lbl_806DB780.x, lbl_806DB780.y);
        TexMgr_SetPos(text[11], lbl_806DB858 + kDateTextPos[11].x, kDateTextPos[11].y);
        TexMgr_SetScale(text[5], lbl_806DB884, lbl_806DB884);
    }
    for (i = 0; i < 12; i++) TexMgr_ApplyAlign(text[i]);
}

clFlowCCDate::~clFlowCCDate() {
    PlayerData *pd = &g_playerData;
    pd->camera = datePage;
    pd->live = dateMode;
    for (int i = 0; i < 12; i++) {
        if (i < 6) TextDraw_ReleaseLargeGlyphs(text[i]);
        else TextDraw_ReleaseNormalGlyphs(text[i]);
    }
    for (int i = 0; i < 6; i++) {
        if (grp[i] != 0) { SpriteAnimHandle_Destroy(grp[i], 1); grp[i] = 0; }
    }
    for (int i = 0; i < 12; i++) {
        if (text[i] != 0) { delete text[i]; text[i] = 0; }
    }
    if (indicator != 0) { delete indicator; indicator = 0; }
    ReleaseResource(0x15F7);
    ReleaseResource(0x15F6);
    ReleaseResource(0x1ECD);
}

int clFlowCCDate::Update() {
    InputPlayer *pl = InputMgr_GetPlayer(GetInputManager(), 0);
    UpdateSlide();
    if (IsIdle() == 1) {
        unsigned char changed = 0;
        if (pl->GetBrake() >= lbl_806DB7A0 && leverLatched == 0) {
            leverLatched = 1;
            if (datePage == 0) {
                datePage = 1;
                changed = 1;
                SpriteAnimParamBlock_Reload(grp[2], 0x166);
                SpriteAnimParamBlock_Reload(grp[3], 0x163);
            } else {
                datePage = 0;
                changed = 1;
                SpriteAnimParamBlock_Reload(grp[2], 0x165);
                SpriteAnimParamBlock_Reload(grp[3], 0x164);
            }
        }
        if (changed) UiSE_SelectChange();
        if (pl->GetBrake() <= lbl_806DB854) leverLatched = 0;
        int delta = input_state()->dir;
        unsigned char pageChanged = 0;
        if (delta < 0 && dateMode == 0) {
            dateMode = 1;
            pageChanged = 1;
            SpriteAnimParamBlock_SetAnimParamCached(grp[4], 0x15F6, 0x15F8);
            SpriteAnimParamBlock_SetAnimParamCached(grp[5], 0x15F9, 0x15F7);
            SpriteAnimParamBlock_SetAnimParamCached(grp[4], 0x1ECD, 0x15D2);
            SpriteAnimParamBlock_SetAnimParamCached(grp[5], 0x15D2, 0x1ECD);
        } else if (delta > 0 && dateMode == 1) {
            dateMode = 0;
            pageChanged = 1;
            SpriteAnimParamBlock_SetAnimParamCached(grp[4], 0x15F8, 0x15F6);
            SpriteAnimParamBlock_SetAnimParamCached(grp[5], 0x15F7, 0x15F9);
            SpriteAnimParamBlock_SetAnimParamCached(grp[4], 0x15D2, 0x1ECD);
            SpriteAnimParamBlock_SetAnimParamCached(grp[5], 0x1ECD, 0x15D2);
        }
        if (pageChanged) { UiSE_SelectChange(); flashTimer = 120; }
    } else {
        for (int i = 0; i < 6; i++) {
            Sprite **group = grp[i];
            if (group != 0) { float x = kDateGrpPos[i].x; (*group)->x = x + slide; }
        }
        for (int i = 0; i < 12; i++) {
            const Vec2 &p = kDateTextPos[i];
            TexMgr_SetPos(text[i], p.x + slide, p.y);
        }
        if (isJapanese()) {
            TexMgr_SetPos(text[0], lbl_806DB780.x + slide, lbl_806DB780.y);
            PositionOffsetText(text[11], kDateTextPos[11], lbl_806DB858, slide);
        }
        SpritePairOwner_SetFrontPos(indicator, lbl_806DB85C + slide, lbl_806DB860);
        SpritePairOwner_SetBackPos(indicator, lbl_806DB85C + slide, lbl_806DB864);
        SpritePairOwner_SetFrontHandlePos(indicator, lbl_806DB868 + slide, lbl_806DB86C);
        SpritePairOwner_SetBackHandlePos(indicator, lbl_806DB868 + slide, lbl_806DB870);
    }
    if (flashTimer > 105) {
        unsigned int color = (int)(lbl_806DB874 - lbl_806DB874 * ((flashTimer - lbl_806DB878) / lbl_806DB858));
        color = (unsigned char)color;
        color |= 0xFFFFFF00U;
        text[11]->color = color;
    } else if (flashTimer > 15) {
        text[11]->color = 0xFFFFFFFF;
    } else if (flashTimer > 0) {
        unsigned int color = (int)(lbl_806DB874 * (flashTimer / lbl_806DB858));
        color = (unsigned char)color;
        color |= 0xFFFFFF00U;
        text[11]->color = color;
    } else {
        text[11]->color = 0xFFFFFF00;
    }
    if (flashTimer > 0) --flashTimer;
    for (int i = 0; i < 6; i++) {
        if (grp[i] != 0) Sprite_AdvanceAnim(*grp[i], 0.0165f);
    }
    if (indicator != 0) SpritePairOwner_Tick(indicator);
}

void clFlowCCDate::Draw() {
    for (int i = 0; i < 6; i++) {
        if (grp[i] != 0) {
            SpriteAnim_Draw(*grp[i]);
        }
    }
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 12; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
    if (indicator != 0) {
        SpritePairOwner_Draw(indicator);
    }
}

void clFlowCCDate::SlideIn() {}

void clFlowCCDate::OnHidden() {
    if (indicator != 0) {
        SpritePairOwner_SetFrontHandleActive(indicator, 0);
        SpritePairOwner_SetBackHandleActive(indicator, 0);
    }
}

void clFlowCCDate::Unk14() {}

clFlowCCItem::clFlowCCItem() : cursorColumn(0), cursorRow(0), resId(0x13B9), paramId(0x1E1D), first(0), indicator(0) {
    PlayerData *pd = &g_playerData;
    grp[0] = 0; grp[1] = 0; grp[2] = 0; grp[3] = 0;
    grp[4] = 0; grp[5] = 0; grp[6] = 0;
    indicator = new clIndicator(-1, 0x4A, -1, 0x1875, 4);
    SpritePairOwner_SetBackPos(indicator, lbl_806DB840 + slide, lbl_806DB844);
    SpritePairOwner_SetBackHandlePos(indicator, lbl_806DB840 + slide, lbl_806DB848);
    SpriteGroup_CreateOrInit(&grp[0], kItemGrp0, 0, kItemGrpPos[0].x, kItemGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kItemGrp1, 0, kItemGrpPos[1].x, kItemGrpPos[1].y);
    SpriteGroup_CreateOrInit(&grp[4], kItemGrp2, 1, kItemGrpPos[4].x, kItemGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kItemGrp3, 1, kItemGrpPos[5].x, kItemGrpPos[5].y);
    SpriteGroup_CreateOrInit(&grp[6], kItemGrp4, 1, kItemGrpPos[6].x, kItemGrpPos[6].y);
    int i = 0;
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 12; col++) {
            int i = row * 12 + col;
            int res = 0x1422;
            if (pd->unlockFlags[kCards[row][col]] == 1) res = Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(pd, kCards[row][col]), 0);
            ResCtrl_Clear(&cards[i]);
            cards[i].resId = res;
            float y;
            float x;
            x = kItemX[col];
            y = kItemY[row];
            cards[i].Show(x, y, 1.0f);
            cards[i].colors[0] = 0xC3CDF0FF; cards[i].colors[1] = 0xC3CDF0FF;
            cards[i].colors[2] = 0xC3CDF0FF; cards[i].colors[3] = 0xC3CDF0FF;
            cards[i].scaleX = lbl_806DB84C; cards[i].scaleY = lbl_806DB84C;
            handles[i] = SpriteHandle_CreateDefault(&cards[i], 4);
        }
    }
    ResCtrl rc;
    rc.tail[0] = 1; rc.tail[1] = 1; rc.tail[2] = 1;
    rc.resId = 0x1E3D;
    rc.Show(lbl_806DB834, lbl_806DB838, 1.0f);
    rc.scaleX = lbl_806DB83C; rc.scaleY = 1.0f;
    handle = SpriteHandle_CreateDefault(&rc, 4);
    for (i = 0; i < 8; i++) text[i] = new TextMgr();
    text[0]->visible = 1; text[1]->visible = 1;
    text[2]->visible = 0; text[3]->visible = 0; text[4]->visible = 0;
    text[5]->visible = 0; text[6]->visible = 0; text[7]->visible = 0;
    TexMgr_SetTexture(text[0], lbl_806DB850);
    TexMgr_SetTexture(text[1], GetTextureByIdAndLang(0x7E, -1));
    TexMgr_SetTexture(text[2], GetTextureByIdAndLang(0x79, -1));
    int count = 0;
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 12; col++) if (pd->unlockFlags[kCards[row][col]] == 1) ++count;
    }
    TexMgr_SetTexture(text[3], GetTextureByIdAndLang(0x7F, -1), count, 60);
    TexMgr_SetTexture(text[4], lbl_806DB82C);
    TexMgr_SetTexture(text[5], lbl_806DB82C);
    TexMgr_SetTexture(text[6], lbl_806DB82C);
    TexMgr_SetTexture(text[7], lbl_806DB82C);
    text[0]->scale = -6.0f; text[2]->scale = -1.0f; text[1]->scale = -2.0f;
    text[3]->scale = -1.0f; text[4]->scale = -1.0f;
    TexMgr_SetPos(text[0], kItemTextPos[0].x, kItemTextPos[0].y);
    TexMgr_SetPos(text[1], kItemTextPos[1].x, kItemTextPos[1].y);
    TexMgr_SetPos(text[2], kItemTextPos[2].x, kItemTextPos[2].y);
    TexMgr_SetPos(text[3], kItemTextPos[3].x, kItemTextPos[3].y);
    TexMgr_SetPos(text[4], kItemTextPos[4].x, kItemTextPos[4].y);
    TexMgr_SetPos(text[5], kItemTextPos[5].x, kItemTextPos[5].y);
    TexMgr_SetPos(text[6], kItemTextPos[6].x, kItemTextPos[6].y);
    TexMgr_SetPos(text[7], kItemTextPos[7].x, kItemTextPos[7].y);
    if (isJapanese()) {
        TexMgr_SetPos(text[0], lbl_806DB780.x, lbl_806DB780.y);
        TexMgr_SetPos(text[3], lbl_806DB828, kItemTextPos[3].y);
        text[1]->scale = lbl_806DB830;
    }
    for (i = 0; i < 8; i++) TexMgr_ApplyAlign(text[i]);
    cursorColumn = -1;
    Select(1);
}

clFlowCCItem::~clFlowCCItem() {
    for (int i = 0; i < 8; i++) {
        if (i < 2) TextDraw_ReleaseLargeGlyphs(text[i]);
        else TextDraw_ReleaseNormalGlyphs(text[i]);
    }
    for (int i = 0; i < 7; i++) {
        if (grp[i] != 0) { SpriteAnimHandle_Destroy(grp[i], 1); grp[i] = 0; }
    }
    for (int i = 0; i < 8; i++) {
        if (text[i] != 0) { delete text[i]; text[i] = 0; }
    }
    SpriteHandle_Destroy(handle);
    for (int i = 0; i < 60; i++) SpriteHandle_Destroy(handles[i]);
    ReleaseResource(0x1E3D);
    if (indicator != 0) { delete indicator; indicator = 0; }
}

int clFlowCCItem::Update() {
    InputPlayer *pl = InputMgr_GetPlayer(GetInputManager(), 0);
    UpdateSlide();
    if (IsIdle() == 1) {
        if (first == 0) {
            first = 1;
            (*grp[4])->layer = 6;
            (*grp[5])->layer = 6;
            (*grp[6])->layer = 6;
            ResCtrl rc;
            for (int row = 0; row < 5; row++) {
                for (int col = 0; col < 12; col++) {
                    int i = row * 12 + col;
                    SpriteHandle_Destroy(handles[i]);
                    handles[i] = SpriteHandle_CreateDefault(&cards[i], 5);
                }
            }
            ResCtrl_Clear(&rc);
            rc.tail[0] = 1; rc.tail[1] = 1; rc.tail[2] = 1;
            rc.resId = 0x1E3D;
            rc.Show(lbl_806DB834, lbl_806DB838, 1.0f);
            rc.scaleX = lbl_806DB83C; rc.scaleY = 1.0f;
            SpriteHandle_Destroy(handle);
            handle = SpriteHandle_CreateDefault(&rc, 6);
        }
        ProcessItemInput(this);
    } else {
        for (int i = 0; i < 7; i++) {
            Sprite **group = grp[i];
            if (group != 0) { float x = kItemGrpPos[i].x; (*group)->x = x + slide; }
        }
        for (int i = 0; i < 8; i++) {
            const Vec2 &p = kItemTextPos[i];
            TexMgr_SetPos(text[i], p.x + slide, p.y);
        }
        if (isJapanese()) {
            TexMgr_SetPos(text[0], lbl_806DB780.x + slide, lbl_806DB780.y);
            TexMgr_SetPos(text[3], lbl_806DB828 + slide, kItemTextPos[3].y);
        }
        for (int row = 0; row < 5; row++) {
            float y = kItemY[row];
            for (int col = 0; col < 12; col++) {
                float x = kItemX[col];
                SpriteHandle_SetPos(handles[row * 12 + col], x + slide, y);
            }
        }
        SpriteHandle_SetPos(handle, lbl_806DB834 + slide, lbl_806DB838);
        SpritePairOwner_SetBackPos(indicator, lbl_806DB840 + slide, lbl_806DB844);
        SpritePairOwner_SetBackHandlePos(indicator, lbl_806DB840 + slide, lbl_806DB848);
    }
    for (int i = 0; i < 7; i++) {
        if (grp[i] != 0) Sprite_AdvanceAnim(*grp[i], 0.0165f);
    }
    SpriteHandle_RecomputeCull(handle);
    for (int i = 0; i < 60; i++) SpriteHandle_RecomputeCull(handles[i]);
    SpritePairOwner_Tick(indicator);
}

void clFlowCCItem::Draw() {
    for (int i = 0; i < 7; i++) {
        if (grp[i] != 0) SpriteAnim_Draw(*grp[i]);
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 8; i++) TextRenderer_Draw(list, text[i], 4);
}

void clFlowCCItem::Select(int delta) {
    if (delta != 0) {
        PlayerData *pd = &g_playerData;
        do {
            cursorColumn += delta;
            if (cursorColumn < 0) { cursorColumn = 11; --cursorRow; }
            if (cursorColumn > 11) { cursorColumn = 0; ++cursorRow; }
            if (cursorRow < 0) cursorRow = 4;
            if (cursorRow > 4) cursorRow = 0;
        } while (pd->unlockFlags[kCards[cursorRow][cursorColumn]] != 1);
        int item = PlayerData_ResolveUnlockedIdByIndex(pd, kCards[cursorRow][cursorColumn]);
        int res = (short)Item_GetDescriptorField0(item, 0);
        SpriteAnimParamBlock_SetAnimParamCached(grp[4], resId, res);
        SpriteAnim_SetFlag(*grp[4], 1);
        PositionSelection();
        SpriteAnimParamBlock_SetAnimParamCached(grp[1], resId, res);
        TexMgr_SetTexture(text[4], Item_GetLocalizedName(item));
        TexMgr_SetTexture(text[5], Item_GetLocalizedVariantText(item, 0));
        TexMgr_SetTexture(text[6], Item_GetLocalizedVariantText(item, 1));
        TexMgr_SetTexture(text[7], Item_GetLocalizedVariantText(item, 2));
        int param = Item_GetDescriptorFieldC(item);
        int anim = -1;
        if (param >= 0) anim = param + 0x1E1D;
        SpriteAnimParamBlock_SetAnimParamCached(grp[1], paramId, anim);
        resId = res;
        paramId = anim;
    }
}

void clFlowCCItem::SlideIn() {
    for (int i = 0; i < 60; i++) {
        SpriteHandle_SetActiveFlag(handles[i], 1);
    }
    SpriteHandle_SetActiveFlag(handle, 1);
}

void clFlowCCItem::OnHidden() {}

void clFlowCCItem::SlideOut() {
    for (int id = 0x1ECD; id < 0x23CD; id += 2) {
        ReleaseResource(id);
    }
}

void clFlowCCItem::Unk14() {}

clFlowCCCharaItem::clFlowCCCharaItem(int which) : which(which), unlockedCount(0), cursorGroup(0), cursorSlot(0), first(1), resId(0x13B9), paramId(0x1E1D) {
    PlayerData *pd = &g_playerData;
    for (int i = 0; i < 11; i++) grp[i] = 0;
    SpriteGroup_CreateOrInit(&grp[0], kCharaGrp0, 0, kCharaGrpPos[0].x, kCharaGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kCharaGrp1, 0, kCharaGrpPos[1].x, kCharaGrpPos[1].y);
    SpriteGroup_CreateOrInit(&grp[8], kCharaGrp2, 1, kCharaGrpPos[8].x, kCharaGrpPos[8].y);
    SpriteGroup_CreateOrInit(&grp[9], kCharaGrp3, 1, kCharaGrpPos[9].x, kCharaGrpPos[9].y);
    SpriteGroup_CreateOrInit(&grp[10], kCharaGrp4, 1, kCharaGrpPos[10].x, kCharaGrpPos[10].y);
    SpriteGroup_CreateOrInit(&grp[2], kCharaGrp5, 0, kCharaGrpPos[2].x, kCharaGrpPos[2].y);
    SpriteGroup_CreateOrInit(&grp[3], kCharaGrp6, 0, kCharaGrpPos[3].x, kCharaGrpPos[3].y);
    SpriteGroup_CreateOrInit(&grp[4], kCharaGrp7, 0, kCharaGrpPos[4].x, kCharaGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kCharaGrp8, 0, kCharaGrpPos[5].x, kCharaGrpPos[5].y);
    SpriteGroup_CreateOrInit(&grp[6], kCharaGrp9, 0, kCharaGrpPos[6].x, kCharaGrpPos[6].y);
    SpriteGroup_CreateOrInit(&grp[7], kCharaGrp10, 0, kCharaGrpPos[7].x, kCharaGrpPos[7].y);
    SpriteAnimSample out;
    SpriteAnim_Sample(*grp[2], 0x13B9, &out);
    slots[0][0] = out.x;
    SpriteAnim_Sample(*grp[2], 0x13BA, &out);
    slots[0][1] = out.x;
    SpriteAnim_Sample(*grp[2], 0x13BB, &out);
    slots[0][2] = out.x;
    SpriteAnim_Sample(*grp[2], 0x13BC, &out);
    slots[0][3] = out.x;
    SpriteAnim_Sample(*grp[2], 0x13BD, &out);
    slots[0][4] = out.x;
    SpriteAnim_Sample(*grp[3], 0x13B9, &out);
    slots[1][0] = out.x;
    SpriteAnim_Sample(*grp[3], 0x13BA, &out);
    slots[1][1] = out.x;
    SpriteAnim_Sample(*grp[3], 0x13BB, &out);
    slots[1][2] = out.x;
    SpriteAnim_Sample(*grp[3], 0x13BC, &out);
    slots[1][3] = out.x;
    SpriteAnim_Sample(*grp[3], 0x13BD, &out);
    slots[1][4] = out.x;
    for (int i = 0; i < 6; i++) {
        int group = i + 2;
        SetCharaGroup(grp, group, this->which, i);
    }
    int i;
    for (i = 0; i < 8; i++) text[i] = new TextMgr();
    text[0]->visible = 1; text[1]->visible = 1;
    text[2]->visible = 0; text[3]->visible = 0; text[4]->visible = 0;
    text[5]->visible = 0; text[6]->visible = 0; text[7]->visible = 0;
    TexMgr_SetTexture(text[0], lbl_806DB818, this->which == 0 ? 3 : 4);
    TexMgr_SetTexture(text[1], GetTextureByIdAndLang(0x80, -1));
    TexMgr_SetTexture(text[2], GetTextureByIdAndLang(0x79, -1));
    for (int group = 0; group < 13; group++) {
        if (group != 1 && group != 9) {
            for (int j = 0; j < 5; j++) if (pd->unlockFlags[ItemUnlock_Get(group, j + 1)] == 1) ++unlockedCount;
        }
    }
    if (pd->unlockFlags[ItemUnlock_Get(0, 0)] == 1) ++unlockedCount;
    TexMgr_SetTexture(text[3], GetTextureByIdAndLang(0x7F, -1), unlockedCount, 56);
    TexMgr_SetTexture(text[4], lbl_806DB82C);
    TexMgr_SetTexture(text[5], lbl_806DB82C);
    TexMgr_SetTexture(text[6], lbl_806DB82C);
    TexMgr_SetTexture(text[7], lbl_806DB82C);
    text[0]->scale = -6.0f; text[2]->scale = -1.0f; text[1]->scale = -2.0f;
    text[3]->scale = -1.0f; text[4]->scale = -1.0f;
    TexMgr_SetPos(text[0], kCharaTextPos[0].x, kCharaTextPos[0].y);
    TexMgr_SetPos(text[1], kCharaTextPos[1].x, kCharaTextPos[1].y);
    TexMgr_SetPos(text[2], kCharaTextPos[2].x, kCharaTextPos[2].y);
    TexMgr_SetPos(text[3], kCharaTextPos[3].x, kCharaTextPos[3].y);
    TexMgr_SetPos(text[4], kCharaTextPos[4].x, kCharaTextPos[4].y);
    TexMgr_SetPos(text[5], kCharaTextPos[5].x, kCharaTextPos[5].y);
    TexMgr_SetPos(text[6], kCharaTextPos[6].x, kCharaTextPos[6].y);
    TexMgr_SetPos(text[7], kCharaTextPos[7].x, kCharaTextPos[7].y);
    if (unlockedCount == 0) {
        TexMgr_SetTexture(text[4], lbl_806DB824);
        TexMgr_SetTexture(text[5], lbl_806DB824);
        TexMgr_SetTexture(text[6], lbl_806DB824);
        TexMgr_SetTexture(text[7], lbl_806DB824);
        SpriteAnimParamBlock_SetAnimParamCached(grp[1], resId, 0x1ECD);
        SpriteAnimParamBlock_SetAnimParamCached(grp[1], paramId, 0x1ECD);
    }
    if (isJapanese()) {
        TexMgr_SetPos(text[3], lbl_806DB828, kItemTextPos[3].y);
        TexMgr_SetPos(text[0], lbl_806DB780.x, lbl_806DB780.y);
        text[1]->scale = lbl_806DB830;
    }
    for (i = 0; i < 8; i++) TexMgr_ApplyAlign(text[i]);
    cursorSlot = -1;
    Select(1);
}

clFlowCCCharaItem::~clFlowCCCharaItem() {
    PlayerData *pd = &g_playerData;
    if (which == 1) {
        for (int id = 0x1ECD; id <= 0x23CD; id += 2) ReleaseResource(id);
    }
    for (int i = 0; i < 6; i++) {
        if ((int)kCharaGroups[which][i] == -1) {
            ReleaseResource((short)Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(pd, ItemUnlock_Get(0, 0)), 0));
        } else {
            for (int j = 0; j < 5; j++) {
                int index = ItemUnlock_Get(kCharaGroups[which][i], j + 1);
                ReleaseResource((short)Item_GetDescriptorField0(PlayerData_ResolveUnlockedIdByIndex(pd, index), 0));
            }
        }
    }
    for (int i = 0; i < 6; i++) {
        ReleaseResource(kCharaFrames[which][i][0]);
        ReleaseResource(kCharaFrames[which][i][1]);
    }
    for (int i = 0; i < 11; i++) {
        if (grp[i] != 0) { SpriteAnimHandle_Destroy(grp[i], 1); grp[i] = 0; }
    }
    for (int i = 0; i < 8; i++) {
        if (text[i] != 0) { delete text[i]; text[i] = 0; }
    }
}

int clFlowCCCharaItem::Update() {
    InputPlayer *pl = InputMgr_GetPlayer(GetInputManager(), 0);
    UpdateSlide();
    if (IsIdle() == 1) {
        if (first == 1) { first = 0; cursorSlot = -1; Select(1); }
        InputState *in = SINGLETON_INSTANCE(g_pInputState);
        int old = cursorGroup;
        Select(in->dir);
        if (old != cursorGroup) UiSE_CursorMove();
    } else {
        for (int i = 0; i < 11; i++) {
            Sprite **group = grp[i];
            if (group != 0) { float x = kCharaGrpPos[i].x; (*group)->x = x + slide; }
        }
        for (int i = 0; i < 8; i++) {
            const Vec2 &p = kCharaTextPos[i];
            TexMgr_SetPos(text[i], p.x + slide, p.y);
        }
        if (isJapanese()) {
            TexMgr_SetPos(text[0], lbl_806DB780.x + slide, lbl_806DB780.y);
            TexMgr_SetPos(text[3], lbl_806DB828 + slide, kItemTextPos[3].y);
        }
    }
    for (int i = 0; i < 11; i++) {
        if (grp[i] != 0) Sprite_AdvanceAnim(*grp[i], 0.0165f);
    }
}

void clFlowCCCharaItem::Draw() {
    for (int i = 0; i < 11; i++) {
        if (grp[i] != 0) {
            SpriteAnim_Draw(*grp[i]);
        }
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 8; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
}

void clFlowCCCharaItem::Select(int delta) {
    if (delta != 0 && unlockedCount != 0) {
        int oldGroup = cursorGroup;
        unsigned char special = 0;
        int max = CharaCardCount(which);
        int oldSlot = cursorSlot;
        PlayerData *pd = &g_playerData;
        int n;
        for (n = 0; n < max; n++) {
            cursorSlot += delta;
            if (cursorSlot < 0) { cursorSlot = 4; --cursorGroup; }
            if (cursorSlot > 4) { cursorSlot = 0; ++cursorGroup; }
            if (cursorGroup > 5) cursorGroup = 0;
            if (cursorGroup < 0) cursorGroup = 5;
            int id = kCharaGroups[which][cursorGroup];
            if (id == -1) {
                if (cursorSlot == 0 && pd->unlockFlags[60] == 1) { special = 1; break; }
            } else {
                if (!(id == -1 && cursorSlot >= 1) && pd->unlockFlags[ItemUnlock_Get(id, cursorSlot + 1)] == 1) break;
            }
        }
        if (oldGroup == cursorGroup && oldSlot == cursorSlot) return;
        if (n >= max) {
            if (oldSlot < 0) {
                TexMgr_SetTexture(text[4], lbl_806DB824);
                TexMgr_SetTexture(text[5], lbl_806DB824);
                TexMgr_SetTexture(text[6], lbl_806DB824);
                TexMgr_SetTexture(text[7], lbl_806DB824);
                SpriteAnimParamBlock_SetAnimParamCached(grp[1], resId, 0x1ECD);
                SpriteAnimParamBlock_SetAnimParamCached(grp[1], paramId, 0x1ECD);
            }
            return;
        }
        int item = !special
            ? PlayerData_ResolveUnlockedIdByIndex(pd, ItemUnlock_Get(kCharaGroups[which][cursorGroup], cursorSlot + 1))
            : PlayerData_ResolveUnlockedIdByIndex(pd, 60);
        short res = Item_GetDescriptorField0(item, 0);
        SpriteAnimParamBlock_SetAnimParamCached(grp[8], resId, res);
        SpriteAnimParamBlock_SetAnimParamCached(grp[1], resId, res);
        TexMgr_SetTexture(text[4], Item_GetLocalizedName(item));
        TexMgr_SetTexture(text[5], Item_GetLocalizedVariantText(item, 0));
        TexMgr_SetTexture(text[6], Item_GetLocalizedVariantText(item, 1));
        TexMgr_SetTexture(text[7], Item_GetLocalizedVariantText(item, 2));
        int anim = Item_GetDescriptorFieldC(item);
        int newParam = -1;
        if (anim >= 0) newParam = anim + 0x1E1D;
        SpriteAnimParamBlock_SetAnimParamCached(grp[1], paramId, newParam);
        resId = res;
        paramId = newParam;
        float x = slots[cursorGroup % 2][cursorSlot];
        float y = kCharaY[cursorGroup / 2];
        { Sprite *sprite = *grp[8]; sprite->x = x; sprite->y = y; }
        { Sprite *sprite = *grp[9]; sprite->x = x; sprite->y = y; }
        { Sprite *sprite = *grp[10]; sprite->x = x; sprite->y = y; }
        if (oldGroup != cursorGroup) {
            SpriteAnimParamBlock_Reload(grp[oldGroup + 2], 0x15E);
            SpriteAnimParamBlock_Reload(grp[cursorGroup + 2], 0x15F);
            SetPageCharaGroup(this, oldGroup);
            SetPageCharaGroup(this, cursorGroup);
        }
    }
}

void clFlowCCCharaItem::SlideIn() {}

void clFlowCCCharaItem::OnHidden() {}

void clFlowCCCharaItem::Unk14() {}

clFlowCCGP::clFlowCCGP(int cc) : cc(cc), first(1) {
    PlayerData *pd = &g_playerData;
    grp[0] = 0;
    grp[1] = 0;
    grp[2] = 0;
    grp[3] = 0;
    grp[4] = 0;
    grp[5] = 0;
    grp[6] = 0;
    grp[7] = 0;
    grp[8] = 0;
    SpriteGroup_CreateOrInit(&grp[0], kGPGrp0, 0, kGPGrpPos[0].x, kGPGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kGPGrp1, 0, kGPGrpPos[1].x, kGPGrpPos[1].y);
    SpriteGroup_CreateOrInit(&grp[2], kGPGrp2, 0, kGPGrpPos[2].x, kGPGrpPos[2].y);
    SpriteGroup_CreateOrInit(&grp[3], kGPGrp3, 0, kGPGrpPos[3].x, kGPGrpPos[3].y);
    SpriteGroup_CreateOrInit(&grp[4], kGPGrp4, 0, kGPGrpPos[4].x, kGPGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kGPGrp5, 0, kGPGrpPos[5].x, kGPGrpPos[5].y);
    SpriteGroup_CreateOrInit(&grp[6], kGPGrp6, 0, kGPGrpPos[6].x, kGPGrpPos[6].y);
    SpriteGroup_CreateOrInit(&grp[7], kGPGrp7, 0, kGPGrpPos[7].x, kGPGrpPos[7].y);
    if (lbl_806D12E4[this->cc] == 1) {
        SpriteGroup_CreateOrInit(&grp[8], kGPGrp8a, 0, kGPGrpPos[8].x, kGPGrpPos[8].y);
    } else {
        SpriteGroup_CreateOrInit(&grp[8], kGPGrp8b, 0, kGPGrpPos[8].x, kGPGrpPos[8].y);
    }
    int sub = 1;
    if (PlayerData_AllCupsCleared3rd(pd, this->cc) == 1) {
        sub = 6;
    }
    int i;
    for (i = 0; i < 8; i++) {
        if (kGPCupIds[i] != 6 || lbl_806D12E4[this->cc] != 0) {
            int rank = PlayerData_GetCupRank(pd, this->cc, kGPCupIds[i]) - sub;
            if (rank < -1) {
                rank = -1;
            }
            int idx = i + 1;
            int j;
            for (j = 3; j > rank; j--) {
                SpriteAnimParamBlock_SetAnimParamCached(grp[idx], kGPRankParams[j][0], 0x1ECD);
                SpriteAnimParamBlock_SetAnimParamCached(grp[idx], kGPRankParams[j][1], 0x1ECD);
            }
            int m = rank;
            if (rank >= 4) {
                m = 3;
            }
            for (j = m; j >= 0; j--) {
                SpriteAnimParamBlock_SetAnimParamCached(grp[idx], kGPRankParams[j][1], 0x15EB);
            }
            if (rank >= 4) {
                SpriteAnimParamBlock_SetAnimParamCached(grp[idx], 0x15C8, 0x15FD);
                SpriteAnimParamBlock_SetAnimParamCached(grp[idx], kGPCupAnim[i], kGPCupAnim[i] + 1);
            }
        }
    }
    handles[1] = -1;
    {
        ResCtrl rc;
        rc.resId = 0x1599;
        rc.Show(kGPHandlePos[0].x, kGPHandlePos[0].y, 1.0f);
        handles[0] = SpriteHandle_CreateDefault(&rc, 4);
    }
    for (i = 0; i < 4; i++) {
        text[i] = new TextMgr();
    }
    text[0]->visible = 1;
    text[1]->visible = 1;
    text[2]->visible = 1;
    text[3]->visible = 0;
    TexMgr_SetTexture(text[0], lbl_806DB818, this->cc + 5);
    TexMgr_SetTexture(text[1], GetTextureByIdAndLang(0x81, -1));
    TexMgr_SetTexture(text[2], kCCNames[this->cc]);
    TexMgr_SetTexture(text[3], GetTextureByIdAndLang(0x79, -1));
    text[0]->scale = -6.0f;
    text[3]->scale = -1.0f;
    text[1]->scale = -2.0f;
    text[2]->scale = -6.0f;
    for (int positionIndex = 0; positionIndex < 4; positionIndex++) {
        TexMgr_SetPos(text[positionIndex], kGPTextPos[positionIndex].x, kGPTextPos[positionIndex].y);
    }
    if (PlayerData_AllCupsCleared3rd(pd, this->cc) == 1) {
        TexMgr_SetPos(text[1], 79.0f, 99.0f);
        TexMgr_SetPos(text[2], 274.0f, 99.0f);
    }
    if (isJapanese()) {
        TexMgr_SetPos(text[0], lbl_806DB780.x, lbl_806DB780.y);
        TexMgr_SetPos(text[2], 45.0f + text[2]->x, text[2]->y);
        text[1]->scale = -4.0f;
    }
    for (i = 0; i < 4; i++) {
        TexMgr_ApplyAlign(text[i]);
    }
}

clFlowCCGP::~clFlowCCGP() {
    for (int i = 0; i < 2; i++) {
        SpriteHandle_Destroy(handles[i]);
    }
    if (cc == 2) {
        for (int i = 0; i < 4; i++) {
            if (i < 3) {
                TextDraw_ReleaseLargeGlyphs(text[i]);
            } else {
                TextDraw_ReleaseNormalGlyphs(text[i]);
            }
        }
        PlayerData *pd = &g_playerData;
        if (PlayerData_AllCupsCleared3rd(pd, 0) == 1 || PlayerData_AllCupsCleared3rd(pd, 1) == 1 || PlayerData_AllCupsCleared3rd(pd, 2) == 1) {
            ReleaseResource(0x15F4);
        }
    }
    ReleaseResource(0x15FD);
    ReleaseResource(0x15D7);
    ReleaseResource(0x15DB);
    for (int i = 0; i < 9; i++) {
        if (grp[i] != 0) {
            SpriteAnimHandle_Destroy(grp[i], 1);
            grp[i] = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (text[i] != 0) {
            delete text[i];
            text[i] = 0;
        }
    }
}

int clFlowCCGP::Update() {
    PlayerData *pd = &g_playerData;
    InputPlayer *pl = InputMgr_GetPlayer(GetInputManager(), 0);
    UpdateSlide();
    if (IsIdle() == 1) {
        if (first == 1) {
            first = 0;
        }
    } else {
        for (int i = 0; i < 9; i++) {
            if (grp[i] != 0) {
                const Vec2 &p = kGPGrpPos[i];
                (*grp[i])->x = p.x + slide;
            }
        }
        for (int i = 0; i < 4; i++) {
            const Vec2 &p = kGPTextPos[i];
            TexMgr_SetPos(text[i], p.x + slide, p.y);
        }
        for (int i = 0; i < 2; i++) {
            const Vec2 &p = kGPHandlePos[i];
            SpriteHandle_SetPos(handles[i], p.x + slide, p.y);
        }
        if (PlayerData_AllCupsCleared3rd(pd, cc) == 1) {
            TexMgr_SetPos(text[1], 79.0f + slide, 99.0f);
            TexMgr_SetPos(text[2], 274.0f + slide, 99.0f);
        }
        if (isJapanese()) {
            TexMgr_SetPos(text[2], 45.0f + text[2]->x, text[2]->y);
            TexMgr_SetPos(text[0], lbl_806DB780.x + slide, lbl_806DB780.y);
        }
    }
    for (int i = 0; i < 9; i++) {
        if (grp[i] != 0) {
            Sprite_AdvanceAnim(*grp[i], 0.0165f);
        }
    }
    for (int i = 0; i < 2; i++) {
        SpriteHandle_RecomputeCull(handles[i]);
    }
}

void clFlowCCGP::Draw() {
    for (int i = 0; i < 9; i++) {
        if (grp[i] != 0) {
            SpriteAnim_Draw(*grp[i]);
        }
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 4; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
    ResCtrl rc;
    rc.resId = PlayerData_AllCupsCleared3rd(&g_playerData, cc) == 1 ? 0x15F4 : 0x1ECD;
    rc.Show(kGPHandlePos[1].x + slide, kGPHandlePos[1].y, 1.0f);
    SpriteHandle_DrawOnce(&rc, 4);
}

void clFlowCCGP::SlideIn() {}

void clFlowCCGP::OnHidden() {}

void clFlowCCGP::Unk14() {}

clFlowCCBattle::clFlowCCBattle() : blink(0) {
    PlayerData *pd = &g_playerData;
    grp[0] = 0;
    grp[1] = 0;
    grp[2] = 0;
    for (int i = 0; i < 101; i++) {
        grid[i] = 0.0f;
    }
    SpriteGroup_CreateOrInit(&grp[0], kBattleGrp0, 0, kBattleGrpPos[0].x, kBattleGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kBattleGrp1, 0, kBattleGrpPos[1].x, kBattleGrpPos[1].y);
    SpriteGroup_CreateOrInit(&grp[2], kBattleGrp2, 0, kBattleGrpPos[2].x, kBattleGrpPos[2].y);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x159D, 0x1ED3);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x159C, 0x1ED1);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x159B, 0x1ECF);
    short d;
    d = pd->wins < 100 ? 0x1ECD : pd->wins / 100 % 10 + 0x159B;
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x1ED3, d);
    d = pd->wins < 10 ? 0x1ECD : pd->wins / 10 % 10 + 0x159B;
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x1ED1, d);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x1ECF, pd->wins % 10 + 0x159B);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x15B0, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x15A8, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x15A7, 0x1ECD);
    SpriteAnimParamBlock_SetAnimParamCached(grp[1], 0x15A6, 0x1ECD);
    for (int i = 0; i < 7; i++) {
        text[i] = new TextMgr();
    }
    text[0]->visible = 1;
    text[1]->visible = 1;
    text[2]->visible = 1;
    text[3]->visible = 1;
    text[4]->visible = 1;
    text[5]->visible = 1;
    text[6]->visible = 0;
    TexMgr_SetTexture(text[0], lbl_806DB7F8);
    TexMgr_SetTexture(text[1], GetTextureByIdAndLang(0x82, -1));
    TexMgr_SetTexture(text[2], GetTextureByIdAndLang(0x83, -1));
    TexMgr_SetTexture(text[3], GetTextureByIdAndLang(0x84, -1), pd->wins + pd->losses);
    TexMgr_SetTexture(text[4], GetTextureByIdAndLang(0x85, -1));
    TexMgr_SetTexture(text[5], GetTextureByIdAndLang(0x86, -1), pd->wins);
    TexMgr_SetTexture(text[6], GetTextureByIdAndLang(0x79, -1));
    text[0]->scale = -6.0f;
    text[6]->scale = -1.0f;
    text[1]->scale = -2.0f;
    text[2]->scale = -1.0f;
    text[3]->scale = -1.0f;
    text[4]->scale = -1.0f;
    text[5]->scale = -1.0f;
    int i;
    for (i = 0; i < 7; i++) {
        TexMgr_SetPos(text[i], kBattleTextPos[i].x, kBattleTextPos[i].y);
    }
    if (isJapanese()) {
        text[2]->visible = 0;
        text[4]->visible = 0;
        TexMgr_SetPos(text[0], lbl_806DB780.x, lbl_806DB780.y);
    }
    for (i = 0; i < 7; i++) {
        TexMgr_ApplyAlign(text[i]);
    }
}

clFlowCCBattle::~clFlowCCBattle() {
    for (int i = 0; i < 7; i++) {
        if (i < 6) {
            TextDraw_ReleaseLargeGlyphs(text[i]);
        } else {
            TextDraw_ReleaseNormalGlyphs(text[i]);
        }
    }
    for (int i = 0; i < 3; i++) {
        if (grp[i] != 0) {
            SpriteAnimHandle_Destroy(grp[i], 1);
            grp[i] = 0;
        }
    }
    for (int i = 0; i < 7; i++) {
        if (text[i] != 0) {
            delete text[i];
            text[i] = 0;
        }
    }
    for (int i = 0; i < 10; i++) {
        ReleaseResource(i + 0x15A6);
        ReleaseResource(i + 0x159B);
    }
}

int clFlowCCBattle::Update() {
    InputPlayer &pl = *InputMgr_GetPlayer(GetInputManager(), 0);
    UpdateSlide();
    if (IsIdle() != 1) {
        for (int i = 0; i < 3; i++) {
            const Vec2 &p = kBattleGrpPos[i];
            if (grp[i] != 0) {
                (*grp[i])->x = p.x + slide;
            }
        }
        for (int i = 0; i < 7; i++) {
            const Vec2 &p = kBattleTextPos[i];
            TexMgr_SetPos(text[i], p.x + slide, p.y);
        }
        if (isJapanese()) {
            TexMgr_SetPos(text[0], lbl_806DB780.x + slide, lbl_806DB780.y);
            TexMgr_SetPos(text[2], text[2]->x, 4.0f + text[2]->y);
            TexMgr_SetPos(text[4], text[4]->x, 4.0f + text[4]->y);
        }
    }
    if (++blink >= 0) {
        if (blink == 16) {
            blink = -120;
            grid[100] = 0.0f;
        } else {
            grid[100] = 0.0165f * blink;
        }
    }
    for (int y = 4; y >= 0; y--) {
        for (int x = 19; x >= 0; x--) {
            int dst = x + y * 20;
            int src = 100;
            if (y > 0) {
                src = x + (y - 1) * 20;
            } else if (x > 0) {
                src = (x - 1) + y * 20;
            }
            grid[dst] = grid[src];
        }
    }
    for (int i = 0; i < 3; i++) {
        if (grp[i] != 0) {
            Sprite_AdvanceAnim(*grp[i], 0.0165f);
        }
    }
}

void clFlowCCBattle::Draw() {
    for (int i = 0; i < 2; i++) {
        if (grp[i] != 0) {
            SpriteAnim_Draw(*grp[i]);
        }
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 7; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
    float x;
    float y = 219.0f;
    for (int row = 0; row < 5; row++) {
        x = 34.0f;
        for (int col = 0; col < 20; col++) {
            int idx = row * 20 + col;
            if (g_playerData.wins <= idx) {
                return;
            }
            Sprite *s = *grp[2];
            s->x = x + slide;
            s->y = y;
            Sprite_SetAnimTime(*grp[2], grid[idx]);
            SpriteAnim_Draw(*grp[2]);
            x += 30.0f;
        }
        y += 32.0f;
    }
}

void clFlowCCBattle::SlideIn() {}

void clFlowCCBattle::OnHidden() {}

void clFlowCCBattle::Unk14() {}

clFlowCardCheck::clFlowCardCheck()
    : stickLatch(0), page(0), prevPage(-1), timer(0), state(0), timeLeft(30.0f), result(-1), indicator(0) {
    PlayerData *pd = &g_playerData;
    pages[0] = 0;
    pages[1] = 0;
    pages[2] = 0;
    pages[3] = 0;
    pages[4] = 0;
    pages[5] = 0;
    pages[6] = 0;
    pages[7] = 0;
    SetSyncTarget(9);
    if (input_state()) {
        InputState *in = input_state();
        in->enabled = 1;
        in->held = 0;
        in->edge = 0;
    }
    InitBGM();
    SetupBgSprites(1);
    FlowGuide_Open(0x1AD7);
    FlowGuide_SetText(0x1AD7);
    FlowTimer_Set(timeLeft);
    pages[0] = 0;
    pages[1] = 0;
    pages[2] = 0;
    pages[3] = 0;
    pages[4] = 0;
    pages[5] = 0;
    pages[6] = 0;
    pages[7] = 0;
    for (int i = 0; i < 60; i++) {
        PreloadResource(CardRes(pd, i));
    }
    indicator = new clIndicator(0x74, 0x14, 0x186F, 0x1871, 5);
    SpritePairOwner_SetFrontPos(indicator, 383.0f, 450.0f);
    SpritePairOwner_SetBackPos(indicator, 193.0f, 454.0f);
    SpritePairOwner_SetFrontHandlePos(indicator, 451.0f, 450.0f);
    SpritePairOwner_SetBackHandlePos(indicator, 265.0f, 450.0f);
    SpritePairOwner_Tick(indicator);
    InitRumbleController(1);
}

clFlowCardCheck::~clFlowCardCheck() {
    FlowTimer_Set(-1.0f);
    PlayerData *pd = &g_playerData;
    for (int i = 0; i < 60; i++) {
        ReleaseResource(CardRes(pd, i));
    }
    for (int i = 0; i < 8; i++) {
        if (pages[i] != 0) {
            delete pages[i];
            pages[i] = 0;
        }
    }
    if (indicator != 0) {
        delete indicator;
        indicator = 0;
    }
}

/* Lowest addresses of the file: deferred generation reverses the order. */
static inline void ClearPage(clFlowCCInterface **pages, const int &index) {
    clFlowCCInterface *page = pages[index];
    if (page != 0) {
        delete page;
        pages[index] = 0;
    }
}

int clFlowCardCheck::Update() {
    InputState *in = input_state();
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        pages[0] = new clFlowCCDate();
        pages[page]->Open(18);
        state = 2;
        SetRumbleOutput(0, 1);
        SetRumbleOutput(1, 1);
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetAccelerator() >= lbl_806DB7A0) {
            stickLatch = 1;
        }
        break;
    case 2:
        if (in->held == 3) {
            SetRumbleMode(1, 1, 1);
            UiSE_SelectChange();
            if (prevPage < 0) {
                prevPage = page;
                pages[page]->Close(18);
                if (++page >= 8) {
                    page = 0;
                }
                if (pages[page] == 0) {
                    switch (page) {
                    case 0:
                        pages[page] = new clFlowCCDate();
                        break;
                    case 1:
                        pages[page] = new clFlowCCItem();
                        break;
                    case 2:
                        pages[page] = new clFlowCCCharaItem(0);
                        break;
                    case 3:
                        pages[page] = new clFlowCCCharaItem(1);
                        break;
                    case 4:
                        pages[page] = new clFlowCCGP(0);
                        break;
                    case 5:
                        pages[page] = new clFlowCCGP(1);
                        break;
                    case 6:
                        pages[page] = new clFlowCCGP(2);
                        break;
                    case 7:
                        pages[page] = new clFlowCCBattle();
                        break;
                    }
                }
                pages[page]->Open(18);
                timer = 18;
            }
        }
        if (prevPage >= 0) {
            clFlowCCInterface *p = pages[prevPage];
            if (p != 0) {
                if (p->active == 0) {
                    ClearPage(pages, prevPage);
                    prevPage = -1;
                }
            } else {
                prevPage = -1;
            }
        }
        {
            void *mgr = GetInputManager();
            if (InputMgr_GetPlayer(mgr, 0)->GetAccelerator() < lbl_806DB7A0) {
                stickLatch = 0;
            }
            if (InputMgr_GetPlayer(mgr, 0)->GetPressed(0x2000) ||
                (InputMgr_GetPlayer(mgr, 0)->GetAccelerator() >= lbl_806DB7A0 && stickLatch == 0) || timeLeft <= 0.0f) {
                timeLeft = -1.0f;
                UiSE_Decide2();
                state = 3;
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
        break;
    case 3:
        state = 0;
        result = 11;
        break;
    }
    for (int i = 0; i < 8; i++) {
        clFlowCCInterface *p = pages[i];
        if (p != 0 && p->active == 1) {
            p->Update();
        }
    }
    SpritePairOwner_Tick(indicator);
    timeLeft -= lbl_806DB7AC;
    if (timeLeft < 0.0f) {
        timeLeft = -1.0f;
    }
    FlowTimer_Set(timeLeft);
    FlowTimer_UpdateDigits();
    return result;
}


void clFlowCardCheck::Draw() {
    clFlowCCInterface *p = pages[page];
    if (p != 0 && p->active == 1) {
        p->Draw();
    }
    if (prevPage >= 0) {
        p = pages[prevPage];
        if (p != 0 && p->active == 1) {
            p->Draw();
        }
    }
    SpritePairOwner_Draw(indicator);
}

#pragma readonly_strings on
