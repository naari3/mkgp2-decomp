/*
 * The continue screen of the Grand Prix ("GPContinue", imamura/RsContinue00.cpp
 * by its own debug string), 0x8024CFE8..0x8024E344: the coin counter, the
 * task (clRsContinueTask) and the scene (clRsContinue00).
 *
 * Built with -inline deferred: the functions are generated in the reverse of
 * this order, and the CoinCounter methods defined first are expanded into
 * the task that follows. The static initializer of g_continueTimerStart is
 * the last function of the file. The scene's table is written ahead of the
 * functions (its key function is the last one read) and the task's behind
 * them, which is why the jump table of clRsContinueTask::Update lies
 * between the two in .data.
 */
#include "game/ContinueScene.h"
#include "game/ItemDisplay.h"
#include "game/ChoicePanelClass.h"
#include "game/GameIds.h"
#include "game/types/clButtonLamp.h"
#include "game/types/clRsContinueTask.h"
extern "C" {
#include "game/SpritePairOwner.h"
}
#include "game/FlowScene.h"
#include "game/singleton.h"
#include "game/types/clSceneInterface.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/ChoicePanelInline.h"
/* The tables of the shared headers, in the order MnCardRenew.cpp has
 * them too. Nothing here reads them; they open the file's .rodata
 * (0x803EFEA0), and the short texts of the popup tables open its .sdata2. */
#include "game/speed_curves.h"
#include "game/unused_zero.h"
#include "game/shared_param_table.h"
#include "game/popup_tables.h"

extern "C" {
/* "N more coins" / "N00 yen more", by the coin setting. */
const char *g_continueCreditFormats[2] = { "コインをあと%d枚", "あと%d00円" };
}

extern "C" {
#include "game/clMnSetting.h"
extern const int g_continueTimerStart = g_countdownFrames;
}

CoinCounter::CoinCounter(int s) : slot(s), timer(0), done(1), window(0) {
    clMenuInput *in;
    window = new FlowPanel;
    window->showBg = 1;
    in = teSingleton<clMenuInput>::GetInstance();
    in->SetEnabled(1);
}

CoinCounter::~CoinCounter() {
    if (window) {
        delete window;
    }
}

void CoinCounter::Show() {
    FlowPanelEntry param;
    timer = 0xB4;
    done = 0;
    param.resource[0] = -1;
    param.resource[1] = 0x1CFE;
    param.text[0] = "";
    param.text[1] = "コインを入れてください";
    param.text[2] = "";
    param.align = 0;
    param.iconMode = 0;
    window->Open(&param);
}

void CoinCounter::Update() {
    char buf[0x80];
    int idx;
    int coinsNeeded = CreditMgr_GetCoinsNeeded(slot);
    window->Update(teSingleton<clMenuInput>::GetInstance()->held == 1);
    if (done != 1) {
        idx = g_backupData.options.coin ? 1 : 0;
        if (isEnglishVersion() == 0) {
            sprintf(buf, g_continueCreditFormats[idx], coinsNeeded);
            window->SetText(buf, 1);
            window->SetText("入れてください。", 2);
        } else {
            sprintf(buf, "more %dcoin(s)", coinsNeeded);
            window->SetText("Please insert", 1);
            window->SetText(buf, 2);
        }
        if (coinsNeeded <= 0 || window->state == FlowPanel::STATE_CLOSED) {
            window->Close();
            done = 1;
        }
    }
}

void CoinCounter::Draw() {
    window->Draw();
    if (done == 1) {
        return;
    }
}

clRsContinueTask::clRsContinueTask(int id)
    : clMnCardT0Interface(id), retries(0), coins(CreditMgr_GetCoinCount(0, -1)), creditReady(0), started(0), counter(0),
      detail(0), prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 3)) {
    state = STATE_INIT;
    timer = g_continueTimerStart + 1;
    detail = new ChoicePanel(0, 0, 7);
    fader->Set(0, 0x1E, 0x1E);
    state = STATE_FADE_IN;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_NEXT_RACE);
    counter = new CoinCounter(CREDIT_SLOT_NEXT_RACE);
    TimerDisp_GetOrCreate()->SetTime((float)timer / 60.0f);
    prompt->SetFrontPos(346.0f, 454.0f);
    prompt->SetFrontHandlePos(400.0f, 450.0f);
    prompt->SetBackPos(193.0f, 450.0f);
    prompt->SetBackHandlePos(244.0f, 450.0f);
    prompt->Reset();
}

