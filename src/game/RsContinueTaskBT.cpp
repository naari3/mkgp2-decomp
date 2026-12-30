/*
 * Network battle continue scene.
 *
 * clRsContinueTaskBT derives from clMnCardT0Interface. The compiler emits
 * its vtable (__vt__18clRsContinueTaskBT) and RTTI. It
 * reuses CoinCounter from RsContinue00.cpp out of line and shows the
 * other cabinets' answers in a clCSPartsContPlayerBT.
 */
#include "game/TitleDisplay.h"
#include "game/SpriteAnimIds.h"
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/types/clButtonLamp.h"

#include "game/types/clMnCardClasses.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/CoinCounter.h"
#include "game/sprite/Sprite.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clTimerDisp.h"
#include "game/types/clCSPartsContPlayerBT.h"
#include "game/types/clInputInterface.h"
#include "game/types/CourseBanner.h"
#include "game/SpritePairOwner.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/ChoicePanelInline.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/clMnSetting.h"
#include "game/clFlow.h"
#include "game/CreditMgr.h"
#include "game/UISeHelpers.h"
#include "game/Debug.h"
#include "game/clFlowCourse.h"
#include "game/PCBCheck.h"
#include "game/InputMgr.h"
#include "game/singleton/TimerDisp.h"
#include "game/CreditReady.h"
#include "game/RankLogInline.h"
#include "game/types/clMenuInput.h"
#include "game/SafeDelete.h"
#include <dolphin/os.h>
typedef clInputInterface InputPlayer;

/* The countdown length constant (see RsContinue00.cpp, g_continueTimerStart):
 * a dynamic const, so the file ends with its static initializer. Nothing in
 * this file reads its copy and the original kept it all the same (probably a
 * constant of a header both continue screens include). */
extern "C" {
extern const int g_battleContinueCountdownFrames = g_countdownFrames;
}

struct TitleDisplay;
class clRankLog;

inline CourseBanner::CourseBanner() : state(STATE_HIDDEN), timer(0) {
    main.FillScreen();
    labels[0].resId = RES_VS_WAIT_BAR;
    labels[0].Show(320.0f, 240.0f);
    labels[1].resId = RES_VS_WAIT_TEXT;
    labels[1].Show(320.0f, 232.0f);
    main.SetColor(0);
    labels[0].SetColor(0xFFFFFF00);
    labels[1].SetColor(0xFFFFFF00);
}

struct clRsContinueTaskBT : clMnCardT0Interface {
    /* state: Update's steps of the battle continue prompt */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_SELECT = 2,        /* Select: continue or quit */
        STATE_WAIT_OTHERS = 3,   /* continued: until the host confirms the battle */
        STATE_CHOOSE_YES = 4,    /* ChooseYes: move the choice to yes once the credit is in */
        STATE_CHOOSE_NO = 5,     /* ChooseNo (never entered: the time-out closes at once) */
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
    unsigned char readyShown;
    int unused38;
    int waiting;
    unsigned char autoQuit;
    OSTime waitStart;
    unsigned char confirmed;
    clCSPartsContPlayerBT *waiter;
    CoinCounter *counter;
    ChoicePanel *choice;
    std::auto_ptr<SpritePairOwner> prompt;
    std::auto_ptr<CourseBanner> panel;
    clRsContinueTaskBT(int id);
    virtual ~clRsContinueTaskBT();
    virtual void Finish();
    virtual void run();
    virtual void Draw();
    void Select();
    void ChooseNo();
    void ChooseYes();
};

/* Deferred generation: definitions in reverse target order. */

clRsContinueTaskBT::clRsContinueTaskBT(int id)
    : clMnCardT0Interface(id), unused2C(0), coins(CreditMgr_GetCoinCount(0)), creditReady(0), readyShown(0), unused38(0),
      waiting(0), autoQuit(0), confirmed(0), waiter(0), counter(0), choice(0),
      prompt(new SpritePairOwner(SPR_ANI_PEDAL_A, SPR_ANI_HANDLE_ROT, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 3)), panel(new CourseBanner) {
    SetLocalPcbRole(PCBROLE_ENTRY_BT);
    cursor = 0;
    state = STATE_INIT;
    timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
    autoQuit = 1;
    choice = new ChoicePanel(0, 0, 8);
    choice->SetRect(213.0f, 217.0f, 426.0f, 217.0f);
    fader->Set(0, 0x1E, 0x1E);
    state = STATE_FADE_IN;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_NEXT_RACE);
    waiter = new clCSPartsContPlayerBT;
    counter = new CoinCounter(CREDIT_SLOT_NEXT_RACE);
    Prompt_PlaceAtBottom(prompt);
    prompt->Reset();
}

clRsContinueTaskBT::~clRsContinueTaskBT() {
    ButtonLamp_SetMode(LAMP_ON);
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    SAFE_DELETE(choice);
    SAFE_DELETE(waiter);
    SAFE_DELETE(counter);
}

clMnTaskInterface *clRsContinueTaskBT_Create(int id) { return new clRsContinueTaskBT(id); }

void clRsContinueTaskBT::Finish() { delete this; }

/* The linked game's continue choice. The countdown is the one shared by the
 * linked cabinets. A coin that completes a credit continues at once; yes with
 * credit continues and waits for the others (SYNC_NEXT_RACE); no, or the end
 * of the countdown with autoQuit, leaves the link (SYNC_PLAY_END). */
