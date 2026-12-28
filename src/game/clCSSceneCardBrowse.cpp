/*
 * clCSSceneCardBrowse (0x80157F1C..0x8015B70C): the card browse scene and
 * its page helpers, written in reverse address order (deferred generation).
 * The factory clCSSceneCardBrowse_Create (0x8015B6D0) comes first: a real
 * new-expression for the DELETEPOINTER extab action; mangled names are
 * bridged in tools/extab_user_renames.json.
 */

#include "game/Rumble.h"
#include "game/KartPreview.h"
#include "game/clGame.h"
#include "game/types/clMenuInput.h"
#include "game/GameIds.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/clCSSceneCardBrowse.h"

extern "C" struct clSceneInterface *clCSSceneCardBrowse_Create(void) {
    return new clCSSceneCardBrowse;
}

/* Shared small-data constants used by the scene helpers. */


#include "game/types/clMenuInput.h"

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;


#include "game/clMnBackTask.h"
extern "C" {
#include "game/SpriteHandle.h"
#include "sysdolphin/baselib/state.h"
struct InputManager;
#include "game/InputMgr.h"
/* clGame.cpp's; clGame.h fails the host build of this unit (linkage) */
void SetSyncTarget(int id);
#include "game/clsound/ClSound.h"
#include "game/UISeHelpers.h"
#include "game/GetLangText.h"
#include "game/ItemTables.h"
#include "game/types/ItemClassColor.h"
#include "game/CourseTables.h"
/* KartPreview.h queues a clCSModel *; the browser passes void *, so it keeps
 * its own view of the PreviewModel list calls (below too). */
void PreviewModel_Queue(class clCSModel *m, int layer);
void PreviewModel_RenderLayer(int layer);
class clRankLog;
#include "game/RankLog.h"

}

/* The TU .rodata 0x803678D8..0x80367F68: shared curve, color and layout
 * tables, followed by the scene text pool. */
#include "game/speed_curves.h"
#include "game/InputButtons.h"
#include "game/types/teSingleton.h"
class clRankLog;

/* RGB colours, three words each. */
struct OptionColor { unsigned int r, g, b; };
static const OptionColor optionColors[14] = {
    { 96, 255, 0 }, { 200, 64, 0 }, { 0, 96, 255 }, { 0, 96, 255 },
    { 0, 96, 255 }, { 0, 96, 255 }, { 0, 96, 255 }, { 0, 96, 255 },
    { 0, 96, 255 }, { 0, 96, 255 }, { 0, 96, 255 }, { 0, 96, 255 },
    { 0, 96, 255 }, { 0, 96, 255 },
};

static const float optionPositions[5] = {
    -153.0f, -105.0f, -59.0f, -15.0f, 32.0f,
};

static const float optionIconX[5] = {
    -17.0f, 69.0f, 155.0f, 241.0f, 337.0f,
};

static const float optionMarkX[5] = {
    -17.0f, 49.0f, 135.0f, 221.0f, 307.0f,
};

static const int optionThresholds[17] = {
    3, 5, 7, 10, 15, 20, 25, 30,
    35, 40, 45, 50, 60, 70, 80, 90,
    100,
};

static inline InputPlayer *player0(void) {
    return GetInputManager()->GetPlayer(0);
}

inline void clCSSceneCardBrowse::DrawPage(int page, int layer, float x, float y, float alpha) {
    switch (page) {
    case clCSSceneCardBrowse::PAGE_BASIC:
        this->DrawBasicData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_ITEM:
        this->DrawItemData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_GRANDPRIX:
        this->DrawGrandPrixData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_VERSUS:
        this->DrawVersusData(layer, x, y, alpha);
        break;
    case clCSSceneCardBrowse::PAGE_TIMEATTACK:
        this->DrawTimeAttackData(layer, x, y, alpha);
        break;
    }
}

static inline void DrawSpriteScaled(int layer, int id, float x, float y, float scale, float alpha) {
    Draw2D_SpriteScaledAlpha(layer, x, y, scale, scale, alpha, id, 0);
}

static inline void DrawDigits(int layer, signed char *digits, float x, float y, float alpha) {
    int i;
    for (i = 0; i < 3; i++) {
        Draw2D_SpriteAlpha(layer, 64.0f * i + x, y, alpha, digits[i] + RES_GFONT64_DIGIT_0, 0);
    }
}

