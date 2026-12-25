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
#include "game/types/reg_args.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/ChoicePanelInline.h"
/* The tables of the shared headers, in the order CardCreditFlow.cpp has
 * them too. Nothing here reads them; they open the file's .rodata
 * (0x803EFEA0), and the short texts of the popup tables open its .sdata2. */
#include "game/speed_curves.h"
static const float sZeroVec[3] = { 0.0f, 0.0f, 0.0f };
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
    InputState *in;
    window = new FlowPanel;
    window->showBg = 1;
    in = MenuInput_Get();
    in->enabled = 1;
    in->held = 0;
    in->edge = 0;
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
    param.mode = 0;
    param.state = 0;
    window->Open(&param);
}

void CoinCounter::Draw() {
    char buf[0x80];
    int idx;
    int credits = CreditMgr_GetCreditCount(slot);
    window->Update(MenuInput_Get()->held == 1);
    if (done != 1) {
        idx = g_backupData.coin ? 1 : 0;
        if (isJapanese() == 0) {
            sprintf(buf, g_continueCreditFormats[idx], credits);
            window->SetText(buf, 1);
            window->SetText("入れてください。", 2);
        } else {
            sprintf(buf, "more %dcoin(s)", credits);
            window->SetText("Please insert", 1);
            window->SetText(buf, 2);
        }
        if (credits <= 0 || window->state == 0) {
            window->Close();
            done = 1;
        }
    }
}

void CoinCounter::Update() {
    window->Draw();
    if (done == 1) {
        return;
    }
}

clRsContinueTask::clRsContinueTask(int id)
    : clMnCardT0Interface(id), retries(0), coins(CreditMgr_GetCoinCount(0, -1)), noCredit(0), started(0),
      counter(0), detail(0), prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 3)) {
    state = STATE_INIT;
    timer = g_continueTimerStart + 1;
    detail = new ChoicePanel(0, 0, 7);
    fader->Set(0, 0x1E, 0x1E);
    state = STATE_FADE_IN;
    CreditMgr_SetActiveSlot(1);
    counter = new CoinCounter(1);
    TimerDisp_GetOrCreate()->SetTime((float)timer / 60.0f);
    prompt.p->SetFrontPos(346.0f, 454.0f);
    prompt.p->SetFrontHandlePos(400.0f, 450.0f);
    prompt.p->SetBackPos(193.0f, 450.0f);
    prompt.p->SetBackHandlePos(244.0f, 450.0f);
    SpritePairOwner_Reset(prompt.p);
}

clRsContinueTask::~clRsContinueTask() {
    CreditMgr_SetActiveSlot(0);
    delete counter;
    if (detail) {
        delete detail;
    }
}

extern "C" clRsContinueTask *clRsContinueTask_Create(int id) {
    return new clRsContinueTask(id);
}

void clRsContinueTask::Finish() {
    delete this;
}

