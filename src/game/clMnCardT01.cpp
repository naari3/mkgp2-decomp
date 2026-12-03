/* TextManager's out-of-line constructor (fn_80149214) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
#include "game/types/clMnCardT01.h"
#include "game/types/PlayerData.h"
#include "game/types/Sprite.h"
extern "C" void TweenI_Set(void *, int, int, int);

#include "game/singleton.h"
/* One slot of a ChoicePanel list, as PtrVec_At returns it. */
union PanelSlot { Sprite *sprite; TextManager *text; };
struct BuyMode { int pad[2]; int light; };
extern "C" {
extern const float lbl_806DA7F0, lbl_806DA7F4, lbl_806DA7F8, lbl_806DA7FC;
extern const int lbl_806DA848;
BuyMode *PcbLink_GetInstance();
PanelSlot *PtrVec_At(void *, int);

void ChoicePanel_Choose(void *, int, int); void ChoicePanel_Close(void *);
unsigned char CardSave_Tick(); int Sci2Card_GetPrintErrorCode(); int CardErr_CheckSaveAlt(int);
int CreditMgr_GetPlayState(int); int CreditMgr_GetCreditCount(int); void CreditMgr_TryConfirmPlay(int);
void FlowPanel_Close(void *); int MsgPopup_GetCurrent();
void SpritePairOwner_FadeOut(void *); void clTimerDisp_SetTime(clTimerDisp *, float);
void *TextRenderer_GetInstance(); void TextRenderer_Draw(void *, void *, int);
void ChoicePanel_Update(void *, int, int); void CoinCounter_Draw(void *);
void FlowPanel_Update(void *, unsigned char); void SpritePairOwner_Tick(SpritePairOwner *);
}
static inline void SetSpritePos(Sprite *s, float x, float y) {
    s->x = x;
    s->y = y;
}
static inline void PanelPosition(ChoicePanel *p, float px, float py, float px2, float py2) {
    p->ax = px; p->ay = py; p->bx = px2; p->by = py2;
    SetSpritePos(PtrVec_At(&p->sprites, 0)->sprite, p->ax, p->ay);
    SetSpritePos(PtrVec_At(&p->sprites, 1)->sprite, p->bx, p->by);
    TexMgr_SetPos(PtrVec_At(&p->labels, 0)->text, p->ax + p->offs[0][0], p->ay + p->offs[0][1]);
    TexMgr_SetPos(PtrVec_At(&p->labels, 1)->text, p->ax + p->offs[1][0], p->ay + p->offs[1][1]);
    TexMgr_SetPos(PtrVec_At(&p->labels, 2)->text, p->bx + p->offs[2][0], p->by + p->offs[2][1]);
    TexMgr_SetPos(PtrVec_At(&p->labels, 3)->text, p->bx + p->offs[3][0], p->by + p->offs[3][1]);
    SetSpritePos(p->cursor,
        p->ax + 0.5f * (p->bx - p->ax),
        p->ay + 0.5f * (p->by - p->ay));
}
static inline void BuyFadeTick(clIntCounter *f) { f->Step(); }
static inline void StepSaveFade(clMnCardT01 *self, InputState *input) {
    clIntCounter *f = (clIntCounter *)self->fader.p;
    BuyFadeTick(f);
    if (input->held == 1 || ((clIntCounter *)self->fader.p)->Done()) {
        FlowPanel_Close(self->window.p);
        self->subState = 3;
    }
}
static inline void UpdateKart(void *kart) {
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    FlowPanel_Update(kart, input->dir != 0);
}

