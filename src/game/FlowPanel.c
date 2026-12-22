/* FlowPanel: the three-line text panel of the flow screens (kart select and
 * friends), 0x801D8DF8..0x801DA1C4 in address order: SetText, SetPos, SetLayer, Close,
 * Open, clFlowKart_SetupTextLayout, Draw, Update, Destroy, ctor.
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
#pragma cplusplus on
#include "game/types/FlowPanel.h"
#include "game/types/TextManager.h"
#include "game/FlowKartPosition_private.h"
#include "game/types/Sprite.h"
#include "game/types/size_t.h"
#include "game/FlowKartSetup_private.h"
#include "game/types/Vec2.h"
#include "game/types/ResCtrl.h"
#include "game/FlowPanelNative.h"
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
static inline void InitIcons(FlowPanel *panel) {
    FlowPanel *cursor = panel;
    panel->state = 0;
    panel->layout = 0;
    panel->timer = 0;
    panel->alpha = 0;
    panel->layer = 5;
    panel->showBg = 0;
    panel->autoClose = 1;
    panel->labelB = 0;
    panel->labelA = 0;
    for (int i = 0; i < 3; i++) {
        cursor->icons[0] = new ResCtrl;
        cursor = (FlowPanel *)((char *)cursor + sizeof(ResCtrl *));
    }
}

FlowPanel::FlowPanel() {
    InitIcons(this);
    float scale;
    float spacing;
    spacing = 0.9f;
    scale = -4.0f;
    if (isJapanese()) {
        scale = -2.3f;
        spacing = 0.75f;
    }
    for (int i = 0; i < 3; i++) {
        texts[i] = new TextManager;
        TexMgr_SetTexture(texts[i], "");
        texts[i]->advance = scale;
        texts[i]->font = 1;
        TexMgr_SetScale(texts[i], spacing, spacing);
    }
    nextLayout = -1;
    queued = 0;
    pending.resource[0] = 0;
    pending.resource[1] = 0;
    pending.text[0] = "";
    pending.text[1] = "";
    pending.text[2] = "";
    pending.mode = 0;
    pending.state = -1;
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
extern "C" void MemoryManager_TimedFree(void *);
extern "C" void Sprite_Destroy(void *sprite, int arg);

static inline void FreeBuffer(void *p) {
    if (p != 0) {
        MemoryManager_TimedFree(p);
    }
}

extern "C" void *FlowPanel_Destroy(FlowPanel *self, short flag) {
    int i;

    if (self != 0) {
        if (self->labelB != 0) {
            Sprite_Destroy(self->labelB, 1);
            self->labelB = 0;
        }
        if (self->labelA != 0) {
            Sprite_Destroy(self->labelA, 1);
            self->labelA = 0;
        }
        for (i = 0; i < 3; i++) {
            if (self->icons[i] != 0) {
                FreeBuffer(self->icons[i]);
                self->icons[i] = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            if (self->texts[i] != 0) {
                FreeBuffer(self->texts[i]);
                self->texts[i] = 0;
            }
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
extern "C" {
unsigned char SpriteAnim_IsPlaying(Sprite *);
void SpriteAnim_Release(Sprite *);
void Sprite_SetupAnim(Sprite *, int, int, int);
void Sprite_SetAnimTime(Sprite *, float);
unsigned char Sprite_AdvanceAnim(Sprite *, float);
void UiSE_PanelClose();
unsigned char FlowPanel_Open(FlowPanel *, const FlowPanelEntry *);
}
static inline void ClosePanel(FlowPanel *self) {
    if (self->state != 0 && self->state != 3) {
        self->state = 3;
        self->timer = 0;
        self->alpha = 128;
        self->layout = -1;
        if (self->labelA) Sprite_SetupAnim(self->labelA, 15, 1, 0);
        else self->labelA = new Sprite(15, 1, 0);
        Sprite_SetAnimTime(self->labelA, 0.0f);
        self->labelA->layer = self->layer;
        for (int i = 0; i < 3; i++) {
            TexMgr_SetTexture(self->texts[i], "");
            self->texts[i]->color = 0xFFFFFF00;
        }
        ResCtrl_Clear(self->icons[1]);
        ResCtrl_Clear(self->icons[0]);
        ResCtrl_Clear(self->icons[2]);
        if (self->labelB) SpriteAnim_Release(self->labelB);
        UiSE_PanelClose();
    }
}
extern "C" void FlowPanel_Update(FlowPanel *self, unsigned char pressed) {
    switch (self->state) {
    case 0: self->timer = 0; break;
    case 1:
        if (self->timer <= 10) {
            self->alpha = (int)(128.0f * (self->timer / 10.0f));
        }
        if (self->timer >= 8) {
            float t = ((float)self->timer - 8.0f) / 8.0f;
            if (t > 1.0f) t = 1.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(255.0f * t), 0, 24, 31);
            self->texts[0]->color = c;
            self->texts[1]->color = c;
            self->texts[2]->color = c;
        }
        if (!SpriteAnim_IsPlaying(self->labelA)) {
            self->state = 2;
            self->timer = 0;
            SpriteAnim_Release(self->labelA);
            self->icons[0]->resId = 0x1E86;
            self->texts[0]->color = -1;
            self->texts[1]->color = -1;
            self->texts[2]->color = -1;
        }
        break;
    case 2:
        if ((self->timer >= 180 || pressed) && self->autoClose == 1) ClosePanel(self);
        break;
    case 3:
        if (self->timer <= 15) {
            self->alpha = (int)(128.0f * (1.0f - self->timer / 15.0f));
        }
        {
            float t = 1.0f - self->timer / 15.0f;
            if (t < 0.0f) t = 0.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(255.0f * t), 0, 24, 31);
            self->texts[0]->color = c;
            self->texts[1]->color = c;
            self->texts[2]->color = c;
        }
        if (!SpriteAnim_IsPlaying(self->labelA) || self->timer >= 20) {
            self->state = 0;
            self->timer = 0;
            SpriteAnim_Release(self->labelA);
            if (self->queued == 1) {
                FlowPanel_Open(self, &self->pending);
                self->layout = self->nextLayout;
                self->nextLayout = -1;
                self->queued = 0;
                self->pending.resource[0] = 0;
                self->pending.resource[1] = 0;
                self->pending.text[0] = "";
                self->pending.text[1] = "";
                self->pending.text[2] = "";
                self->pending.mode = 0;
                self->pending.state = -1;
            }
        }
        break;
    }
    if (self->labelA) Sprite_AdvanceAnim(self->labelA, 0.0165f);
    if (self->labelB) Sprite_AdvanceAnim(self->labelB, 0.0165f);
    self->timer++;
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int layer);
void SpriteAnim_Draw(void *label);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *text, int layer);
}

extern "C" void FlowPanel_Draw(FlowPanel *self) {
    int i;

    if (self->showBg == 1) {
        ResCtrl rc;
        unsigned int color;
        rc.mode = 2;
        rc.width = 640.0f;
        rc.height = 480.0f;
        rc.flag = 1;
        rc.x = 320.0f;
        rc.y = 240.0f;
        rc.z = 1.0f;
        color = (unsigned char)self->alpha;
        rc.colors[0] = color;
        rc.colors[1] = color;
        rc.colors[2] = color;
        rc.colors[3] = color;
        SpriteHandle_DrawOnce(&rc, self->layer);
    }
    if (self->labelA != 0) {
        SpriteAnim_Draw(self->labelA);
    }
    if (self->labelB != 0) {
        SpriteAnim_Draw(self->labelB);
    }
    for (i = 0; i < 3; i++) {
        ResCtrl *icon = self->icons[i];
        if (icon != 0 && self->state == 2 && (int)icon->resId != -1) {
            SpriteHandle_DrawOnce(icon, self->layer);
        }
    }
    {
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 3; i++) {
            TextRenderer_Draw(mgr, self->texts[i], self->layer);
        }
    }
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* The panel texts of each layout, Japanese and English
 * (clFlowKart_SetupTextLayout picks one by isJapanese()). */
