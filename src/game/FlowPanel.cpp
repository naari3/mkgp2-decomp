/* FlowPanel: the three-line message panel of the flow and card screens
 * (FlowPanel.h lists its users), 0x801D8DF8..0x801DA1C4 in address order: SetText, SetPos, SetLayer, Close,
 * Open, FlowPanel::SetLayout, Draw, Update, Destroy, ctor.
 * One unit: all of them share one float pool. SetLayer and Destroy are
 * extern "C" functions.
 *
 * Built with -inline deferred and -rostr, so the definitions below run from
 * the constructor up to SetText (code comes out in reverse). The panel text
 * tables are parsed before any function is generated, so their literals
 * open the unit's .rodata (Japanese strings, Japanese table, English
 * strings, English table, then the layout offsets), as in the target.
 * The float pool (.sdata2 0x806DA1A8..) is not owned yet: in the target it
 * starts with " ", "" and then the constructor's four constants, ahead of
 * SetPos's, which this order does not give (docs/thread_tips.md). */
#include "game/SpriteAnimIds.h"
#include "game/FlowPanelMsg.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/FlowPanel.h"
#include "game/types/TextManager.h"
#include "game/sprite/Sprite.h"
#include "game/types/ResCtrl.h"
#include "game/SpriteHandle.h"
#include "game/UISeHelpers.h"
#include "game/types/operator_new.h"
#include "game/FlowScene.h"
#include "game/types/mem_fns.h"
#include "game/types/FlowPanelOffset.h"
#include "game/SafeDelete.h"

struct TextManager;
static inline FlowPanelOffset operator+(const FlowPanelOffset &a, const FlowPanelOffset &b) {
    FlowPanelOffset r; r.x = a.x + b.x; r.y = a.y + b.y; return r;
}

static inline void PanelSetSpritePos(Sprite *s, const FlowPanelOffset &p) { s->x=p.x; s->y=p.y; }
static inline void PanelShowIconAt(ResCtrl *icon, const FlowPanelOffset &p) { icon->centered=1; icon->x=p.x; icon->y=p.y; icon->z=1.0f; }
extern "C" {
extern const FlowPanelOffset g_flowPanelOffsets[];
}
/* Entries of g_flowPanelOffsets. All but the first are added to it. */
enum FlowPanelPlace {
    PANEL_ORIGIN = 0,
    PANEL_TEXT_CENTERED = 1, /* the three lines of a centred entry (align 1) */
    PANEL_TEXT = 4,          /* the three lines of any other entry */
    PANEL_PICTURE_LEFT = 7,
    PANEL_PICTURE_TOP = 8,
    PANEL_PICTURE_CENTER = 9,
    PANEL_PLACE_COUNT = 10
};
static inline void PanelPlaceText(TextManager *t, const FlowPanelOffset &p) { t->SetPos(p.x,p.y); }
static inline FlowPanelOffset PanelOffsetAt(float x,float y,const FlowPanelOffset &b) { FlowPanelOffset r; r.x=x+b.x; r.y=y+b.y; return r; }

static inline void PanelShowIcon(ResCtrl *r, const FlowPanelOffset &p) { r->Show(p.x,p.y); }

/* Closed, auto-closing, layer 5, with three icon controls. */
inline void FlowPanel::InitMembers() {
    state = FlowPanel::STATE_CLOSED;
    layout = 0;
    timer = 0;
    alpha = 0;
    layer = 5;
    showBg = 0;
    autoClose = 1;
    busyIcon = 0;
    frame = 0;
    for (int i = 0; i < 3; i++) {
        icons[i] = new ResCtrl;
    }
}

/* The texts' advance and scale, English or Japanese. Defined at the end of
 * the file (generated first, so its literals open the pool) and expanded
 * here. */
void FlowPanel_GetTextStyle(float &advance, float &scale);

/* Forgets the layout waiting to be shown. */
inline void FlowPanel::ClearPending() {
    nextLayout = -1;
    queued = 0;
    pending.resource[0] = 0;
    pending.resource[1] = 0;
    for (int i = 0; i < 3; i++) {
        pending.text[i] = "";
    }
    pending.align = 0;
    pending.iconMode = -1;
}