clRsContinueTask::~clRsContinueTask() {
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    delete counter;
    if (detail) {
        delete detail;
    }
}

extern "C" clRsContinueTask *clRsContinueTask_Create(int id) { return new clRsContinueTask(id); }

void clRsContinueTask::Finish() { delete this; }

/* The continue choice (cursor 0 yes, 1 no) under a countdown that restarts
 * when a coin goes in. Yes with credit plays on; yes without credit shows the
 * coin count (and the first time gives the countdown once more); no closes.
 * When the countdown ends on yes the play is confirmed, on no it closes. In GP
 * a continue makes this round the next one (RoundResult::SetNext) while the
 * card has not reached the cup's last round (the URA rounds count once
 * unlocked). */
void clRsContinueTask::Select() {
    bool ready;
    clMenuInput *in;
    bool active;
    int mode;
    int c;
    in = teSingleton<clMenuInput>::GetInstance();
    mode = detail->Choice();
    active = mode != 0;

    cursor += in->dir;
    if (cursor < 0) {
        cursor = 0;
    } else if (cursor > 1) {
        cursor = 1;
    }
    c = CreditMgr_GetCoinCount(0, -1);
    if (coins != c) {
        timer = g_continueTimerStart + 1;
    }
    coins = c;
    ready = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
    if (timer > 0) {
        timer--;
    }
    TimerDisp_GetOrCreate()->SetTime((float)timer / 60.0f);
    UiSE_CountdownTick(timer);
    if (ready && creditReady != ready && !started && cursor > 0) {
        fader->Set(0, 0xF, 0xF);
        started = 1;
        state = STATE_CANCEL;
    }
    if (in->held == 1) {
        if (cursor == 0) {
            if (ready) {
                if (CreditMgr_TryConfirmPlay(1)) {
                    goto confirmed;
                }
            } else if (!ready) {
                g_continueChosen = 0;
                state = STATE_COIN_COUNT;
                counter->Show();
                if (!active) {
                    if (retries < 1) {
                        retries++;
                        timer = g_continueTimerStart + 1;
                    }
                    detail->Choose(0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            state = STATE_CLOSE;
            {
                clRankLog *log = teSingleton<clRankLog>::GetInstance();
                if (log) {
                    log->ResetRaceStagingState();
                }
            }
        }
    }
    if (timer <= 0) {
        g_continueChosen = 0;
        if (cursor == 0) {
            fader->Set(0, 0xF, 0xF);
            state = STATE_CONFIRM;
        } else {
            state = STATE_CLOSE;
            detail->Close();
        }
        {
            clRankLog *log = teSingleton<clRankLog>::GetInstance();
            if (log) {
                log->ResetRaceStagingState();
            }
        }
    }
    creditReady = ready;
    return;

/* Paid and confirmed. Kept after the return with a goto: written in place
 * of the goto, the block moves and main.dol no longer matches (tried 12-28). */
confirmed:
    detail->Close();
    g_continueChosen = 1;
    {
        RoundResult *res = RoundResult_GetInstance();
        if (g_gameMode == GAMEMODE_GP) {
            int cup;
            bool clear;
            cup = g_cupId;
            clear = 0;
            DebugPrintf("GPContinue : %d, imamura/RsContinue00.cpp - %d\n", ++g_raceCounter, 0x244);
            if (!res->done && cup >= CUP_MR && cup <= CUP_DN) {
                unsigned char all = PlayerData_IsUraUnlocked(&g_playerData, g_ccClass);
                int m = ROUND_INDEX_LAST_NORMAL;
                if (all == 1) {
                    m = ROUND_INDEX_LAST;
                }
                if (!PlayerData_HasReachedRound(&g_playerData, g_ccClass, g_cupId, m)) {
                    clear = 1;
                }
            }
            if (clear == 1 && !g_continueAfterGpClear) {
                int round = g_roundIndex;
                res->SetNext(cup, round);
            }
        } else if (g_gameMode == GAMEMODE_VS) {
            g_continueAsBattleGuest = 1;
        }
    }
    state = STATE_CLOSE;
    {
        clRankLog *log = teSingleton<clRankLog>::GetInstance();
        if (log) {
            log->OnRoundComplete();
            log->ResetRaceStagingState();
        }
    }
    ItemDisplay_GetOrCreate()->Hide();
}

void clRsContinueTask::Cancel() {
    detail->Choose(0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = STATE_SELECT;
    }
}

void clRsContinueTask::Confirm() {
    detail->Choose(1, 0);
    detail->Close();
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = STATE_CLOSE;
    }
    ItemDisplay_GetOrCreate()->Hide();
}

/* The continue screen's states; the start button lamp flickers while held. */
void clRsContinueTask::Update() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    if (in->held == 1) {
        ButtonLamp_SetMode(LAMP_FLICKER);
    } else {
        ButtonLamp_SetMode(LAMP_ON);
    }
    switch (state) {
    case -1:
        break;
    case STATE_INIT:
        break;
    case STATE_FADE_IN:
        fader->Step();
        if (fader->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) {
                timer = g_continueTimerStart + 1;
            }
            this->coins = coins;
            creditReady = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
            state = STATE_SELECT;
            prompt->FadeIn();
        }
        break;
    case STATE_SELECT:
        Select();
        break;
    case STATE_CANCEL:
        Cancel();
        break;
    case STATE_CONFIRM:
        Confirm();
        break;
    case STATE_COIN_COUNT:
        if (counter->done == 1) {
            state = STATE_SELECT;
        }
        break;
    case STATE_CLOSE:
        TimerDisp_GetOrCreate()->Reset();
        prompt->FadeOut();
        this->detail->Close();
        state = STATE_FINISH;
        ItemDisplay_GetOrCreate()->Hide();
        break;
    case STATE_FINISH:
        if (list->Count() <= 0) {
            if (detail->Closed() == 1) {
                finishState = 1;
                state = -1;
            }
        }
        break;
    }
    list->Update();
    prompt->Tick();
    if (this->detail) {
        if (state == STATE_COIN_COUNT) {
            this->detail->Update(0, 0);
        } else {
            clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
            this->detail->Update(in->dir, 0);
        }
    }
    counter->Update();
}

