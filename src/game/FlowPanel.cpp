/* FlowPanel: the three-line text panel of the flow screens (kart select and
 * friends), 0x801D8DF8..0x801DA1C4 in address order: SetText, SetPos, SetLayer, Close,
 * Open, FlowPanel_SetLayout, Draw, Update, Destroy, ctor.
 * Joined 2026-12-04 from nine units that share one float pool. The C pieces
 * (SetLayer, Destroy) are extern "C" functions in C++ regions.
 *
 * Built with -inline deferred and -rostr, so the definitions below run from
 * the constructor up to SetText (code comes out in reverse). The panel text
 * tables are parsed before any function is generated, so their literals
 * open the unit's .rodata (Japanese strings, Japanese table, English
 * strings, English table, then the layout offsets), as in the target.
 * The float pool (.sdata2 0x806DA1A8..) is not owned yet: in the target it
 * starts with " ", "" and then the constructor's four constants, ahead of
 * SetPos's, which this order does not give (docs/thread_tips.md). */
#include "game/FlowPanelMsg.h"
#include "game/FlowPanel.h"
#include "game/sprite/Sprite.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/FlowPanel.h"
#include "game/types/TextManager.h"
#include "game/FlowKartPosition_private.h"
#include "game/types/Sprite.h"
#include "game/types/size_t.h"
#include "game/FlowKartSetup_private.h"
#include "game/types/ResCtrl.h"
#include "game/FlowPanelNative.h"
#include "game/SpriteHandle.h"

static inline void InitIcons(FlowPanel *panel) {
    panel->state = FlowPanel::STATE_CLOSED;
    panel->layout = 0;
    panel->timer = 0;
    panel->alpha = 0;
    panel->layer = 5;
    panel->showBg = 0;
    panel->autoClose = 1;
    panel->busyIcon = 0;
    panel->frame = 0;
    for (int i = 0; i < 3; i++) {
        panel->icons[i] = new ResCtrl;
    }
}

/* The texts' advance and scale, English or Japanese. Defined at the end of
 * the file (generated first, so its literals open the pool) and expanded
 * here. */
void FlowPanel_GetTextStyle(float &advance, float &scale);

FlowPanel::FlowPanel() {
    InitIcons(this);
    float advance;
    float scale;
    FlowPanel_GetTextStyle(advance, scale);
    for (int i = 0; i < 3; i++) {
        texts[i] = new TextManager;
        texts[i]->SetTexture("");
        texts[i]->advance = advance;
        texts[i]->font = 1;
        texts[i]->SetScale(scale, scale);
    }
    nextLayout = -1;
    queued = 0;
    pending.resource[0] = 0;
    pending.resource[1] = 0;
    pending.text[0] = "";
    pending.text[1] = "";
    pending.text[2] = "";
    pending.align = 0;
    pending.iconMode = -1;
}

static inline void FreeBuffer(void *p) {
    if (p != 0) {
        MemoryManager_TimedFree(p);
    }
}