void clRsContinueTaskBT::Select() {
    bool ready; /* before the gotos that jump past its first value */
    if (confirmed == 1) {
        return;
    }
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    bool active = choice->Choice() != 0;
    Menu_MoveYesNo(cursor, in->dir);
    if (timeLeft > 0.5f) {
        int c = CreditMgr_GetCoinCount(0);
        if (coins != c) {
            if (coins < CreditMgr_GetCoinsPerStart(-1)) {
                g_pcbCreditChanged = 1;
            }
            if (coins == CreditMgr_GetCoinsPerStart(-1) - 1) {
                choice->Update(0, 0);
                choice->Choose(0, 0);
                CreditMgr_TryConfirmPlay(1);
                goto confirmed_;
            }
        }
    }
    coins = CreditMgr_GetCoinCount(0);
    ready = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
    timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
    UiSE_CountdownTick((int)timeLeft);
    TimerDisp_GetOrCreate()->SetTime(timeLeft);
    if (timeLeft > 0.5f && ready && creditReady != ready && !readyShown && cursor > 0) {
        fader->Set(0, 0xF, 0xF);
        readyShown = 1;
        state = STATE_CHOOSE_YES;
    }
    if (in->command == MENUCMD_DECIDE) {
        if (cursor == 0) {
            if (ready) {
                if (timeLeft > 0.5f && CreditMgr_TryConfirmPlay(1)) {
                    goto confirmed_;
                }
            } else if (!ready) {
                g_continueChosen = 0;
                counter->Show();
                state = STATE_COIN_COUNT;
                if (!active) {
                    choice->Choose(0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            SetLocalPcbRole(PCBROLE_NONE);
            SetSyncTarget(SYNC_PLAY_END);
            state = STATE_CLOSE;
            cursor = 1;
            RankLog_DropRace();
        }
    }
    if (autoQuit && timeLeft <= 0.0f) {
        cursor = 1;
        g_continueChosen = 0;
        SetLocalPcbRole(PCBROLE_NONE);
        SetSyncTarget(SYNC_PLAY_END);
        choice->Choose(1, 0);
        choice->Update(0, 0);
        choice->Close();
        state = STATE_CLOSE;
        RankLog_DropRace();
    }
    creditReady = ready;
    return;

/* Paid and confirmed.
 * fakematch (goto): two places jump behind the return, and the block comes
 * once. natural and tried forms: see clRsContinueTask::Select
 * (RsContinue00.cpp); none matches here either (12-29). */
confirmed_:
    cursor = 0;
    choice->Choose(0, 1);
    DebugPrintf("Continue  - RsContinueTaskBT.cpp\n");
    CourseBanner *p = panel.get();
    if (p->state == CourseBanner::STATE_HIDDEN) {
        p->state = CourseBanner::STATE_FADE_IN;
        p->timer = 0;
    }
    confirmed = 1;
    state = STATE_WAIT_OTHERS;
    SetSyncTarget(SYNC_NEXT_RACE);
}

/* As clRsContinueTask::ChooseYes. */
void clRsContinueTaskBT::ChooseYes() {
    choice->Choose(0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = STATE_SELECT;
    }
}

/* As clRsContinueTask::ChooseNo, leaving the versus group as well. */
void clRsContinueTaskBT::ChooseNo() {
    choice->Choose(1, 0);
    choice->Close();
    SetLocalPcbRole(PCBROLE_NONE);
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
void clRsContinueTaskBT::run() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    if (in->command == MENUCMD_DECIDE) {
        ButtonLamp_SetMode(LAMP_FLICKER);
    } else {
        ButtonLamp_SetMode(LAMP_ON);
    }
    switch (state) {
    case STATE_FADE_IN:
        fader->Step();
        if (fader->Done()) {
            coins = CreditMgr_GetCoinCount(0);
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
        if (waiter->CountPreparing() == 0 && waiting == 0) {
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
                    g_continueAsBattleGuest = g_localPcbRole != PCBROLE_NONE;
                    state = STATE_DECIDED;
                    waitStart = OSGetTime();
                    RankLog_FinishRound();
                }
            }
        }
        break;
    case STATE_CHOOSE_YES:
        ChooseYes();
        break;
    case STATE_CHOOSE_NO:
        ChooseNo();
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
        choice->Close();
        prompt->FadeOut();
        TimerDisp_GetOrCreate()->Reset();
        TitleDisplay_GetOrCreate()->Hide();
        state = STATE_FINISH;
        break;
    case -1:
    case STATE_INIT:
    case STATE_UNUSED7:
        break;
    case STATE_FINISH:
        if (list->Count() <= 0 && choice->Closed() == 1) {
            finishState = 1;
            state = -1;
        }
        break;
    }
    waiter->Update();
    list->Update();
    prompt->Tick();
    if (choice) {
        if (state == STATE_COIN_COUNT) {
            choice->Update(0, 0);
        } else {
            choice->Update(in->dir, 0);
        }
    }
    counter->Update();
    panel->Update();
}

/* The row of player icons, the tasks, the prompt, the choice and coin panels,
 * and the "waiting" banner while shown. */
void clRsContinueTaskBT::Draw() {
    waiter->Draw();
    list->Draw();
    prompt->Draw();
    if (choice) {
        choice->Draw();
    }
    if (counter) {
        counter->Draw();
    }
    CourseBanner *p = panel.get();
    if (p->state != CourseBanner::STATE_HIDDEN) {
        p->main.DrawOnce(6);
        p->labels[0].DrawOnce(6);
        p->labels[1].DrawOnce(6);
    }
}
