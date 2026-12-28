/* The card check pages (0x80232884..0x802379F8), which show what the card
 * holds: clFlowCCDate, clFlowCCGP (GP results), clFlowCCBattle,
 * clFlowCCItem and clFlowCCCharaItem (items). */
#include "game/InputButtons.h"
#include "game/sprite/Sprite.h"
#include "game/InputButtons.h"
#include "game/types/clRankLog.h"
#include "game/types/InputManager.h"
#include "game/types/ResCtrl.h"
#include "game/FlowCardCheckPages_private.h"
#include "game/GameIds.h"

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
/* The battle page's digit font: digits 0..9 are RES_WINS_DIGIT_0 + n. */
enum CCBattleResource { RES_WINS_DIGIT_0 = 0x159B };

static int kBattleGrp1[] = {0x154};
static int kBattleGrp2[] = {0x18};

/* Where each page draws its title text. */
extern "C" const Vec2 g_cardCheckTitlePos = { 430.0f, 100.0f };
/* Text resource of each card check page kind (the first .data of the file). */
extern "C" const char *g_cardCheckCcNames[3] = {
    "50cc", "100cc", "150cc"
};

#include "game/unused_zero.h"
#include "game/shared_param_table.h"
#include "game/speed_curves.h"
static const int kCards[5][12] = {{6, 2, 1, 0, 7, 3, 11, 8, 10, 9, 13, 12}, {4, 5, 42, 15, 30, 14, 22, 23, 44, 27, 43, 59}, {38, 40, 39, 58, 37, 16, 41, 45, 19, 25, 29, 20}, {24, 31, 35, 34, 33, 18, 28, 32, 21, 36, 26, 17}, {46, 54, 48, 50, 53, 57, 55, 56, 49, 52, 47, 51}};
static const Vec2 kDateGrpPos[6] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {339.0f, 286.0f}, {452.0f, 285.0f}, {339.0f, 378.0f}, {452.0f, 378.0f}};
static const Vec2 kDateTextPos[12] = {{398.0f, 100.0f}, {34.0f, 100.0f}, {82.0f, 178.0f}, {82.0f, 274.0f}, {82.0f, 369.0f}, {294.0f, 178.0f}, {455.0f, 104.0f}, {78.0f, 146.0f}, {78.0f, 242.0f}, {78.0f, 337.0f}, {290.0f, 146.0f}, {448.0f, 335.0f}};
static const Vec2 kItemGrpPos[7] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {34.0f, 164.0f}, {600.0f, 164.0f}, {86.0f, 154.0f}, {86.0f, 154.0f}, {86.0f, 154.0f}};
static const Vec2 kItemTextPos[8] = {{398.0f, 100.0f}, {33.0f, 99.0f}, {455.0f, 104.0f}, {203.0f, 103.0f}, {125.0f, 328.0f}, {325.0f, 332.0f}, {325.0f, 354.0f}, {325.0f, 376.0f}};
static const float kItemX[12] = {86.0f, 128.0f, 170.0f, 212.0f, 254.0f, 296.0f, 338.0f, 380.0f, 422.0f, 464.0f, 506.0f, 548.0f};
static const float kItemY[5] = {154.0f, 185.0f, 216.0f, 247.0f, 278.0f};
static const Vec2 kCharaGrpPos[11] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {173.0f, 146.0f}, {471.0f, 146.0f}, {173.0f, 208.0f}, {471.0f, 208.0f}, {173.0f, 271.0f}, {471.0f, 271.0f}, {-640.0f, -480.0f}, {-640.0f, -480.0f}, {-640.0f, -480.0f}};
static const Vec2 kCharaTextPos[8] = {{398.0f, 100.0f}, {33.0f, 99.0f}, {455.0f, 104.0f}, {296.0f, 103.0f}, {125.0f, 328.0f}, {325.0f, 332.0f}, {325.0f, 354.0f}, {325.0f, 376.0f}};
static const int kCharaFrames[2][6][2] = {
    {{RES_HEAD_MARIO, RES_HEAD_LUIGI}, {RES_HEAD_PEACH, RES_BLANK}, {RES_HEAD_BOWSER, RES_BLANK}, {RES_HEAD_TOAD, RES_BLANK}, {RES_HEAD_WARIO, RES_BLANK}, {RES_HEAD_WALUIGI, RES_BLANK}},
    {{RES_HEAD_DK, RES_BLANK}, {RES_HEAD_YOSHI, RES_BLANK}, {RES_HEAD_PACMAN, RES_HEAD_MSPACMAN}, {RES_HEAD_BLINKY, RES_BLANK}, {RES_HEAD_MAMETCH, RES_BLANK}, {RES_BLANK, RES_BLANK}}
};
static const int kCharaGroups[2][6] = { { 0, 3, 4, 5, 2, 11 }, { 6, 7, 8, 10, 12, -1 } };
static const float kCharaY[3] = {146.0f, 208.0f, 271.0f};
static const int kCharaParams[5] = {RES_ITEM_TILE_MIDORI_KOURA, RES_ITEM_TILE_BANANA, RES_ITEM_TILE_TATUMAKI, RES_ITEM_TILE_BLACK_KOURA, RES_ITEM_TILE_DOKU_BANANA_HOU};
static const Vec2 kGPGrpPos[9] = {{320.0f, 250.0f}, {176.0f, 160.0f}, {465.0f, 160.0f}, {176.0f, 228.0f}, {465.0f, 228.0f}, {176.0f, 296.0f}, {465.0f, 296.0f}, {176.0f, 364.0f}, {465.0f, 364.0f}};
static const Vec2 kGPTextPos[4] = {{398.0f, 100.0f}, {32.0f, 99.0f}, {230.0f, 99.0f}, {455.0f, 104.0f}};
static const Vec2 kGPHandlePos[2] = {{320.0f, 250.0f}, {40.0f, 102.0f}};
static const int kGPRankParams[4][2] = {{RES_CARDINFO_ROUND_STAR_1, 0x2467}, {RES_CARDINFO_ROUND_STAR_1 + 1, 0x2469},
                                           {RES_CARDINFO_ROUND_STAR_1 + 2, 0x246B}, {RES_CARDINFO_ROUND_STAR_1 + 3, 0x246D}};
static const int kGPCupAnim[8] = {RES_CARDINFO_CUP_CHALLENGE, RES_CARDINFO_CUP_CHALLENGE + 2, RES_CARDINFO_CUP_CHALLENGE + 4, RES_CARDINFO_CUP_CHALLENGE + 6,
                                RES_CARDINFO_CUP_CHALLENGE + 8, RES_CARDINFO_CUP_CHALLENGE + 10, RES_CARDINFO_CUP_CHALLENGE + 12, RES_CARDINFO_CUP_CHALLENGE + 14};
static const int kGPCupIds[8] = {CUP_YI, CUP_MR, CUP_DN, CUP_DK, CUP_WC, CUP_PC, CUP_KP, CUP_RB};
static const Vec2 kBattleGrpPos[3] = {{320.0f, 250.0f}, {320.0f, 250.0f}, {-640.0f, -240.0f}};
static const Vec2 kBattleTextPos[7] = {{398.0f, 100.0f}, {33.0f, 99.0f}, {54.0f, 380.0f}, {213.0f, 380.0f}, {366.0f, 380.0f}, {512.0f, 380.0f}, {455.0f, 104.0f}};

/* The icon of cell i of the item page's 5 x 12 grid (row i / 12, column i %
 * 12). */
inline int PlayerData::CardRes(int i) {
    return Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(this, kCards[i / 12][i % 12]), 0);
}

#include "game/SpriteAnimTraversal_private.h"
#include <dolphin/gx/GXEnum.h>

/* Puts the cursor frames (grp 4 to 6) on the selected cell and the row
 * highlight on its row. */
