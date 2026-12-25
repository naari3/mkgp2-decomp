#include "game/ItemDisplay.h"
#include "game/ChoicePanelClass.h"
#include "game/ChoicePanel.h"
#include "game/singleton.h"
#include "game/types/clButtonLamp.h"
/*
 * Network battle continue scene @ 0x8024E344..0x8024F400.
 *
 * clRsContinueTaskBT derives from clMnCardT0Interface. The compiler emits
 * its vtable (bridged to __vt__18clRsContinueTaskBT) and RTTI. It
 * reuses CoinCounter from ContinueScene.cpp out of line and waits for the
 * host PCB through a clCSPartsContPlayerBT.
 */

#include "game/types/clMnCardClasses.h"

typedef long long OSTime;
extern "C" OSTime OSGetTime(void);
#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

#include "game/types/SpritePairOwner.h"

#include "game/types/CoinCounter.h"

#include "game/types/Sprite.h"

#include "game/types/ChoicePanel.h"

#include "game/types/clTimerDisp.h"

#include "game/types/clCSPartsContPlayerBT.h"

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;

#include "game/types/CourseBanner.h"

/* The countdown length constant (see ContinueScene.cpp, g_continueTimerStart):
 * a dynamic const, so the file ends with its static initializer. Nothing in
 * this file reads its copy and the original kept it all the same (probably a
 * constant of a header both continue screens include). */
extern "C" {
extern const int g_countdownFrames;
#pragma force_active on
extern const int g_battleContinueCountdownFrames = g_countdownFrames;
#pragma force_active reset
}

struct ItemDisplay;
class clRankLog;

extern "C" {
#include "game/clFlowItem.h"
#include "game/clFlow.h"
#include "game/CreditMgr.h"
void SpritePairOwner_dtor(SpritePairOwner *p, int flag);
void SpritePairOwner_Reset(SpritePairOwner *p);
void SpritePairOwner_Tick(SpritePairOwner *p);
#include "game/TimerDisp.h"
#include "game/clFloatCntScheduler.h"

#include "game/UISeHelpers.h"
#include "game/Debug.h"
#include "game/ContinueScene.h"
void CourseBanner_Update(CourseBanner *self);
float PcbSyncTable_LookupValueByState(int state);
struct InputManager;
struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
}

static inline clTimerDisp *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}


static inline void SetPcbMode(int mode) {
    clButtonLamp *m = clButtonLamp_GetInstance();
    m->mode[0] = mode;
}

static inline bool IsNoCredit() {
    if (CreditMgr_GetPlayState(0) == 3) {
        return 1;
    }
    if (CreditMgr_GetCreditCount(1) == 0) {
        return 1;
    }
    return 0;
}

static inline float ElapsedMs(OSTime start) {
    return (float)OSTicksToMilliseconds(OSGetTime() - start);
}

#include "game/types/CoinPromptHolder.h"
#include "game/PCBCheck.h"
#include "game/RankLog.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"

inline CourseBanner::CourseBanner() : state(STATE_HIDDEN), timer(0) {
    main.mode = 2;
    main.SetSize(640.0f, 480.0f);
    main.Show(320.0f, 240.0f, 1.0f);
    labels[0].resId = 0x1B12;
    labels[0].Show(320.0f, 240.0f, 1.0f);
    labels[1].resId = 0x1B13;
    labels[1].Show(320.0f, 232.0f, 1.0f);
    main.SetColor(0);
    labels[0].SetColor(0xFFFFFF00);
    labels[1].SetColor(0xFFFFFF00);
}

static inline void SetXY(Sprite *s, float x, float y) {
    s->x = x;
    s->y = y;
}

#include "game/ChoicePanelInline.h"
#include "game/singleton/RankLog.h"

struct clRsContinueTaskBT : clMnCardT0Interface {
    /* state: Update's steps of the battle continue prompt */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_SELECT = 2,        /* Select: continue or quit */
        STATE_WAIT_OTHERS = 3,   /* continued: until the host confirms the battle */
        STATE_CANCEL = 4,        /* Cancel */
        STATE_CONFIRM = 5,       /* Confirm */
        STATE_COIN_COUNT = 6,    /* the coin counter after a coin went in */
        STATE_UNUSED7 = 7,
        STATE_DECIDED = 8,
        STATE_CLOSE = 9,
        STATE_FINISH = 10        /* until the list and the panel are closed */
    };
    float timeLeft;
    int unused2C;
    int coins;
    unsigned char noCredit;
    unsigned char started;
    int unused38;
    int waiting;
    unsigned char autoQuit;
    OSTime waitStart;
    unsigned char confirmed;
    clCSPartsContPlayerBT *waiter;
    CoinCounter *counter;
    ChoicePanel *detail;
    CoinPromptHolder prompt;
    std::auto_ptr<CourseBanner> panel;
    clRsContinueTaskBT(int id);
    virtual ~clRsContinueTaskBT();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void Select();
    void Confirm();
    void Cancel();
};