void clRsContinueTask::Draw() {
    list->Draw();
    prompt->Draw();
    if (detail) {
        detail->Draw();
    }
    if (counter) {
        counter->Draw();
    }
}

struct clRsContinue00 : clSceneInterface {
    virtual ~clRsContinue00();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<clMnTaskManager> list;
    int result;
    unsigned char missing;
    unsigned char align11[3];
    clRsContinue00();
};

struct ItemDisplay;
class clRankLog;
#include "game/BattleContinueScene.h"
extern "C" {
#include "game/clFlow.h"
#include "sysdolphin/baselib/state.h"
#include "game/CardSession.h"
#include "game/types/teSingleton.h"
class clRankLog;
#include "game/types/clMenuInput.h"
#include "game/clGame.h"
#include "game/PCBCheck.h"
#include "game/types/clRankLog.h"
}

clRsContinue00::clRsContinue00() : list(new clMnTaskManager), result(0), missing(0) {
    ItemDisplay_GetOrCreate()->Start(0x1ADC);
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    CardSession_PrintResults();
    CardSession_Start(0);
    if (g_gameMode == GAMEMODE_VS) {
        SetSyncTarget(FLOW_ENTRY_BT);
        PcbRole_PromoteToClientConfirmed();
        PCBComm_PromoteToClientConfirmed();
        clMnTaskManager *target = list.get();
        target->Add(clRsContinueTaskBT_Create(0), 0x28);
    } else {
        clMnTaskManager *target = list.get();
        target->Add(clRsContinueTask_Create(0), 0x28);
    }
}

clRsContinue00::~clRsContinue00() {
    list->KillAll();
    ItemDisplay_GetOrCreate()->Hide();
}

extern "C" clSceneInterface *clRsContinue00_Create() { return new clRsContinue00; }
void clRsContinue00::Destroy() { delete this; }

/* Follows the continue task's cursor into result until the task is gone, then
 * resets the rank log (keeping the race set-up if the player continued). */
void clRsContinue00::Update() {
    if (!done) {
        clMnTaskInterface *task = list->Find(0);
        if (task) {
            result = dynamic_cast<clMnCardT0Interface *>(task)->cursor;
        } else {
            ItemDisplay_GetOrCreate()->Hide();
            missing = 1;
        }
        if (list->Count() <= 0) {
            done = 1;
            ItemDisplay_GetOrCreate()->Hide();
            clRankLog *log = teSingleton<clRankLog>::GetInstance();
            if (log) {
                if (g_continueChosen == 1) {
                    log->ResetRaceStagingState();
                } else {
                    log->Reset();
                }
            }
        }
        list->Update();
    }
}

void clRsContinue00::Draw() {
    if (!done) {
        list->Draw();
        HSD_StateInvalidate(~0U);
    }
}
