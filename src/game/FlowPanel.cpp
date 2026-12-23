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
#include "game/sprite/Sprite.h"
#include "game/types/FlowPanel.h"
#include "game/types/TextManager.h"
#include "game/FlowKartPosition_private.h"
#include "game/types/Sprite.h"
#include "game/types/size_t.h"
#include "game/FlowKartSetup_private.h"
#include "game/types/Vec2.h"
#include "game/types/ResCtrl.h"
#include "game/FlowPanelNative.h"
#include "game/SpriteHandle.h"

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

/* The texts' scale and advance, English and Japanese. They are read, not
 * folded: the definitions are at the end of the file. */
extern "C" const float g_flowPanelTextScale, g_flowPanelTextAdvance;
extern "C" const float g_flowPanelTextAdvanceJP, g_flowPanelTextScaleJP;

FlowPanel::FlowPanel() {
    InitIcons(this);
    float scale;
    float spacing;
    spacing = g_flowPanelTextScale;
    scale = g_flowPanelTextAdvance;
    if (isJapanese()) {
        scale = g_flowPanelTextAdvanceJP;
        spacing = g_flowPanelTextScaleJP;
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
#ifdef __MWERKS__
#endif

#pragma push
#pragma use_lmw_stmw on

static inline void FreeBuffer(void *p) {
    if (p != 0) {
        MemoryManager_TimedFree(p);
    }
}

FlowPanel::~FlowPanel() {
    int i;

    if (labelB != 0) {
        Sprite_Destroy(labelB, 1);
        labelB = 0;
    }
    if (labelA != 0) {
        Sprite_Destroy(labelA, 1);
        labelA = 0;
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
#pragma pop

extern "C" {
void UiSE_PanelClose();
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
void FlowPanel::Update(bool pressed) {
    switch (this->state) {
    case 0: this->timer = 0; break;
    case 1:
        if (this->timer <= 10) {
            this->alpha = (int)(128.0f * (this->timer / 10.0f));
        }
        if (this->timer >= 8) {
            float t = ((float)this->timer - 8.0f) / 8.0f;
            if (t > 1.0f) t = 1.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(255.0f * t), 0, 24, 31);
            this->texts[0]->color = c;
            this->texts[1]->color = c;
            this->texts[2]->color = c;
        }
        if (!SpriteAnim_IsPlaying(this->labelA)) {
            this->state = 2;
            this->timer = 0;
            SpriteAnim_Release(this->labelA);
            this->icons[0]->resId = 0x1E86;
            this->texts[0]->color = -1;
            this->texts[1]->color = -1;
            this->texts[2]->color = -1;
        }
        break;
    case 2:
        if ((this->timer >= 180 || pressed) && this->autoClose == 1) ClosePanel(this);
        break;
    case 3:
        if (this->timer <= 15) {
            this->alpha = (int)(128.0f * (1.0f - this->timer / 15.0f));
        }
        {
            float t = 1.0f - this->timer / 15.0f;
            if (t < 0.0f) t = 0.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(255.0f * t), 0, 24, 31);
            this->texts[0]->color = c;
            this->texts[1]->color = c;
            this->texts[2]->color = c;
        }
        if (!SpriteAnim_IsPlaying(this->labelA) || this->timer >= 20) {
            this->state = 0;
            this->timer = 0;
            SpriteAnim_Release(this->labelA);
            if (this->queued == 1) {
                this->Open(&this->pending);
                this->layout = this->nextLayout;
                this->nextLayout = -1;
                this->queued = 0;
                this->pending.resource[0] = 0;
                this->pending.resource[1] = 0;
                this->pending.text[0] = "";
                this->pending.text[1] = "";
                this->pending.text[2] = "";
                this->pending.mode = 0;
                this->pending.state = -1;
            }
        }
        break;
    }
    if (this->labelA) Sprite_AdvanceAnim(this->labelA, 0.0165f);
    if (this->labelB) Sprite_AdvanceAnim(this->labelB, 0.0165f);
    this->timer++;
}
#ifdef __MWERKS__
#endif


extern "C" {
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *text, int layer);
}

void FlowPanel::Draw() {
    int i;

    if (this->showBg == 1) {
        ResCtrl rc;
        unsigned int color;
        rc.mode = 2;
        rc.width = 640.0f;
        rc.height = 480.0f;
        rc.flag = 1;
        rc.x = 320.0f;
        rc.y = 240.0f;
        rc.z = 1.0f;
        color = (unsigned char)this->alpha;
        rc.colors[0] = color;
        rc.colors[1] = color;
        rc.colors[2] = color;
        rc.colors[3] = color;
        SpriteHandle_DrawOnce(&rc, this->layer);
    }
    if (this->labelA != 0) {
        SpriteAnim_Draw(this->labelA);
    }
    if (this->labelB != 0) {
        SpriteAnim_Draw(this->labelB);
    }
    for (i = 0; i < 3; i++) {
        ResCtrl *icon = this->icons[i];
        if (icon != 0 && this->state == 2 && (int)icon->resId != -1) {
            SpriteHandle_DrawOnce(icon, this->layer);
        }
    }
    {
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 3; i++) {
            TextRenderer_Draw(mgr, this->texts[i], this->layer);
        }
    }
}
#ifdef __MWERKS__
#endif

/* The panel texts of each layout, Japanese and English
 * (clFlowKart_SetupTextLayout picks one by isJapanese()). */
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
extern "C" FlowPanelEntry *g_flowPanelTexts[2] = {
    (FlowPanelEntry *)sPanelTextsJP, (FlowPanelEntry *)sPanelTextsEN
};
static inline Vec2 operator+(const Vec2 &a, const Vec2 &b)
{
    Vec2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}

extern "C" void clFlowKart_SetupTextLayout(FlowPanel *self, int kind)
{
    if (self->Open(&g_flowPanelTexts[isJapanese()][kind]) == 1) {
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
#ifdef __MWERKS__
#endif

#pragma push
#pragma use_lmw_stmw on

static inline void ShowPanelIcon(ResCtrl *icon, FKPosition position) {
    /* fakematch (permuter): preserve the separate Y-coordinate load.
     * natural: FKShowIcon(icon, position). */
    float y = static_cast<const volatile float &>(position.y);
    icon->Show(position.x, y, 1.0f);
}

unsigned char FlowPanel::Open(const FlowPanelEntry *entry) {
    int i;
    if (this->state != 0) {
        memcpy(&this->pending,entry,0x1C);
        this->nextLayout=-1;
        this->queued=0;
        return 0;
    }
    this->layout=-1;
    this->state=1;
    this->timer=0;
    this->alpha=0;
    this->mode=entry->mode;
    if (this->labelA) Sprite_SetupAnim(this->labelA,0x10,1,0);
    else this->labelA=new Sprite(0x10,1,0);
    FKSetSpritePos(this->labelA,g_flowKartPositions[0].x,g_flowKartPositions[0].y);
    this->labelA->layer=this->layer;
    TexMgr_SetTexture(this->texts[0],entry->text[0]);
    TexMgr_SetTexture(this->texts[1],entry->text[1]);
    TexMgr_SetTexture(this->texts[2],entry->text[2]);
    for(i=0;i<3;++i) TexMgr_SetAlign(this->texts[i],entry->mode);
    if (entry->mode==1) {
        FKPlaceText(this->texts[0],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[1]));
        FKPlaceText(this->texts[1],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[2]));
        FKPlaceText(this->texts[2],g_flowKartPositions[0]+g_flowKartPositions[3]);
    } else {
        FKPlaceText(this->texts[0],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[4]));
        FKPlaceText(this->texts[1],
                    FKTextOffset(g_flowKartPositions[0].x, g_flowKartPositions[0].y, g_flowKartPositions[5]));
        FKPlaceText(this->texts[2],g_flowKartPositions[0]+g_flowKartPositions[6]);
    }
    float scale;
    if (isJapanese() == 0) scale=g_flowPanelTextScale; else scale=g_flowPanelTextScaleJP;
    for(i=0;i<3;++i) {
        TexMgr_SetScale(this->texts[i],scale,scale);
        TexMgr_ApplyAlign(this->texts[i]);
        this->texts[i]->color=0xFFFFFF00;
    }
    ResCtrl_Clear(this->icons[1]);
    this->icons[1]->resId=entry->resource[1];
    FKShowIcon(this->icons[1],g_flowKartPositions[0]+g_flowKartPositions[7]);
    this->icons[0]->resId=0x1E86;
    ShowPanelIcon(this->icons[0], g_flowKartPositions[0]+g_flowKartPositions[9]);
    ResCtrl_Clear(this->icons[2]);
    this->icons[2]->resId=entry->resource[0];
    FKShowIcon(this->icons[2],g_flowKartPositions[0]+g_flowKartPositions[8]);
    this->iconMode=entry->state;
    if (this->iconMode==2) FKShowIcon(this->icons[1],g_flowKartPositions[0]+g_flowKartPositions[9]);
    if (entry->state==3) {
        if (this->labelB) Sprite_SetupAnim(this->labelB,0x19,1,0);
        else this->labelB=new Sprite(0x19,1,0);
        SpriteAnim_SetFlag(this->labelB,1);
        this->labelB->layer=6;
        FKSetSpritePos(this->labelB,g_flowKartPositions[0]+g_flowKartPositions[7]);
    }
    if (this->layout==13) this->icons[1]->SetScale(g_flowPanelTextScale);
    UiSE_PanelOpen();
    return 1;
}
#pragma pop
#ifdef __MWERKS__
#endif

