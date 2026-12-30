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
 * them, which is why the jump table of clRsContinueTask::run lies
 * between the two in .data.
 */
#include "game/ContinueScene.h"
#include "game/SpriteAnimIds.h"
#include "game/TitleDisplay.h"
#include "game/ChoicePanelClass.h"
#include "game/GameIds.h"
#include "game/types/clButtonLamp.h"
#include "game/types/clRsContinueTask.h"
#include "game/SpritePairOwner.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/ChoicePanelInline.h"
/* The tables of the shared headers, in the order MnCardRenew.cpp has them too.
 * Nothing here reads them; they open the file's .rodata, and the short texts
 * of the popup tables open its .sdata2. */
#include "game/speed_curves.h"
#include "game/unused_zero.h"
#include "game/shared_param_table.h"
#include "game/popup_tables.h"

#include "game/clMnSetting.h"
#include "game/RankLogInline.h"
#include "game/CreditMgr.h"
#include "game/BattleContinueScene.h"
#include "game/clFlow.h"
#include "game/CardSession.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/PCBCheck.h"
#include "game/types/clRankLog.h"
extern "C" {
#include "sysdolphin/baselib/state.h"
}
extern "C" {
/* "N more coins" / "N00 yen more", by the coin setting. */
const char *g_continueCreditFormats[2] = { "コインをあと%d枚", "あと%d00円" };

extern const int g_continueTimerStart = g_countdownFrames;
}

CoinCounter::CoinCounter(int slot_) : slot(slot_), timer(0), done(1), window(0) {
    window = new FlowPanel;
    window->showBg = 1;
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
}

CoinCounter::~CoinCounter() {
    if (window) {
        delete window;
    }
}

/* Opens the "insert coins" panel. */
void CoinCounter::Show() {
    FlowPanelEntry param;
    timer = 180;
    done = 0;
    param.resource[0] = -1;
    param.resource[1] = RES_CARD_IMG_INSERT_COIN;
    param.text[0] = "";
    param.text[1] = "コインを入れてください";
    param.text[2] = "";
    param.align = 0;
    param.iconMode = FLOWPANEL_ICON_SIDES;
    window->Open(&param);
}

/* Keeps the panel's text on the coins still needed (in coins or yen by the
 * operator setting); closes when enough are in or the panel closed. */
void CoinCounter::Update() {
    int coinsNeeded = CreditMgr_GetCoinsNeeded(slot);
    window->Update(teSingleton<clMenuInput>::GetInstance()->command == MENUCMD_DECIDE);
    if (done != 1) {
        char buf[0x80];
        int idx = g_backupData.options.coin ? 1 : 0;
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
    : clMnCardT0Interface(id), timerRestarts(0), coins(CreditMgr_GetCoinCount(0)), creditReady(0), readyShown(0), counter(0),
      choice(0), prompt(new SpritePairOwner(SPR_ANI_PEDAL_A, SPR_ANI_HANDLE_ROT, RES_JOU_CAPTION_OK, RES_JOU_CAPTION_SELECT, 3)) {
    state = STATE_INIT;
    timer = g_continueTimerStart + 1;
    choice = new ChoicePanel(0, 0, 7);
    fader->Set(0, 0x1E, 0x1E);
    state = STATE_FADE_IN;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_NEXT_RACE);
    counter = new CoinCounter(CREDIT_SLOT_NEXT_RACE);
    TimerDisp_GetOrCreate()->SetTime((float)timer / 60.0f);
    Prompt_PlaceAtBottom(prompt);
    prompt->Reset();
}

clRsContinueTask::~clRsContinueTask() {
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    delete counter;
    if (choice) {
        delete choice;
    }
}

clRsContinueTask *clRsContinueTask_Create(int id) { return new clRsContinueTask(id); }

void clRsContinueTask::Finish() { delete this; }

/* The continue choice (cursor 0 yes, 1 no) under a countdown that restarts
 * when a coin goes in. Yes with credit plays on; yes without credit shows the
 * coin count (and the first time gives the countdown once more); no closes.
 * When the countdown ends on yes the choice
 * moves to no (ChooseNo) and the screen closes, as it does on no. In GP
 * a continue makes this round the next one (clRsInfomation::SetNext) while the
 * card has not reached the cup's last round (the URA rounds count once
 * unlocked). */
void clRsContinueTask::Select() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    bool active = choice->Choice() != 0;

    Menu_MoveYesNo(cursor, in->dir);
    Menu_RestartTimerOnCoin(coins, timer, g_continueTimerStart + 1);
    bool ready = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
    if (timer > 0) {
        timer--;
    }
    TimerDisp_GetOrCreate()->SetTime((float)timer / 60.0f);
    UiSE_CountdownTick(timer);
    if (ready && creditReady != ready && !readyShown && cursor > 0) {
        fader->Set(0, 0xF, 0xF);
        readyShown = 1;
        state = STATE_CHOOSE_YES;
    }
    if (in->command == MENUCMD_DECIDE) {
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
                    if (timerRestarts < 1) {
                        timerRestarts++;
                        timer = g_continueTimerStart + 1;
                    }
                    choice->Choose(0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            state = STATE_CLOSE;
            RankLog_DropRace();
        }
    }
    if (timer <= 0) {
        g_continueChosen = 0;
        if (cursor == 0) {
            fader->Set(0, 0xF, 0xF);
            state = STATE_CHOOSE_NO;
        } else {
            state = STATE_CLOSE;
            choice->Close();
        }
        RankLog_DropRace();
    }
    creditReady = ready;
    return;

/* Paid and confirmed.
 * fakematch (goto): the choice jumps behind the return.
 * natural: this block in place of the goto. 12-29: that, and the block in an
 * inline member called there, put it in the middle of the function; a done
 * flag, or the choice in an inline bool member with the block behind its
 * call, keeps the flag in a register. `do { ... break; } while (0)` gives the
 * same code as the goto. Lane 1, later 12-29: the block in place with a
 * return gives the same instruction list in which four branches have other
 * targets, and main.dol differs; the decide branch as
 * `cursor != 0 / !ready / TryConfirmPlay` with the block last is 10 off. */
confirmed:
    choice->Close();
    g_continueChosen = 1;
    clRsInfomation *res = RoundResult_GetInstance();
    if (g_gameMode == GAMEMODE_GP) {
        int cup = g_cupId;
        bool clear = 0;
        DebugPrintf("GPContinue : %d, imamura/RsContinue00.cpp - %d\n", ++g_raceCounter, 0x244);
        if (!res->done && cup >= CUP_MR && cup <= CUP_DN) {
            unsigned char all = PlayerData_IsUraUnlocked(&g_playerData, g_ccClass);
            int m = ROUND_INDEX_LAST_NORMAL;
            if (all == 1) {
                m = ROUND_INDEX_LAST;
            }
            if (!g_playerData.HasClearedRound(g_ccClass, g_cupId, m)) {
                clear = 1;
            }
        }
        if (clear == 1 && !g_continueAfterGpClear) {
            res->SetNext(cup, g_roundIndex);
        }
    } else if (g_gameMode == GAMEMODE_VS) {
        g_continueAsBattleGuest = 1;
    }
    state = STATE_CLOSE;
    RankLog_FinishRound();
    TitleDisplay_GetOrCreate()->Hide();
}

