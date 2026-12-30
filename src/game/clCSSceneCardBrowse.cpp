/*
 * clCSSceneCardBrowse (0x80157F1C..0x8015B70C): the card browse scene and
 * its page helpers, written in reverse address order (deferred generation).
 */

#include "game/DegToRad.h"
#include "game/Rumble.h"
#include "game/PreviewModel.h"
#include "game/clGame.h"
#include "game/types/clMenuInput.h"
#include "game/GameIds.h"
#include "game/misc3d/Draw2D.h"
#include "game/PlayerDataProgress.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/clMnPedalTasks.h"
#include "game/types/clCSPartsPedal.h"
#include "game/types/clCSKartModel.h"
#include "game/types/clInputInterface.h"
#include "game/clMnBackTask.h"
#include "game/SpriteHandle.h"
#include "sysdolphin/baselib/state.h"
#include "game/InputMgr.h"
#include "game/clsound/ClSound.h"
#include "game/UISeHelpers.h"
#include "game/GetLangText.h"
#include "game/ItemTables.h"
#include "game/types/ItemClassColor.h"
#include "game/CourseTables.h"
#include "game/RankLog.h"
#include "game/InputButtons.h"
#include "game/types/teSingleton.h"
#include "game/speed_curves.h"
#include "game/shared_param_table.h"
#include "game/KeepWithin.h"

/* What a cup's line of the grand prix page shows as cleared. */
enum {
    CUPDATA_ROUNDS = 0xF,      /* one bit per round */
    CUPDATA_CHALLENGE = 0x10,
    CUPDATA_ALL = CUPDATA_ROUNDS | CUPDATA_CHALLENGE
};

/* The card browse scene: five pages of what the card in the reader holds
 * (settings, items, grand prix, versus and time attack records); the first
 * page also sets the card's BGM volume and camera. */
struct clCSSceneCardBrowse : clSceneInterface {
    virtual ~clCSSceneCardBrowse();
    virtual void Destroy();
    virtual void Update();
    void ApplyVolume();
    virtual void Draw();
    /* state: fade in, browse a page, slide to the next page, leave (sets
     * the sync target), fade out. */
    enum State {
        STATE_FADE_IN = 0,
        STATE_BROWSE = 1,
        STATE_SLIDE = 2,
        STATE_LEAVE = 8,
        STATE_FADE_OUT = 9
    };
    /* page / nextPage, after the Draw*Data member each draws. */
    enum Page {
        PAGE_BASIC = 0,
        PAGE_ITEM = 1,
        PAGE_GRANDPRIX = 2,
        PAGE_VERSUS = 3,
        PAGE_TIMEATTACK = 4,
        PAGE_COUNT = 5
    };
    unsigned char active; char pad9[3];
    int state; float timer;
    int page;                /* Page */
    int nextPage;
    unsigned char brakeHeld, brakePressed; char pad1e[2]; /* brake pedal past 0.7; pressed only on the first frame (toggles the camera) */
    PlayerData *player;
    clCSKartModel *driver;
    int timeout;             /* frames left (1800 = 30 s) */
    clMnTimeSprTask *timeSpr;   /* the countdown */
    clMnPedalSprTask *pedalSpr; /* the pedal prompt */
    clCSPartsPageChange *badge; clCSPartsPedal *prompt; clCSPartsHandle *item, *extraItem;
    float blink;
    int character;           /* the driver shown (PlayerData::variant) */
    bool camera;    /* PlayerData::camera, toggled on page 0 */
    float volumeNoticeTimer, volumePulseTimer;    /* page 0: volume warning and volume pulse timers */
    unsigned char volume;    /* PlayerData::volume, 0..4 */
    float blink2;            /* page 1: the selected item's bounce */
    int count;               /* page 1: items unlocked */
    int selItem;             /* page 1: selected item index, -1 for none */
    int lastItem;            /* PlayerData::lastGetItem */
    /* page 2 (grand prix): rule bit 0 adds the ura tag, rule 2 and up shows
     * 150cc in place of the challenge; flags[cup] is CUPDATA_*. Nothing in the scene writes them. */
    int rule;
    unsigned char flags[6]; char pad76[2];
    unsigned short wins, losses;
    signed char digitsA[3], digitsB[3]; /* wins / losses, hundreds tens ones */
    int scroll, scrollTimer; /* page 3 */
    float time[6]; int course[6]; int mode[6]; int reverse[6]; int kind[6]; /* page 4 records
        * (reverse: the REVERSE label); the ctor clears the first four and
        * nothing fills them, so the page shows none */
    clCSSceneCardBrowse();
    void UpdatePage(int mode);
    void DrawTimeAttackData(int layer, float x, float y, float alpha);
    void DrawVersusData(int layer, float x, float y, float alpha);
    void DrawGrandPrixData(int layer, float x, float y, float alpha);
    void DrawItemData(int layer, float x, float y, float alpha);
    void DrawBasicData(int layer, float x, float y, float alpha);
    void DrawPage(int page, int layer, float x, float y, float alpha);
};

clSceneInterface *clCSSceneCardBrowse_Create(void) {
    return new clCSSceneCardBrowse;
}

/* Shared small-data constants used by the scene helpers. */

typedef clInputInterface InputPlayer;

/* clGame.cpp's; clGame.h fails the host build of this unit (linkage) */
class clRankLog;

/* The TU .rodata 0x803678D8..0x80367F68: shared curve, color and layout
 * tables, followed by the scene text pool. */

/* RGB colours, three words each. */

static const float optionPositions[5] = {
    -153.0f, -105.0f, -59.0f, -15.0f, 32.0f,
};

static const float optionIconX[5] = {
    -17.0f, 69.0f, 155.0f, 241.0f, 337.0f,
};

static const float optionMarkX[5] = {
    -17.0f, 49.0f, 135.0f, 221.0f, 307.0f,
};

static const int winMilestones[17] = {
    3, 5, 7, 10, 15, 20, 25, 30,
    35, 40, 45, 50, 60, 70, 80, 90,
    100,
};