inline void clFlowCCItem::PositionSelection() {
    float x = kItemX[cursorColumn];
    float y = kItemY[cursorRow];
    {
        Sprite *sprite = grp[4]->sprite;
        sprite->SetPos(x, y);
    }
    {
        Sprite *sprite = grp[5]->sprite;
        sprite->SetPos(x, y);
    }
    {
        Sprite *sprite = grp[6]->sprite;
        sprite->SetPos(x, y);
    }
    SpriteHandle_SetPos(handle, 320.0f, y);
}

inline void clFlowCCItem::ProcessItemInput() {
    int delta = teSingleton<clMenuInput>::GetInstance()->dir;
    Select(delta);
    if (delta != 0) {
        UiSE_CursorMove();
    }
}

/* The heads of row index of character page which; Mario and Luigi, and Pac-
 * Man and Ms. Pac-Man, share a row. */
inline void SpriteAnimHandle::SetCharaGroupFrame(const int &which, int index) {
    SetAnimParamCached(RES_HEAD_MARIO, kCharaFrames[which][index][0]);
    SetAnimParamCached(RES_HEAD_LUIGI, kCharaFrames[which][index][1]);
}

/* The row with no character of its own: one tile (the star, or the unknown
 * tile while it is locked) and four blanks. */
inline void SpriteAnimHandle::SetSpecialCharaCards(int res) {
    SetAnimParamCached(RES_ITEM_TILE_MIDORI_KOURA, res);
    SetAnimParamCached(RES_ITEM_TILE_BANANA, RES_BLANK);
    SetAnimParamCached(RES_ITEM_TILE_TATUMAKI, RES_BLANK);
    SetAnimParamCached(RES_ITEM_TILE_BLACK_KOURA, RES_BLANK);
    SetAnimParamCached(RES_ITEM_TILE_DOKU_BANANA_HOU, RES_BLANK);
}

/* The icon of character id's item j + 1, or the unknown tile while the card
 * has not unlocked it. */
static inline void ResolveCharaCardResource(int &res, PlayerData *pd, int id, int j) {
    res = RES_ITEM_TILE_UNKNOWN;
    int unlocked = ItemUnlock_Get(id, j + 1);
    if (pd->unlockFlags[unlocked] == 1) {
        res = (short)Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(pd, unlocked), 0);
    }
}

static inline void SetCharaGroupForPlayer(SpriteAnimHandle **groups, int slot, const int &which, int index,
                                          PlayerData *pd) {
    int id = kCharaGroups[which][index];
    SpriteAnimHandle *group = groups[slot];
    unsigned char special = (which == 1 && index == 5) || id < 0;
    if (!special) {
        int res;
        for (int j = 0; j < 5; j++) {
            ResolveCharaCardResource(res, pd, id, j);
            group->SetAnimParamCached(kCharaParams[j], res);
        }
    } else {
        int res = RES_ITEM_TILE_UNKNOWN;
        if (pd->unlockFlags[ItemUnlock_Get(0, 0)] == 1) {
            res = RES_ITEM_TILE_STAR;
        }
        group->SetSpecialCharaCards(res);
    }
    group->SetCharaGroupFrame(which, index);
}

static inline void SetCharaGroup(SpriteAnimHandle **groups, int slot, const int &which, int index) {
    PlayerData *pd = &g_playerData;
    SetCharaGroupForPlayer(groups, slot, which, index, pd);
}

inline void clFlowCCCharaItem::SetPageCharaGroup(int index) {
    int id = kCharaGroups[which][index];
    SpriteAnimHandle *group = grp[index + 2];
    unsigned char special = (which == 1 && index == 5) || id < 0;
    PlayerData *pd = &g_playerData;
    if (!special) {
        int res;
        for (int j = 0; j < 5; j++) {
            ResolveCharaCardResource(res, pd, id, j);
            group->SetAnimParamCached(kCharaParams[j], res);
        }
    } else {
        int res = RES_ITEM_TILE_UNKNOWN;
        if (pd->unlockFlags[ItemUnlock_Get(0, 0)] == 1) {
            res = RES_ITEM_TILE_STAR;
        }
        group->SetSpecialCharaCards(res);
    }
    group->SetCharaGroupFrame(which, index);
}

static inline int CharaCardCount(int which) {
    int max = 30;
    if (kCharaGroups[which][5] == -1) {
        max = 26;
    }
    return max;
}

inline void TextManager::PositionOffsetText(const Vec2 &position, float offset, float slide) {
    float x = offset + position.x;
    SetPos(x + slide, position.y);
}

clFlowCCDate::clFlowCCDate() : camera(1), live(1), brakeLatched(0), flashTimer(0), indicator(0) {
    int i;
    indicator = new SpritePairOwner(0x75, 0x4A, RES_JOU_CAPTION_SELECT, RES_JOU_CAPTION_SELECT, 6);
    indicator->SetFrontPos(525.0f, 290.0f);
    indicator->SetBackPos(525.0f, 378.0f);
    indicator->SetFrontHandlePos(576.0f, 286.0f);
    indicator->SetBackHandlePos(576.0f, 376.0f);
    indicator->Reset();
    indicator->FadeIn();
    for (int k = 0; k < 6; k++) {
        grp[k] = 0;
    }
    PlayerData *pd = &g_playerData;
    camera = pd->camera;
    live = pd->live;
    SpriteGroup_CreateOrInit(&grp[0], kDateGrp0, 0, kDateGrpPos[0].x, kDateGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kDateGrp1, 0, kDateGrpPos[1].x, kDateGrpPos[1].y);
    if (camera == 1) {
        SpriteGroup_CreateOrInit(&grp[2], kDateGrp2a, 0, kDateGrpPos[2].x, kDateGrpPos[2].y);
        SpriteGroup_CreateOrInit(&grp[3], kDateGrp3a, 0, kDateGrpPos[3].x, kDateGrpPos[3].y);
    } else {
        SpriteGroup_CreateOrInit(&grp[2], kDateGrp2b, 0, kDateGrpPos[2].x, kDateGrpPos[2].y);
        SpriteGroup_CreateOrInit(&grp[3], kDateGrp3b, 0, kDateGrpPos[3].x, kDateGrpPos[3].y);
    }
    SpriteGroup_CreateOrInit(&grp[4], kDateGrp4, 0, kDateGrpPos[4].x, kDateGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kDateGrp5, 0, kDateGrpPos[5].x, kDateGrpPos[5].y);
    if (live == 1) {
        grp[5]->SetAnimParamCached(RES_CARDINFO_NASHI_ON, RES_CARDINFO_NASHI);
        grp[5]->SetAnimParamCached(RES_CARDINFO_CHOICE_FRAME, RES_BLANK);
    } else {
        grp[4]->SetAnimParamCached(RES_CARDINFO_ARI_ON, RES_CARDINFO_ARI);
        grp[4]->SetAnimParamCached(RES_CARDINFO_CHOICE_FRAME, RES_BLANK);
    }
    for (i = 0; i < 12; i++) {
        text[i] = new TextManager();
    }
    for (int k = 0; k < 6; k++) {
        text[k]->font = 1;
    }
    for (int k = 6; k < 12; k++) {
        text[k]->font = 0;
    }
    text[0]->SetTexture("1/8");
    text[1]->SetTexture(GetLangText(LANG_CHECK_BASIC_DATA, -1));
    text[2]->SetTextureW(pd->name);
    text[3]->SetTexture(GetLangText(LANG_CHECK_PLAYS, -1), pd->playsLeft);
    text[4]->SetTexture(GetLangText(LANG_CHECK_COIN_COUNT, -1), GetCoinMilage(pd));
    text[5]->SetTexture(teSingleton<clRankLog>::GetInstance()->GetTitleNameGlobal());
    text[6]->SetTexture(GetLangText(LANG_CHECK_PAGE, -1));
    text[7]->SetTexture(GetLangText(LANG_CHECK_NAME, -1));
    text[8]->SetTexture(GetLangText(LANG_CHECK_CARD_LIFE, -1));
    text[9]->SetTexture(GetLangText(LANG_CHECK_COINS, -1));
    text[10]->SetTexture(GetLangText(LANG_CHECK_TITLE, -1));
    text[11]->SetTexture(GetLangText(LANG_SETTING_CHANGED, -1));
    text[0]->advance = -6.0f;
    text[6]->advance = -1.0f;
    text[11]->advance = !isEnglishVersion() ? -1.0f : -3.0f;
    for (int i = 0; i < 12; i++) {
        text[i]->SetPos(kDateTextPos[i].x, kDateTextPos[i].y);
    }
    if (isEnglishVersion()) {
        text[0]->SetPos(g_cardCheckTitlePos.x, g_cardCheckTitlePos.y);
        text[11]->SetPos(15.0f + kDateTextPos[11].x, kDateTextPos[11].y);
        text[5]->SetScale(0.8f, 0.8f);
    }
    for (i = 0; i < 12; i++) {
        text[i]->ApplyAlign();
    }
}