/* The credit is complete: the cursor moves to yes while the fader runs, then
 * the choice goes on. */
void clRsContinueTask::ChooseYes() {
    choice->Choose(0, 0);
    fader->Step();
    if (fader->Done()) {
        cursor = 0;
        state = STATE_SELECT;
    }
}

/* The countdown ran out on yes: the cursor moves to no and the screen
 * closes. */
void clRsContinueTask::ChooseNo() {
    choice->Choose(1, 0);
    choice->Close();
    fader->Step();
    if (fader->Done()) {
        cursor = 1;
        state = STATE_CLOSE;
    }
    TitleDisplay_GetOrCreate()->Hide();
}

/* The continue screen's states; the start button lamp flickers while held. */
void clRsContinueTask::run() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    if (in->command == MENUCMD_DECIDE) {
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
            Menu_RestartTimerOnCoin(coins, timer, g_continueTimerStart + 1);
            creditReady = CreditMgr_IsReady(CREDIT_SLOT_NEXT_RACE);
            state = STATE_SELECT;
            prompt->FadeIn();
        }
        break;
    case STATE_SELECT:
        Select();
        break;
    case STATE_CHOOSE_YES:
        ChooseYes();
        break;
    case STATE_CHOOSE_NO:
        ChooseNo();
        break;
    case STATE_COIN_COUNT:
        if (counter->done == 1) {
            state = STATE_SELECT;
        }
        break;
    case STATE_CLOSE:
        TimerDisp_GetOrCreate()->Reset();
        prompt->FadeOut();
        choice->Close();
        state = STATE_FINISH;
        TitleDisplay_GetOrCreate()->Hide();
        break;
    case STATE_FINISH:
        if (list->Count() <= 0 && choice->Closed() == 1) {
            finishState = 1;
            state = -1;
        }
        break;
    }
    list->Update();
    prompt->Tick();
    if (choice) {
        if (state == STATE_COIN_COUNT) {
            choice->Update(0, 0);
        } else {
            choice->Update(teSingleton<clMenuInput>::GetInstance()->dir, 0);
        }
    }
    counter->Update();
}

void clRsContinueTask::Draw() {
    list->Draw();
    prompt->Draw();
    if (choice) {
        choice->Draw();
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
    int result;            /* the task's cursor; never read */
    unsigned char missing; /* the task is gone; never read */
    clRsContinue00();
};

struct TitleDisplay;
class clRankLog;

clRsContinue00::clRsContinue00() : list(new clMnTaskManager), result(0), missing(0) {
    TitleDisplay_GetOrCreate()->Start(RES_TITLE_CONTINUE);
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    CardSession_PrintResults();
    CardSession_Start(0);
    if (g_gameMode == GAMEMODE_VS) {
        SetSyncTarget(FLOW_ENTRY_BT);
        PcbRole_PromoteToClientConfirmed();
        PCBComm_PromoteToClientConfirmed();
        list->Add(clRsContinueTaskBT_Create(0), 0x28);
    } else {
        list->Add(clRsContinueTask_Create(0), 0x28);
    }
}

clRsContinue00::~clRsContinue00() {
    list->KillAll();
    TitleDisplay_GetOrCreate()->Hide();
}

clSceneInterface *clRsContinue00_Create() { return new clRsContinue00; }
void clRsContinue00::Destroy() { delete this; }

/* Follows the continue task's cursor into result until the task is gone, then
 * resets the rank log (keeping the race set-up if the player continued). */
void clRsContinue00::Update() {
    if (!done) {
        clMnTaskInterface *task = list->Find(0);
        if (task) {
            result = dynamic_cast<clMnCardT0Interface *>(task)->cursor;
        } else {
            TitleDisplay_GetOrCreate()->Hide();
            missing = 1;
        }
        if (list->Count() <= 0) {
            done = 1;
            TitleDisplay_GetOrCreate()->Hide();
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
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}