/* Deferred generation: definitions in reverse target order. */

clRsContinueTaskBT::clRsContinueTaskBT(int id)
    : clMnCardT0Interface(id), unused2C(0), coins(CreditMgr_GetCoinCount(0, -1)), noCredit(0), started(0),
      unused38(0), waiting(0), autoQuit(0), confirmed(0), waiter(0), counter(0), detail(0),
      prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 3)), panel(new CourseBanner) {
    SetLocalPcbRole(5);
    cursor = 0;
    state = STATE_INIT;
    timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
    autoQuit = 1;
    detail = new ChoicePanel(0, 0, 8);
    detail->SetRect(213.0f, 217.0f, 426.0f, 217.0f);
    fader->Set(0, 0x1E, 0x1E);
    state = STATE_FADE_IN;
    CreditMgr_SetActiveSlot(1);
    waiter = new clCSPartsContPlayerBT;
    counter = new CoinCounter(1);
    prompt.p->SetFrontPos(346.0f, 454.0f);
    prompt.p->SetFrontHandlePos(400.0f, 450.0f);
    prompt.p->SetBackPos(193.0f, 450.0f);
    prompt.p->SetBackHandlePos(244.0f, 450.0f);
    SpritePairOwner_Reset(prompt.p);
}

clRsContinueTaskBT::~clRsContinueTaskBT() {
    SetPcbMode(1);
    CreditMgr_SetActiveSlot(0);
    if (detail) {
        delete detail;
        detail = 0;
    }
    if (waiter) {
        delete waiter;
        waiter = 0;
    }
    if (counter) {
        delete counter;
        counter = 0;
    }
}

extern "C" clRsContinueTaskBT *clRsContinueTaskBT_Create(int id) {
    return new clRsContinueTaskBT(id);
}

void clRsContinueTaskBT::Finish() {
    delete this;
}