void clRsContinueTask::Select() {
    bool noCred;
    InputState *in;
    bool active;
    int mode;
    int c;
    in = MenuInput_Get();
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
    noCred = IsNoCredit();
    if (timer > 0) {
        timer--;
    }
    TimerDisp_GetOrCreate()->SetTime((float)timer / 60.0f);
    UiSE_CountdownTick(timer);
    if (noCred && noCredit != noCred && !started && cursor > 0) {
        fader->Set(0, 0xF, 0xF);
        started = 1;
        state = STATE_CANCEL;
    }
    if (in->held == 1) {
        if (cursor == 0) {
            if (noCred) {
                if (CreditMgr_TryConfirmPlay(1)) {
                    goto confirmed;
                }
            } else if (!noCred) {
                g_continueChosen = 0;
                state = STATE_COIN_COUNT;
                counter->Show();
                if (!active) {
                    if (retries < 1) {
                        retries++;
                        timer = g_continueTimerStart + 1;
                    }
                    ChoicePanel_Choose(detail, 0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            state = STATE_CLOSE;
            {
                clRankLog *log = RankLog_Get();
                if (log) {
                    TitleStats_ResetRaceStagingState(log);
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
            ChoicePanel_Close(detail);
        }
        {
            clRankLog *log = RankLog_Get();
            if (log) {
                TitleStats_ResetRaceStagingState(log);
            }
        }
    }
    noCredit = noCred;
    return;

confirmed:
    ChoicePanel_Close(detail);
    g_continueChosen = 1;
    {
        RoundResult *res = RoundResult_GetInstance();
        if (g_gameMode == GAMEMODE_GP) {
            int cup;
            bool clear;
            cup = g_cupId;
            clear = 0;
            DebugPrintf("GPContinue : %d, imamura/RsContinue00.cpp - %d\n", ++g_raceCounter, 0x244);
            if (!res->done && cup >= 1 && cup <= 8) {
                unsigned char all = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass);
                int m = 3;
                if (all == 1) {
                    m = 7;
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
        clRankLog *log = RankLog_Get();
        if (log) {
            RankLog_OnRoundComplete(log);
            TitleStats_ResetRaceStagingState(log);
        }
    }
    ItemDisplay_GetOrCreate()->Hide();
}

void clRsContinueTask::Cancel() {
    ChoicePanel_Choose(detail, 0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = STATE_SELECT;
    }
}

void clRsContinueTask::Confirm() {
    ChoicePanel_Choose(detail, 1, 0);
    ChoicePanel_Close(detail);
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = STATE_CLOSE;
    }
    ItemDisplay_GetOrCreate()->Hide();
}

void clRsContinueTask::Update() {
    InputState *in = MenuInput_Get();
    if (in->held == 1) {
        clButtonLamp *mode = clButtonLamp_GetInstance();
        mode->mode[0] = 4;
    } else {
        clButtonLamp *mode = clButtonLamp_GetInstance();
        mode->mode[0] = 1;
    }
    switch (this->state) {
    case -1: break;
    case STATE_INIT: break;
    case STATE_FADE_IN:
        this->fader->Step();
        if (this->fader->Done()) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) this->timer = g_continueTimerStart + 1;
            this->coins = coins;
            this->noCredit = IsNoCredit();
            this->state = STATE_SELECT;
            this->prompt.p->FadeIn();
        }
        break;
    case STATE_SELECT: Select(); break;
    case STATE_CANCEL: Cancel(); break;
    case STATE_CONFIRM: Confirm(); break;
    case STATE_COIN_COUNT:
        if (this->counter->done == 1) this->state = STATE_SELECT;
        break;
    case STATE_CLOSE:
        TimerDisp_GetOrCreate()->Reset();
        this->prompt.p->FadeOut();
        ChoicePanel_Close(this->detail);
        this->state = STATE_FINISH;
        ItemDisplay_GetOrCreate()->Hide();
        break;
    case STATE_FINISH:
        if (this->list->Count() <= 0) {
            if (detail->Closed() == 1) {
                this->finishState = 1;
                this->state = -1;
            }
        }
        break;
    }
    this->list->Update();
    SpritePairOwner_Tick(this->prompt.p);
    if (this->detail) {
        if (this->state == STATE_COIN_COUNT) ChoicePanel_Update(this->detail, 0, 0);
        else {
            InputState *in = MenuInput_Get();
            ChoicePanel_Update(this->detail, in->dir, 0);
        }
    }
    this->counter->Draw();
}

void clRsContinueTask::Draw() {
    list->Draw();
    prompt.p->Draw();
    if (detail) ChoicePanel_Draw(detail);
    if (counter) counter->window->Draw();
}


struct clRsContinue00 : clSceneInterface {
    virtual ~clRsContinue00();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<FlowSceneList> list;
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


/* SDK, C library and sysdolphin functions as this unit calls them: the SDK headers need MSL's <stdarg.h>, which game units do not see, and the sysdolphin ones are declared with other types (docs/open_work.md). */
void HSD_StateInvalidate(unsigned int);

#include "game/CardSession.h"
#include "game/singleton/RankLog.h"
#include "game/MenuInputEnable.h"
/* clGame.c defines it with an int argument, which the call below leaves in r3 (reg_args.h); clGame.h does not declare it */
void PcbRole_PromoteToClientConfirmed(REG_ARGS1(int arg));
#include "game/PCBCheck.h"
}

clRsContinue00::clRsContinue00() : list(new clMnTaskManager), result(0), missing(0)
{
    ItemDisplay_GetOrCreate()->Start(0x1ADC);
    MenuInput_SetEnabled(1);
    CardSession_AbortForService();
    CardSession_Start(0);
    if (g_gameMode == GAMEMODE_VS) {
        SetSyncTarget(0x31);
        PcbRole_PromoteToClientConfirmed(REG_ARGS1(0)); /* the callee only returns its argument, and the result is dropped */
        PCBComm_PromoteToClientConfirmed();
        FlowSceneList *target = list.get();
        target->Add(clRsContinueTaskBT_Create(0), 0x28);
    } else {
        FlowSceneList *target = list.get();
        target->Add(clRsContinueTask_Create(0), 0x28);
    }
}

clRsContinue00::~clRsContinue00() {
    list->KillAll();
    ItemDisplay_GetOrCreate()->Hide();
}

extern "C" clSceneInterface *clRsContinue00_Create() { return new clRsContinue00; }
void clRsContinue00::Destroy() { delete this; }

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
            clRankLog *log = RankLog_Get();
            if (log) {
                if (g_continueChosen == 1) {
                    TitleStats_ResetRaceStagingState(log);
                } else {
                    RankLog_Reset(log);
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