void operator delete(void *p) throw();


extern "C" {
void UiSE_PanelClose(void);
}

void FlowPanel::Close() {
    int i;

    if (this->state == 0 || this->state == 3) {
        return;
    }
    this->state = 3;
    this->timer = 0;
    this->alpha = 0x80;
    this->layout = -1;
    if (this->labelA != 0) {
        Sprite_SetupAnim(this->labelA, 0xF, 1, 0);
    } else {
        this->labelA = new Sprite(0xF, 1, 0);
    }
    Sprite_SetAnimTime(this->labelA, 0.0f);
    this->labelA->layer = this->layer;
    for (i = 0; i < 3; i++) {
        TexMgr_SetTexture(this->texts[i], "");
        this->texts[i]->color = -0x100;
    }
    ResCtrl_Clear(this->icons[1]);
    ResCtrl_Clear(this->icons[0]);
    ResCtrl_Clear(this->icons[2]);
    if (this->labelB != 0) {
        SpriteAnim_Release(this->labelB);
    }
    UiSE_PanelClose();
}
#ifdef __MWERKS__
#endif

/* FlowPanel (types/FlowPanel.h): set the layer of the panel and of its
 * label sprite. */

void FlowPanel::SetLayer(int v) {
    Sprite *p;
    this->layer = v;
    p = this->labelA;
    if (p != 0) {
        p->layer = this->layer;
    }
}