extern "C" {
extern const int lbl_803BFF54[];
extern const float lbl_806DA81C, lbl_806DA800;

extern PlayerData g_playerData;
int CreditMgr_GetCoinCount(int, int); int CreditMgr_GetPlayState(int);
int CreditMgr_GetCreditCount(int);
void CoinCounter_Show(void *); void ChoicePanel_Choose(void *, int, int);
void ChoicePanel_Close(void *); void clTimerDisp_SetTime(clTimerDisp *, float);
void UiSE_CountdownTick(int); void UiSE_SelectChange(); void UiSE_Decide2();
void *ItemDisplay_GetOrCreate(); void ItemDisplay_Hide(void *);
void SpritePairOwner_FadeOut(void *); void card_save_trigger(int);
void FlowPanel_Close(void *); unsigned char PlayerData_HasExtraItem(void *);
void clFlowKart_SetupTextLayout(void *, int);
}
static inline unsigned char IsCreditOnly() {
    if (CreditMgr_GetPlayState(0) == 3) return 1;
    if (CreditMgr_GetCreditCount(2) == 0) return 1;
    return 0;
}

clMnCardT01::clMnCardT01(int arg)
    : clMnCardT0Interface(arg), kind(2), creditOnly(0), retries(0), coins(CreditMgr_GetCoinCount(0, -1)),
      creditOnlyShown(0), lightTimer(0), counter(0), window(new CoinWindow),
      prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 4)) {
    InputState *in;
    int jp;
    in = GetInput();
    in->enabled = 1;
    in->held = 0;
    int initialTimer = lbl_803BFF40[1];
    in->edge = 0;
    subState = 1;
    timer = initialTimer + 1;
    cursor = 0;
    state = 0;
    texts = new TextManager[3];
    texts[0].font = 1;
    texts[1].font = 1;
    texts[2].font = 1;
    TexMgr_SetPos(&texts[0], lbl_806DA820, lbl_806DA824);
    TexMgr_SetPos(&texts[1], lbl_806DA820, lbl_806DA820);
    TexMgr_SetPos(&texts[2], lbl_806DA820, lbl_806DA828);
    jp = isJapanese() != 0;
    TexMgr_SetTexture(&texts[0], g_noCardWarningText[jp][0]);
    TexMgr_SetTexture(&texts[1], g_noCardWarningText[jp][1]);
    TexMgr_SetTexture(&texts[2], g_noCardWarningText[jp][2]);
    if (jp == 1) {
        texts[0].advance = lbl_806DA82C;
        texts[1].advance = lbl_806DA82C;
        texts[2].advance = lbl_806DA82C;
    }
    CreditMgr_SetActiveSlot(2);
    CreditHud_SetActiveSlot(2);
    counter = new CoinCounter(2);
    SpritePairOwner_Reset(prompt.p);
    SpritePairOwner_SetFrontPos(prompt.p, lbl_806DA814, lbl_806DA818);
    SpritePairOwner_SetFrontHandlePos(prompt.p, lbl_806DA7EC, lbl_806DA7E8);
    SpritePairOwner_SetBackPos(prompt.p, lbl_806DA810, lbl_806DA7E8);
    SpritePairOwner_SetBackHandlePos(prompt.p, lbl_806DA7E4, lbl_806DA7E8);
    SpritePairOwner_Tick(prompt.p);
    SpritePairOwner_FadeIn(prompt.p);
    *((unsigned char *)window.p + 0x20) = 1;
}

clMnCardT01::~clMnCardT01() {
    clTimerDisp_SetTime(ItemMsg_Get(), lbl_806DA800);
    if (detail) {
        ChoicePanel_dtor(detail, 1);
    }
    CoinCounter_dtor(counter, 1);
    delete[] texts;
    CreditMgr_SetActiveSlot(0);
    CreditHud_SetActiveSlot(0);
    {
        BuyMode *mgr = PcbLink_GetInstance();
        mgr->light = 0;
    }
}


extern "C" clMnCardT01 *clMnCardT01_Create(int arg) {
    return new clMnCardT01(arg);
}