static inline int Item_IsSpecial(int id) {
    return id >= 0x9f;
}

static inline unsigned int Item_NameSprite(int n) {
    int r;
    if (n < 0) {
        r = -1;
    } else {
        r = n + 0x4f3;
    }
    return r;
}

struct OptionDrawPoint { float x, y; };

extern "C" {
/* KartPreview.cpp's; see the PreviewModel_Queue note above */

}

extern "C" {
/* KartPreview.cpp's (it returns int); see the PreviewModel_Queue note above */
int PreviewModel_InitLists(void);
clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id);

}

/* A count's hundreds, tens and ones. */
static inline void SplitDigits3(signed char *digits, const unsigned short &count) {
    digits[0] = (int)count / 100;
    digits[1] = ((int)count - digits[0] * 100) / 10;
    digits[2] = (int)count - digits[0] * 100 - digits[1] * 10;
}

void clCSSceneCardBrowse::Destroy() {
    delete this;
}

clCSSceneCardBrowse::clCSSceneCardBrowse() {
    int i;
    int itemId;
    int extra;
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
    timeout = 0x708;
    timeSpr = clMnTimeSprTask_Create(0, 0);
    timeSpr->SetPos(586.0f, 55.0f);
    pedalSpr = clMnPedalSprTask_Create(2, 0, 0);
    pedalSpr->SetPos(315.0f, 453.0f);
    badge = new clCSPartsPageChange;
    badge->obj = 0;
    badge->SetPos(77.0f, 453.0f);
    prompt = new clCSPartsPedal;
    item = new clCSPartsHandle(0);
    character = (signed char)player->lastCharacter;
    camera = player->camera;
    volume = player->volume;
    if (character >= CHARA_COUNT) {
        character = 0;
    }
    if (character < 0) {
        character = 0;
    }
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
        isNew[i] = 0;
        kind[i] = 0;
    }
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    SetRumbleMode(1, RUMBLE_BLINK_SLOW, -1);
    PreloadResource(0x63f);
    PreloadResource(0x640);
    PreloadResource(RES_CARD_ROW_BGM_VOLUME);
    for (i = 0; i < 5; ++i) {
        PreloadResource(i + RES_CARD_VOLUME_0);
        PreloadResource(i + RES_CARD_VOLUME_0_GREY);
    }
    PreloadResource(RES_CARD_OPTION_FRAME);
    PreloadResource(0x7cf);
    PreloadResource(Item_GetIconSprite(0, 0));
    PreloadResource(RES_CARD_PLUS);
    for (i = 0; i < 60; ++i) {
        itemId = PlayerData_GetUnlockedItemIdByIndex_U8(i);
        extra = Item_GetOverlayIcon(itemId);
        PreloadResource(Item_GetIconSprite(itemId, 0));
        if (extra >= 0) {
            PreloadResource(extra + 0x4f3);
        }
    }
    PreloadResource(RES_CARD_MARIO_KART_LOGO);
    PreloadResource(0x665);
    PreloadResource(0x666);
    PreloadResource(0x667);
    PreloadResource(0x668);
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
    PreloadResource(0x645);
    PreloadResource(0x644);
    PreloadResource(0x7db);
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
        fade50 = 60.0f;
        fade54 = 25.0f;
        {
            i = volume;
            if (clStream_IsPlaying(BGM_SYS_SLT)) {
                clStream_setVolume(BGM_SYS_SLT, ClSound_CardVolumeLevel(i));
            }
        }
        break;
    case PAGE_ITEM:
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
        if (clStream_IsPlaying(BGM_SYS_SLT)) {
            clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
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
    if (clStream_IsPlaying(BGM_SYS_SLT)) {
        clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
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

void clCSSceneCardBrowse::DrawBasicData(int layer, float x, float y, float alpha) {
    OptionDrawPoint rowOrigin;
    float nameX, rowY, imageX, nameY, titleY;
    OptionDrawPoint tp;
    float pulseScale, pulseAlpha;
    const float *positions;
    int count, i;
    const char *title;
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1Alpha(layer, 388.0f + x, 112.0f + y, alpha, "1/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        Draw2D_TextF1Alpha(layer, 35.0f + x, rowOrigin.y = 112.0f + y, alpha, "基本データ");
        Draw2D_TextF1Alpha(layer, 366.0f + x, rowOrigin.y, alpha, "1/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "ページ");
    }
    const char *texture = GetLangText(LANG_BROWSE_CHARACTER, -1);
    Draw2D_TextF0Alpha(layer, 30.0f + x, tp.y = 156.0f + y, alpha, texture);
    texture = Chara_GetName(this->character, -1);
    Draw2D_TextF1Alpha(layer, 34.0f + x, nameY = 184.0f + y, alpha, texture);
    this->driver->SetViewOffset(140.0f + x, 370.0f + y);
    this->driver->SetRotationY(-0.13962634f);
    this->driver->SetRotationX(0.17453292f);
    this->driver->SetScale(0.018f, 0.018f, 0.018f);
    this->driver->SetAlpha(alpha);
    this->driver->Animate();
    PreviewModel_Queue((clCSModel *)this->driver, layer);
    texture = GetLangText(LANG_BROWSE_NAME, -1);
    imageX = 268.0f + x;
    Draw2D_TextF0Alpha(layer, imageX, tp.y, alpha, texture);
    nameX = 388.0f + x;
    Draw2D_WTextF1Alpha(layer, nameX, 152.0f + y, alpha, this->player->name);
    Draw2D_TextF0Alpha(layer, imageX, 188.0f + y, alpha, GetLangText(LANG_BROWSE_TITLE, -1));
    clRankLog *global = teSingleton<clRankLog>::GetInstance();
    title = "";
    if (global) {
        title = global->GetTitleNameGlobal();
    }
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1ScaledAlpha(layer, nameX, nameY, 1.0f, 1.0f, alpha, title);
    } else {
        Draw2D_TextF1ScaledAlpha(layer, nameX, nameY, 0.9f, 1.0f, alpha, title);
    }
    Draw2D_TextF0Alpha(layer, imageX, 220.0f + y, alpha, GetLangText(LANG_BROWSE_CARD_LIFE, -1));
    count = this->player->playsLeft - 1;
    count = count >= 0 ? count : 0;
    Draw2D_TextF1Alpha(layer, nameX, 216.0f + y, alpha, GetLangText(LANG_BROWSE_PLAYS_LEFT, -1), count);
    rowOrigin.x = 435.0f + x;
    Draw2D_SpriteAlpha(layer, rowOrigin.x, 256.0f + y, alpha, RES_CARD_ROW_SOLO_PHOTO, 0);
    if (this->camera) {
        Draw2D_SpriteAlpha(layer, 301.0f + x, rowY = 308.0f + y, alpha, RES_CARD_PHOTO_YES, 0);
        Draw2D_SpriteAlpha(layer, 444.0f + x, rowY, alpha, RES_CARD_PHOTO_NO_GREY, 0);
    } else {
        Draw2D_SpriteAlpha(layer, 301.0f + x, rowY = 308.0f + y, alpha, RES_CARD_PHOTO_YES_GREY, 0);
        Draw2D_SpriteAlpha(layer, 444.0f + x, rowY, alpha, RES_CARD_PHOTO_NO, 0);
    }
    this->prompt->SetLayer(layer);
    this->prompt->SetPos(591.0f + x, 305.0f + y);
    this->prompt->alpha = alpha;
    this->prompt->Draw();
    rowY = 356.0f + y;
    Draw2D_SpriteAlpha(layer, rowOrigin.x, rowY, alpha, RES_CARD_ROW_BGM_VOLUME, 0);
    rowOrigin.y = 33.0f + rowY;
    positions = optionPositions;
    for (i = 0; i < 5; i++, positions++) {
        if (this->volume == i) {
            Draw2D_SpriteAlpha(layer, rowOrigin.x + *positions, rowOrigin.y, alpha, RES_CARD_VOLUME_0 + i, 0);
        } else {
            Draw2D_SpriteAlpha(layer, rowOrigin.x + *positions, rowOrigin.y, alpha, RES_CARD_VOLUME_0_GREY + i, 0);
        }
    }
    if (this->fade50 < 60.0f) {
        texture = GetLangText(LANG_SETTING_CHANGED, -1);
        Draw2D_TextF0RGBA(layer, 428.0f + x, rowY, 1.0f, 0.0f, 0.0f, alpha, texture);
    } else if (isEnglishVersion() == 0) {
        Draw2D_TextF0Alpha(layer, 428.0f + x, rowY, alpha, "音量を変更できます。");
    }
    this->item->SetLayer(layer);
    this->item->SetPos(526.0f + x, 388.0f + y);
    this->item->alpha = alpha;
    this->item->Draw();
    if (this->fade54 < 25.0f) {
        float t = this->fade54;
        if (t < 10.0f) {
            pulseAlpha = t / 10.0f;
            pulseScale = 0.5f + (0.5f * t) / 10.0f;
        } else if (t < 20.0f) {
            pulseScale = 1.0f + (t - 10.0f) / 10.0f;
            pulseAlpha = 1.0f - (t - 10.0f) / 10.0f;
        }
        Draw2D_SpriteScaledAlpha(layer, rowOrigin.x + optionPositions[this->volume], rowOrigin.y, pulseScale,
                                 pulseScale, pulseAlpha * alpha, 0x67F, 0);
        t = this->fade54;
        if (t > 5.0f) {
            if (t < 15.0f) {
                float d = t - 5.0f;
                pulseScale = 0.5f + (0.5f * d) / 10.0f;
                pulseAlpha = d / 10.0f;
            } else if (t < 25.0f) {
                pulseScale = 1.0f + (t - 15.0f) / 10.0f;
                pulseAlpha = 1.0f - (t - 15.0f) / 10.0f;
            }
            Draw2D_SpriteScaledAlpha(layer, rowOrigin.x + optionPositions[this->volume], rowOrigin.y,
                                     pulseScale, pulseScale, pulseAlpha * alpha, 0x67F, 0);
        }
    }
}

void clCSSceneCardBrowse::DrawItemData(int layer, float x, float y, float alpha) {
    float rowY;
    float rowY2;

    if (isEnglishVersion() == 1) {
        Draw2D_TextF0Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "Number of item(s) received %02d/%d",
                           this->count, 0x3c);
        Draw2D_TextF1Alpha(layer, 388.0f + x, rowY, alpha, "2/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        Draw2D_TextF1Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "アイテム獲得数%02d", this->count);
        Draw2D_TextF0Alpha(layer, (280.0f + x) - 16.0f, rowY2 = 114.0f + y, alpha, "／%d個中", 0x3c);
        Draw2D_TextF1Alpha(layer, 366.0f + x, rowY, alpha, "2/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, rowY2, alpha, "ページ");
    }
    int idx;
    int j;
    int i;
    int page = this->selItem / 12;
    unsigned char special;
    for (i = 0; i < 5; i++) {
        float cy = y + (34.0f * i + 155.0f);
        for (j = 0; j < 12; j++) {
            idx = i * 12 + j;
            float cx = x + (46.0f * j + 65.0f);
            Draw2D_SpriteAlpha(layer, cx, cy, alpha, 0x7cf, 0);
            int id = PlayerData_GetUnlockedItemIdByIndex_U8(idx);
            special = Item_IsSpecial(id);
            if (i == page) {
                if (this->selItem != idx) {
                    if (this->player->unlockFlags[idx]) {
                        Draw2D_SpriteScaledAlpha(layer, cx, cy, 0.75f, 0.75f, alpha,
                                                 Item_GetIconSprite(id, 0), 0);
                        if (special) {
                            Draw2D_SpriteScaledAlpha(layer, 15.0f + cx, cy - 10.5f, 0.75f, 0.75f, alpha,
                                                     0x7c5, 0);
                        }
                    } else {
                        Draw2D_SpriteScaledAlpha(layer, cx, cy, 0.75f, 0.75f, alpha, Item_GetIconSprite(0, 0),
                                                 0);
                    }
                }
            } else {
                if (this->player->unlockFlags[idx]) {
                    Draw2D_SpriteScaledRGBA(layer, cx, cy, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, alpha,
                                            Item_GetIconSprite(id, 0), 0);
                    if (special) {
                        Draw2D_SpriteScaledRGBA(layer, 15.0f + cx, cy - 10.5f, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f,
                                                alpha, 0x7c5, 0);
                    }
                } else {
                    Draw2D_SpriteScaledRGBA(layer, cx, cy, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, alpha,
                                            Item_GetIconSprite(0, 0), 0);
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 12; j++) {
            idx = i * 12 + j;
            if (this->selItem != idx && this->player->unlockFlags[idx]) {
                if (this->lastItem == PlayerData_GetUnlockedItemIdByIndex_U8(idx)) {
                    float rx = 46.0f * j + 65.0f;
                    float ry = 34.0f * i + 155.0f;
                    if (i == page) {
                        Draw2D_SpriteScaledRGBA(layer, x + rx, y + ry, 0.75f, 0.75f, 1.0f, 1.0f, 1.0f, alpha,
                                                0x7d3, 0);
                    } else {
                        Draw2D_SpriteScaledRGBA(layer, x + rx, y + ry, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, alpha,
                                                0x7d3, 0);
                    }
                }
            }
        }
    }
    float py;
    float px = 317.0f + x;
    py = 368.0f + y;
    Draw2D_SpriteAlpha(layer, px, py, alpha, RES_CARD_MARIO_KART_LOGO, 0);
    if (this->selItem >= 0) {
        float selX;
        float selY;
        float sx;
        float cy2;
        float cx2;
        float tx;
        float sy;
        int id = PlayerData_GetUnlockedItemIdByIndex_U8(this->selItem);
        special = Item_IsSpecial(id);
        selX = 46.0f * (this->selItem % 12) + 65.0f;
        selY = 34.0f * (this->selItem / 12) + 155.0f;
        int nameId = Item_GetOverlayIcon(id);
        int kind = Item_GetTier(id);
        int spr = Item_NameSprite(nameId);
        ItemClassColor *col = ItemClass_GetColor(kind);
        this->extraItem->SetLayer(layer);
        this->extraItem->SetPos(599.0f + x, 356.0f + y);
        this->extraItem->alpha = alpha;
        this->extraItem->Draw();
        float t = this->blink2;
        if (t < 10.0f) {
            sx = 0.75f + 0.28f * t / 10.0f;
            sy = 0.75f + 0.58f * t / 10.0f;
        } else if (t < 14.0f) {
            float d = t - 10.0f;
            sx = 0.12f * d / 4.0f + 1.03f;
            sy = 1.33f - 0.3f * d / 4.0f;
        } else if (t < 18.0f) {
            float d = t - 14.0f;
            sx = 1.15f - 0.12f * d / 4.0f;
            sy = 0.3f * d / 4.0f + 1.03f;
        } else if (t < 24.0f) {
            float d = t - 18.0f;
            sx = 1.03f - 0.28f * d / 6.0f;
            sy = 1.33f - 0.09f * d / 6.0f;
        } else if (t < 30.0f) {
            float d = t - 24.0f;
            sx = 0.75f - 0.1f * d / 6.0f;
            sy = 1.24f - 0.09f * d / 6.0f;
        } else if (t < 42.0f) {
            float d = t - 30.0f;
            sx = 0.65f + 0.03f * d / 12.0f;
            sy = 1.15f - 0.34f * d / 12.0f;
        } else {
            float d = t - 42.0f;
            sx = 0.68f + 0.12f * d / 3.0f;
            sy = 0.71f + 0.04f * d / 3.0f;
        }
        cx2 = x + selX;
        cy2 = y + selY;
        Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, 0x7cf, 0);
        if (this->player->unlockFlags[this->selItem]) {
            Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, Item_GetIconSprite(id, 0), 0);
            if (special) {
                Draw2D_SpriteScaledAlpha(layer, 20.0f * sx + cx2, cy2 - 14.0f * sy, sx, sy, alpha, RES_CARD_PLUS, 0);
            }
            if (this->lastItem == id) {
                Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, RES_CARD_NEW_RED, 0);
            }
            Draw2D_SpriteAlpha(layer, px - 104.0f, 1.0f + py, alpha, spr, 0);
            Draw2D_SpriteAlpha(layer, px - 40.0f, 8.0f + py, alpha, Item_GetIconSprite(id, 0), 0);
            if (special) {
                Draw2D_SpriteAlpha(layer, px - 20.0f, py - 6.0f, alpha, RES_CARD_PLUS, 0);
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
            Draw2D_SpriteScaledAlpha(layer, cx2, cy2, sx, sy, alpha, Item_GetIconSprite(0, 0), 0);
        }
    }
}

void clCSSceneCardBrowse::DrawGrandPrixData(int layer, float x, float y, float alpha) {
    float rowY;

    if (isEnglishVersion() == 1) {
        Draw2D_TextF0Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "Grand Prix mode");
        Draw2D_TextF1Alpha(layer, 388.0f + x, rowY, alpha, "3/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "page");
    } else {
        Draw2D_TextF1Alpha(layer, 35.0f + x, rowY = 112.0f + y, alpha, "グランプリモード　データ");
        Draw2D_TextF1Alpha(layer, 366.0f + x, rowY, alpha, "3/5");
        Draw2D_TextF0Alpha(layer, 436.0f + x, 114.0f + y, alpha, "ページ");
    }
    unsigned char allSet = 1;
    for (int i = 0; i < 6; i++) {
        /* computed in the loop: the compiler moves these two sums out, but
         * not the sums that use them (300.0f + colX ...), which the target
         * pools in source order */
        float colX = 217.0f + x;
        float lineY = 48.0f * i + (162.0f + y);
        if ((this->flags[i] & 0x1F) == 0x1F) {
            Draw2D_SpriteAlpha(layer, colX, lineY, alpha, 0x665, 0);
            Draw2D_SpriteAlpha(layer, 300.0f + colX, lineY, alpha, 0x666, 0);
        } else {
            if (i < 5 && (this->flags[i] & 0xF) != 0xF) {
                allSet = 0;
            }
            Draw2D_SpriteAlpha(layer, colX, lineY, alpha, 0x667, 0);
            Draw2D_SpriteAlpha(layer, 300.0f + colX, lineY, alpha, 0x668, 0);
        }
        if (i == 5 && !allSet) {
            Draw2D_SpriteAlpha(layer, colX - 128.0f, lineY - 9.0f, alpha, RES_CARD_CUP_LABEL_UNKNOWN, 0);
        } else {
            Draw2D_SpriteAlpha(layer, colX - 128.0f, lineY - 9.0f, alpha, i + RES_CARD_CUP_LABEL_MARIO, 0);
            if ((this->rule & 1) == 1) {
                Draw2D_SpriteAlpha(layer, colX - 92.0f, 4.0f + lineY, alpha, RES_CARD_URA_TAG, 0);
            }
        }
        float iconY = -4.0f + lineY;
        float markY = -9.0f + lineY;
        for (int j = 0; j < 4; j++) {
            if (i == 5 && !allSet) {
                Draw2D_SpriteAlpha(layer, colX + optionIconX[j], iconY, alpha, j + RES_CARD_ROUND_1_GREY, 0);
            } else {
                if (j < 1 || (this->flags[i] & (1 << (j - 1)))) {
                    Draw2D_SpriteAlpha(layer, colX + optionIconX[j], iconY, alpha, j + RES_CARD_ROUND_1, 0);
                } else {
                    Draw2D_SpriteAlpha(layer, colX + optionIconX[j], iconY, alpha, j + RES_CARD_ROUND_1_GREY, 0);
                }
                if (this->flags[i] & (1 << j)) {
                    Draw2D_SpriteAlpha(layer, colX + optionMarkX[j], markY, alpha, RES_CARD_CLEAR_STAMP, 0);
                }
            }
        }
        if (this->rule < 2) {
            if ((this->flags[i] & 0xF) == 0xF) {
                Draw2D_SpriteAlpha(layer, colX + optionIconX[4], iconY, alpha, RES_CARD_CHALLENGE, 0);
                if (this->flags[i] & 0x10) {
                    Draw2D_SpriteAlpha(layer, colX + optionMarkX[4], markY, alpha, RES_CARD_CLEAR_STAMP, 0);
                }
            } else {
                Draw2D_SpriteAlpha(layer, colX + optionIconX[4], iconY, alpha, RES_CARD_CHALLENGE_GREY, 0);
            }
        } else {
            Draw2D_SpriteAlpha(layer, 342.0f + colX, lineY, alpha, RES_CARD_150CC, 0);
        }
    }
}

void clCSSceneCardBrowse::DrawVersusData(int layer, float x, float y, float alpha) {
    float colX;
    float gridY;
    float rowY;
    int i;
    int id;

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
    DrawDigits(layer, this->digitsA, 100.0f + x, rowY, alpha);
    DrawDigits(layer, this->digitsB, 388.0f + x, rowY, alpha);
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
    for (i = 0; i < 100; i++) {
        int col = i % 20;
        int row = i / 20;
        float px = 30.0f * col + colX;
        float py = 32.0f * row + gridY;
        id = 0x647;
        if (i < this->wins) {
            int k = col + row;
            id = 0x654;
            if (k <= this->scroll) {
                int v = ((this->scroll - k) * 4 + this->scrollTimer) / 4;
                if (v < 6) {
                    id = v + 0x654;
                }
            }
        } else {
            if (row & 1) {
                id = 0x649;
            }
            const int *p = optionThresholds;
            for (int j = 0; j < 17; j++, p++) {
                if (i + 1 == *p) {
                    id--;
                    if ((i + 1) % 10 == 0) {
                        id = i / 10 + 0x64A;
                    }
                    break;
                }
            }
        }
        Draw2D_SpriteAlpha(layer, px, py, alpha, id, 0);
    }
    if (isEnglishVersion() == 1) {
        float rowY;
        Draw2D_TextF1ScaledAlpha(layer, 56.0f + x, rowY = 392.0f + y, 0.7f, 1.0f, alpha,
                                 "Versus Race count %03d", this->wins + this->losses);
        Draw2D_TextF1ScaledAlpha(layer, 368.0f + x, rowY, 0.7f, 1.0f, alpha, "Number of Wins %03d",
                                 this->wins);
    } else {
        float rowY;
        Draw2D_TextF1Alpha(layer, 56.0f + x, rowY = 392.0f + y, alpha, "対戦レース数");
        Draw2D_TextF1Alpha(layer, 248.0f + x, rowY, alpha, "%03d戦", this->wins + this->losses);
        Draw2D_TextF1Alpha(layer, 368.0f + x, rowY, alpha, "優勝回数");
        Draw2D_TextF1Alpha(layer, 512.0f + x, rowY, alpha, "%03d勝", this->wins);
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
    float by;
    float px;
    float dy;
    int i;
    int j;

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
    for (i = 0; i < 4; i++) {
        px = 60.0f + (120.0f * (float)i + (80.0f + x));
        by = 238.0f + y;
        DrawSpriteScaled(layer, 0x7db, px, by, 0.85f, alpha);
        if (this->time[i] > 0.0f) {
            Draw2D_SpriteAlpha(layer, px - 14.0f, by - 52.0f, alpha, RES_CARD_SLOT, 0);
            Draw2D_SpriteAlpha(layer, 33.0f + px, by - 52.0f, alpha, i + RES_CARD_SLOT_DIGIT_1, 0);
            DrawSpriteScaled(layer, this->course[i] + 0x76c, px - 1.0f, by - 15.0f, 0.5f, alpha);
            if (this->kind[i] == 2) {
                DrawSpriteScaled(layer, 0x7b0, 30.0f + px, by - 5.0f, 0.4f, alpha);
            }
            Draw2D_SpriteAlpha(layer, px - 1.0f, 15.0f + by, alpha,
                               0x7e4 + this->course[i] * 2 + this->mode[i], 0);
            if (this->isNew[i] != 0) {
                if (isEnglishVersion() == 1) {
                    Draw2D_TextF0Alpha(layer, px - 28.0f, 32.0f + by, alpha, GetLangText(LANG_REVERSE, -1));
                } else {
                    Draw2D_TextF0Alpha(layer, px - 10.0f, 32.0f + by, alpha, GetLangText(LANG_REVERSE, -1));
                }
            }
            dy = 48.0f + by;
            px -= 32.0f;
            for (j = 0; j < 8; j++) {
                Draw2D_SpriteAlpha(layer, 10.0f * (float)j + px, dy, alpha,
                                   Time_GetClockDigit(7 - j, this->time[i]) + RES_BLANK, 0);
            }
        } else {
            Draw2D_TextF0Alpha(layer, px - 6.0f, by - 8.0f, alpha, "NO");
            Draw2D_TextF0Alpha(layer, px - 18.0f, 10.0f + by, alpha, "DATA");
        }
    }
}

void clCSSceneCardBrowse::UpdatePage(int mode) {
    switch (mode) {
    case clCSSceneCardBrowse::PAGE_BASIC:
        if (teSingleton<clMenuInput>::GetInstance()) {
            int dir = teSingleton<clMenuInput>::GetInstance()->dir;
            if (dir == INPUT_STEP_NEXT) {
                if (this->volume < 4) {
                    UiSE_CursorMove();
                    this->volume++;
                    this->player->volume = this->volume;
                    this->fade50 = 0.0f;
                    this->fade54 = 0.0f;
                    unsigned char v = this->volume;
                    if (clStream_IsPlaying(BGM_SYS_SLT)) {
                        clStream_setVolume(BGM_SYS_SLT, ClSound_CardVolumeLevel(v));
                    }
                }
            } else if (dir == INPUT_STEP_PREV) {
                if (this->volume != 0) {
                    UiSE_CursorMove();
                    this->volume--;
                    this->player->volume = this->volume;
                    this->fade50 = 0.0f;
                    this->fade54 = 0.0f;
                    unsigned char v = this->volume;
                    if (clStream_IsPlaying(BGM_SYS_SLT)) {
                        clStream_setVolume(BGM_SYS_SLT, ClSound_CardVolumeLevel(v));
                    }
                }
            }
        }
        if (this->brakePressed) {
            UiSE_CursorMove();
            this->camera = !this->camera;
            this->player->camera = this->camera;
        }
        if (this->fade50 < 60.0f) {
            this->fade50 += 1.0f;
        }
        if (this->fade54 < 25.0f) {
            this->fade54 += 1.0f;
        }
        if ((this->blink += 1.0f) >= 240.0f) {
            this->blink = 0.0f;
        }
        break;
    case clCSSceneCardBrowse::PAGE_ITEM:
        if (teSingleton<clMenuInput>::GetInstance()) {
            int dir = teSingleton<clMenuInput>::GetInstance()->dir;
            if (dir == INPUT_STEP_NEXT) {
                UiSE_CursorMove();
                this->selItem++;
                if (this->selItem >= 60) {
                    this->selItem = 0;
                }
                this->blink2 = 0.0f;
            } else if (dir == INPUT_STEP_PREV) {
                UiSE_CursorMove();
                this->selItem--;
                if (this->selItem < 0) {
                    this->selItem = 59;
                }
                this->blink2 = 0.0f;
            }
        }
        if ((this->blink2 += 1.0f) >= 45.0f) {
            this->blink2 = 0.0f;
        }
        break;
    case clCSSceneCardBrowse::PAGE_GRANDPRIX:
        break;
    case clCSSceneCardBrowse::PAGE_VERSUS:
        if (this->scroll < 0) {
            if (this->scrollTimer > 0) {
                this->scrollTimer--;
            } else {
                this->scroll = 0;
                this->scrollTimer = 0;
            }
        } else if (++this->scrollTimer >= 4) {
            if (++this->scroll < 31) {
                this->scrollTimer = 0;
            } else {
                this->scroll = -1;
                this->scrollTimer = 120;
            }
        }
        break;
    case clCSSceneCardBrowse::PAGE_TIMEATTACK:
        break;
    }
}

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
    if (player0()->GetBrake() > 0.7f) {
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
        if (timeout == 0 || player0()->IsPressed(INPUT_ACCEL) || player0()->IsPressed(0x2000)) {
            SetRumbleMode(0, RUMBLE_FLICKER, 10);
            UiSE_Decide2();
            SetSyncTarget(14);
            state = STATE_LEAVE;
        } else if (player0()->IsPressed(0x400)) {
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
                fade50 = 60.0f;
                fade54 = 25.0f;
                unsigned char v = volume;
                if (clStream_IsPlaying(BGM_SYS_SLT)) {
                    clStream_setVolume(BGM_SYS_SLT, ClSound_CardVolumeLevel(v));
                }
                break;
            }
            case PAGE_ITEM:
                blink2 = 0.0f;
                int k;
                count = selItem = k = 0;
                for (; k < 60; k++) {
                    if (player->unlockFlags[k]) {
                        count++;
                        if (selItem < 0) {
                            selItem = k;
                        }
                    }
                }
                if (clStream_IsPlaying(BGM_SYS_SLT)) {
                    clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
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
    Draw2D_Sprite(0, 500.0f, 105.0f, 0x640, 0);
    Draw2D_Sprite(0, 318.0f, 262.0f, 0x63f, 0);
    timeSpr->Update();
    pedalSpr->Update();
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
        Draw2D_Sprite(1, 318.0f - 640.0f * t, 262.0f, 0x63f, 0);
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

void clCSSceneCardBrowse::Draw() {
    if (done == 0 && active == 1) {
        timeSpr->Draw();
        pedalSpr->Draw();
        HSD_StateInvalidate(-1);
        for (int i = 0; i < 8; i++) {
            PreviewModel_RenderLayer(i);
            SpriteHandle_DrawSingleLayer(i);
        }
        HSD_StateInvalidate(-1);
    }
}
