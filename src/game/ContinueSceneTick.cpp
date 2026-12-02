#include "game/types/clRsContinueTask.h"
struct ContinueMode { int pad[2]; int mode; };
extern "C" {
ContinueMode *PcbLink_GetInstance();
void SpritePairOwner_FadeIn(CoinPrompt *);
void SpritePairOwner_FadeOut(CoinPrompt *);
void SpritePairOwner_Tick(CoinPrompt *);
void fn_802321D4(ItemMsgWnd *);
void ChoicePanel_Update(CoinPopupDetail *, int, int);
static inline void CounterDraw(CoinCounter *c, const char *base) {
    char buf[0x80];
    int idx;
    int credits = CreditMgr_GetCreditCount(c->slot);
    FlowPanel_Update(c->window, GetInput()->held == 1);
    if (c->done != 1) {
        idx = g_backupData.coin ? 1 : 0;
        if (isJapanese() == 0) {
            sprintf(buf, lbl_806D0970[idx], credits);
            FlowPanel_SetText(c->window, buf, 1);
            FlowPanel_SetText(c->window, base + 0x984, 2);
        } else {
            sprintf(buf, base + 0x998, credits);
            FlowPanel_SetText(c->window, base + 0x768, 1);
            FlowPanel_SetText(c->window, buf, 2);
        }
        if (credits <= 0 || c->window->state == 0) {
            FlowPanel_Close(c->window);
            c->done = 1;
        }
    }
}
}
void clRsContinueTask::Update() {
    const char *strings = lbl_803EFEA0;
    InputState *in = GetInput();
    if (in->held == 1) {
        ContinueMode *mode = PcbLink_GetInstance();
        mode->mode = 4;
    } else {
        ContinueMode *mode = PcbLink_GetInstance();
        mode->mode = 1;
    }
    switch (this->state) {
    case -1: break;
    case 0: break;
    case 1:
        this->fader.p->Step();
        if (this->fader.p->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) this->timer = lbl_806D1AB8 + 1;
            this->coins = coins;
            this->noCredit = IsNoCredit();
            this->state = 2;
            SpritePairOwner_FadeIn(this->prompt.p);
        }
        break;
    case 2: Select(); break;
    case 3: Cancel(); break;
    case 4: Confirm(); break;
    case 5:
        if (this->counter->done == 1) this->state = 2;
        break;
    case 7:
        fn_802321D4(ItemMsg_Get());
        SpritePairOwner_FadeOut(this->prompt.p);
        ChoicePanel_Close(this->detail);
        this->state = 8;
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
        break;
    case 8:
        if (this->list.p->entries.count <= 0) {
            if ((unsigned char)(this->detail->state == 6) == 1) {
                this->finishState = 1;
                this->state = -1;
            }
        }
        break;
    }
    this->list.p->Update();
    SpritePairOwner_Tick(this->prompt.p);
    if (this->detail) {
        if (this->state == 5) ChoicePanel_Update(this->detail, 0, 0);
        else {
            InputState *in = GetInput();
            ChoicePanel_Update(this->detail, in->dir, 0);
        }
    }
    CounterDraw(this->counter, strings);
}
