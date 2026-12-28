/*
 * Network battle continue scene @ 0x8024E344..0x8024F40C.
 *
 * clRsContinueTaskBT derives from clMnCardT0Interface. The compiler emits
 * its vtable (__vt__18clRsContinueTaskBT) and RTTI. It
 * reuses CoinCounter from RsContinue00.cpp out of line and waits for the
 * host PCB through a clCSPartsContPlayerBT.
 */
#include "game/ItemDisplay.h"
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/ChoicePanelClass.h"
#include "game/ChoicePanel.h"
#include "game/singleton.h"
#include "game/types/clButtonLamp.h"

#include "game/types/clMnCardClasses.h"
#include <dolphin/os.h>
#include "game/types/SpritePairOwner.h"
#include "game/types/CoinCounter.h"
#include "game/types/Sprite.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clTimerDisp.h"
#include "game/types/clCSPartsContPlayerBT.h"
#include "game/types/clInputInterface.h"
#include "game/types/CourseBanner.h"
#include "game/SpritePairOwner.h"
#include "game/RankLog.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/ChoicePanelInline.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
typedef clInputInterface InputPlayer;

/* The countdown length constant (see RsContinue00.cpp, g_continueTimerStart):
 * a dynamic const, so the file ends with its static initializer. Nothing in
 * this file reads its copy and the original kept it all the same (probably a
 * constant of a header both continue screens include). */
extern "C" {
#include "game/clMnSetting.h"
extern const int g_battleContinueCountdownFrames = g_countdownFrames;
}

struct ItemDisplay;
class clRankLog;

extern "C" {
#include "game/clFlowItem.h"
#include "game/clFlow.h"
#include "game/CreditMgr.h"
}
extern "C" {
#include "game/TimerDisp.h"
#include "game/UISeHelpers.h"
#include "game/Debug.h"
#include "game/ContinueScene.h"
#include "game/clFlowCourse.h"
#include "game/PCBCheck.h"
struct InputManager;
#include "game/InputMgr.h"
}
#include "game/singleton/TimerDisp.h"
#include "game/CreditReady.h"

inline CourseBanner::CourseBanner() : state(STATE_HIDDEN), timer(0) {
    main.mode = RESCTRL_TEV_COLOR;
    main.SetSize(640.0f, 480.0f);
    main.Show(320.0f, 240.0f, 1.0f);
    labels[0].resId = RES_VS_WAIT_BAR;
    labels[0].Show(320.0f, 240.0f, 1.0f);
    labels[1].resId = RES_VS_WAIT_TEXT;
    labels[1].Show(320.0f, 232.0f, 1.0f);
    main.SetColor(0);
    labels[0].SetColor(0xFFFFFF00);
    labels[1].SetColor(0xFFFFFF00);
}

class clRankLog;

struct clRsContinueTaskBT : clMnCardT0Interface {
    /* state: Update's steps of the battle continue prompt */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_SELECT = 2,        /* Select: continue or quit */
        STATE_WAIT_OTHERS = 3,   /* continued: until the host confirms the battle */
        STATE_CANCEL = 4,        /* Cancel */
        STATE_CONFIRM = 5,       /* Confirm */
        STATE_COIN_COUNT = 6,    /* Continue without enough credit: the "N more coins" panel */
        STATE_UNUSED7 = 7,
        STATE_DECIDED = 8,
        STATE_CLOSE = 9,
        STATE_FINISH = 10        /* until the list and the panel are closed */
    };
    float timeLeft;
    int unused2C;
    int coins;
    unsigned char creditReady;
    unsigned char started;
    int unused38;
    int waiting;
    unsigned char autoQuit;
    OSTime waitStart;
    unsigned char confirmed;
    clCSPartsContPlayerBT *waiter;
    CoinCounter *counter;
    ChoicePanel *detail;
    std::auto_ptr<SpritePairOwner> prompt;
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
    : clMnCardT0Interface(id), unused2C(0), coins(CreditMgr_GetCoinCount(0, -1)), creditReady(0), started(0), unused38(0),
      waiting(0), autoQuit(0), confirmed(0), waiter(0), counter(0), detail(0),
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
    CreditMgr_SetActiveSlot(CREDIT_SLOT_NEXT_RACE);
    waiter = new clCSPartsContPlayerBT;
    counter = new CoinCounter(CREDIT_SLOT_NEXT_RACE);
    prompt->SetFrontPos(346.0f, 454.0f);
    prompt->SetFrontHandlePos(400.0f, 450.0f);
    prompt->SetBackPos(193.0f, 450.0f);
    prompt->SetBackHandlePos(244.0f, 450.0f);
    prompt->Reset();
}