/* Draws one page at (x, y) with alpha (pages slide in and out). */
inline void clCSSceneCardBrowse::DrawPage(int page, int layer, float x, float y, float alpha) {
    switch (page) {
    case clCSSceneCardBrowse::PAGE_BASIC:
        DrawBasicData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_ITEM:
        DrawItemData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_GRANDPRIX:
        DrawGrandPrixData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_VERSUS:
        DrawVersusData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_TIMEATTACK:
        DrawTimeAttackData(layer, x, y, alpha);
        break;
    }
}

static void DrawDigits(int layer, signed char *digits, float x, float y, float alpha) {
    for (int i = 0; i < 3; i++) {
        Draw2D_SpriteAlpha(layer, 64.0f * i + x, y, alpha, digits[i] + RES_GFONT64_DIGIT_0);
    }
}

/* Ids from ITEM_NO_EQUIP up are the stronger versions of the plain items
 * (g_itemAliasTable); the item page marks them with a plus. */
static int Item_IsSpecial(int id) {
    return id >= ITEM_NO_EQUIP;
}

/* The card screen's picture for overlay n (Item_GetOverlayIcon), -1 for
 * none. */
static unsigned int Item_CardOverlaySprite(int n) {
    int r;
    if (n < 0) {
        r = -1;
    } else {
        r = n + RES_CARD_ITEM_OVERLAY_0;
    }
    return r;
}

struct OptionDrawPoint { float x, y; };

/* A count's hundreds, tens and ones. */
static void SplitDigits3(signed char *digits, const unsigned short &count) {
    digits[0] = count / 100;
    digits[1] = (count - digits[0] * 100) / 10;
    digits[2] = count - digits[0] * 100 - digits[1] * 10;
}

void clCSSceneCardBrowse::Destroy() {
    delete this;
}

/* The card data browser: the player's character, camera, volume, last item
 * and win/loss digits from g_playerData, the page tabs and pedal prompts,
 * and the page textures preloaded. */
clCSSceneCardBrowse::clCSSceneCardBrowse() {
    int i;
    SpriteHandle_ResetAll();
    PreviewModel_InitLists();
    active = 0;
    state = STATE_FADE_IN;
    timer = 0.0f;
    page = PAGE_BASIC;
    driver = 0;
    player = &g_playerData;
    brakeHeld = 0;
    brakePressed = 0;
    timeout = 1800;
    timeSpr = clMnTimeSprTask_Create(0, 0);
    timeSpr->SetPos(586.0f, 55.0f);
    pedalSpr = clMnPedalSprTask_Create(PEDALS_DONE, 0, 0);
    pedalSpr->SetPos(315.0f, 453.0f);
    badge = new clCSPartsPageChange;
    badge->obj = 0;
    badge->SetPos(77.0f, 453.0f);
    prompt = new clCSPartsPedal;
    item = new clCSPartsHandle(0);
    character = player->lastCharacter;
    camera = player->camera;
    volume = player->volume;
    if (character >= CHARA_COUNT) {
        character = 0;
    }
    KeepAtLeast(character, 0);
    driver = new clCSKartModel(character, 1);
    extraItem = new clCSPartsHandle(1);
    lastItem = player->lastGetItem;
    wins = player->wins;
    losses = player->losses;
    SplitDigits3(digitsA, wins);
    SplitDigits3(digitsB, losses);
    for (int i = 0; i < 4; ++i) {
        time[i] = 0.0f;
        course[i] = 0;
        mode[i] = 0;
        reverse[i] = 0;
        kind[i] = 0;
    }
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    SetRumbleMode(1, RUMBLE_BLINK_SLOW, -1);
    PreloadResource(RES_CARD_PAGE);
    PreloadResource(RES_CARD_PAGE_TABS);
    PreloadResource(RES_CARD_ROW_BGM_VOLUME);
    for (i = 0; i < 5; ++i) {
        PreloadResource(i + RES_CARD_VOLUME_0);
        PreloadResource(i + RES_CARD_VOLUME_0_GREY);
    }
    PreloadResource(RES_CARD_OPTION_FRAME);
    PreloadResource(RES_CARD_SHADOW);
    PreloadResource(Item_GetIconSprite(0));
    PreloadResource(RES_CARD_PLUS);
    for (i = 0; i < 60; ++i) {
        int itemId = PlayerData_GetUnlockedItemIdByIndex_U8(i);
        int extra = Item_GetOverlayIcon(itemId);
        PreloadResource(Item_GetIconSprite(itemId));
        if (extra >= 0) {
            PreloadResource(extra + RES_CARD_ITEM_OVERLAY_0);
        }
    }
    PreloadResource(RES_CARD_MARIO_KART_LOGO);
    PreloadResource(RES_CARD_BAR_PINK);
    PreloadResource(RES_CARD_BAR_PINK_END);
    PreloadResource(RES_CARD_BAR_BLUE);
    PreloadResource(RES_CARD_BAR_BLUE_END);
    for (i = 0; i < 7; ++i) {
        PreloadResource(i + RES_CARD_CUP_LABEL_MARIO);
    }
    PreloadResource(RES_CARD_URA_TAG);
    for (i = 0; i < 5; ++i) {
        PreloadResource(i + RES_CARD_ROUND_1);
        PreloadResource(i + RES_CARD_ROUND_1_GREY);
    }
    PreloadResource(RES_CARD_CLEAR_STAMP);
    for (i = 0; i < 10; ++i) {
        PreloadResource(i + RES_GFONT64_DIGIT_0);
    }
    PreloadResource(RES_CARD_STAR_BLUE_1);
    PreloadResource(RES_CARD_STAR_BLUE_0);
    PreloadResource(RES_CARD_STAGE_PANEL);
    PreloadResource(RES_CARD_SLOT);
    PreloadResource(RES_CARD_NEW_GREEN);
    for (i = 0; i < 6; ++i) {
        PreloadResource(i + RES_CARD_SLOT_DIGIT_1);
    }
    for (i = 0; i < 6; ++i) {
        PreloadResource(i + RES_CARD_STAGE_MARIO);
    }
    for (i = 0; i < 12; ++i) {
        PreloadResource(i + RES_CARD_COURSE_NAME_0);
    }
    switch (page) {
    case PAGE_BASIC:
        blink = 0.0f;
        volumeNoticeTimer = 60.0f;
        volumePulseTimer = 25.0f;
        i = volume;
        if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
            clSound::setStreamVolume(BGM_SYS_SLT, clSound::cardVolumeLevel(i));
        }
        break;
    case PAGE_ITEM:
        /* never runs: page is PAGE_BASIC here (the same slip as in Update,
         * selItem starts at 0) */
        i = 0;
        blink2 = 0.0f;
        selItem = i;
        count = i;
        for (; i < 60; ++i) {
            if (player->unlockFlags[i]) {
                ++count;
                if (selItem < 0) {
                    selItem = i;
                }
            }
        }
        if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
            clSound::setStreamVolume(BGM_SYS_SLT, clSound::getBgmVolume());
        }
        break;
    case PAGE_VERSUS:
        scroll = -1;
        scrollTimer = 0;
        break;
    case PAGE_GRANDPRIX:
    case PAGE_TIMEATTACK:
        break;
    }
}