FlowPanel::FlowPanel() {
    InitMembers();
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
    ClearPending();
}

FlowPanel::~FlowPanel() {
    int i;

    SAFE_DELETE(busyIcon);
    SAFE_DELETE(frame);
    for (i = 0; i < 3; i++) {
        SAFE_DELETE(icons[i]);
    }
    for (i = 0; i < 3; i++) {
        SAFE_DELETE(texts[i]);
    }
}

inline void FlowPanel::SetTextColor(unsigned int c) {
    texts[0]->color = c;
    texts[1]->color = c;
    texts[2]->color = c;
}

/* Starts the closing animation (the same as Close). */
inline void FlowPanel::ClosePanel() {
    if (state != FlowPanel::STATE_CLOSED && state != FlowPanel::STATE_CLOSING) {
        state = FlowPanel::STATE_CLOSING;
        timer = 0;
        alpha = 128;
        layout = -1;
        if (frame) {
            frame->SetupAnim(SPR_ANI_BLUE_PLATE01_END);
        } else {
            frame = new Sprite(SPR_ANI_BLUE_PLATE01_END);
        }
        frame->SetAnimTime(0.0f);
        frame->layer = layer;
        for (int i = 0; i < 3; i++) {
            texts[i]->SetTexture("");
            texts[i]->color = 0xFFFFFF00;
        }
        icons[1]->Clear();
        icons[0]->Clear();
        icons[2]->Clear();
        if (busyIcon) {
            busyIcon->Release();
        }
        UiSE_PanelClose();
    }
}

/* OPENING: the backdrop and texts fade in while the frame opens. OPEN: an
 * autoClose panel closes after 180 frames or a press. CLOSING: fades out,
 * then opens the queued message if there is one. */