FlowPanel::~FlowPanel() {
    int i;

    if (busyIcon != 0) {
        delete busyIcon;
        busyIcon = 0;
    }
    if (frame != 0) {
        delete frame;
        frame = 0;
    }
    for (i = 0; i < 3; i++) {
        if (icons[i] != 0) {
            FreeBuffer(icons[i]);
            icons[i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (texts[i] != 0) {
            FreeBuffer(texts[i]);
            texts[i] = 0;
        }
    }
}

#include "game/UISeHelpers.h"
static inline void ClosePanel(FlowPanel *self) {
    if (self->state != FlowPanel::STATE_CLOSED && self->state != FlowPanel::STATE_CLOSING) {
        self->state = FlowPanel::STATE_CLOSING;
        self->timer = 0;
        self->alpha = 128;
        self->layout = -1;
        if (self->frame) {
            self->frame->SetupAnim(15, 1, 0);
        } else {
            self->frame = new Sprite(15, 1, 0);
        }
        self->frame->SetAnimTime(0.0f);
        self->frame->layer = self->layer;
        for (int i = 0; i < 3; i++) {
            self->texts[i]->SetTexture("");
            self->texts[i]->color = 0xFFFFFF00;
        }
        ResCtrl_Clear(self->icons[1]);
        ResCtrl_Clear(self->icons[0]);
        ResCtrl_Clear(self->icons[2]);
        if (self->busyIcon) {
            self->busyIcon->Release();
        }
        UiSE_PanelClose();
    }
}
void FlowPanel::Update(bool pressed) {
    switch (state) {
    case STATE_CLOSED:
        timer = 0;
        break;
    case STATE_OPENING:
        if (timer <= 10) {
            this->alpha = (int)(128.0f * (timer / 10.0f));
        }
        if (timer >= 8) {
            float t = ((float)timer - 8.0f) / 8.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            /* White with alpha 255*t; the plain (c & ~0xFF) | a spelling
             * builds the mask in a different order, so __rlwimi stays. */
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(255.0f * t), 0, 24, 31);
            texts[0]->color = c;
            texts[1]->color = c;
            texts[2]->color = c;
        }
        if (!frame->IsPlaying()) {
            state = STATE_OPEN;
            timer = 0;
            frame->Release();
            icons[0]->resId = 0x1E86;
            texts[0]->color = -1;
            texts[1]->color = -1;
            texts[2]->color = -1;
        }
        break;
    case STATE_OPEN:
        if ((timer >= 180 || pressed) && autoClose == 1) {
            ClosePanel(this);
        }
        break;
    case STATE_CLOSING:
        if (timer <= 15) {
            this->alpha = (int)(128.0f * (1.0f - timer / 15.0f));
        }
        {
            float t = 1.0f - timer / 15.0f;
            if (t < 0.0f) {
                t = 0.0f;
            }
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(255.0f * t), 0, 24, 31);
            texts[0]->color = c;
            texts[1]->color = c;
            texts[2]->color = c;
        }
        if (!frame->IsPlaying() || timer >= 20) {
            state = STATE_CLOSED;
            timer = 0;
            frame->Release();
            if (queued == 1) {
                Open(&pending);
                layout = nextLayout;
                nextLayout = -1;
                queued = 0;
                pending.resource[0] = 0;
                pending.resource[1] = 0;
                pending.text[0] = "";
                pending.text[1] = "";
                pending.text[2] = "";
                pending.align = 0;
                pending.iconMode = -1;
            }
        }
        break;
    }
    if (frame) {
        frame->AdvanceAnim(0.0165f);
    }
    if (busyIcon) {
        busyIcon->AdvanceAnim(0.0165f);
    }
    timer++;
}

void FlowPanel::Draw() {
    int i;

    if (showBg == 1) {
        ResCtrl rc;
        unsigned int color;
        rc.mode = 2;
        rc.width = 640.0f;
        rc.height = 480.0f;
        rc.flag = 1;
        rc.x = 320.0f;
        rc.y = 240.0f;
        rc.z = 1.0f;
        color = (unsigned char)alpha;
        for (int k = 0; k < 4; k++) {
            rc.colors[k] = color;
        }
        SpriteHandle_DrawOnce(&rc, layer);
    }
    if (frame != 0) {
        frame->Draw();
    }
    if (busyIcon != 0) {
        busyIcon->Draw();
    }
    for (i = 0; i < 3; i++) {
        ResCtrl *icon = icons[i];
        if (icon != 0 && state == STATE_OPEN && (int)icon->resId != -1) {
            SpriteHandle_DrawOnce(icon, layer);
        }
    }
    {
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 3; i++) {
            TextRenderer_Draw(mgr, texts[i], layer);
        }
    }
}

/* The panel texts of each layout, Japanese and English
 * (FlowPanel_SetLayout picks one by isEnglishVersion()). */