clCSSceneCardBrowse::~clCSSceneCardBrowse() {
    SpriteHandle_ResetAll();
    PreviewModel_FreeLists();
    if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
        clSound::setStreamVolume(BGM_SYS_SLT, clSound::getBgmVolume());
    }
    if (timeSpr) {
        timeSpr->Finish();
    }
    if (pedalSpr) {
        pedalSpr->Finish();
    }
    if (badge) {
        delete badge;
    }
    if (prompt) {
        delete prompt;
    }
    if (item) {
        delete item;
    }
    if (extraItem) {
        delete extraItem;
    }
    if (driver) {
        delete driver;
    }
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
}

/* Page 1, basic data: the character and its kart model, the name, title
 * and plays left, the photo setting with the brake prompt, and the five
 * volume buttons; a changed volume shows a red notice for 60 frames and
 * two rings that grow from the chosen button over 25. */
void clCSSceneCardBrowse::DrawBasicData(int layer, float x, float y, float alpha) {
    OptionDrawPoint rowOrigin;
    float nameX, rowY;
    OptionDrawPoint tp;
    float pulseScale, pulseAlpha;
    int i;
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1Alpha(layer, 388.0f + x, 112.0f + y, alpha, "1/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        Draw2D_TextF1Alpha(layer, 35.0f + x, rowOrigin.y = 112.0f + y, alpha, "基本データ");
        Draw2D_TextF1Alpha(layer, 366.0f + x, rowOrigin.y, alpha, "1/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "ページ");
    }
    const char *texture = GetLangText(LANG_BROWSE_CHARACTER);
    Draw2D_TextF0Alpha(layer, 30.0f + x, tp.y = 156.0f + y, alpha, texture);
    texture = Chara_GetName(character);
    Draw2D_TextF1Alpha(layer, 34.0f + x, 184.0f + y, alpha, texture);
    driver->SetViewOffset(140.0f + x, 370.0f + y);
    driver->SetRotationY(MTXDegToRad(-8.0f));
    driver->SetRotationX(MTXDegToRad(10.0f));
    driver->SetScale(0.018f, 0.018f, 0.018f);
    driver->SetAlpha(alpha);
    driver->Animate();
    PreviewModel_Queue(driver, layer);
    texture = GetLangText(LANG_BROWSE_NAME);
    float imageX = 268.0f + x;
    Draw2D_TextF0Alpha(layer, imageX, tp.y, alpha, texture);
    nameX = 388.0f + x;
    Draw2D_WTextF1Alpha(layer, nameX, 152.0f + y, alpha, player->name);
    Draw2D_TextF0Alpha(layer, imageX, 188.0f + y, alpha, GetLangText(LANG_BROWSE_TITLE));
    clRankLog *global = teSingleton<clRankLog>::GetInstance();
    const char *title = "";
    if (global) {
        title = global->GetTitleNameGlobal();
    }
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1ScaledAlpha(layer, nameX, 184.0f + y, 1.0f, 1.0f, alpha, title);
    } else {
        Draw2D_TextF1ScaledAlpha(layer, nameX, 184.0f + y, 0.9f, 1.0f, alpha, title);
    }
    Draw2D_TextF0Alpha(layer, imageX, 220.0f + y, alpha, GetLangText(LANG_BROWSE_CARD_LIFE));
    int count = player->playsLeft - 1;
    count = count >= 0 ? count : 0;
    Draw2D_TextF1Alpha(layer, nameX, 216.0f + y, alpha, GetLangText(LANG_BROWSE_PLAYS_LEFT), count);
    rowOrigin.x = 435.0f + x;
    Draw2D_SpriteAlpha(layer, rowOrigin.x, 256.0f + y, alpha, RES_CARD_ROW_SOLO_PHOTO);
    if (camera) {
        Draw2D_SpriteAlpha(layer, 301.0f + x, rowY = 308.0f + y, alpha, RES_CARD_PHOTO_YES);
        Draw2D_SpriteAlpha(layer, 444.0f + x, rowY, alpha, RES_CARD_PHOTO_NO_GREY);
    } else {
        Draw2D_SpriteAlpha(layer, 301.0f + x, rowY = 308.0f + y, alpha, RES_CARD_PHOTO_YES_GREY);
        Draw2D_SpriteAlpha(layer, 444.0f + x, rowY, alpha, RES_CARD_PHOTO_NO);
    }
    prompt->SetLayer(layer);
    prompt->SetPos(591.0f + x, 305.0f + y);
    prompt->alpha = alpha;
    prompt->Draw();
    rowY = 356.0f + y;
    Draw2D_SpriteAlpha(layer, rowOrigin.x, rowY, alpha, RES_CARD_ROW_BGM_VOLUME);
    rowOrigin.y = 33.0f + rowY;
    for (i = 0; i < 5; i++) {
        if (volume == i) {
            Draw2D_SpriteAlpha(layer, rowOrigin.x + optionPositions[i], rowOrigin.y, alpha, RES_CARD_VOLUME_0 + i);
        } else {
            Draw2D_SpriteAlpha(layer, rowOrigin.x + optionPositions[i], rowOrigin.y, alpha, RES_CARD_VOLUME_0_GREY + i);
        }
    }
    if (volumeNoticeTimer < 60.0f) {
        texture = GetLangText(LANG_SETTING_CHANGED);
        Draw2D_TextF0RGBA(layer, 428.0f + x, rowY, 1.0f, 0.0f, 0.0f, alpha, texture);
    } else if (isEnglishVersion() == 0) {
        Draw2D_TextF0Alpha(layer, 428.0f + x, rowY, alpha, "音量を変更できます。");
    }
    item->SetLayer(layer);
    item->SetPos(526.0f + x, 388.0f + y);
    item->alpha = alpha;
    item->Draw();
    if (volumePulseTimer < 25.0f) {
        float t = volumePulseTimer;
        if (t < 10.0f) {
            pulseAlpha = t / 10.0f;
            pulseScale = 0.5f + (0.5f * t) / 10.0f;
        } else if (t < 20.0f) {
            pulseScale = 1.0f + (t - 10.0f) / 10.0f;
            pulseAlpha = 1.0f - (t - 10.0f) / 10.0f;
        }
        /* Original slip: from 20 to 24 neither is set, and the first ring
         * is drawn with whatever f28 / f29 held on entry
         * (original_bugs.md). */
        Draw2D_SpriteScaledAlpha(layer, rowOrigin.x + optionPositions[volume], rowOrigin.y, pulseScale,
                                 pulseScale, pulseAlpha * alpha, RES_CARD_OPTION_FRAME);
        t = volumePulseTimer;
        if (t > 5.0f) {
            if (t < 15.0f) {
                float d = t - 5.0f;
                pulseScale = 0.5f + (0.5f * d) / 10.0f;
                pulseAlpha = d / 10.0f;
            } else if (t < 25.0f) {
                pulseScale = 1.0f + (t - 15.0f) / 10.0f;
                pulseAlpha = 1.0f - (t - 15.0f) / 10.0f;
            }
            Draw2D_SpriteScaledAlpha(layer, rowOrigin.x + optionPositions[volume], rowOrigin.y,
                                     pulseScale, pulseScale, pulseAlpha * alpha, RES_CARD_OPTION_FRAME);
        }
    }
}