static inline void SetPanelIconPosition(ResCtrl *icon, FKPosition position) {
    icon->flag = 1;
    icon->x = position.x;
    /* fakematch (permuter): keep this Y load in its own local register.
     * natural: icon->y = position.y. */
    float y = static_cast<const volatile float &>(position.y);
    icon->y = y;
    icon->z = 1.0f;
}

void FlowPanel::SetPos(float x, float y) {
    if (this->labelA) FKSetSpritePos(this->labelA,x,y);
    if (this->mode == 1) {
        FKPlaceText(this->texts[0],FKTextOffset(x,y,g_flowKartPositions[1]));
        FKPlaceText(this->texts[1],FKTextOffset(x,y,g_flowKartPositions[2]));
        FKPlaceText(this->texts[2], FKOffset(x,y,g_flowKartPositions[3]));
    } else {
        FKPlaceText(this->texts[0],FKTextOffset(x,y,g_flowKartPositions[4]));
        FKPlaceText(this->texts[1],FKTextOffset(x,y,g_flowKartPositions[5]));
        FKPlaceText(this->texts[2], FKOffset(x,y,g_flowKartPositions[6]));
    }
    SetPanelIconPosition(this->icons[1], FKOffset(x,y,g_flowKartPositions[7]));
    SetPanelIconPosition(this->icons[0], FKOffset(x,y,g_flowKartPositions[9]));
    FKShowIconAt(this->icons[2],FKOffset(x,y,g_flowKartPositions[8]));
    if (this->iconMode == 2) FKShowIconAt(this->icons[1],FKOffset(x,y,g_flowKartPositions[9]));
    if (this->iconMode == 3) FKSetSpritePos(this->labelB,FKOffset(x,y,g_flowKartPositions[7]));
}
#ifdef __MWERKS__
#endif



void FlowPanel::SetText(const char *text, int idx) {
    TexMgr_SetTexture(this->texts[idx], text);
}

/* Defined last, so that no use folds them. */
extern "C" const float g_flowPanelTextScale = 0.9f;
extern "C" const float g_flowPanelTextAdvance = -4.0f;
extern "C" const float g_flowPanelTextAdvanceJP = -2.3f;
extern "C" const float g_flowPanelTextScaleJP = 0.75f;