/* " " and "": the pool's first two strings (.sdata2 0x806DA1A8), which
 * the unit cannot own yet (the constructor's constants come first in it). */
extern "C" const char lbl_806DA1A8[], lbl_806DA1AC[];
static const FlowPanelEntry sPanelTextsJP[32] = {
    {{0x1AEB, 0x1D04}, {lbl_806DA1A8, "基本アイテム　ゲット！", lbl_806DA1A8}, 0, 0},
    {{0x1AEB, 0x1D04}, {lbl_806DA1A8, "ゴールドアイテム　ゲット！", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1CFC}, {lbl_806DA1A8, "カードをおとりください。", lbl_806DA1AC}, 0, 0},
    {{-1, 0x1CFC}, {lbl_806DA1A8, "使用済みカードを", "おとりください。"}, 0, 0},
    {{-1, 0x1CFD}, {lbl_806DA1A8, "マリオカードを入れてください", lbl_806DA1A8}, 0, 0},
    {{-1, -1}, {lbl_806DA1A8, "ゲームデータをセーブしています", lbl_806DA1A8}, 0, 3},
    {{-1, 0x1D09}, {lbl_806DA1A8, "ただいまカードを使って", "遊ぶことができません"}, 0, 0},
    {{-1, 0x1D09}, {lbl_806DA1A8, "ただいまカードの", "新規発行はできません"}, 0, 0},
    {{-1, 0x1D03}, {"更新時期になりました。", "次回のプレイでカードを", "更新することができます。"}, 0, 0},
    {{-1, 0x1D03}, {"このカードは更新時期のため", "データを記録することが", "できません。"}, 0, 0},
    {{-1, 0x1D04}, {lbl_806DA1A8, "カード更新中。", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {lbl_806DA1A8, "ロケテストカードです。", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {lbl_806DA1A8, "このカードはロケテストカードのため", "データを記録することができません。"}, 0, 0},
    {{-1, 0x18D1}, {lbl_806DA1A8, lbl_806DA1A8, lbl_806DA1A8}, 0, 2},
    {{-1, 0x18CF}, {lbl_806DA1A8, lbl_806DA1A8, lbl_806DA1A8}, 0, 2},
    {{-1, 0x1D00}, {"対戦者は現れませんでした。", "シングルモードに", "切りかわります"}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "別のマリオカードを", "入れてください。"}, 0, 0},
    {{-1, 0x1D06}, {"使用済みカードです。", "別のマリオカードを", "入れてください。"}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "このカードは使用できません", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {"データが破損している可能性が", "あります。別のマリオカードを", "入れてください"}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "データを読み取れません。", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "カードの向きを確認して", "もう一度入れてください"}, 0, 0},
    {{-1, 0x1D06}, {"本日はテスト設置中のため", "前作のカードは使えません。", "もうしわけありません。"}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "このカードでゲームを", "することはできません。"}, 0, 0},
    {{-1, 0x1D04}, {lbl_806DA1A8, "データを引継ぎました。", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "カードを使用せずに", "ゲームをスタートします"}, 0, 0},
    {{-1, 0x1D08}, {lbl_806DA1A8, "スタッフゴーストが出現", "するようになりました。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "データを正しく保存", "できませんでした。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "カードが詰まりました。", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "データを正しく印字", "できませんでした。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "リーダライタに異常が", "発生しました。"}, 0, 0},
    {{-1, 0x1D00}, {"係員を呼んでください。", "リーダライタの接続を", "確認してください。"}, 0, 0},
};
static const FlowPanelEntry sPanelTextsEN[32] = {
    {{0x1AEB, 0x1D04}, {lbl_806DA1A8, "Basic Item", "Received!"}, 0, 0},
    {{0x1AEB, 0x1D04}, {lbl_806DA1A8, "Gold Item", "Received!"}, 0, 0},
    {{-1, 0x1CFC}, {lbl_806DA1A8, "Take card.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1CFC}, {lbl_806DA1A8, "Your old card will", "be ejected."}, 0, 0},
    {{-1, 0x1CFD}, {lbl_806DA1A8, "Insert Mario card.", lbl_806DA1A8}, 0, 0},
    {{-1, -1}, {lbl_806DA1A8, "Saving game data.", lbl_806DA1A8}, 0, 3},
    {{-1, 0x1D09}, {"Card readers are", "not functional.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D09}, {lbl_806DA1A8, "New cards are", "not available"}, 0, 0},
    {{-1, 0x1D03}, {"Your card must be renewed", "Card can be renewed", " during the next game."}, 0, 0},
    {{-1, 0x1D03}, {"Your card cannot", "be saved since ", "it is not renewed."}, 0, 0},
    {{-1, 0x1D04}, {lbl_806DA1A8, "Your card has", "been updated."}, 0, 0},
    {{-1, 0x1D00}, {lbl_806DA1A8, "This is a test version card.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {"Data cannot be saved since", " this card is test version card.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x18D1}, {lbl_806DA1A8, lbl_806DA1A8, lbl_806DA1A8}, 0, 2},
    {{-1, 0x18CF}, {lbl_806DA1A8, lbl_806DA1A8, lbl_806DA1A8}, 0, 2},
    {{-1, 0x1D00}, {lbl_806DA1A8, "There was no", "challenging player."}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "Try again with a ", "different card."}, 0, 0},
    {{-1, 0x1D06}, {"This card is no longer", "valid. Try again with a", "different card."}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "This card is not valid.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {"Data may be corrupt.", "Try again with a", "different card."}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "Card data load error.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "Check card position", "and try again."}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "This card is not valid.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "This card cannot be used.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D04}, {lbl_806DA1A8, "Data transferred.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D06}, {lbl_806DA1A8, "Start game with out", "using card."}, 0, 0},
    {{-1, 0x1D08}, {lbl_806DA1A8, "スタッフゴーストが出現", "するようになりました。"}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Data save failure.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Card jam.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Card printing has failed.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Card writer error.", lbl_806DA1A8}, 0, 0},
    {{-1, 0x1D00}, {"Please call an attendant.", "Please confirm card", "R/W connections."}, 0, 0},
};
/* The panel layout: the panel position, then the text and icon offsets. */
extern "C" const FKPosition g_flowKartPositions[10] = {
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
extern "C" FlowPanelEntry *clFlowKart_SetupTextLayout_data_806CFED0[2] = {
    (FlowPanelEntry *)sPanelTextsJP, (FlowPanelEntry *)sPanelTextsEN
};
static inline Vec2 operator+(const Vec2 &a, const Vec2 &b)
{
    Vec2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}
extern "C" {
int isJapanese(void);
void TexMgr_SetPos(TextManager *tm, float x, float y);
void TexMgr_SetScale(TextManager *tm, float x, float y);
}

extern "C" void clFlowKart_SetupTextLayout(FlowPanel *self, int kind)
{
    if (FlowPanel_Open(self, &clFlowKart_SetupTextLayout_data_806CFED0[isJapanese()][kind]) == 1) {
        self->layout = kind;
    } else {
        self->nextLayout = kind;
    }
    if (isJapanese() == 1 && self->layout == 8) {
        Vec2 p;
        p = ((const Vec2 *)g_flowKartPositions)[0] + ((const Vec2 *)g_flowKartPositions)[4];
        TexMgr_SetPos(self->texts[0], p.x - 10.0f, p.y);
        p = ((const Vec2 *)g_flowKartPositions)[0] + ((const Vec2 *)g_flowKartPositions)[5];
        TexMgr_SetPos(self->texts[1], p.x - 10.0f, p.y);
        p = ((const Vec2 *)g_flowKartPositions)[0] + ((const Vec2 *)g_flowKartPositions)[6];
        TexMgr_SetPos(self->texts[2], p.x - 10.0f, p.y);
        for (int i = 0; i < 3; i++) {
            TexMgr_SetScale(self->texts[i], 0.7f, 0.7f);
        }
    }
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on

static inline void ShowPanelIcon(ResCtrl *icon, FKPosition position) {
    /* fakematch (permuter): preserve the separate Y-coordinate load.
     * natural: FKShowIcon(icon, position). */
    float y = static_cast<const volatile float &>(position.y);
    icon->Show(position.x, y, 1.0f);
}

extern "C" unsigned char FlowPanel_Open(FlowPanel *self, const FlowPanelEntry *entry) {
    int i;
    if (self->state != 0) {
        memcpy(&self->pending,entry,0x1C);
        self->nextLayout=-1;
        self->queued=0;
        return 0;
    }
    self->layout=-1;
    self->state=1;
    self->timer=0;
    self->alpha=0;
    self->mode=entry->mode;
    if (self->labelA) Sprite_SetupAnim(self->labelA,0x10,1,0);
    else self->labelA=new Sprite(0x10,1,0);
    FKSetSpritePos(self->labelA,g_flowKartPositions[0].x,g_flowKartPositions[0].y);
    self->labelA->layer=self->layer;
    TexMgr_SetTexture(self->texts[0],entry->text[0]);
    TexMgr_SetTexture(self->texts[1],entry->text[1]);
    TexMgr_SetTexture(self->texts[2],entry->text[2]);
    for(i=0;i<3;++i) TexMgr_SetAlign(self->texts[i],entry->mode);
    if (entry->mode==1) {
        FKPlaceText(self->texts[0],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[1]));
        FKPlaceText(self->texts[1],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[2]));
        FKPlaceText(self->texts[2],g_flowKartPositions[0]+g_flowKartPositions[3]);
    } else {
        FKPlaceText(self->texts[0],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[4]));
        FKPlaceText(self->texts[1],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[5]));
        FKPlaceText(self->texts[2],g_flowKartPositions[0]+g_flowKartPositions[6]);
    }
    float scale;
    if (isJapanese() == 0) scale=0.9f; else scale=0.75f;
    for(i=0;i<3;++i) {
        TexMgr_SetScale(self->texts[i],scale,scale);
        TexMgr_ApplyAlign(self->texts[i]);
        self->texts[i]->color=0xFFFFFF00;
    }
    ResCtrl_Clear(self->icons[1]);
    self->icons[1]->resId=entry->resource[1];
    FKShowIcon(self->icons[1],g_flowKartPositions[0]+g_flowKartPositions[7]);
    self->icons[0]->resId=0x1E86;
    ShowPanelIcon(self->icons[0], g_flowKartPositions[0]+g_flowKartPositions[9]);
    ResCtrl_Clear(self->icons[2]);
    self->icons[2]->resId=entry->resource[0];
    FKShowIcon(self->icons[2],g_flowKartPositions[0]+g_flowKartPositions[8]);
    self->iconMode=entry->state;
    if (self->iconMode==2) FKShowIcon(self->icons[1],g_flowKartPositions[0]+g_flowKartPositions[9]);
    if (entry->state==3) {
        if (self->labelB) Sprite_SetupAnim(self->labelB,0x19,1,0);
        else self->labelB=new Sprite(0x19,1,0);
        SpriteAnim_SetFlag(self->labelB,1);
        self->labelB->layer=6;
        FKSetSpritePos(self->labelB,g_flowKartPositions[0]+g_flowKartPositions[7]);
    }
    if (self->layout==13) self->icons[1]->SetScale(0.9f);
    UiSE_PanelOpen();
    return 1;
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
void *operator new(size_t size);
void operator delete(void *p) throw();


extern "C" {
void Sprite_SetupAnim(Sprite *sprite, int anim, int loop, int flags);
void Sprite_SetAnimTime(Sprite *sprite, float time);
void TexMgr_SetTexture(TextManager *tex, const char *fmt, ...);
void ResCtrl_Clear(struct ResCtrl *icon);
void SpriteAnim_Release(Sprite *label);
void UiSE_PanelClose(void);
}

extern "C" void FlowPanel_Close(FlowPanel *self) {
    int i;

    if (self->state == 0 || self->state == 3) {
        return;
    }
    self->state = 3;
    self->timer = 0;
    self->alpha = 0x80;
    self->layout = -1;
    if (self->labelA != 0) {
        Sprite_SetupAnim(self->labelA, 0xF, 1, 0);
    } else {
        self->labelA = new Sprite(0xF, 1, 0);
    }
    Sprite_SetAnimTime(self->labelA, 0.0f);
    self->labelA->layer = self->layer;
    for (i = 0; i < 3; i++) {
        TexMgr_SetTexture(self->texts[i], "");
        self->texts[i]->color = -0x100;
    }
    ResCtrl_Clear(self->icons[1]);
    ResCtrl_Clear(self->icons[0]);
    ResCtrl_Clear(self->icons[2]);
    if (self->labelB != 0) {
        SpriteAnim_Release(self->labelB);
    }
    UiSE_PanelClose();
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* FlowPanel (types/FlowPanel.h): set the layer of the panel and of its
 * label sprite. */

extern "C" void FlowPanel_SetLayer(FlowPanel *self, int v) {
    Sprite *p;
    self->layer = v;
    p = self->labelA;
    if (p != 0) {
        p->layer = self->layer;
    }
}
#pragma cplusplus reset

#pragma cplusplus on

static inline void SetPanelIconPosition(ResCtrl *icon, FKPosition position) {
    icon->flag = 1;
    icon->x = position.x;
    /* fakematch (permuter): keep this Y load in its own local register.
     * natural: icon->y = position.y. */
    float y = static_cast<const volatile float &>(position.y);
    icon->y = y;
    icon->z = 1.0f;
}

extern "C" void FlowPanel_SetPos(FlowPanel *self, float x, float y) {
    if (self->labelA) FKSetSpritePos(self->labelA,x,y);
    if (self->mode == 1) {
        FKPlaceText(self->texts[0],FKTextOffset(x,y,g_flowKartPositions[1]));
        FKPlaceText(self->texts[1],FKTextOffset(x,y,g_flowKartPositions[2]));
        FKPlaceText(self->texts[2], FKOffset(x,y,g_flowKartPositions[3]));
    } else {
        FKPlaceText(self->texts[0],FKTextOffset(x,y,g_flowKartPositions[4]));
        FKPlaceText(self->texts[1],FKTextOffset(x,y,g_flowKartPositions[5]));
        FKPlaceText(self->texts[2], FKOffset(x,y,g_flowKartPositions[6]));
    }
    SetPanelIconPosition(self->icons[1], FKOffset(x,y,g_flowKartPositions[7]));
    SetPanelIconPosition(self->icons[0], FKOffset(x,y,g_flowKartPositions[9]));
    FKShowIconAt(self->icons[2],FKOffset(x,y,g_flowKartPositions[8]));
    if (self->iconMode == 2) FKShowIconAt(self->icons[1],FKOffset(x,y,g_flowKartPositions[9]));
    if (self->iconMode == 3) FKSetSpritePos(self->labelB,FKOffset(x,y,g_flowKartPositions[7]));
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on

extern "C" void TexMgr_SetTexture(TextManager *tex, const char *fmt, ...);

extern "C" void FlowPanel_SetText(FlowPanel *self, const char *text, int idx) {
    TexMgr_SetTexture(self->texts[idx], text);
}
#pragma cplusplus reset