/* Page 2, items: the count of the 60 unlocked, a 5 x 12 grid of item
 * tiles (the cursor's row bright, the others dimmed, locked ones as the
 * unknown tile, stronger items with a plus), a mark on the last item won,
 * and the selected item large with its name and three description lines. */
void clCSSceneCardBrowse::DrawItemData(int layer, float x, float y, float alpha) {

    if (isEnglishVersion() == 1) {
        Draw2D_TextF0Alpha(layer, 35.0f + x, 112.0f + y, alpha, "Number of item(s) received %02d/%d",
                           count, 60);
        Draw2D_TextF1Alpha(layer, 388.0f + x, 112.0f + y, alpha, "2/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        float rowY2;
        Draw2D_TextF1Alpha(layer, 35.0f + x, 112.0f + y, alpha, "アイテム獲得数%02d", count);
        Draw2D_TextF0Alpha(layer, (280.0f + x) - 16.0f, rowY2 = 114.0f + y, alpha, "／%d個中", 60);
        Draw2D_TextF1Alpha(layer, 366.0f + x, 112.0f + y, alpha, "2/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, rowY2, alpha, "ページ");
    }
    int idx;
    int j;
    int i;
    int cursorRow = selItem / 12;
    unsigned char special;
    for (i = 0; i < 5; i++) {
        float cy = y + (34.0f * i + 155.0f);
        for (j = 0; j < 12; j++) {
            idx = i * 12 + j;
            float cx = x + (46.0f * j + 65.0f);
            Draw2D_SpriteAlpha(layer, cx, cy, alpha, RES_CARD_SHADOW);
            int id = PlayerData_GetUnlockedItemIdByIndex_U8(idx);
            special = Item_IsSpecial(id);
            if (i == cursorRow) {
                if (selItem != idx) {
                    if (player->unlockFlags[idx]) {
                        Draw2D_SpriteScaledAlpha(layer, cx, cy, 0.75f, 0.75f, alpha,
                                                 Item_GetIconSprite(id));
                        if (special) {
                            Draw2D_SpriteScaledAlpha(layer, 15.0f + cx, cy - 10.5f, 0.75f, 0.75f, alpha,
                                                     RES_CARD_PLUS);
                        }
                    } else {
                        Draw2D_SpriteScaledAlpha(layer, cx, cy, 0.75f, 0.75f, alpha, Item_GetIconSprite(0));
                    }
                }
            } else if (player->unlockFlags[idx]) {
                Draw2D_SpriteScaledRGBA(layer, cx, cy, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, alpha,
                                        Item_GetIconSprite(id), 0);
                if (special) {
                    Draw2D_SpriteScaledRGBA(layer, 15.0f + cx, cy - 10.5f, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f,
                                            alpha, RES_CARD_PLUS, 0);
                }
            } else {
                Draw2D_SpriteScaledRGBA(layer, cx, cy, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, alpha,
                                        Item_GetIconSprite(0), 0);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 12; j++) {
            idx = i * 12 + j;
            if (selItem != idx && player->unlockFlags[idx]) {
                if (lastItem == PlayerData_GetUnlockedItemIdByIndex_U8(idx)) {
                    float rx = 46.0f * j + 65.0f;
                    float ry = 34.0f * i + 155.0f;
                    if (i == cursorRow) {
                        Draw2D_SpriteScaledRGBA(layer, x + rx, y + ry, 0.75f, 0.75f, 1.0f, 1.0f, 1.0f, alpha,
                                                RES_CARD_NEW_RED, 0);
                    } else {
                        Draw2D_SpriteScaledRGBA(layer, x + rx, y + ry, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, alpha,
                                                RES_CARD_NEW_RED, 0);
                    }
                }
            }
        }
    }
    float py;
    float px = 317.0f + x;
    py = 368.0f + y;
    Draw2D_SpriteAlpha(layer, px, py, alpha, RES_CARD_MARIO_KART_LOGO);
    if (selItem >= 0) {
        float selX;
        float selY;
        float sx;
        float cy2;
        float cx2;
        float tx;
        float sy;
        int id = PlayerData_GetUnlockedItemIdByIndex_U8(selItem);
        special = Item_IsSpecial(id);
        selX = 46.0f * (selItem % 12) + 65.0f;
        selY = 34.0f * (selItem / 12) + 155.0f;
        int overlay = Item_GetOverlayIcon(id);
        int kind = Item_GetTier(id);
        int overlaySprite = Item_CardOverlaySprite(overlay);
        ItemClassColor *col = ItemClass_GetColor(kind);
        extraItem->SetLayer(layer);
        extraItem->SetPos(599.0f + x, 356.0f + y);
        extraItem->alpha = alpha;
        extraItem->Draw();
        if (blink2 < 10.0f) {
            sx = 0.75f + 0.28f * blink2 / 10.0f;
            sy = 0.75f + 0.58f * blink2 / 10.0f;
        } else if (blink2 < 14.0f) {
            float d = blink2 - 10.0f;
            sx = 0.12f * d / 4.0f + 1.03f;
            sy = 1.33f - 0.3f * d / 4.0f;
        } else if (blink2 < 18.0f) {
            float d = blink2 - 14.0f;
            sx = 1.15f - 0.12f * d / 4.0f;
            sy = 0.3f * d / 4.0f + 1.03f;
        } else if (blink2 < 24.0f) {
            float d = blink2 - 18.0f;
            sx = 1.03f - 0.28f * d / 6.0f;
            sy = 1.33f - 0.09f * d / 6.0f;
        } else if (blink2 < 30.0f) {
            float d = blink2 - 24.0f;
            sx = 0.75f - 0.1f * d / 6.0f;
            sy = 1.24f - 0.09f * d / 6.0f;
        } else if (blink2 < 42.0f) {
            float d = blink2 - 30.0f;
            sx = 0.65f + 0.03f * d / 12.0f;
            sy = 1.15f - 0.34f * d / 12.0f;
        } else {
            float d = blink2 - 42.0f;
            sx = 0.68f + 0.12f * d / 3.0f;
            sy = 0.71f + 0.04f * d / 3.0f;
        }
        cx2 = x + selX;
        cy2 = y + selY;
        Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, RES_CARD_SHADOW);
        if (player->unlockFlags[selItem]) {
            Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, Item_GetIconSprite(id));
            if (special) {
                Draw2D_SpriteScaledAlpha(layer, 20.0f * sx + cx2, cy2 - 14.0f * sy, sx, sy, alpha, RES_CARD_PLUS);
            }
            if (lastItem == id) {
                Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, RES_CARD_NEW_RED);
            }
            Draw2D_SpriteAlpha(layer, px - 104.0f, 1.0f + py, alpha, overlaySprite);
            Draw2D_SpriteAlpha(layer, px - 40.0f, 8.0f + py, alpha, Item_GetIconSprite(id));
            if (special) {
                Draw2D_SpriteAlpha(layer, px - 20.0f, py - 6.0f, alpha, RES_CARD_PLUS);
            }
            if (col) {
                Draw2D_TextF0RGBA(layer, px - 192.0f, py - 29.0f, col->r, col->g, col->b, col->a * alpha,
                                  Item_GetLocalizedName(id));
            } else {
                Draw2D_TextF0Alpha(layer, px - 192.0f, py - 29.0f, alpha, Item_GetLocalizedName(id));
            }
            Draw2D_TextF0Alpha(layer, tx = 12.0f + px, py - 25.0f, alpha, Item_GetDescription(id, 0));
            Draw2D_TextF0Alpha(layer, tx, py - 3.0f, alpha, Item_GetDescription(id, 1));
            Draw2D_TextF0Alpha(layer, tx, 19.0f + py, alpha, Item_GetDescription(id, 2));
        } else {
            Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, Item_GetIconSprite(0));
        }
    }
}