void clRsContinueTaskBT::Select() {
    InputState *in;
    bool noCred;
    bool active;
    int mode;
    int c;

    if (confirmed == 1) {
        return;
    }
    in = MenuInput_Get();
    mode = detail->Choice();
    active = mode != 0;
    cursor += in->dir;
    if (cursor < 0) {
        cursor = 0;
    } else if (cursor > 1) {
        cursor = 1;
    }
    if (timeLeft > 0.5f) {
        c = CreditMgr_GetCoinCount(0, -1);
        if (coins != c) {
            if (coins < CreditMgr_GetCoinsPerCredit(-1)) {
                g_pcbCreditChanged = 1;
            }
            if (coins == CreditMgr_GetCoinsPerCredit(-1) - 1) {
                ChoicePanel_Update(detail, 0, 0);
                ChoicePanel_Choose(detail, 0, 0);
                CreditMgr_TryConfirmPlay(1);
                goto confirmed_;
            }
        }
    }
    coins = CreditMgr_GetCoinCount(0, -1);
    noCred = IsNoCredit();
    timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
    UiSE_CountdownTick((int)timeLeft);
    ItemMsg_Get()->SetTime(timeLeft);
    if (timeLeft > 0.5f && noCred && noCredit != noCred && !started && cursor > 0) {
        fader->Set(0, 0xF, 0xF);
        started = 1;
        state = STATE_CANCEL;
    }
    if (in->held == 1) {
        if (cursor == 0) {
            if (noCred) {
                if (timeLeft > 0.5f) {
                    if (CreditMgr_TryConfirmPlay(1)) {
                        goto confirmed_;
                    }
                }
            } else if (!noCred) {
                g_continueChosen = 0;
                CoinCounter_Show(counter);
                state = STATE_COIN_COUNT;
                if (!active) {
                    ChoicePanel_Choose(detail, 0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            SetLocalPcbRole(0);
            SetSyncTarget(0x34);
            state = STATE_CLOSE;
            cursor = 1;
            {
                clRankLog *log = RankLog_Get();
                if (log) {
                    TitleStats_ResetRaceStagingState(log);
                }
            }
        }
    }
    if (autoQuit && timeLeft <= 0.0f) {
        cursor = 1;
        g_continueChosen = 0;
        SetLocalPcbRole(0);
        SetSyncTarget(0x34);
        ChoicePanel_Choose(detail, 1, 0);
        ChoicePanel_Update(detail, 0, 0);
        ChoicePanel_Close(detail);
        state = STATE_CLOSE;
        {
            clRankLog *log = RankLog_Get();
            if (log) {
                TitleStats_ResetRaceStagingState(log);
            }
        }
    }
    noCredit = noCred;
    return;

confirmed_:
    cursor = 0;
    ChoicePanel_Choose(detail, 0, 1);
    DebugPrintf("Continue  - RsContinueTaskBT.cpp\n");
    {
        CourseBanner *p = panel.get();
        if (p->state == CourseBanner::STATE_HIDDEN) {
            p->state = CourseBanner::STATE_FADE_IN;
            p->timer = 0;
        }
    }
    confirmed = 1;
    state = STATE_WAIT_OTHERS;
    SetSyncTarget(0x32);
}

void clRsContinueTaskBT::Cancel() {
    ChoicePanel_Choose(detail, 0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = STATE_SELECT;
    }
}

void clRsContinueTaskBT::Confirm() {
    ChoicePanel_Choose(detail, 1, 0);
    ChoicePanel_Close(detail);
    SetLocalPcbRole(0);
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = STATE_CLOSE;
    }
}

void clRsContinueTaskBT::Update() {
    InputState *in = MenuInput_Get();
    if (in->held == 1) {
        SetPcbMode(4);
    } else {
        SetPcbMode(1);
    }
    switch (state) {
    case STATE_FADE_IN:
        fader->Step();
        if (fader->Done()) {
            coins = CreditMgr_GetCoinCount(0, -1);
            noCredit = IsNoCredit();
            state = STATE_SELECT;
            prompt.p->FadeIn();
        }
        break;
    case STATE_SELECT:
        Select();
        break;
    case STATE_WAIT_OTHERS:
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetPressed(0x2000)) {
            PCBComm_SetEntryPressed();
        }
        timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
        UiSE_CountdownTick((int)timeLeft);
        ItemMsg_Get()->SetTime(timeLeft);
        if (waiter->CountFlagged() == 0 && waiting == 0) {
            waiting = 1;
            unused38 = 0;
            waitStart = OSGetTime();
            waiter->BeginClose();
        }
        if (waiting > 0) {
            if ((float)OSTicksToMilliseconds(OSGetTime() - waitStart) / 1000.0f >= 0.5f) {
                if (PCBComm_ConfirmHostBattle() == 1) {
                    CourseBanner *p = panel.get();
                    if (p->state == CourseBanner::STATE_FADE_IN || p->state == CourseBanner::STATE_SHOWN) {
                        p->state = CourseBanner::STATE_FADE_OUT;
                        p->timer = 0;
                    }
                    g_continueChosen = 1;
                    UiSE_Decide2();
                    g_continueAsBattleGuest = g_localPcbRole != 0;
                    state = STATE_DECIDED;
                    waitStart = OSGetTime();
                    {
                        clRankLog *log = RankLog_Get();
                        if (log) {
                            RankLog_OnRoundComplete(log);
                            TitleStats_ResetRaceStagingState(log);
                        }
                    }
                }
            }
        }
        break;
    case STATE_CANCEL:
        Cancel();
        break;
    case STATE_CONFIRM:
        Confirm();
        break;
    case STATE_COIN_COUNT:
        CoinCounter_Draw(counter);
        if (counter->done == 1) {
            state = STATE_SELECT;
        }
        break;
    case STATE_DECIDED:
        if ((float)OSTicksToMilliseconds(OSGetTime() - waitStart) / 1000.0f >= 0.6f) {
            waiter->BeginClose();
            state = STATE_CLOSE;
        }
        break;
    case STATE_CLOSE:
        ChoicePanel_Close(detail);
        prompt.p->FadeOut();
        ItemMsg_Get()->Reset();
        ItemDisplay_GetOrCreate()->Hide();
        state = STATE_FINISH;
        break;
    case -1:
    case STATE_INIT:
    case STATE_UNUSED7:
        break;
    case STATE_FINISH:
        if (list->Count() <= 0 && detail->Closed() == 1) {
            finishState = 1;
            state = -1;
        }
        break;
    }
    waiter->Update();
    list->Update();
    SpritePairOwner_Tick(prompt.p);
    if (detail) {
        if (state == STATE_COIN_COUNT) {
            ChoicePanel_Update(detail, 0, 0);
        } else {
            ChoicePanel_Update(detail, in->dir, 0);
        }
    }
    CoinCounter_Draw(counter);
    CourseBanner_Update(panel.get());
}

void clRsContinueTaskBT::Draw() {
    waiter->Draw();
    list->Draw();
    prompt.p->Draw();
    if (detail) {
        ChoicePanel_Draw(detail);
    }
    if (counter) {
        CoinCounter_Update(counter);
    }
    {
        CourseBanner *p = panel.get();
        if (p->state != CourseBanner::STATE_HIDDEN) {
            SpriteHandle_DrawOnce(&p->main, 6);
            SpriteHandle_DrawOnce(&p->labels[0], 6);
            SpriteHandle_DrawOnce(&p->labels[1], 6);
        }
    }
}
