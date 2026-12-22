/*
 * The continue screen of the Grand Prix ("GPContinue", imamura/RsContinue00.cpp
 * by its own debug string), 0x8024D36C..0x8024E344.
 *
 * Built with -inline deferred: the functions are generated in the reverse of
 * this order, and the CoinCounter methods defined first are expanded into
 * the task that follows. The static initializer of g_continueTimerStart is
 * the last function of the file.
 *
 * clRsContinueTask::Update and ::Draw (0x8024D36C..0x8024D764) belong here
 * as well and are still ContinueSceneTick.cpp and ContinueSceneDraw.cpp: see
 * docs/thread_tips.md, "RsContinue00.cpp".
 */
#include "game/types/clButtonLamp.h"
#include "game/types/clRsContinueTask.h"

extern "C" {
extern const int lbl_806DA85C;
extern const int g_continueTimerStart = lbl_806DA85C;
}

/* --- owned .rodata 0x803F0860..0x803F08B4 (tools/own_data.py) --- */
extern "C" const char ContinueScene_rodata_803F0860[84] = { 71, 80, 67, 111, 110, 116, 105, 110, 117, 101, 32, 58, 32, 37, 100, 44, 32, 105, 109, 97, 109, 117, 114, 97, 47, 82, 115, 67, 111, 110, 116, 105, 110, 117, 101, 48, 48, 46, 99, 112, 112, 32, 45, 32, 37, 100, 10, 0, 99, 108, 89, 84, 97, 115, 107, 77, 97, 110, 97, 103, 101, 114, 60, 99, 108, 77, 110, 84, 97, 115, 107, 73, 110, 116, 101, 114, 102, 97, 99, 101, 62, 0, 0, 0 };

CoinCounter::CoinCounter(int s) : slot(s), timer(0), done(1), window(0) {
    InputState *in;
    window = new FlowPanel;
    window->showBg = 1;
    in = GetInput();
    in->enabled = 1;
    in->held = 0;
    in->edge = 0;
}

CoinCounter::~CoinCounter() {
    if (window) {
        FlowPanel_Destroy(window, 1);
    }
}

void CoinCounter::Show() {
    MsgParam param;
    timer = 0xB4;
    done = 0;
    param.a = -1;
    param.b = 0x1CFE;
    param.c = lbl_806DC020;
    param.d = ContinueScene_rodata_803F0848;
    param.e = lbl_806DC020;
    param.f = 0;
    param.g = 0;
    FlowPanel_Open(window, &param);
}

void CoinCounter::Draw() {
    const char *base = lbl_803EFEA0;
    char buf[0x80];
    int idx;
    int credits = CreditMgr_GetCreditCount(slot);
    FlowPanel_Update(window, GetInput()->held == 1);
    if (done != 1) {
        idx = g_backupData.coin ? 1 : 0;
        if (isJapanese() == 0) {
            sprintf(buf, g_continueCreditFormats[idx], credits);
            FlowPanel_SetText(window, buf, 1);
            FlowPanel_SetText(window, base + 0x984, 2);
        } else {
            sprintf(buf, base + 0x998, credits);
            FlowPanel_SetText(window, base + 0x768, 1);
            FlowPanel_SetText(window, buf, 2);
        }
        if (credits <= 0 || window->state == 0) {
            FlowPanel_Close(window);
            done = 1;
        }
    }
}

void CoinCounter::Update() {
    FlowPanel_Draw(window);
    if (done == 1) {
        return;
    }
}

/* ASSUMED: the task's own functions are not expanded into each other in the
 * target (Create calls the constructor), the CoinCounter methods above are. */
#pragma auto_inline off
clRsContinueTask::clRsContinueTask(int id)
    : clMnCardT0Interface(id), retries(0), coins(CreditMgr_GetCoinCount(0, -1)), noCredit(0), started(0),
      counter(0), detail(0), prompt(new SpritePairOwner(0x74, 0x4A, 0x1874, 0x1875, 3)) {
    state = 0;
    timer = g_continueTimerStart + 1;
    detail = new ChoicePanel(0, 0, 7);
    TweenI_Set(fader.p, 0, 0x1E, 0x1E);
    state = 1;
    CreditMgr_SetActiveSlot(1);
    counter = new CoinCounter(1);
    clTimerDisp_SetTime(ItemMsg_Get(), (float)timer / lbl_806DC024);
    SpritePairOwner_SetFrontPos(prompt.p, lbl_806DC028, lbl_806DC02C);
    SpritePairOwner_SetFrontHandlePos(prompt.p, lbl_806DC014, lbl_806DC010);
    SpritePairOwner_SetBackPos(prompt.p, lbl_806DC030, lbl_806DC010);
    SpritePairOwner_SetBackHandlePos(prompt.p, lbl_806DC00C, lbl_806DC010);
    SpritePairOwner_Reset(prompt.p);
}

clRsContinueTask::~clRsContinueTask() {
    CreditMgr_SetActiveSlot(0);
    delete counter;
    if (detail) {
        ChoicePanel_dtor(detail, 1);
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
    in = GetInput();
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
    clTimerDisp_SetTime(ItemMsg_Get(), (float)timer / lbl_806DC024);
    UiSE_CountdownTick(timer);
    if (noCred && noCredit != noCred && !started && cursor > 0) {
        TweenI_Set(fader.p, 0, 0xF, 0xF);
        started = 1;
        state = 3;
    }
    if (in->held == 1) {
        if (cursor == 0) {
            if (noCred) {
                if (CreditMgr_TryConfirmPlay(1)) {
                    goto confirmed;
                }
            } else if (!noCred) {
                g_continueChosen = 0;
                state = 5;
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
            state = 7;
            {
                RankLog *log = GetRankLog();
                if (log) {
                    TitleStats_ResetRaceStagingState(log);
                }
            }
        }
    }
    if (timer <= 0) {
        g_continueChosen = 0;
        if (cursor == 0) {
            TweenI_Set(fader.p, 0, 0xF, 0xF);
            state = 4;
        } else {
            state = 7;
            ChoicePanel_Close(detail);
        }
        {
            RankLog *log = GetRankLog();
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
        if (g_gameMode == 0) {
            int cup;
            bool clear;
            cup = g_cupId;
            clear = 0;
            DebugPrintf(ContinueScene_rodata_803F0860, ++g_raceCounter, 0x244);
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
        } else if (g_gameMode == 2) {
            g_continueAsBattleGuest = 1;
        }
    }
    state = 7;
    {
        RankLog *log = GetRankLog();
        if (log) {
            RankLog_OnRoundComplete(log);
            TitleStats_ResetRaceStagingState(log);
        }
    }
    ItemDisplay_Hide(ItemDisplay_GetOrCreate());
}

void clRsContinueTask::Cancel() {
    ChoicePanel_Choose(detail, 0, 0);
    fader.p->Step();
    if (fader.p->Done()) {
        cursor = 0;
        state = 2;
    }
}

void clRsContinueTask::Confirm() {
    ChoicePanel_Choose(detail, 1, 0);
    ChoicePanel_Close(detail);
    fader.p->Step();
    if (fader.p->Done()) {
        cursor = 1;
        state = 7;
    }
    ItemDisplay_Hide(ItemDisplay_GetOrCreate());
}