clFlowCCDate::~clFlowCCDate() {
    PlayerData *pd = &g_playerData;
    pd->camera = camera;
    pd->live = live;
    for (int i = 0; i < 12; i++) {
        if (i < 6) {
            TextDraw_ReleaseLargeGlyphs(text[i]);
        } else {
            TextDraw_ReleaseNormalGlyphs(text[i]);
        }
    }
    for (int i = 0; i < 6; i++) {
        if (grp[i] != 0) {
            delete grp[i];
            grp[i] = 0;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (text[i] != 0) {
            delete text[i];
            text[i] = 0;
        }
    }
    if (indicator != 0) {
        delete indicator;
        indicator = 0;
    }
    ReleaseResource(RES_CARDINFO_NASHI);
    ReleaseResource(RES_CARDINFO_ARI);
    ReleaseResource(RES_BLANK);
}

/* Page 1, the basic data (name, plays left, coins, title) and two
 * settings: the brake (pressed past half, let go below 0.1) turns the
 * NamCam photo on or off, steering left / right the voice stream (live);
 * a live change shows "setting changed" (text 11) for 120 frames, fading
 * in and out over 15. The destructor writes both back to g_playerData. While the
 * page slides, its parts follow the slide. */
int clFlowCCDate::Update() {
    InputPlayer *pl = GetInputManager()->GetPlayer(0);
    UpdateSlide();
    if (IsIdle() == 1) {
        unsigned char changed = 0;
        if (pl->GetBrake() >= 0.5f && brakeLatched == 0) {
            brakeLatched = 1;
            if (camera == 0) {
                camera = 1;
                changed = 1;
                grp[2]->Reload(0x166);
                grp[3]->Reload(0x163);
            } else {
                camera = 0;
                changed = 1;
                grp[2]->Reload(0x165);
                grp[3]->Reload(0x164);
            }
        }
        if (changed) {
            UiSE_SelectChange();
        }
        if (pl->GetBrake() <= 0.1f) {
            brakeLatched = 0;
        }
        int delta = teSingleton<clMenuInput>::GetInstance()->dir;
        unsigned char pageChanged = 0;
        if (delta < 0 && live == 0) {
            live = 1;
            pageChanged = 1;
            grp[4]->SetAnimParamCached(RES_CARDINFO_ARI, RES_CARDINFO_ARI_ON);
            grp[5]->SetAnimParamCached(RES_CARDINFO_NASHI_ON, RES_CARDINFO_NASHI);
            grp[4]->SetAnimParamCached(RES_BLANK, RES_CARDINFO_CHOICE_FRAME);
            grp[5]->SetAnimParamCached(RES_CARDINFO_CHOICE_FRAME, RES_BLANK);
        } else if (delta > 0 && live == 1) {
            live = 0;
            pageChanged = 1;
            grp[4]->SetAnimParamCached(RES_CARDINFO_ARI_ON, RES_CARDINFO_ARI);
            grp[5]->SetAnimParamCached(RES_CARDINFO_NASHI, RES_CARDINFO_NASHI_ON);
            grp[4]->SetAnimParamCached(RES_CARDINFO_CHOICE_FRAME, RES_BLANK);
            grp[5]->SetAnimParamCached(RES_BLANK, RES_CARDINFO_CHOICE_FRAME);
        }
        if (pageChanged) {
            UiSE_SelectChange();
            flashTimer = 120;
        }
    } else {
        for (int i = 0; i < 6; i++) {
            SpriteAnimHandle *group = grp[i];
            if (group != 0) {
                float x = kDateGrpPos[i].x;
                group->sprite->x = x + slide;
            }
        }
        for (int i = 0; i < 12; i++) {
            const Vec2 &p = kDateTextPos[i];
            text[i]->SetPos(p.x + slide, p.y);
        }
        if (isEnglishVersion()) {
            text[0]->SetPos(g_cardCheckTitlePos.x + slide, g_cardCheckTitlePos.y);
            text[11]->PositionOffsetText(kDateTextPos[11], 15.0f, slide);
        }
        indicator->SetFrontPos(525.0f + slide, 290.0f);
        indicator->SetBackPos(525.0f + slide, 378.0f);
        indicator->SetFrontHandlePos(576.0f + slide, 286.0f);
        indicator->SetBackHandlePos(576.0f + slide, 376.0f);
    }
    if (flashTimer > 105) {
        unsigned int color = (int)(255.0f - 255.0f * ((flashTimer - 105.0f) / 15.0f));
        color = (unsigned char)color;
        color |= 0xFFFFFF00U;
        text[11]->color = color;
    } else if (flashTimer > 15) {
        text[11]->color = 0xFFFFFFFF;
    } else if (flashTimer > 0) {
        unsigned int color = (int)(255.0f * (flashTimer / 15.0f));
        color = (unsigned char)color;
        color |= 0xFFFFFF00U;
        text[11]->color = color;
    } else {
        text[11]->color = 0xFFFFFF00;
    }
    if (flashTimer > 0) {
        --flashTimer;
    }
    for (int i = 0; i < 6; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    if (indicator != 0) {
        indicator->Tick();
    }
}

void clFlowCCDate::Draw() {
    for (int i = 0; i < 6; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->Draw();
        }
    }
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 12; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
    if (indicator != 0) {
        indicator->Draw();
    }
}

void clFlowCCDate::SlideIn() {}

void clFlowCCDate::OnHidden() {
    if (indicator != 0) {
        indicator->SetFrontHandleActive(0);
        indicator->SetBackHandleActive(0);
    }
}

void clFlowCCDate::Unused14() {}

clFlowCCItem::clFlowCCItem() :
    cursorColumn(0), cursorRow(0), resId(RES_ITEM_TILE_MIDORI_KOURA), paramId(0x1E1D), first(0),
    indicator(0) {
    PlayerData *pd = &g_playerData;
    for (int k = 0; k < 7; k++) {
        grp[k] = 0;
    }
    indicator = new SpritePairOwner(-1, 0x4A, -1, RES_JOU_CAPTION_SELECT, 4);
    indicator->SetBackPos(597.0f + slide, 344.0f);
    indicator->SetBackHandlePos(597.0f + slide, 380.0f);
    SpriteGroup_CreateOrInit(&grp[0], kItemGrp0, 0, kItemGrpPos[0].x, kItemGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kItemGrp1, 0, kItemGrpPos[1].x, kItemGrpPos[1].y);
    SpriteGroup_CreateOrInit(&grp[4], kItemGrp2, 1, kItemGrpPos[4].x, kItemGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kItemGrp3, 1, kItemGrpPos[5].x, kItemGrpPos[5].y);
    SpriteGroup_CreateOrInit(&grp[6], kItemGrp4, 1, kItemGrpPos[6].x, kItemGrpPos[6].y);
    int i = 0;
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 12; col++) {
            int i = row * 12 + col;
            int res = RES_ITEM_TILE_UNKNOWN;
            if (pd->unlockFlags[kCards[row][col]] == 1) {
                res = Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(pd, kCards[row][col]), 0);
            }
            cards[i].Clear();
            cards[i].resId = res;
            float y;
            float x;
            x = kItemX[col];
            y = kItemY[row];
            cards[i].Show(x, y, 1.0f);
            for (int c = 0; c < 4; c++) {
                cards[i].colors[c] = 0xC3CDF0FF;
            }
            cards[i].SetScale(0.6f);
            handles[i] = cards[i].CreateHandle(4);
        }
    }
    ResCtrl rc;
    rc.blendMode = GX_BM_BLEND;
    rc.blendSrc = GX_BL_ONE;
    rc.blendDst = GX_BL_ONE;
    rc.resId = RES_ITEMSEL_BAR;
    rc.Show(320.0f, 154.0f, 1.0f);
    rc.SetScaleXY(1.2f, 1.0f);
    handle = rc.CreateHandle(4);
    for (i = 0; i < 8; i++) {
        text[i] = new TextManager();
    }
    text[0]->font = 1;
    text[1]->font = 1;
    for (int k = 2; k < 8; k++) {
        text[k]->font = 0;
    }
    text[0]->SetTexture("2/8");
    text[1]->SetTexture(GetLangText(LANG_CHECK_ITEMS, -1));
    text[2]->SetTexture(GetLangText(LANG_CHECK_PAGE, -1));
    int count = 0;
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 12; col++) {
            if (pd->unlockFlags[kCards[row][col]] == 1) {
                ++count;
            }
        }
    }
    text[3]->SetTexture(GetLangText(LANG_CHECK_ITEMS_OF, -1), count, 60);
    /* Written out one by one: a loop over texts 4..7 changes the code.
     * not matching: `for (i = 4; i < 8; i++) text[i]->SetTexture(" ");` */
    text[4]->SetTexture(" ");
    text[5]->SetTexture(" ");
    text[6]->SetTexture(" ");
    text[7]->SetTexture(" ");
    text[0]->advance = -6.0f;
    text[2]->advance = -1.0f;
    text[1]->advance = -2.0f;
    text[3]->advance = -1.0f;
    text[4]->advance = -1.0f;
    /* Written out one by one: a loop over the eight texts changes the code.
     * not matching: `for (i = 0; i < 8; i++) text[i]->SetPos(kItemTextPos[i].x, kItemTextPos[i].y);` */
    text[0]->SetPos(kItemTextPos[0].x, kItemTextPos[0].y);
    text[1]->SetPos(kItemTextPos[1].x, kItemTextPos[1].y);
    text[2]->SetPos(kItemTextPos[2].x, kItemTextPos[2].y);
    text[3]->SetPos(kItemTextPos[3].x, kItemTextPos[3].y);
    text[4]->SetPos(kItemTextPos[4].x, kItemTextPos[4].y);
    text[5]->SetPos(kItemTextPos[5].x, kItemTextPos[5].y);
    text[6]->SetPos(kItemTextPos[6].x, kItemTextPos[6].y);
    text[7]->SetPos(kItemTextPos[7].x, kItemTextPos[7].y);
    if (isEnglishVersion()) {
        text[0]->SetPos(g_cardCheckTitlePos.x, g_cardCheckTitlePos.y);
        text[3]->SetPos(365.0f, kItemTextPos[3].y);
        text[1]->advance = -5.0f;
    }
    for (i = 0; i < 8; i++) {
        text[i]->ApplyAlign();
    }
    cursorColumn = -1;
    Select(1);
}