static const FlowPanelEntry sPanelTextsJP[32] = {
    {{0x1AEB, 0x1D04}, {" ", "基本アイテム　ゲット！", " "}, 0, 0},
    {{0x1AEB, 0x1D04}, {" ", "ゴールドアイテム　ゲット！", " "}, 0, 0},
    {{-1, 0x1CFC}, {" ", "カードをおとりください。", ""}, 0, 0},
    {{-1, 0x1CFC}, {" ", "使用済みカードを", "おとりください。"}, 0, 0},
    {{-1, 0x1CFD}, {" ", "マリオカードを入れてください", " "}, 0, 0},
    {{-1, -1}, {" ", "ゲームデータをセーブしています", " "}, 0, 3},
    {{-1, 0x1D09}, {" ", "ただいまカードを使って", "遊ぶことができません"}, 0, 0},
    {{-1, 0x1D09}, {" ", "ただいまカードの", "新規発行はできません"}, 0, 0},
    {{-1, 0x1D03}, {"更新時期になりました。", "次回のプレイでカードを", "更新することができます。"}, 0, 0},
    {{-1, 0x1D03}, {"このカードは更新時期のため", "データを記録することが", "できません。"}, 0, 0},
    {{-1, 0x1D04}, {" ", "カード更新中。", " "}, 0, 0},
    {{-1, 0x1D00}, {" ", "ロケテストカードです。", " "}, 0, 0},
    {{-1, 0x1D00}, {" ", "このカードはロケテストカードのため", "データを記録することができません。"}, 0, 0},
    {{-1, 0x18D1}, {" ", " ", " "}, 0, 2},
    {{-1, 0x18CF}, {" ", " ", " "}, 0, 2},
    {{-1, 0x1D00}, {"対戦者は現れませんでした。", "シングルモードに", "切りかわります"}, 0, 0},
    {{-1, 0x1D06}, {" ", "別のマリオカードを", "入れてください。"}, 0, 0},
    {{-1, 0x1D06}, {"使用済みカードです。", "別のマリオカードを", "入れてください。"}, 0, 0},
    {{-1, 0x1D06}, {" ", "このカードは使用できません", " "}, 0, 0},
    {{-1, 0x1D06}, {"データが破損している可能性が", "あります。別のマリオカードを", "入れてください"}, 0, 0},
    {{-1, 0x1D06}, {" ", "データを読み取れません。", " "}, 0, 0},
    {{-1, 0x1D06}, {" ", "カードの向きを確認して", "もう一度入れてください"}, 0, 0},
    {{-1, 0x1D06}, {"本日はテスト設置中のため", "前作のカードは使えません。", "もうしわけありません。"}, 0, 0},
    {{-1, 0x1D06}, {" ", "このカードでゲームを", "することはできません。"}, 0, 0},
    {{-1, 0x1D04}, {" ", "データを引継ぎました。", " "}, 0, 0},
    {{-1, 0x1D06}, {" ", "カードを使用せずに", "ゲームをスタートします"}, 0, 0},
    {{-1, 0x1D08}, {" ", "スタッフゴーストが出現", "するようになりました。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "データを正しく保存", "できませんでした。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "カードが詰まりました。", " "}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "データを正しく印字", "できませんでした。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "リーダライタに異常が", "発生しました。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "リーダライタの接続を", "確認してください。"}, 0, 0},
};
static const FlowPanelEntry sPanelTextsEN[32] = {
    {{0x1AEB, 0x1D04}, {" ", "Basic Item", "Received!"}, 0, 0},
    {{0x1AEB, 0x1D04}, {" ", "Gold Item", "Received!"}, 0, 0},
    {{-1, 0x1CFC}, {" ", "Take card.", " "}, 0, 0},
    {{-1, 0x1CFC}, {" ", "Your old card will", "be ejected."}, 0, 0},
    {{-1, 0x1CFD}, {" ", "Insert Mario card.", " "}, 0, 0},
    {{-1, -1}, {" ", "Saving game data.", " "}, 0, 3},
    {{-1, 0x1D09}, {"Card readers are", "not functional.", " "}, 0, 0},
    {{-1, 0x1D09}, {" ", "New cards are", "not available"}, 0, 0},
    {{-1, 0x1D03}, {"Your card must be renewed", "Card can be renewed", " during the next game."}, 0, 0},
    {{-1, 0x1D03}, {"Your card cannot", "be saved since ", "it is not renewed."}, 0, 0},
    {{-1, 0x1D04}, {" ", "Your card has", "been updated."}, 0, 0},
    {{-1, 0x1D00}, {" ", "This is a test version card.", " "}, 0, 0},
    {{-1, 0x1D00}, {"Data cannot be saved since", " this card is test version card.", " "}, 0, 0},
    {{-1, 0x18D1}, {" ", " ", " "}, 0, 2},
    {{-1, 0x18CF}, {" ", " ", " "}, 0, 2},
    {{-1, 0x1D00}, {" ", "There was no", "challenging player."}, 0, 0},
    {{-1, 0x1D06}, {" ", "Try again with a ", "different card."}, 0, 0},
    {{-1, 0x1D06}, {"This card is no longer", "valid. Try again with a", "different card."}, 0, 0},
    {{-1, 0x1D06}, {" ", "This card is not valid.", " "}, 0, 0},
    {{-1, 0x1D06}, {"Data may be corrupt.", "Try again with a", "different card."}, 0, 0},
    {{-1, 0x1D06}, {" ", "Card data load error.", " "}, 0, 0},
    {{-1, 0x1D06}, {" ", "Check card position", "and try again."}, 0, 0},
    {{-1, 0x1D06}, {" ", "This card is not valid.", " "}, 0, 0},
    {{-1, 0x1D06}, {" ", "This card cannot be used.", " "}, 0, 0},
    {{-1, 0x1D04}, {" ", "Data transferred.", " "}, 0, 0},
    {{-1, 0x1D06}, {" ", "Start game with out", "using card."}, 0, 0},
    {{-1, 0x1D08}, {" ", "スタッフゴーストが出現", "するようになりました。"}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Data save failure.", " "}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Card jam.", " "}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Card printing has failed.", " "}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Card writer error.", " "}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Please confirm card", "R/W connections."}, 0, 0},
};
/* The panel layout: the panel position, then the text and icon offsets. */
extern "C" const FKPosition g_flowPanelOffsets[10] = {
    { 320.0f, 230.0f },
    { 0.0f, -45.0f },
    { 0.0f, -5.0f },
    { 0.0f, 37.0f },
    { -20.0f, -45.0f },
    { -20.0f, -4.0f },
    { -20.0f, 37.0f },
    { -122.0f, 0.0f },
    { 0.0f, -90.0f },
    { 0.0f, 0.0f }
};
extern "C" FlowPanelEntry *g_flowPanelTexts[2] = {
    (FlowPanelEntry *)sPanelTextsJP, (FlowPanelEntry *)sPanelTextsEN
};
extern "C" void FlowPanel_SetLayout(FlowPanel *self, int kind) {
    if (self->Open(&g_flowPanelTexts[isEnglishVersion()][kind]) == 1) {
        self->layout = kind;
    } else {
        self->nextLayout = kind;
    }
    if (isEnglishVersion() == 1 && self->layout == FLOWMSG_RENEW_DUE) {
        FKPosition p;
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[4];
        self->texts[0]->SetPos(p.x - 10.0f, p.y);
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[5];
        self->texts[1]->SetPos(p.x - 10.0f, p.y);
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[6];
        self->texts[2]->SetPos(p.x - 10.0f, p.y);
        for (int i = 0; i < 3; i++) {
            self->texts[i]->SetScale(0.7f, 0.7f);
        }
    }
}