void FlowPanel::Update(bool pressed) {
    switch (state) {
    case STATE_CLOSED:
        timer = 0;
        break;
    case STATE_OPENING:
        if (timer <= 10) {
            alpha = (int)(128.0f * (timer / 10.0f));
        }
        if (timer >= 8) {
            float t = ((float)timer - 8.0f) / 8.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            /* White with alpha 255*t. */
            unsigned int c = (int)(255.0f * t);
            c = 0xFFFFFF00 | (c & 0xFF);
            SetTextColor(c);
        }
        if (!frame->IsPlaying()) {
            state = STATE_OPEN;
            timer = 0;
            frame->Release();
            icons[0]->resId = RES_PLATE_BLUE;
            SetTextColor(-1);
        }
        break;
    case STATE_OPEN:
        if ((timer >= 180 || pressed) && autoClose == 1) {
            ClosePanel();
        }
        break;
    case STATE_CLOSING:
        if (timer <= 15) {
            alpha = (int)(128.0f * (1.0f - timer / 15.0f));
        }
        float t = 1.0f - timer / 15.0f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        unsigned int c = (int)(255.0f * t);
        c = 0xFFFFFF00 | (c & 0xFF);
        SetTextColor(c);
        if (!frame->IsPlaying() || timer >= 20) {
            state = STATE_CLOSED;
            timer = 0;
            frame->Release();
            if (queued == 1) {
                Open(&pending);
                layout = nextLayout;
                ClearPending();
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

/* The darkened screen (black at alpha, when showBg), the frame, the busy
 * icon, the layout's pictures (only while open) and its three text lines. */
void FlowPanel::Draw() {
    int i;

    if (showBg == 1) {
        ResCtrl rc;
        rc.FillScreen();
        unsigned int color = (unsigned char)alpha;
        for (int k = 0; k < 4; k++) {
            rc.colors[k] = color;
        }
        rc.DrawOnce(layer);
    }
    if (frame != 0) {
        frame->Draw();
    }
    if (busyIcon != 0) {
        busyIcon->Draw();
    }
    for (i = 0; i < 3; i++) {
        ResCtrl *icon = icons[i];
        if (icon != 0 && state == STATE_OPEN && icon->resId != -1) {
            icon->DrawOnce(layer);
        }
    }
    TextRenderer *mgr = TextRenderer::GetInstance();
    for (i = 0; i < 3; i++) {
        mgr->Draw(texts[i], layer);
    }
}

/* The panel texts of each layout, Japanese and English
 * (FlowPanel::SetLayout picks one by isEnglishVersion()). */
static const FlowPanelEntry sPanelTextsJP[32] = {
    {{RES_MARIO_CARD_MADE, RES_CARD_IMG_NEW_CARD}, {" ", "基本アイテム　ゲット！", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{RES_MARIO_CARD_MADE, RES_CARD_IMG_NEW_CARD}, {" ", "ゴールドアイテム　ゲット！", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, 0x1CFC}, {" ", "カードをおとりください。", ""}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, 0x1CFC}, {" ", "使用済みカードを", "おとりください。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_INSERT_CARD}, {" ", "マリオカードを入れてください", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, -1}, {" ", "ゲームデータをセーブしています", " "}, 0, FLOWPANEL_ICON_BUSY},
    {{-1, RES_CARD_IMG_NO_CARDS}, {" ", "ただいまカードを使って", "遊ぶことができません"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_NO_CARDS}, {" ", "ただいまカードの", "新規発行はできません"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_RENEW}, {"更新時期になりました。", "次回のプレイでカードを", "更新することができます。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_RENEW}, {"このカードは更新時期のため", "データを記録することが", "できません。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_NEW_CARD}, {" ", "カード更新中。", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {" ", "ロケテストカードです。", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {" ", "このカードはロケテストカードのため", "データを記録することができません。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, 0x18D1}, {" ", " ", " "}, 0, FLOWPANEL_ICON_CENTER},
    {{-1, 0x18CF}, {" ", " ", " "}, 0, FLOWPANEL_ICON_CENTER},
    {{-1, RES_CARD_IMG_SORRY}, {"対戦者は現れませんでした。", "シングルモードに", "切りかわります"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "別のマリオカードを", "入れてください。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {"使用済みカードです。", "別のマリオカードを", "入れてください。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "このカードは使用できません", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {"データが破損している可能性が", "あります。別のマリオカードを", "入れてください"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "データを読み取れません。", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "カードの向きを確認して", "もう一度入れてください"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {"本日はテスト設置中のため", "前作のカードは使えません。", "もうしわけありません。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "このカードでゲームを", "することはできません。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_NEW_CARD}, {" ", "データを引継ぎました。", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "カードを使用せずに", "ゲームをスタートします"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_01}, {" ", "スタッフゴーストが出現", "するようになりました。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"係員を呼んでください。", "データを正しく保存", "できませんでした。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"係員を呼んでください。", "カードが詰まりました。", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"係員を呼んでください。", "データを正しく印字", "できませんでした。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"係員を呼んでください。", "リーダライタに異常が", "発生しました。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"係員を呼んでください。", "リーダライタの接続を", "確認してください。"}, 0, FLOWPANEL_ICON_SIDES},
};
static const FlowPanelEntry sPanelTextsEN[32] = {
    {{RES_MARIO_CARD_MADE, RES_CARD_IMG_NEW_CARD}, {" ", "Basic Item", "Received!"}, 0, FLOWPANEL_ICON_SIDES},
    {{RES_MARIO_CARD_MADE, RES_CARD_IMG_NEW_CARD}, {" ", "Gold Item", "Received!"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, 0x1CFC}, {" ", "Take card.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, 0x1CFC}, {" ", "Your old card will", "be ejected."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_INSERT_CARD}, {" ", "Insert Mario card.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, -1}, {" ", "Saving game data.", " "}, 0, FLOWPANEL_ICON_BUSY},
    {{-1, RES_CARD_IMG_NO_CARDS}, {"Card readers are", "not functional.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_NO_CARDS}, {" ", "New cards are", "not available"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_RENEW}, {"Your card must be renewed", "Card can be renewed", " during the next game."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_RENEW}, {"Your card cannot", "be saved since ", "it is not renewed."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_NEW_CARD}, {" ", "Your card has", "been updated."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {" ", "This is a test version card.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"Data cannot be saved since", " this card is test version card.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, 0x18D1}, {" ", " ", " "}, 0, FLOWPANEL_ICON_CENTER},
    {{-1, 0x18CF}, {" ", " ", " "}, 0, FLOWPANEL_ICON_CENTER},
    {{-1, RES_CARD_IMG_SORRY}, {" ", "There was no", "challenging player."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "Try again with a ", "different card."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {"This card is no longer", "valid. Try again with a", "different card."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "This card is not valid.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {"Data may be corrupt.", "Try again with a", "different card."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "Card data load error.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "Check card position", "and try again."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "This card is not valid.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "This card cannot be used.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_NEW_CARD}, {" ", "Data transferred.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_REFUSED}, {" ", "Start game with out", "using card."}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_01}, {" ", "スタッフゴーストが出現", "するようになりました。"}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"Please call an attendant.", "Data save failure.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"Please call an attendant.", "Card jam.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"Please call an attendant.", "Card printing has failed.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"Please call an attendant.", "Card writer error.", " "}, 0, FLOWPANEL_ICON_SIDES},
    {{-1, RES_CARD_IMG_SORRY}, {"Please call an attendant.", "Please confirm card", "R/W connections."}, 0, FLOWPANEL_ICON_SIDES},
};

/* The panel layout: the panel position, then the text and icon offsets. */
extern "C" const FlowPanelOffset g_flowPanelOffsets[PANEL_PLACE_COUNT] = {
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

/* Opens message kind (FLOWMSG_*) in the cabinet's language; the English
 * renewal notice is set smaller. */
void FlowPanel::SetLayout(int kind) {
    if (Open(&g_flowPanelTexts[isEnglishVersion()][kind]) == 1) {
        layout = kind;
    } else {
        nextLayout = kind;
    }
    if (isEnglishVersion() == 1 && layout == FLOWMSG_RENEW_DUE) {
        FlowPanelOffset p;
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT];
        texts[0]->SetPos(p.x - 10.0f, p.y);
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT + 1];
        texts[1]->SetPos(p.x - 10.0f, p.y);
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT + 2];
        texts[2]->SetPos(p.x - 10.0f, p.y);
        for (int i = 0; i < 3; i++) {
            texts[i]->SetScale(0.7f, 0.7f);
        }
    }
}

/* Opens the panel with an entry's texts and pictures; 0 if the panel is busy.
 * Bug: a busy panel copies the entry to pending but leaves queued at 0, and
 * nothing sets it to 1, so the queued message is never shown. */
unsigned char FlowPanel::Open(const FlowPanelEntry *entry) {
    int i;
    FlowPanelOffset p;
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
        frame->SetupAnim(SPR_ANI_BLUE_PLATE01_START);
    } else {
        frame = new Sprite(SPR_ANI_BLUE_PLATE01_START);
    }
    frame->SetPos(g_flowPanelOffsets[PANEL_ORIGIN].x, g_flowPanelOffsets[PANEL_ORIGIN].y);
    frame->layer = layer;
    texts[0]->SetTexture(entry->text[0]);
    texts[1]->SetTexture(entry->text[1]);
    texts[2]->SetTexture(entry->text[2]);
    for (i = 0; i < 3; ++i) {
        texts[i]->SetAlign(entry->align);
    }
    if (entry->align == 1) {
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT_CENTERED];
        PanelPlaceText(texts[0], p);
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT_CENTERED + 1];
        PanelPlaceText(texts[1], p);
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT_CENTERED + 2];
        PanelPlaceText(texts[2], p);
    } else {
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT];
        PanelPlaceText(texts[0], p);
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT + 1];
        PanelPlaceText(texts[1], p);
        p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_TEXT + 2];
        PanelPlaceText(texts[2], p);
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
    icons[1]->Clear();
    icons[1]->resId = entry->resource[1];
    p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_PICTURE_LEFT];
    PanelShowIcon(icons[1], p);
    icons[0]->resId = RES_PLATE_BLUE;
    p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_PICTURE_CENTER];
    PanelShowIcon(icons[0], p);
    icons[2]->Clear();
    icons[2]->resId = entry->resource[0];
    p = g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_PICTURE_TOP];
    PanelShowIcon(icons[2], p);
    iconMode = entry->iconMode;
    if (iconMode == FLOWPANEL_ICON_CENTER) {
        PanelShowIcon(icons[1], g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_PICTURE_CENTER]);
    }
    if (entry->iconMode == FLOWPANEL_ICON_BUSY) {
        if (busyIcon) {
            busyIcon->SetupAnim(SPR_ANI_CARD_IMG_017);
        } else {
            busyIcon = new Sprite(SPR_ANI_CARD_IMG_017);
        }
        busyIcon->SetLoop(1);
        busyIcon->layer = 6;
        PanelSetSpritePos(busyIcon, g_flowPanelOffsets[PANEL_ORIGIN] + g_flowPanelOffsets[PANEL_PICTURE_LEFT]);
    }
    /* Never true: layout was set to -1 above and FlowPanel::SetLayout sets
     * it only after Open returns. */
    if (layout == FLOWMSG_PICTURE_18D1) {
        icons[1]->SetScale(0.9f);
    }
    UiSE_PanelOpen();
    return 1;
}

/* Starts the closing animation (frame anim 0xF): clears the texts and
 * pictures, drops the busy icon and plays the close sound. Does nothing if
 * already closing or closed. */
void FlowPanel::Close() {
    if (state == STATE_CLOSED || state == STATE_CLOSING) {
        return;
    }
    state = STATE_CLOSING;
    timer = 0;
    alpha = 0x80;
    layout = -1;
    if (frame != 0) {
        frame->SetupAnim(SPR_ANI_BLUE_PLATE01_END);
    } else {
        frame = new Sprite(SPR_ANI_BLUE_PLATE01_END);
    }
    frame->SetAnimTime(0.0f);
    frame->layer = layer;
    for (int i = 0; i < 3; i++) {
        texts[i]->SetTexture("");
        texts[i]->color = -0x100;
    }
    icons[1]->Clear();
    icons[0]->Clear();
    icons[2]->Clear();
    if (busyIcon != 0) {
        busyIcon->Release();
    }
    UiSE_PanelClose();
}

/* FlowPanel (types/FlowPanel.h): set the layer of the panel and of its
 * frame sprite. */

void FlowPanel::SetLayer(int v) {
    layer = v;
    if (frame != 0) {
        frame->layer = layer;
    }
}

/* Moves the frame, texts and pictures together. */
void FlowPanel::SetPos(float x, float y) {
    FlowPanelOffset p;
    if (frame) {
        frame->SetPos(x, y);
    }
    if (align == 1) {
        p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_TEXT_CENTERED]);
        PanelPlaceText(texts[0], p);
        p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_TEXT_CENTERED + 1]);
        PanelPlaceText(texts[1], p);
        p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_TEXT_CENTERED + 2]);
        PanelPlaceText(texts[2], p);
    } else {
        p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_TEXT]);
        PanelPlaceText(texts[0], p);
        p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_TEXT + 1]);
        PanelPlaceText(texts[1], p);
        p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_TEXT + 2]);
        PanelPlaceText(texts[2], p);
    }
    p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_PICTURE_LEFT]);
    PanelShowIconAt(icons[1], p);
    p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_PICTURE_CENTER]);
    PanelShowIconAt(icons[0], p);
    p = PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_PICTURE_TOP]);
    PanelShowIconAt(icons[2], p);
    if (iconMode == FLOWPANEL_ICON_CENTER) {
        PanelShowIconAt(icons[1], PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_PICTURE_CENTER]));
    }
    if (iconMode == FLOWPANEL_ICON_BUSY) {
        PanelSetSpritePos(busyIcon, PanelOffsetAt(x, y, g_flowPanelOffsets[PANEL_PICTURE_LEFT]));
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