clFlowCCItem::~clFlowCCItem() {
    for (int i = 0; i < 8; i++) {
        if (i < 2) {
            TextDraw_ReleaseLargeGlyphs(text[i]);
        } else {
            TextDraw_ReleaseNormalGlyphs(text[i]);
        }
    }
    for (int i = 0; i < 7; i++) {
        if (grp[i] != 0) {
            delete grp[i];
            grp[i] = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (text[i] != 0) {
            delete text[i];
            text[i] = 0;
        }
    }
    SpriteHandle_Destroy(handle);
    for (int i = 0; i < 60; i++) {
        SpriteHandle_Destroy(handles[i]);
    }
    ReleaseResource(RES_ITEMSEL_BAR);
    if (indicator != 0) {
        delete indicator;
        indicator = 0;
    }
}

/* On the first frame the page stops sliding, makes the 60 item icons and the
 * additive cursor glow, then moves the cursor with the menu input. While the
 * page slides, every sprite and text follows `slide`. */
int clFlowCCItem::Update() {
    InputPlayer *pl = GetInputManager()->GetPlayer(0);
    UpdateSlide();
    if (IsIdle() == 1) {
        if (first == 0) {
            first = 1;
            grp[4]->sprite->layer = 6;
            grp[5]->sprite->layer = 6;
            grp[6]->sprite->layer = 6;
            ResCtrl rc;
            for (int row = 0; row < 5; row++) {
                for (int col = 0; col < 12; col++) {
                    int i = row * 12 + col;
                    SpriteHandle_Destroy(handles[i]);
                    handles[i] = cards[i].CreateHandle(5);
                }
            }
            rc.Clear();
            rc.blendMode = GX_BM_BLEND;
            rc.blendSrc = GX_BL_ONE;
            rc.blendDst = GX_BL_ONE;
            rc.resId = RES_ITEMSEL_BAR;
            rc.Show(320.0f, 154.0f, 1.0f);
            rc.SetScaleXY(1.2f, 1.0f);
            SpriteHandle_Destroy(handle);
            handle = rc.CreateHandle(6);
        }
        ProcessItemInput();
    } else {
        for (int i = 0; i < 7; i++) {
            SpriteAnimHandle *group = grp[i];
            if (group != 0) {
                float x = kItemGrpPos[i].x;
                group->sprite->x = x + slide;
            }
        }
        for (int i = 0; i < 8; i++) {
            const Vec2 &p = kItemTextPos[i];
            text[i]->SetPos(p.x + slide, p.y);
        }
        if (isEnglishVersion()) {
            text[0]->SetPos(g_cardCheckTitlePos.x + slide, g_cardCheckTitlePos.y);
            text[3]->SetPos(365.0f + slide, kItemTextPos[3].y);
        }
        for (int row = 0; row < 5; row++) {
            float y = kItemY[row];
            for (int col = 0; col < 12; col++) {
                float x = kItemX[col];
                SpriteHandle_SetPos(handles[row * 12 + col], x + slide, y);
            }
        }
        SpriteHandle_SetPos(handle, 320.0f + slide, 154.0f);
        indicator->SetBackPos(597.0f + slide, 344.0f);
        indicator->SetBackHandlePos(597.0f + slide, 380.0f);
    }
    for (int i = 0; i < 7; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    SpriteHandle_RecomputeCull(handle);
    for (int i = 0; i < 60; i++) {
        SpriteHandle_RecomputeCull(handles[i]);
    }
    indicator->Tick();
}

void clFlowCCItem::Draw() {
    for (int i = 0; i < 7; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->Draw();
        }
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 8; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
}

/* Moves the cursor delta places over the 5 x 12 grid in reading order,
 * wrapping at both ends and skipping the items the player has not unlocked
 * (with none unlocked it would never stop), then shows the item's icon,
 * name, three description lines and overlay icon. 0 does nothing. */
void clFlowCCItem::Select(int delta) {
    if (delta != 0) {
        PlayerData *pd = &g_playerData;
        do {
            cursorColumn += delta;
            if (cursorColumn < 0) {
                cursorColumn = 11;
                --cursorRow;
            }
            if (cursorColumn > 11) {
                cursorColumn = 0;
                ++cursorRow;
            }
            if (cursorRow < 0) {
                cursorRow = 4;
            }
            if (cursorRow > 4) {
                cursorRow = 0;
            }
        } while (pd->unlockFlags[kCards[cursorRow][cursorColumn]] != 1);
        int item = PlayerData_ResolveUnlockedIdByIndex(pd, kCards[cursorRow][cursorColumn]);
        int res = (short)Item_GetIconSprite(item, 0);
        grp[4]->SetAnimParamCached(resId, res);
        grp[4]->sprite->SetLoop(1);
        PositionSelection();
        grp[1]->SetAnimParamCached(resId, res);
        text[4]->SetTexture(Item_GetLocalizedName(item));
        text[5]->SetTexture(Item_GetDescription(item, 0));
        text[6]->SetTexture(Item_GetDescription(item, 1));
        text[7]->SetTexture(Item_GetDescription(item, 2));
        int param = Item_GetOverlayIcon(item);
        int anim = -1;
        if (param >= 0) {
            anim = param + 0x1E1D;
        }
        grp[1]->SetAnimParamCached(paramId, anim);
        resId = res;
        paramId = anim;
    }
}

/* Shows the 60 item icons and the cursor glow. */
void clFlowCCItem::SlideIn() {
    for (int i = 0; i < 60; i++) {
        SpriteHandle_SetActiveFlag(handles[i], 1);
    }
    SpriteHandle_SetActiveFlag(handle, 1);
}

void clFlowCCItem::OnHidden() {}

/* Releases the page's sprite resources, RES_BLANK up to 0x23CD. */
void clFlowCCItem::SlideOut() {
    for (int id = RES_BLANK; id < 0x23CD; id += 2) {
        ReleaseResource(id);
    }
}

void clFlowCCItem::Unused14() {}

clFlowCCCharaItem::clFlowCCCharaItem(int which) :
    which(which), unlockedCount(0), cursorGroup(0), cursorSlot(0), first(1),
    resId(RES_ITEM_TILE_MIDORI_KOURA), paramId(0x1E1D) {
    PlayerData *pd = &g_playerData;
    for (int i = 0; i < 11; i++) {
        grp[i] = 0;
    }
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
    grp[2]->sprite->Sample(RES_ITEM_TILE_MIDORI_KOURA, &out);
    slots[0][0] = out.x;
    grp[2]->sprite->Sample(RES_ITEM_TILE_BANANA, &out);
    slots[0][1] = out.x;
    grp[2]->sprite->Sample(RES_ITEM_TILE_TATUMAKI, &out);
    slots[0][2] = out.x;
    grp[2]->sprite->Sample(RES_ITEM_TILE_BLACK_KOURA, &out);
    slots[0][3] = out.x;
    grp[2]->sprite->Sample(RES_ITEM_TILE_DOKU_BANANA_HOU, &out);
    slots[0][4] = out.x;
    grp[3]->sprite->Sample(RES_ITEM_TILE_MIDORI_KOURA, &out);
    slots[1][0] = out.x;
    grp[3]->sprite->Sample(RES_ITEM_TILE_BANANA, &out);
    slots[1][1] = out.x;
    grp[3]->sprite->Sample(RES_ITEM_TILE_TATUMAKI, &out);
    slots[1][2] = out.x;
    grp[3]->sprite->Sample(RES_ITEM_TILE_BLACK_KOURA, &out);
    slots[1][3] = out.x;
    grp[3]->sprite->Sample(RES_ITEM_TILE_DOKU_BANANA_HOU, &out);
    slots[1][4] = out.x;
    for (int i = 0; i < 6; i++) {
        int group = i + 2;
        SetCharaGroup(grp, group, this->which, i);
    }
    int i;
    for (i = 0; i < 8; i++) {
        text[i] = new TextManager();
    }
    text[0]->font = 1;
    text[1]->font = 1;
    for (int k = 2; k < 8; k++) {
        text[k]->font = 0;
    }
    text[0]->SetTexture("%d/8", this->which == 0 ? 3 : 4);
    text[1]->SetTexture(GetLangText(LANG_CHECK_SPECIAL_ITEMS, -1));
    text[2]->SetTexture(GetLangText(LANG_CHECK_PAGE, -1));
    for (int group = 0; group < 13; group++) {
        if (group != 1 && group != 9) {
            for (int j = 0; j < 5; j++) {
                if (pd->unlockFlags[ItemUnlock_Get(group, j + 1)] == 1) {
                    ++unlockedCount;
                }
            }
        }
    }
    if (pd->unlockFlags[ItemUnlock_Get(0, 0)] == 1) {
        ++unlockedCount;
    }
    text[3]->SetTexture(GetLangText(LANG_CHECK_ITEMS_OF, -1), unlockedCount, 56);
    /* Written out one by one: a loop over texts 4..7 changes the code.
     * not matching: `for (i = 4; i < 8; i++) text[i]->SetTexture(" ");` */
    text[4]->SetTexture(" ");
    text[5]->SetTexture(" ");
    text[6]->SetTexture(" ");
    text[7]->SetTexture(" ");
    text[0]->advance = -6.0f;
    text[2]->advance = -1.0f;
    text[1]->advance = -2.0f;
    text[3]->advance = -1.0f;
    text[4]->advance = -1.0f;
    /* Written out one by one: a loop over the eight texts changes the code.
     * not matching: `for (i = 0; i < 8; i++) text[i]->SetPos(kCharaTextPos[i].x, kCharaTextPos[i].y);` */
    text[0]->SetPos(kCharaTextPos[0].x, kCharaTextPos[0].y);
    text[1]->SetPos(kCharaTextPos[1].x, kCharaTextPos[1].y);
    text[2]->SetPos(kCharaTextPos[2].x, kCharaTextPos[2].y);
    text[3]->SetPos(kCharaTextPos[3].x, kCharaTextPos[3].y);
    text[4]->SetPos(kCharaTextPos[4].x, kCharaTextPos[4].y);
    text[5]->SetPos(kCharaTextPos[5].x, kCharaTextPos[5].y);
    text[6]->SetPos(kCharaTextPos[6].x, kCharaTextPos[6].y);
    text[7]->SetPos(kCharaTextPos[7].x, kCharaTextPos[7].y);
    if (unlockedCount == 0) {
        /* Written out one by one: a loop over texts 4..7 changes the code.
         * not matching: `for (i = 4; i < 8; i++) text[i]->SetTexture("");` */
        text[4]->SetTexture("");
        text[5]->SetTexture("");
        text[6]->SetTexture("");
        text[7]->SetTexture("");
        grp[1]->SetAnimParamCached(resId, RES_BLANK);
        grp[1]->SetAnimParamCached(paramId, RES_BLANK);
    }
    if (isEnglishVersion()) {
        text[3]->SetPos(365.0f, kItemTextPos[3].y);
        text[0]->SetPos(g_cardCheckTitlePos.x, g_cardCheckTitlePos.y);
        text[1]->advance = -5.0f;
    }
    for (i = 0; i < 8; i++) {
        text[i]->ApplyAlign();
    }
    cursorSlot = -1;
    Select(1);
}

clFlowCCCharaItem::~clFlowCCCharaItem() {
    PlayerData *pd = &g_playerData;
    if (which == 1) {
        for (int id = RES_BLANK; id <= 0x23CD; id += 2) {
            ReleaseResource(id);
        }
    }
    for (int i = 0; i < 6; i++) {
        if (kCharaGroups[which][i] == -1) {
            ReleaseResource(
                (short)Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(pd, ItemUnlock_Get(0, 0)), 0));
        } else {
            for (int j = 0; j < 5; j++) {
                int index = ItemUnlock_Get(kCharaGroups[which][i], j + 1);
                ReleaseResource((short)Item_GetIconSprite(PlayerData_ResolveUnlockedIdByIndex(pd, index), 0));
            }
        }
    }
    for (int i = 0; i < 6; i++) {
        ReleaseResource(kCharaFrames[which][i][0]);
        ReleaseResource(kCharaFrames[which][i][1]);
    }
    for (int i = 0; i < 11; i++) {
        if (grp[i] != 0) {
            delete grp[i];
            grp[i] = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (text[i] != 0) {
            delete text[i];
            text[i] = 0;
        }
    }
}

/* On the first frame the page stops sliding, selects the first row, then
 * moves the cursor with the menu input (with the cursor sound when the row
 * changes). While the page slides, every sprite and text follows `slide`. */
int clFlowCCCharaItem::Update() {
    InputPlayer *pl = GetInputManager()->GetPlayer(0);
    UpdateSlide();
    if (IsIdle() == 1) {
        if (first == 1) {
            first = 0;
            cursorSlot = -1;
            Select(1);
        }
        clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
        int old = cursorGroup;
        Select(in->dir);
        if (old != cursorGroup) {
            UiSE_CursorMove();
        }
    } else {
        for (int i = 0; i < 11; i++) {
            SpriteAnimHandle *group = grp[i];
            if (group != 0) {
                float x = kCharaGrpPos[i].x;
                group->sprite->x = x + slide;
            }
        }
        for (int i = 0; i < 8; i++) {
            const Vec2 &p = kCharaTextPos[i];
            text[i]->SetPos(p.x + slide, p.y);
        }
        if (isEnglishVersion()) {
            text[0]->SetPos(g_cardCheckTitlePos.x + slide, g_cardCheckTitlePos.y);
            text[3]->SetPos(365.0f + slide, kItemTextPos[3].y);
        }
    }
    for (int i = 0; i < 11; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
}

void clFlowCCCharaItem::Draw() {
    for (int i = 0; i < 11; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->Draw();
        }
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 8; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
}

/* Moves the cursor delta places over the six groups (kCharaGroups)
 * of five item slots, in reading order and wrapping, to the next unlocked
 * item; the second page's sixth group (-1) holds only the
 * star (unlock index 60) in its first slot. Shows the item's icon, name,
 * description lines and overlay icon, moves the cursor sprites to the slot
 * and, when the group changed, moves the highlight to the new group's
 * tile. With no unlocked item found, only the first call (oldSlot < 0)
 * blanks the texts. */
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
            if (cursorSlot < 0) {
                cursorSlot = 4;
                --cursorGroup;
            }
            if (cursorSlot > 4) {
                cursorSlot = 0;
                ++cursorGroup;
            }
            if (cursorGroup > 5) {
                cursorGroup = 0;
            }
            if (cursorGroup < 0) {
                cursorGroup = 5;
            }
            int id = kCharaGroups[which][cursorGroup];
            if (id == -1) {
                if (cursorSlot == 0 && pd->unlockFlags[60] == 1) {
                    special = 1;
                    break;
                }
            } else {
                if (!(id == -1 && cursorSlot >= 1) &&
                    pd->unlockFlags[ItemUnlock_Get(id, cursorSlot + 1)] == 1) {
                    break;
                }
            }
        }
        if (oldGroup == cursorGroup && oldSlot == cursorSlot) {
            return;
        }
        if (n >= max) {
            if (oldSlot < 0) {
                /* Written out one by one: a loop over texts 4..7 changes the code.
                 * not matching: `for (i = 4; i < 8; i++) text[i]->SetTexture("");` */
                text[4]->SetTexture("");
                text[5]->SetTexture("");
                text[6]->SetTexture("");
                text[7]->SetTexture("");
                grp[1]->SetAnimParamCached(resId, RES_BLANK);
                grp[1]->SetAnimParamCached(paramId, RES_BLANK);
            }
            return;
        }
        int item = !special ? PlayerData_ResolveUnlockedIdByIndex(
                                  pd, ItemUnlock_Get(kCharaGroups[which][cursorGroup], cursorSlot + 1))
                            : PlayerData_ResolveUnlockedIdByIndex(pd, 60);
        short res = Item_GetIconSprite(item, 0);
        grp[8]->SetAnimParamCached(resId, res);
        grp[1]->SetAnimParamCached(resId, res);
        text[4]->SetTexture(Item_GetLocalizedName(item));
        text[5]->SetTexture(Item_GetDescription(item, 0));
        text[6]->SetTexture(Item_GetDescription(item, 1));
        text[7]->SetTexture(Item_GetDescription(item, 2));
        int anim = Item_GetOverlayIcon(item);
        int newParam = -1;
        if (anim >= 0) {
            newParam = anim + 0x1E1D;
        }
        grp[1]->SetAnimParamCached(paramId, newParam);
        resId = res;
        paramId = newParam;
        float x = slots[cursorGroup % 2][cursorSlot];
        float y = kCharaY[cursorGroup / 2];
        {
            Sprite *sprite = grp[8]->sprite;
            sprite->SetPos(x, y);
        }
        {
            Sprite *sprite = grp[9]->sprite;
            sprite->SetPos(x, y);
        }
        {
            Sprite *sprite = grp[10]->sprite;
            sprite->SetPos(x, y);
        }
        if (oldGroup != cursorGroup) {
            grp[oldGroup + 2]->Reload(0x15E);
            grp[cursorGroup + 2]->Reload(0x15F);
            SetPageCharaGroup(oldGroup);
            SetPageCharaGroup(cursorGroup);
        }
    }
}