unsigned char FlowPanel::Open(const FlowPanelEntry *entry) {
    int i;
    FKPosition p;
    if (state != STATE_CLOSED) {
        memcpy(&pending, entry, sizeof(pending));
        nextLayout = -1;
        queued = 0;
        return 0;
    }
    layout = -1;
    state = STATE_OPENING;
    timer = 0;
    alpha = 0;
    align = entry->align;
    if (frame) {
        frame->SetupAnim(0x10, 1, 0);
    } else {
        frame = new Sprite(0x10, 1, 0);
    }
    frame->SetPos(g_flowPanelOffsets[0].x, g_flowPanelOffsets[0].y);
    frame->layer = layer;
    texts[0]->SetTexture(entry->text[0]);
    texts[1]->SetTexture(entry->text[1]);
    texts[2]->SetTexture(entry->text[2]);
    for (i = 0; i < 3; ++i) {
        texts[i]->SetAlign(entry->align);
    }
    if (entry->align == 1) {
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[1];
        FKPlaceText(texts[0], p);
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[2];
        FKPlaceText(texts[1], p);
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[3];
        FKPlaceText(texts[2], p);
    } else {
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[4];
        FKPlaceText(texts[0], p);
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[5];
        FKPlaceText(texts[1], p);
        p = g_flowPanelOffsets[0] + g_flowPanelOffsets[6];
        FKPlaceText(texts[2], p);
    }
    float scale;
    if (isEnglishVersion() == 0) {
        scale = 0.9f;
    } else {
        scale = 0.75f;
    }
    for (i = 0; i < 3; ++i) {
        texts[i]->SetScale(scale, scale);
        texts[i]->ApplyAlign();
        texts[i]->color = 0xFFFFFF00;
    }
    ResCtrl_Clear(icons[1]);
    icons[1]->resId = entry->resource[1];
    p = g_flowPanelOffsets[0] + g_flowPanelOffsets[7];
    FKShowIcon(icons[1], p);
    icons[0]->resId = 0x1E86;
    p = g_flowPanelOffsets[0] + g_flowPanelOffsets[9];
    FKShowIcon(icons[0], p);
    ResCtrl_Clear(icons[2]);
    icons[2]->resId = entry->resource[0];
    p = g_flowPanelOffsets[0] + g_flowPanelOffsets[8];
    FKShowIcon(icons[2], p);
    iconMode = entry->iconMode;
    if (iconMode == 2) {
        FKShowIcon(icons[1], g_flowPanelOffsets[0] + g_flowPanelOffsets[9]);
    }
    if (entry->iconMode == 3) {
        if (busyIcon) {
            busyIcon->SetupAnim(0x19, 1, 0);
        } else {
            busyIcon = new Sprite(0x19, 1, 0);
        }
        busyIcon->SetFlag(1);
        busyIcon->layer = 6;
        FKSetSpritePos(busyIcon, g_flowPanelOffsets[0] + g_flowPanelOffsets[7]);
    }
    /* Never true: layout was set to -1 above and FlowPanel_SetLayout sets
     * it only after Open returns. */
    if (layout == FLOWMSG_PICTURE_18D1) {
        icons[1]->SetScale(0.9f);
    }
    UiSE_PanelOpen();
    return 1;
}