void clMnCardT01::Finish() { delete this; }
void clMnCardT01::Select() {
    clMnCardT01 *self = this;
    InputState *input;
    unsigned char creditOnly;
    input = GetInput();
    int result = self->detail->Choice();
    bool ready = result == 0;
    int old = self->cursor;
    self->cursor += input->dir;
    int selection = self->cursor;
    if (selection < 0) self->cursor = 0;
    if (selection > 1) self->cursor = 1;
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (self->coins != coins) self->timer = lbl_803BFF54[1] + 1;
    self->coins = coins;
    creditOnly = IsCreditOnly();
    if (creditOnly && self->creditOnly != creditOnly && !self->creditOnlyShown && self->cursor > 0) {
        TweenI_Set(self->fader.p, 0, 15, 15);
        self->creditOnlyShown = 1; self->state = 3; self->kind = 2;
    }
    if (input->held == 1) {
        if (self->cursor == 0) {
            if (creditOnly) {
                if (CreditMgr_GetCreditCount(2) <= 0) goto purchase;
            } else {
                CoinCounter_Show(self->counter); self->state = 5;
                if (!creditOnly && !ready) {
                    if (self->retries < 1) {
                        self->retries++; self->timer = lbl_803BFF54[1] + 1;
                    }
                    ChoicePanel_Choose(self->detail, 0, 0);
                }
            }
        } else {
            self->state = 7; ChoicePanel_Close(self->detail);
        }
    }
    if (self->timer > 0) self->timer--;
    clTimerDisp_SetTime(ItemMsg_Get(), self->timer / lbl_806DA81C);
    UiSE_CountdownTick(self->timer);
    if (old != self->cursor) UiSE_SelectChange();
    if (self->timer <= 0) {
        if (self->cursor == 0) {
            TweenI_Set(self->fader.p, 0, 15, 15);
            self->state = 4; self->kind = 7; ChoicePanel_Close(self->detail);
        } else { UiSE_Decide2(); self->state = 7; ChoicePanel_Close(self->detail); }
    }
    self->creditOnly = creditOnly;
    return;
purchase:
    ItemDisplay_Hide(ItemDisplay_GetOrCreate());
    clTimerDisp_SetTime(ItemMsg_Get(), lbl_806DA800);
    SpritePairOwner_FadeOut(self->prompt.p); ChoicePanel_Close(self->detail); UiSE_Decide2();
    self->state = 6; self->subState = 1;
    card_save_trigger(0);
    if (*(int *)self->window.p) FlowPanel_Close(self->window.p);
    if (PlayerData_HasExtraItem(&g_playerData) == 1) clFlowKart_SetupTextLayout(self->window.p, 1);
    else clFlowKart_SetupTextLayout(self->window.p, 0);
}

void clMnCardT01::FadeOut() {
    ChoicePanel_Choose(detail, 0, 0);
    fader.p->Step();
    if (fader.p->Done()) { cursor = 0; state = kind; }
}
void clMnCardT01::FadeIn() {
    ChoicePanel_Choose(detail, 1, 0);
    fader.p->Step();
    if (fader.p->Done()) { cursor = 1; state = kind; }
}