void clFlowCCCharaItem::SlideIn() {}

void clFlowCCCharaItem::OnHidden() {}

void clFlowCCCharaItem::Unused14() {}

/* The card check page of GP progress at class cc (page cc + 5 of 8): a star
 * per round cleared in each cup, and the cup lit once all are cleared;
 * Rainbow Road stays blank until every other cup is complete. */
clFlowCCGP::clFlowCCGP(int cc) : cc(cc), first(1) {
    PlayerData *pd = &g_playerData;
    for (int k = 0; k < 9; k++) {
        grp[k] = 0;
    }
    SpriteGroup_CreateOrInit(&grp[0], kGPGrp0, 0, kGPGrpPos[0].x, kGPGrpPos[0].y);
    SpriteGroup_CreateOrInit(&grp[1], kGPGrp1, 0, kGPGrpPos[1].x, kGPGrpPos[1].y);
    SpriteGroup_CreateOrInit(&grp[2], kGPGrp2, 0, kGPGrpPos[2].x, kGPGrpPos[2].y);
    SpriteGroup_CreateOrInit(&grp[3], kGPGrp3, 0, kGPGrpPos[3].x, kGPGrpPos[3].y);
    SpriteGroup_CreateOrInit(&grp[4], kGPGrp4, 0, kGPGrpPos[4].x, kGPGrpPos[4].y);
    SpriteGroup_CreateOrInit(&grp[5], kGPGrp5, 0, kGPGrpPos[5].x, kGPGrpPos[5].y);
    SpriteGroup_CreateOrInit(&grp[6], kGPGrp6, 0, kGPGrpPos[6].x, kGPGrpPos[6].y);
    SpriteGroup_CreateOrInit(&grp[7], kGPGrp7, 0, kGPGrpPos[7].x, kGPGrpPos[7].y);
    if (g_allCupsComplete[this->cc] == 1) {
        SpriteGroup_CreateOrInit(&grp[8], kGPGrp8a, 0, kGPGrpPos[8].x, kGPGrpPos[8].y);
    } else {
        SpriteGroup_CreateOrInit(&grp[8], kGPGrp8b, 0, kGPGrpPos[8].x, kGPGrpPos[8].y);
    }
    /* The stars count rounds: from the start, or past CUPRANK_CLEARED once
     * every cup is cleared and the page shows the reverse (URA) rounds. */
    int sub = 1;
    if (PlayerData_IsUraUnlocked(pd, this->cc) == 1) {
        sub = CUPRANK_CLEARED + 1;
    }
    int i;
    for (i = 0; i < 8; i++) {
        if (kGPCupIds[i] != CUP_RB || g_allCupsComplete[this->cc] != 0) {
            int rank = pd->GetCupRank(this->cc, kGPCupIds[i]) - sub;
            if (rank < -1) {
                rank = -1;
            }
            int idx = i + 1;
            int j;
            for (j = 3; j > rank; j--) {
                grp[idx]->SetAnimParamCached(kGPRankParams[j][0], RES_BLANK);
                grp[idx]->SetAnimParamCached(kGPRankParams[j][1], RES_BLANK);
            }
            int m = rank;
            if (rank >= 4) {
                m = 3;
            }
            for (j = m; j >= 0; j--) {
                grp[idx]->SetAnimParamCached(kGPRankParams[j][1], RES_CARDINFO_CLEAR);
            }
            if (rank >= 4) {
                grp[idx]->SetAnimParamCached(RES_CARDINFO_ROUND_STARS, RES_CARDINFO_ROUND_STARS_ON);
                grp[idx]->SetAnimParamCached(kGPCupAnim[i], kGPCupAnim[i] + 1);
            }
        }
    }
    handles[1] = -1;
    {
        ResCtrl rc;
        rc.resId = RES_CARDINFO_WINDOW;
        rc.Show(kGPHandlePos[0].x, kGPHandlePos[0].y, 1.0f);
        handles[0] = rc.CreateHandle(4);
    }
    for (i = 0; i < 4; i++) {
        text[i] = new TextManager();
    }
    text[0]->font = 1;
    text[1]->font = 1;
    text[2]->font = 1;
    text[3]->font = 0;
    text[0]->SetTexture("%d/8", this->cc + 5);
    text[1]->SetTexture(GetLangText(LANG_CHECK_GP_MODE, -1));
    text[2]->SetTexture(g_cardCheckCcNames[this->cc]);
    text[3]->SetTexture(GetLangText(LANG_CHECK_PAGE, -1));
    text[0]->advance = -6.0f;
    text[3]->advance = -1.0f;
    text[1]->advance = -2.0f;
    text[2]->advance = -6.0f;
    for (int positionIndex = 0; positionIndex < 4; positionIndex++) {
        text[positionIndex]->SetPos(kGPTextPos[positionIndex].x, kGPTextPos[positionIndex].y);
    }
    if (PlayerData_IsUraUnlocked(pd, this->cc) == 1) {
        text[1]->SetPos(79.0f, 99.0f);
        text[2]->SetPos(274.0f, 99.0f);
    }
    if (isEnglishVersion()) {
        text[0]->SetPos(g_cardCheckTitlePos.x, g_cardCheckTitlePos.y);
        text[2]->SetPos(45.0f + text[2]->x, text[2]->y);
        text[1]->advance = -4.0f;
    }
    for (i = 0; i < 4; i++) {
        text[i]->ApplyAlign();
    }
}