#include "game/types/operator_new.h"

void FlowPanel::Close() {
    int i;

    if (state == STATE_CLOSED || state == STATE_CLOSING) {
        return;
    }
    state = STATE_CLOSING;
    timer = 0;
    alpha = 0x80;
    layout = -1;
    if (frame != 0) {
        frame->SetupAnim(0xF, 1, 0);
    } else {
        frame = new Sprite(0xF, 1, 0);
    }
    frame->SetAnimTime(0.0f);
    frame->layer = layer;
    for (i = 0; i < 3; i++) {
        texts[i]->SetTexture("");
        texts[i]->color = -0x100;
    }
    ResCtrl_Clear(icons[1]);
    ResCtrl_Clear(icons[0]);
    ResCtrl_Clear(icons[2]);
    if (busyIcon != 0) {
        busyIcon->Release();
    }
    UiSE_PanelClose();
}

/* FlowPanel (types/FlowPanel.h): set the layer of the panel and of its
 * frame sprite. */

void FlowPanel::SetLayer(int v) {
    Sprite *p;
    layer = v;
    p = frame;
    if (p != 0) {
        p->layer = layer;
    }
}

void FlowPanel::SetPos(float x, float y) {
    FKPosition p;
    if (frame) {
        frame->SetPos(x, y);
    }
    if (align == 1) {
        p = FKOffset(x, y, g_flowPanelOffsets[1]);
        FKPlaceText(texts[0], p);
        p = FKOffset(x, y, g_flowPanelOffsets[2]);
        FKPlaceText(texts[1], p);
        p = FKOffset(x, y, g_flowPanelOffsets[3]);
        FKPlaceText(texts[2], p);
    } else {
        p = FKOffset(x, y, g_flowPanelOffsets[4]);
        FKPlaceText(texts[0], p);
        p = FKOffset(x, y, g_flowPanelOffsets[5]);
        FKPlaceText(texts[1], p);
        p = FKOffset(x, y, g_flowPanelOffsets[6]);
        FKPlaceText(texts[2], p);
    }
    p = FKOffset(x, y, g_flowPanelOffsets[7]);
    FKShowIconAt(icons[1], p);
    p = FKOffset(x, y, g_flowPanelOffsets[9]);
    FKShowIconAt(icons[0], p);
    p = FKOffset(x, y, g_flowPanelOffsets[8]);
    FKShowIconAt(icons[2], p);
    if (iconMode == 2) {
        FKShowIconAt(icons[1], FKOffset(x, y, g_flowPanelOffsets[9]));
    }
    if (iconMode == 3) {
        FKSetSpritePos(busyIcon, FKOffset(x, y, g_flowPanelOffsets[7]));
    }
}

void FlowPanel::SetText(const char *text, int idx) { texts[idx]->SetTexture(text); }

void FlowPanel_GetTextStyle(float &advance, float &scale) {
    scale = 0.9f;
    advance = -4.0f;
    if (isEnglishVersion()) {
        advance = -2.3f;
        scale = 0.75f;
    }
}