/* Page 3, grand prix: a bar per cup (pink once all four rounds and the
 * challenge are cleared), the round buttons (a round lights once the one
 * before it is cleared) with clear stamps, and the challenge, or the
 * 150cc tag from rule 2 on. The sixth cup is unknown until the first five
 * have all their rounds. */
void clCSSceneCardBrowse::DrawGrandPrixData(int layer, float x, float y, float alpha) {

    if (isEnglishVersion() == 1) {
        Draw2D_TextF0Alpha(layer, 35.0f + x, 112.0f + y, alpha, "Grand Prix mode");
        Draw2D_TextF1Alpha(layer, 388.0f + x, 112.0f + y, alpha, "3/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        Draw2D_TextF1Alpha(layer, 35.0f + x, 112.0f + y, alpha, "グランプリモード　データ");
        Draw2D_TextF1Alpha(layer, 366.0f + x, 112.0f + y, alpha, "3/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "ページ");
    }
    unsigned char allSet = 1;
    for (int i = 0; i < 6; i++) {
        /* computed in the loop: the compiler moves these two sums out, but
         * not the sums that use them (300.0f + colX ...), which the target
         * pools in source order */
        float colX = 217.0f + x;
        float lineY = 48.0f * i + (162.0f + y);
        if ((flags[i] & CUPDATA_ALL) == CUPDATA_ALL) {
            Draw2D_SpriteAlpha(layer, colX, lineY, alpha, RES_CARD_BAR_PINK);
            Draw2D_SpriteAlpha(layer, 300.0f + colX, lineY, alpha, RES_CARD_BAR_PINK_END);
        } else {
            if (i < 5 && (flags[i] & CUPDATA_ROUNDS) != CUPDATA_ROUNDS) {
                allSet = 0;
            }
            Draw2D_SpriteAlpha(layer, colX, lineY, alpha, RES_CARD_BAR_BLUE);
            Draw2D_SpriteAlpha(layer, 300.0f + colX, lineY, alpha, RES_CARD_BAR_BLUE_END);
        }
        if (i == 5 && !allSet) {
            Draw2D_SpriteAlpha(layer, colX - 128.0f, lineY - 9.0f, alpha, RES_CARD_CUP_LABEL_UNKNOWN);
        } else {
            Draw2D_SpriteAlpha(layer, colX - 128.0f, lineY - 9.0f, alpha, i + RES_CARD_CUP_LABEL_MARIO);
            if ((rule & 1) == 1) {
                Draw2D_SpriteAlpha(layer, colX - 92.0f, 4.0f + lineY, alpha, RES_CARD_URA_TAG);
            }
        }
        float iconY = -4.0f + lineY;
        float markY = -9.0f + lineY;
        for (int j = 0; j < 4; j++) {
            if (i == 5 && !allSet) {
                Draw2D_SpriteAlpha(layer, colX + optionIconX[j], iconY, alpha, j + RES_CARD_ROUND_1_GREY);
            } else {
                if (j < 1 || (flags[i] & (1 << (j - 1)))) {
                    Draw2D_SpriteAlpha(layer, colX + optionIconX[j], iconY, alpha, j + RES_CARD_ROUND_1);
                } else {
                    Draw2D_SpriteAlpha(layer, colX + optionIconX[j], iconY, alpha, j + RES_CARD_ROUND_1_GREY);
                }
                if (flags[i] & (1 << j)) {
                    Draw2D_SpriteAlpha(layer, colX + optionMarkX[j], markY, alpha, RES_CARD_CLEAR_STAMP);
                }
            }
        }
        if (rule < 2) {
            if ((flags[i] & CUPDATA_ROUNDS) == CUPDATA_ROUNDS) {
                Draw2D_SpriteAlpha(layer, colX + optionIconX[4], iconY, alpha, RES_CARD_CHALLENGE);
                if (flags[i] & CUPDATA_CHALLENGE) {
                    Draw2D_SpriteAlpha(layer, colX + optionMarkX[4], markY, alpha, RES_CARD_CLEAR_STAMP);
                }
            } else {
                Draw2D_SpriteAlpha(layer, colX + optionIconX[4], iconY, alpha, RES_CARD_CHALLENGE_GREY);
            }
        } else {
            Draw2D_SpriteAlpha(layer, 342.0f + colX, lineY, alpha, RES_CARD_150CC);
        }
    }
}

/* Page 4, versus: the wins and losses in big digits and 100 places, a cup
 * for each win (their shine runs along the diagonals as scroll grows) and
 * stars for the rest, blue on the milestones and numbered every tenth. */
void clCSSceneCardBrowse::DrawVersusData(int layer, float x, float y, float alpha) {
    float colX;
    float gridY;
    float rowY;

    if (isEnglishVersion() == 1) {
        float rowY;
        Draw2D_TextF0Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "Versus race result");
        Draw2D_TextF1Alpha(layer, 388.0f + x, rowY, alpha, "4/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        float rowY;
        Draw2D_TextF1Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "対戦成績　データ");
        Draw2D_TextF1Alpha(layer, 366.0f + x, rowY, alpha, "4/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "ページ");
    }
    rowY = 184.0f + y;
    DrawDigits(layer, digitsA, 100.0f + x, rowY, alpha);
    DrawDigits(layer, digitsB, 388.0f + x, rowY, alpha);
    if (isEnglishVersion() == 1) {
        float rowY;
        Draw2D_TextF1Alpha(layer, 272.0f + x, rowY = 204.0f + y, alpha, "Wins");
        Draw2D_TextF1Alpha(layer, 560.0f + x, rowY, alpha, "Lose");
    } else {
        float rowY;
        Draw2D_TextF1Alpha(layer, 272.0f + x, rowY = 204.0f + y, alpha, "勝");
        Draw2D_TextF1Alpha(layer, 560.0f + x, rowY, alpha, "敗");
    }
    colX = 35.0f + x;
    gridY = 232.0f + y;
    for (int i = 0; i < 100; i++) {
        int col = i % 20;
        int row = i / 20;
        float px = 30.0f * col + colX;
        float py = 32.0f * row + gridY;
        int id = RES_CARD_WIN_EMPTY;
        if (i < wins) {
            int k = col + row;
            id = RES_CARD_WIN_CUP;
            if (k <= scroll) {
                int v = ((scroll - k) * 4 + scrollTimer) / 4;
                if (v < 6) {
                    id = v + RES_CARD_WIN_CUP;
                }
            }
        } else {
            if (row & 1) {
                id = RES_CARD_WIN_EMPTY_ALT;
            }
            for (int j = 0; j < 17; j++) {
                if (i + 1 == winMilestones[j]) {
                    id--;
                    if ((i + 1) % 10 == 0) {
                        id = i / 10 + RES_CARD_WIN_10;
                    }
                    break;
                }
            }
        }
        Draw2D_SpriteAlpha(layer, px, py, alpha, id);
    }
    if (isEnglishVersion() == 1) {
        float rowY;
        Draw2D_TextF1ScaledAlpha(layer, 56.0f + x, rowY = 392.0f + y, 0.7f, 1.0f, alpha,
                                 "Versus Race count %03d", wins + losses);
        Draw2D_TextF1ScaledAlpha(layer, 368.0f + x, rowY, 0.7f, 1.0f, alpha, "Number of Wins %03d",
                                 wins);
    } else {
        float rowY;
        Draw2D_TextF1Alpha(layer, 56.0f + x, rowY = 392.0f + y, alpha, "対戦レース数");
        Draw2D_TextF1Alpha(layer, 248.0f + x, rowY, alpha, "%03d戦", wins + losses);
        Draw2D_TextF1Alpha(layer, 368.0f + x, rowY, alpha, "優勝回数");
        Draw2D_TextF1Alpha(layer, 512.0f + x, rowY, alpha, "%03d勝", wins);
    }
}

/* The column's position is worked out inside the loop: `by` is assigned
 * there, so the compiler moves `238.0f + y` and `80.0f + x` in front of the
 * loop but not the row offsets taken from `by` (`by - 52.0f`, `15.0f + by`),
 * which the target computes again for each column. With both sums written
 * in front of the loop every offset is moved out as well (1200 bytes for
 * 1144); that form was held by `#pragma opt_loop_invariants off` until
 * 12-24. */
void clCSSceneCardBrowse::DrawTimeAttackData(int layer, float x, float y, float alpha) {
    float dy;

    if (isEnglishVersion() == 1) {
        float rowY;
        Draw2D_TextF0Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "Time attack record");
        Draw2D_TextF1Alpha(layer, 388.0f + x, rowY, alpha, "5/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        float rowY;
        Draw2D_TextF1Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "タイムアタック　データ");
        Draw2D_TextF1Alpha(layer, 366.0f + x, rowY, alpha, "5/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "ページ");
    }
    for (int i = 0; i < 4; i++) {
        float px = 60.0f + (120.0f * (float)i + (80.0f + x));
        float by = 238.0f + y;
        Draw2D_SpriteScaledAlpha(layer, px, by, 0.85f, 0.85f, alpha, RES_CARD_STAGE_PANEL);
        if (time[i] > 0.0f) {
            Draw2D_SpriteAlpha(layer, px - 14.0f, by - 52.0f, alpha, RES_CARD_SLOT);
            Draw2D_SpriteAlpha(layer, 33.0f + px, by - 52.0f, alpha, i + RES_CARD_SLOT_DIGIT_1);
            Draw2D_SpriteScaledAlpha(layer, px - 1.0f, by - 15.0f, 0.5f, 0.5f, alpha, course[i] + RES_CARD_STAGE_MARIO);
            if (kind[i] == 2) {
                Draw2D_SpriteScaledAlpha(layer, 30.0f + px, by - 5.0f, 0.4f, 0.4f, alpha, RES_CARD_150CC_TAG);
            }
            Draw2D_SpriteAlpha(layer, px - 1.0f, 15.0f + by, alpha,
                               RES_CARD_COURSE_NAME_0 + course[i] * 2 + mode[i]);
            if (reverse[i] != 0) {
                if (isEnglishVersion() == 1) {
                    Draw2D_TextF0Alpha(layer, px - 28.0f, 32.0f + by, alpha, GetLangText(LANG_REVERSE));
                } else {
                    Draw2D_TextF0Alpha(layer, px - 10.0f, 32.0f + by, alpha, GetLangText(LANG_REVERSE));
                }
            }
            dy = 48.0f + by;
            px -= 32.0f;
            for (int j = 0; j < 8; j++) {
                Draw2D_SpriteAlpha(layer, 10.0f * (float)j + px, dy, alpha,
                                   Time_GetClockDigit(7 - j, time[i]) + RES_BLANK);
            }
        } else {
            Draw2D_TextF0Alpha(layer, px - 6.0f, by - 8.0f, alpha, "NO");
            Draw2D_TextF0Alpha(layer, px - 18.0f, 10.0f + by, alpha, "DATA");
        }
    }
}

inline void clCSSceneCardBrowse::ApplyVolume() {
    player->volume = volume;
    volumeNoticeTimer = 0.0f;
    volumePulseTimer = 0.0f;
    unsigned char v = volume;
    if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
        clSound::setStreamVolume(BGM_SYS_SLT, clSound::cardVolumeLevel(v));
    }
}

/* The page's own input: page 1 steps the volume with the wheel and turns
 * the photo setting with the brake, page 2 moves the item cursor (60
 * places, wrapping), page 4 runs the cups' shine across the grid and
 * waits 120 frames before the next run. */
void clCSSceneCardBrowse::UpdatePage(int mode) {
    switch (mode) {
    case clCSSceneCardBrowse::PAGE_BASIC:
        if (teSingleton<clMenuInput>::GetInstance()) {
            int dir = teSingleton<clMenuInput>::GetInstance()->dir;
            if (dir == INPUT_STEP_NEXT) {
                if (volume < 4) {
                    UiSE_CursorMove();
                    volume++;
                    ApplyVolume();
                }
            } else if (dir == INPUT_STEP_PREV) {
                if (volume != 0) {
                    UiSE_CursorMove();
                    volume--;
                    ApplyVolume();
                }
            }
        }
        if (brakePressed) {
            UiSE_CursorMove();
            camera = !camera;
            player->camera = camera;
        }
        if (volumeNoticeTimer < 60.0f) {
            volumeNoticeTimer += 1.0f;
        }
        if (volumePulseTimer < 25.0f) {
            volumePulseTimer += 1.0f;
        }
        if ((blink += 1.0f) >= 240.0f) {
            blink = 0.0f;
        }
        break;
    case clCSSceneCardBrowse::PAGE_ITEM:
        if (teSingleton<clMenuInput>::GetInstance()) {
            int dir = teSingleton<clMenuInput>::GetInstance()->dir;
            if (dir == INPUT_STEP_NEXT) {
                UiSE_CursorMove();
                selItem++;
                if (selItem >= 60) {
                    selItem = 0;
                }
                blink2 = 0.0f;
            } else if (dir == INPUT_STEP_PREV) {
                UiSE_CursorMove();
                selItem--;
                if (selItem < 0) {
                    selItem = 59;
                }
                blink2 = 0.0f;
            }
        }
        if ((blink2 += 1.0f) >= 45.0f) {
            blink2 = 0.0f;
        }
        break;
    case clCSSceneCardBrowse::PAGE_GRANDPRIX:
        break;
    case clCSSceneCardBrowse::PAGE_VERSUS:
        if (scroll < 0) {
            if (scrollTimer > 0) {
                scrollTimer--;
            } else {
                scroll = 0;
                scrollTimer = 0;
            }
        } else if (++scrollTimer >= 4) {
            if (++scroll < 31) {
                scrollTimer = 0;
            } else {
                scroll = -1;
                scrollTimer = 120;
            }
        }
        break;
    case clCSSceneCardBrowse::PAGE_TIMEATTACK:
        break;
    }
}

/* Counts down the 30 seconds; the pedal, the item button or the time
 * leaves, the cancel button slides to the next page (setting it up: the
 * card's volume on page 1, the game's on the others). Then draws the
 * folder and the page for the state: fade in, browse, slide (15 frames),
 * fade out (30). */
void clCSSceneCardBrowse::Update() {
    float t;

    if (done != 0) {
        return;
    }
    UiSE_CountdownTick(timeout);
    timeSpr->SetTimer(timeout);
    if (timeout != 0) {
        timeout--;
    }
    if (GetInputManager()->GetPlayer(0)->GetBrake() > 0.7f) {
        if (brakeHeld == 0) {
            brakeHeld = 1;
            brakePressed = 1;
        } else {
            brakePressed = 0;
        }
    } else {
        brakeHeld = 0;
        brakePressed = 0;
    }
    if (state == STATE_BROWSE) {
        if (timeout == 0 || GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL) || GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM)) {
            SetRumbleMode(0, RUMBLE_FLICKER, 10);
            UiSE_Decide2();
            SetSyncTarget(FLOW_CHARA + 1);
            state = STATE_LEAVE;
        } else if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL)) {
            UiSE_SelectChange();
            nextPage = page + 1;
            if (nextPage >= PAGE_COUNT) {
                nextPage = PAGE_BASIC;
            }
            state = STATE_SLIDE;
            timer = 0.0f;
            switch (nextPage) {
            case PAGE_BASIC: {
                blink = 0.0f;
                volumeNoticeTimer = 60.0f;
                volumePulseTimer = 25.0f;
                unsigned char v = volume;
                if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
                    clSound::setStreamVolume(BGM_SYS_SLT, clSound::cardVolumeLevel(v));
                }
                break;
            }
            case PAGE_ITEM:
                blink2 = 0.0f;
                int k;
                /* original slip: selItem starts at 0, not -1, so the
                 * test below never picks the first unlocked item and the
                 * cursor always starts on slot 0 (original_bugs.md) */
                count = selItem = k = 0;
                for (; k < 60; k++) {
                    if (player->unlockFlags[k]) {
                        count++;
                        if (selItem < 0) {
                            selItem = k;
                        }
                    }
                }
                if (clSound::isStreamPlaying(BGM_SYS_SLT)) {
                    clSound::setStreamVolume(BGM_SYS_SLT, clSound::getBgmVolume());
                }
                break;
            case PAGE_GRANDPRIX:
                break;
            case PAGE_VERSUS:
                scroll = -1;
                scrollTimer = 0;
                break;
            case PAGE_TIMEATTACK:
                break;
            }
        }
    }
    Draw2D_Sprite(0, 500.0f, 105.0f, RES_CARD_PAGE_TABS);
    Draw2D_Sprite(0, 318.0f, 262.0f, RES_CARD_PAGE);
    timeSpr->run();
    pedalSpr->run();
    badge->Update();
    badge->Draw();
    prompt->Update();
    item->Update();
    extraItem->Update();
    switch (state) {
    case STATE_FADE_IN:
        timer += 1.0f;
        t = timer / 30.0f;
        DrawPage(page, 1, 0.0f, 0.0f, 1.0f);
        DrawScreenFill(2, 0.0f, 0.0f, 0.0f, 1.0f - t);
        if (timer >= 30.0f) {
            state = STATE_BROWSE;
            timer = 0.0f;
        }
        break;
    case STATE_BROWSE:
        UpdatePage(page);
        DrawPage(page, 1, 0.0f, 0.0f, 1.0f);
        break;
    case STATE_SLIDE:
        timer += 1.0f;
        t = timer / 15.0f;
        DrawPage(nextPage, 1, 0.0f, 0.0f, t);
        Draw2D_Sprite(1, 318.0f - 640.0f * t, 262.0f, RES_CARD_PAGE);
        DrawPage(page, 2, -640.0f * t, 0.0f, 1.0f);
        if (timer >= 15.0f) {
            page = nextPage;
            state = STATE_BROWSE;
            timer = 0.0f;
        }
        break;
    case STATE_LEAVE:
        DrawPage(page, 1, 0.0f, 0.0f, 1.0f);
        state = STATE_FADE_OUT;
        timer = 0.0f;
        break;
    case STATE_FADE_OUT:
        timer += 1.0f;
        t = timer / 30.0f;
        DrawPage(page, 1, 0.0f, 0.0f, 1.0f);
        DrawScreenFill(2, 0.0f, 0.0f, 0.0f, t);
        if (timer >= 30.0f) {
            done = 1;
        }
        break;
    }
    RumbleUpdate();
    if (active == 0) {
        active = 1;
    }
}

/* The timer and pedal prompts, then every model and sprite layer. */
void clCSSceneCardBrowse::Draw() {
    if (done == 0 && active == 1) {
        timeSpr->Draw();
        pedalSpr->Draw();
        HSD_StateInvalidate(HSD_STATE_ALL);
        for (int i = 0; i < 8; i++) {
            PreviewModel_RenderLayer(i);
            SpriteHandle_DrawSingleLayer(i);
        }
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}