clFlowCCGP::~clFlowCCGP() {
    for (int i = 0; i < 2; i++) {
        SpriteHandle_Destroy(handles[i]);
    }
    if (cc == CCCLASS_150) {
        for (int i = 0; i < 4; i++) {
            if (i < 3) {
                TextDraw_ReleaseLargeGlyphs(text[i]);
            } else {
                TextDraw_ReleaseNormalGlyphs(text[i]);
            }
        }
        PlayerData *pd = &g_playerData;
        if (PlayerData_IsUraUnlocked(pd, 0) == 1 || PlayerData_IsUraUnlocked(pd, 1) == 1 ||
            PlayerData_IsUraUnlocked(pd, 2) == 1) {
            ReleaseResource(RES_CARDINFO_URA_STAR);
        }
    }
    ReleaseResource(RES_CARDINFO_ROUND_STARS_ON);
    ReleaseResource(RES_CARDINFO_ROUND_STAR_1);
    ReleaseResource(RES_CARDINFO_CUP_CHALLENGE);
    for (int i = 0; i < 9; i++) {
        if (grp[i] != 0) {
            delete grp[i];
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

/* Nothing to choose on this page: while it slides, every sprite and text
 * follows `slide`, the ura cup labels included when the card has opened them.
 * */
int clFlowCCGP::Update() {
    PlayerData *pd = &g_playerData;
    InputPlayer *pl = GetInputManager()->GetPlayer(0);
    UpdateSlide();
    if (IsIdle() == 1) {
        if (first == 1) {
            first = 0;
        }
    } else {
        for (int i = 0; i < 9; i++) {
            if (grp[i] != 0) {
                const Vec2 &p = kGPGrpPos[i];
                grp[i]->sprite->x = p.x + slide;
            }
        }
        for (int i = 0; i < 4; i++) {
            const Vec2 &p = kGPTextPos[i];
            text[i]->SetPos(p.x + slide, p.y);
        }
        for (int i = 0; i < 2; i++) {
            const Vec2 &p = kGPHandlePos[i];
            SpriteHandle_SetPos(handles[i], p.x + slide, p.y);
        }
        if (PlayerData_IsUraUnlocked(pd, cc) == 1) {
            text[1]->SetPos(79.0f + slide, 99.0f);
            text[2]->SetPos(274.0f + slide, 99.0f);
        }
        if (isEnglishVersion()) {
            text[2]->SetPos(45.0f + text[2]->x, text[2]->y);
            text[0]->SetPos(g_cardCheckTitlePos.x + slide, g_cardCheckTitlePos.y);
        }
    }
    for (int i = 0; i < 9; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    for (int i = 0; i < 2; i++) {
        SpriteHandle_RecomputeCull(handles[i]);
    }
}

void clFlowCCGP::Draw() {
    for (int i = 0; i < 9; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->Draw();
        }
    }
    void *list = TextRenderer_GetInstance();
    for (int i = 0; i < 4; i++) {
        TextRenderer_Draw(list, text[i], 4);
    }
    ResCtrl rc;
    rc.resId = PlayerData_IsUraUnlocked(&g_playerData, cc) == 1 ? RES_CARDINFO_URA_STAR : RES_BLANK;
    rc.Show(kGPHandlePos[1].x + slide, kGPHandlePos[1].y, 1.0f);
    rc.DrawOnce(4);
}

void clFlowCCGP::SlideIn() {}

void clFlowCCGP::OnHidden() {}

void clFlowCCGP::Unused14() {}

/* The last card check page (8/8): versus races and wins; the animation's
 * losses counter is blanked. */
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
    /* The win count: the animation's three digit slots (keyed by digit
     * images 0..2) are first moved to keys of their own, the system font's digits 0..2,
     * so that setting one digit cannot hit another slot by its key. */
    grp[1]->SetAnimParamCached(RES_WINS_DIGIT_0 + 2, RES_SYSFONT_DIGIT_0 + 4);
    grp[1]->SetAnimParamCached(RES_WINS_DIGIT_0 + 1, RES_SYSFONT_DIGIT_0 + 2);
    grp[1]->SetAnimParamCached(RES_WINS_DIGIT_0, RES_SYSFONT_DIGIT_0);
    short d;
    d = pd->wins < 100 ? RES_BLANK : pd->wins / 100 % 10 + RES_WINS_DIGIT_0;
    grp[1]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 4, d);
    d = pd->wins < 10 ? RES_BLANK : pd->wins / 10 % 10 + RES_WINS_DIGIT_0;
    grp[1]->SetAnimParamCached(RES_SYSFONT_DIGIT_0 + 2, d);
    grp[1]->SetAnimParamCached(RES_SYSFONT_DIGIT_0, pd->wins % 10 + RES_WINS_DIGIT_0);
    grp[1]->SetAnimParamCached(RES_CARDINFO_LOSSES, RES_BLANK);
    grp[1]->SetAnimParamCached(RES_CARDINFO_DIGIT_0 + 2, RES_BLANK);
    grp[1]->SetAnimParamCached(RES_CARDINFO_DIGIT_0 + 1, RES_BLANK);
    grp[1]->SetAnimParamCached(RES_CARDINFO_DIGIT_0, RES_BLANK);
    for (int i = 0; i < 7; i++) {
        text[i] = new TextManager();
    }
    for (int k = 0; k < 6; k++) {
        text[k]->font = 1;
    }
    text[6]->font = 0;
    text[0]->SetTexture("8/8");
    text[1]->SetTexture(GetLangText(LANG_CHECK_VS_RESULTS, -1));
    text[2]->SetTexture(GetLangText(LANG_CHECK_VS_RACES, -1));
    text[3]->SetTexture(GetLangText(LANG_CHECK_RACE_COUNT, -1), pd->wins + pd->losses);
    text[4]->SetTexture(GetLangText(LANG_CHECK_WINS, -1));
    text[5]->SetTexture(GetLangText(LANG_CHECK_WIN_COUNT, -1), pd->wins);
    text[6]->SetTexture(GetLangText(LANG_CHECK_PAGE, -1));
    text[0]->advance = -6.0f;
    text[6]->advance = -1.0f;
    text[1]->advance = -2.0f;
    for (int k = 2; k < 6; k++) {
        text[k]->advance = -1.0f;
    }
    int i;
    for (i = 0; i < 7; i++) {
        text[i]->SetPos(kBattleTextPos[i].x, kBattleTextPos[i].y);
    }
    if (isEnglishVersion()) {
        text[2]->font = 0;
        text[4]->font = 0;
        text[0]->SetPos(g_cardCheckTitlePos.x, g_cardCheckTitlePos.y);
    }
    for (i = 0; i < 7; i++) {
        text[i]->ApplyAlign();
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
            delete grp[i];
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
        ReleaseResource(i + RES_CARDINFO_DIGIT_0);
        ReleaseResource(i + RES_WINS_DIGIT_0);
    }
}

/* Moves the parts with the slide, then runs the shine over the win marks:
 * a value that rises for 16 frames every 136 enters at the first mark,
 * moves one mark right along the first row each frame, and every row
 * takes the row above it a frame later. Draw shows one mark per win. */
int clFlowCCBattle::Update() {
    InputPlayer &pl = *GetInputManager()->GetPlayer(0);
    UpdateSlide();
    if (IsIdle() != 1) {
        for (int i = 0; i < 3; i++) {
            const Vec2 &p = kBattleGrpPos[i];
            if (grp[i] != 0) {
                grp[i]->sprite->x = p.x + slide;
            }
        }
        for (int i = 0; i < 7; i++) {
            const Vec2 &p = kBattleTextPos[i];
            text[i]->SetPos(p.x + slide, p.y);
        }
        if (isEnglishVersion()) {
            text[0]->SetPos(g_cardCheckTitlePos.x + slide, g_cardCheckTitlePos.y);
            text[2]->SetPos(text[2]->x, 4.0f + text[2]->y);
            text[4]->SetPos(text[4]->x, 4.0f + text[4]->y);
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
            grp[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
}

void clFlowCCBattle::Draw() {
    for (int i = 0; i < 2; i++) {
        if (grp[i] != 0) {
            grp[i]->sprite->Draw();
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
            Sprite *s = grp[2]->sprite;
            s->SetPos(x + slide, y);
            grp[2]->sprite->SetAnimTime(grid[idx]);
            grp[2]->sprite->Draw();
            x += 30.0f;
        }
        y += 32.0f;
    }
}

void clFlowCCBattle::SlideIn() {}

void clFlowCCBattle::OnHidden() {}

void clFlowCCBattle::Unused14() {}

clFlowCardCheck::clFlowCardCheck() :
    stickLatch(0), page(PAGE_DATE), prevPage(-1), timer(0), state(STATE_START), timeLeft(30.0f), result(-1),
    indicator(0) {
    PlayerData *pd = &g_playerData;
    for (int k = 0; k < 8; k++) {
        pages[k] = 0;
    }
    SetSyncTarget(FLOW_CARD);
    if (teSingleton<clMenuInput>::GetInstance()) {
        clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
        in->SetEnabled(1);
    }
    InitBGM();
    SetupBgSprites(1);
    FlowGuide_Open(0x1AD7);
    FlowGuide_SetText(0x1AD7);
    FlowTimer_Set(timeLeft);
    for (int k = 0; k < 8; k++) {
        pages[k] = 0;
    }
    for (int i = 0; i < 60; i++) {
        PreloadResource(pd->CardRes(i));
    }
    indicator = new SpritePairOwner(0x74, 0x14, RES_JOU_CAPTION_CANCEL_WIDE, RES_JOU_CAPTION_PAGE, 5);
    indicator->SetFrontPos(383.0f, 450.0f);
    indicator->SetBackPos(193.0f, 454.0f);
    indicator->SetFrontHandlePos(451.0f, 450.0f);
    indicator->SetBackHandlePos(265.0f, 450.0f);
    indicator->Tick();
    InitRumbleController(1);
}

clFlowCardCheck::~clFlowCardCheck() {
    FlowTimer_Set(-1.0f);
    PlayerData *pd = &g_playerData;
    for (int i = 0; i < 60; i++) {
        ReleaseResource(pd->CardRes(i));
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

/* Returns -1 while the screen runs, then FLOW_CLASS. The page button
 * (held == 3) closes the page and opens the next of the eight in turn
 * (date, items, the two character item pages, GP 50/100/150cc, battle),
 * creating it if needed; the old page is freed once it has closed. Button
 * 0x2000, a new accelerator press (one held when the screen opened must be
 * let go first) or the end of the 30 seconds leaves. Both cabinet lamps
 * (SetRumbleOutput) are lit while browsing. */
int clFlowCardCheck::Update() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    switch (state) {
    case STATE_START:
        state = STATE_OPEN;
        break;
    case STATE_OPEN:
        pages[PAGE_DATE] = new clFlowCCDate();
        pages[page]->Open(18);
        state = STATE_BROWSE;
        SetRumbleOutput(0, 1);
        SetRumbleOutput(1, 1);
        if (GetInputManager()->GetPlayer(0)->GetAccelerator() >= 0.5f) {
            stickLatch = 1;
        }
        break;
    case STATE_BROWSE:
        if (in->held == 3) {
            SetRumbleMode(1, RUMBLE_FLASH, 1);
            UiSE_SelectChange();
            if (prevPage < 0) {
                prevPage = page;
                pages[page]->Close(18);
                if (++page >= PAGE_COUNT) {
                    page = PAGE_DATE;
                }
                if (pages[page] == 0) {
                    switch (page) {
                    case PAGE_DATE:
                        pages[page] = new clFlowCCDate();
                        break;
                    case PAGE_ITEM:
                        pages[page] = new clFlowCCItem();
                        break;
                    case PAGE_CHARA_1:
                        pages[page] = new clFlowCCCharaItem(0);
                        break;
                    case PAGE_CHARA_2:
                        pages[page] = new clFlowCCCharaItem(1);
                        break;
                    case PAGE_GP_50:
                        pages[page] = new clFlowCCGP(CCCLASS_50);
                        break;
                    case PAGE_GP_100:
                        pages[page] = new clFlowCCGP(CCCLASS_100);
                        break;
                    case PAGE_GP_150:
                        pages[page] = new clFlowCCGP(CCCLASS_150);
                        break;
                    case PAGE_BATTLE:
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
            InputManager *mgr = GetInputManager();
            if (mgr->GetPlayer(0)->GetAccelerator() < 0.5f) {
                stickLatch = 0;
            }
            if (mgr->GetPlayer(0)->GetPressed(INPUT_ITEM) ||
                (mgr->GetPlayer(0)->GetAccelerator() >= 0.5f && stickLatch == 0) || timeLeft <= 0.0f) {
                timeLeft = -1.0f;
                UiSE_Decide2();
                state = STATE_EXIT;
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
        break;
    case STATE_EXIT:
        state = STATE_START;
        result = FLOW_CLASS;
        break;
    }
    for (int i = 0; i < PAGE_COUNT; i++) {
        clFlowCCInterface *p = pages[i];
        if (p != 0 && p->active == 1) {
            p->Update();
        }
    }
    indicator->Tick();
    timeLeft -= 0.016666668f;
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
    indicator->Draw();
}