clRsContinueTaskBT::~clRsContinueTaskBT() {
    ButtonLamp_SetMode(LAMP_ON);
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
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

extern "C" clMnTaskInterface *clRsContinueTaskBT_Create(int id) { return new clRsContinueTaskBT(id); }

void clRsContinueTaskBT::Finish() { delete this; }

/* The linked game's continue choice. The countdown is the one shared by the
 * linked cabinets. A coin that completes a credit continues at once; yes with
 * credit continues and waits for the others (SYNC_NEXT_RACE); no, or the end
 * of the countdown with autoQuit, leaves the link (SYNC_PLAY_END). */
void clRsContinueTaskBT::Select() {
    clMenuInput *in;
    bool ready;
    bool active;
    int mode;
    int c;

    if (confirmed == 1) {
        return;
    }
    in = teSingleton<clMenuInput>::GetInstance();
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
                detail->Update(0, 0);
                detail->Choose(0, 0);
                CreditMgr_TryConfirmPlay(1);
                goto confirmed_;
            }
        }
    }
    coins = CreditMgr_GetCoinCount(0, -1);
    ready = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
    timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
    UiSE_CountdownTick((int)timeLeft);
    TimerDisp_GetOrCreate()->SetTime(timeLeft);
    if (timeLeft > 0.5f && ready && creditReady != ready && !started && cursor > 0) {
        fader->Set(0, 0xF, 0xF);
        started = 1;
        state = STATE_CANCEL;
    }
    if (in->held == 1) {
        if (cursor == 0) {
            if (ready) {
                if (timeLeft > 0.5f) {
                    if (CreditMgr_TryConfirmPlay(1)) {
                        goto confirmed_;
                    }
                }
            } else if (!ready) {
                g_continueChosen = 0;
                counter->Show();
                state = STATE_COIN_COUNT;
                if (!active) {
                    detail->Choose(0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            SetLocalPcbRole(0);
            SetSyncTarget(SYNC_PLAY_END);
            state = STATE_CLOSE;
            cursor = 1;
            {
                clRankLog *log = teSingleton<clRankLog>::GetInstance();
                if (log) {
                    log->ResetRaceStagingState();
                }
            }
        }
    }
    if (autoQuit && timeLeft <= 0.0f) {
        cursor = 1;
        g_continueChosen = 0;
        SetLocalPcbRole(0);
        SetSyncTarget(SYNC_PLAY_END);
        detail->Choose(1, 0);
        detail->Update(0, 0);
        detail->Close();
        state = STATE_CLOSE;
        {
            clRankLog *log = teSingleton<clRankLog>::GetInstance();
            if (log) {
                log->ResetRaceStagingState();
            }
        }
    }
    creditReady = ready;
    return;

/* Paid and confirmed: two places jump here, and the block comes once,
 * after the return, as in RsContinue00 (where writing it in place of the
 * goto was tried and moves the block). */
confirmed_:
    cursor = 0;
    detail->Choose(0, 1);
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
    SetSyncTarget(SYNC_NEXT_RACE);
}

void clRsContinueTaskBT::Cancel() {
    detail->Choose(0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = STATE_SELECT;
    }
}

void clRsContinueTaskBT::Confirm() {
    detail->Choose(1, 0);
    detail->Close();
    SetLocalPcbRole(0);
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = STATE_CLOSE;
    }
}

/* The versus "continue?" step after a race: choose (Select), pay (the coin
 * count window), then wait for the other cabinets; once none is still
 * choosing and the host confirms, the next battle goes ahead (as a guest
 * unless this is the host). Note: counter->Update runs twice a frame, in
 * STATE_COIN_COUNT and again below, so its window animates at double speed. */
void clRsContinueTaskBT::Update() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    if (in->held == 1) {
        ButtonLamp_SetMode(LAMP_FLICKER);
    } else {
        ButtonLamp_SetMode(LAMP_ON);
    }
    switch (state) {
    case STATE_FADE_IN:
        fader->Step();
        if (fader->Done()) {
            coins = CreditMgr_GetCoinCount(0, -1);
            creditReady = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
            state = STATE_SELECT;
            prompt->FadeIn();
        }
        break;
    case STATE_SELECT:
        Select();
        break;
    case STATE_WAIT_OTHERS:
        if (GetInputManager()->GetPlayer(0)->GetPressed(INPUT_ITEM)) {
            PCBComm_SetEntryPressed();
        }
        timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
        UiSE_CountdownTick((int)timeLeft);
        TimerDisp_GetOrCreate()->SetTime(timeLeft);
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
                        clRankLog *log = teSingleton<clRankLog>::GetInstance();
                        if (log) {
                            log->OnRoundComplete();
                            log->ResetRaceStagingState();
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
        counter->Update();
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
        detail->Close();
        prompt->FadeOut();
        TimerDisp_GetOrCreate()->Reset();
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
    prompt->Tick();
    if (detail) {
        if (state == STATE_COIN_COUNT) {
            detail->Update(0, 0);
        } else {
            detail->Update(in->dir, 0);
        }
    }
    counter->Update();
    panel->Update();
}

void clRsContinueTaskBT::Draw() {
    waiter->Draw();
    list->Draw();
    prompt->Draw();
    if (detail) {
        detail->Draw();
    }
    if (counter) {
        counter->Draw();
    }
    {
        CourseBanner *p = panel.get();
        if (p->state != CourseBanner::STATE_HIDDEN) {
            p->main.DrawOnce(6);
            p->labels[0].DrawOnce(6);
            p->labels[1].DrawOnce(6);
        }
    }
}