void clMnCardT01::Update() {
    clMnCardT01 *self = this;
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    if (input->held == 1) self->lightTimer = 10;
    if (self->lightTimer > 0) {
        self->lightTimer--; BuyMode *m = PcbLink_GetInstance(); m->light = 4;
    } else { BuyMode *m = PcbLink_GetInstance(); m->light = 1; }
    switch (self->state) {
    case -1: break;
    case 0:
        self->detail = new ChoicePanel(0, 0, 4);
        PanelPosition(self->detail, lbl_806DA7F0, lbl_806DA7F4, lbl_806DA7F8, lbl_806DA7F4);
        TweenI_Set(self->fader.p, 0, 30, 30); self->state = 1;
        break;
    case 1: {
        clIntCounter *f = (clIntCounter *)self->fader.p;
        BuyFadeTick(f);
        if (((clIntCounter *)self->fader.p)->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (self->coins != coins) self->timer = lbl_803BFF54[1] + 1;
            self->coins = coins;
            unsigned char credit;
            if (CreditMgr_GetPlayState(0) == 3) credit = 1;
            else if (CreditMgr_GetCreditCount(2) == 0) credit = 1;
            else credit = 0;
            self->creditOnly = credit;
            self->state = 2;
        }
        break;
    }
    case 2: Select(); break;
    case 3: FadeOut(); break;
    case 4: FadeIn(); break;
    case 6: {
        InputState *input = SINGLETON_INSTANCE(g_pInputState);
        switch (self->subState) {
        case 1:
            if (CardSave_Tick()) {
                switch (CardErr_CheckSaveAlt(Sci2Card_GetPrintErrorCode())) {
                case 0:
                    self->subState = 2;
                    TweenI_Set(self->fader.p, 0, lbl_806DA848, (short)lbl_806DA848);
                    CreditMgr_TryConfirmPlay(2);
                    break;
                case 6: case 7: FlowPanel_Close(self->window.p); self->state = -1; break;
                }
            }
            break;
        case 2: {
            StepSaveFade(self, input);
            break;
        }
        case 3:
            if (MsgPopup_GetCurrent() == -1) { FlowPanel_Close(self->window.p); self->state = 7; }
            break;
        }
        break;
    }
    case 5:
        if (*((unsigned char *)self->counter + 8) == 1) self->state = 2;
        break;
    case 7:
        SpritePairOwner_FadeOut(self->prompt.p); clTimerDisp_SetTime(ItemMsg_Get(), lbl_806DA800);
        if (self->detail->state == 6) self->state = 8;
        break;
    case 8: self->finishState = 1; self->state = -1; break;
    }
    if (self->state >= 1 && self->state < 6) {
        TextRenderer_Draw(TextRenderer_GetInstance(), self->texts, 4);
        TextRenderer_Draw(TextRenderer_GetInstance(), (char *)self->texts + 0x230, 4);
        TextRenderer_Draw(TextRenderer_GetInstance(), (char *)self->texts + 0x460, 4);
    }
    if (self->detail) {
        if (self->state == 5) ChoicePanel_Update(self->detail, 0, 0);
        else ChoicePanel_Update(self->detail, SINGLETON_INSTANCE(g_pInputState)->dir, 0);
    }
    CoinCounter_Draw(self->counter);
    UpdateKart(self->window.p);
    SpritePairOwner_Tick(self->prompt.p);
}

extern "C" { void ChoicePanel_Draw(void *); void CoinCounter_Update(void *); void FlowPanel_Draw(void *); void SpritePairOwner_Draw(void *); }
void clMnCardT01::Draw() {
    if (detail) ChoicePanel_Draw(detail);
    if (counter) CoinCounter_Update(counter);
    FlowPanel_Draw(window.p);
    SpritePairOwner_Draw(prompt.p);
}

extern "C" {
/* 8-aligned in the original: probably the first object of a TU */
extern const char lbl_803BFCD8[36] = "\215\354\202\347\202\310\202\242\217\352\215\207\201A\215\241\211\361\203\214\201[\203X\202\305\212l\223\276\202\265\202\275";
extern const char lbl_803BFCFC[36] = "\203}\203\212\203I\203R\203C\203\223\202\315\202\267\202\327\202\304\202\310\202\255\202\310\202\350\202\334\202\267\201B";
extern const char lbl_803BFD20[] = "If you do not have a card,";
extern const char lbl_803BFD3C[] = "you will lose all MARIO COIN";
extern const char lbl_803BFD5C[] = "received in this race.";
extern const char lbl_806DA7E0[];
const char *g_noCardWarningText[2][3] = {
    lbl_803BFCD8, lbl_803BFCFC, lbl_806DA7E0,
    lbl_803BFD20, lbl_803BFD3C, lbl_803BFD5C
};
}
