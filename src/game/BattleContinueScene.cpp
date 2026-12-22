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
extern const int lbl_806DA85C;
#pragma force_active on
extern const int g_battleContinueCountdownFrames = lbl_806DA85C;
#pragma force_active reset
}

struct ItemDisplay;
struct RankLog;

extern "C" {
extern clTimerDisp *g_flowCardFader;
extern unsigned char g_continueChosen;
extern unsigned char g_continueAsBattleGuest;
extern int g_pcbCreditChanged;
extern RankLog *g_rankLog;
extern int g_localPcbRole;
extern const float lbl_806DC038;
extern const float lbl_806DC03C;
extern const float lbl_806DC040;
extern const float lbl_806DC044;
extern const float lbl_806DC048;
extern const float lbl_806DC04C;
extern const float lbl_806DC050;
extern const float lbl_806DC054;
extern const float lbl_806DC058;
extern const float lbl_806DC05C;
extern const float lbl_806DC060;
extern const float lbl_806DC064;
extern const float lbl_806DC068;
extern const float lbl_806DC06C;
extern const float lbl_806DC070;
extern const float lbl_806DC074;
extern const float lbl_806DC078;
extern const float lbl_806DC07C;
extern const float lbl_806DC080;
int CreditMgr_GetPlayState(int slot);
int CreditMgr_GetCreditCount(int slot);
int CreditMgr_GetCoinsPerCredit(int slot);
bool CreditMgr_TryConfirmPlay(int slot);
void SpritePairOwner_dtor(SpritePairOwner *p, int flag);
void SpritePairOwner_Reset(SpritePairOwner *p);
void SpritePairOwner_SetFrontPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_Draw(SpritePairOwner *p);
void SpritePairOwner_Tick(SpritePairOwner *p);
void SpritePairOwner_FadeIn(SpritePairOwner *p);
void SpritePairOwner_FadeOut(SpritePairOwner *p);
void clTimerDisp_SetTime(clTimerDisp *wnd, float t);
void ChoicePanel_Choose(ChoicePanel *p, int a, int b);
void ChoicePanel_Close(ChoicePanel *p);
void ChoicePanel_dtor(ChoicePanel *p, int flag);
void ChoicePanel_Draw(ChoicePanel *p);
void ChoicePanel_Update(ChoicePanel *p, int dir, int b);
void **PtrVec_At(void *list, int index);
void TweenI_Set(clIntCounter *f, int a, int b, int c);
ItemDisplay *ItemDisplay_GetOrCreate(void);
void ItemDisplay_Hide(ItemDisplay *d);
void UiSE_CountdownTick(int t);
void UiSE_Decide2(void);
void TitleStats_ResetRaceStagingState(RankLog *log);
void RankLog_OnRoundComplete(RankLog *log);
void DebugPrintf(const char *fmt, ...);
void CoinCounter_dtor(CoinCounter *p, int flag);
void CoinCounter_Draw(CoinCounter *p);
void CoinCounter_Update(CoinCounter *p);
void CoinCounter_Show(CoinCounter *p);
void CourseBanner_Update(CourseBanner *b);
void SpriteHandle_DrawOnce(ResCtrl *r, int mode);
void SetLocalPcbRole(int role);
void SetSyncTarget(int target);
float PcbSyncTable_LookupValueByState(int state);
void PCBComm_SetEntryPressed(void);
unsigned char PCBComm_ConfirmHostBattle(void);
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int index);
}

static inline clTimerDisp *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

static inline RankLog *GetRankLog() {
    return SINGLETON_INSTANCE(g_rankLog);
}

static inline void SetPcbMode(int mode) {
    clButtonLamp *m = PcbLink_GetInstance();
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

inline CourseBanner::CourseBanner() : state(3), timer(0) {
    main.mode = 2;
    main.SetSize(lbl_806DC038, lbl_806DC03C);
    main.Show(lbl_806DC040, lbl_806DC044, lbl_806DC048);
    labels[0].resId = 0x1B12;
    labels[0].Show(lbl_806DC040, lbl_806DC044, lbl_806DC048);
    labels[1].resId = 0x1B13;
    labels[1].Show(lbl_806DC040, lbl_806DC068, lbl_806DC048);
    main.SetColor(0);
    labels[0].SetColor(0xFFFFFF00);
    labels[1].SetColor(0xFFFFFF00);
}

static inline void SetXY(Sprite *s, float x, float y) {
    s->x = x;
    s->y = y;
}

inline void ChoicePanel::SetRect(float x0, float y0, float x1, float y1) {
    ax = x0;
    ay = y0;
    bx = x1;
    by = y1;
    SetXY((Sprite *)*PtrVec_At(&sprites, 0), ax, ay);
    SetXY((Sprite *)*PtrVec_At(&sprites, 1), bx, by);
    TexMgr_SetPos((TextManager *)*PtrVec_At(&labels, 0), ax + offs[0][0], ay + offs[0][1]);
    TexMgr_SetPos((TextManager *)*PtrVec_At(&labels, 1), ax + offs[1][0], ay + offs[1][1]);
    TexMgr_SetPos((TextManager *)*PtrVec_At(&labels, 2), bx + offs[2][0], by + offs[2][1]);
    TexMgr_SetPos((TextManager *)*PtrVec_At(&labels, 3), bx + offs[3][0], by + offs[3][1]);
    SetXY(cursor, 0.5f * (bx - ax) + ax, 0.5f * (by - ay) + ay);
}



struct clRsContinueTaskBT : clMnCardT0Interface {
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
    VHolder<CourseBanner> panel;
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
    state = 0;
    timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
    autoQuit = 1;
    detail = new ChoicePanel(0, 0, 8);
    detail->SetRect(lbl_806DC06C, lbl_806DC070, lbl_806DC074, lbl_806DC070);
    TweenI_Set(fader.p, 0, 0x1E, 0x1E);
    state = 1;
    CreditMgr_SetActiveSlot(1);
    waiter = new clCSPartsContPlayerBT;
    counter = new CoinCounter(1);
    SpritePairOwner_SetFrontPos(prompt.p, lbl_806DC078, lbl_806DC07C);
    SpritePairOwner_SetFrontHandlePos(prompt.p, lbl_806DC054, lbl_806DC050);
    SpritePairOwner_SetBackPos(prompt.p, lbl_806DC080, lbl_806DC050);
    SpritePairOwner_SetBackHandlePos(prompt.p, lbl_806DC04C, lbl_806DC050);
    SpritePairOwner_Reset(prompt.p);
}

clRsContinueTaskBT::~clRsContinueTaskBT() {
    SetPcbMode(1);
    CreditMgr_SetActiveSlot(0);
    if (detail) {
        ChoicePanel_dtor(detail, 1);
        detail = 0;
    }
    if (waiter) {
        delete waiter;
        waiter = 0;
    }
    if (counter) {
        CoinCounter_dtor(counter, 1);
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
    in = GetInput();
    mode = detail->Choice();
    active = mode != 0;
    cursor += in->dir;
    if (cursor < 0) {
        cursor = 0;
    } else if (cursor > 1) {
        cursor = 1;
    }
    if (timeLeft > lbl_806DC05C) {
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
    clTimerDisp_SetTime(ItemMsg_Get(), timeLeft);
    if (timeLeft > lbl_806DC05C && noCred && noCredit != noCred && !started && cursor > 0) {
        TweenI_Set(fader.p, 0, 0xF, 0xF);
        started = 1;
        state = 4;
    }
    if (in->held == 1) {
        if (cursor == 0) {
            if (noCred) {
                if (timeLeft > lbl_806DC05C) {
                    if (CreditMgr_TryConfirmPlay(1)) {
                        goto confirmed_;
                    }
                }
            } else if (!noCred) {
                g_continueChosen = 0;
                CoinCounter_Show(counter);
                state = 6;
                if (!active) {
                    ChoicePanel_Choose(detail, 0, 0);
                }
            }
        } else {
            g_continueChosen = 0;
            SetLocalPcbRole(0);
            SetSyncTarget(0x34);
            state = 9;
            cursor = 1;
            {
                RankLog *log = GetRankLog();
                if (log) {
                    TitleStats_ResetRaceStagingState(log);
                }
            }
        }
    }
    if (autoQuit && timeLeft <= lbl_806DC064) {
        cursor = 1;
        g_continueChosen = 0;
        SetLocalPcbRole(0);
        SetSyncTarget(0x34);
        ChoicePanel_Choose(detail, 1, 0);
        ChoicePanel_Update(detail, 0, 0);
        ChoicePanel_Close(detail);
        state = 9;
        {
            RankLog *log = GetRankLog();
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
        CourseBanner *p = panel.p;
        if (p->state == 3) {
            p->state = 0;
            p->timer = 0;
        }
    }
    confirmed = 1;
    state = 3;
    SetSyncTarget(0x32);
}


#pragma auto_inline off
void clRsContinueTaskBT::Cancel() {
    ChoicePanel_Choose(detail, 0, 0);
    fader.p->Step();
    if (fader.p->Done()) {
        cursor = 0;
        state = 2;
    }
}


void clRsContinueTaskBT::Confirm() {
    ChoicePanel_Choose(detail, 1, 0);
    ChoicePanel_Close(detail);
    SetLocalPcbRole(0);
    fader.p->Step();
    if (fader.p->Done()) {
        cursor = 1;
        state = 9;
    }
}


void clRsContinueTaskBT::Update() {
    InputState *in = GetInput();
    if (in->held == 1) {
        SetPcbMode(4);
    } else {
        SetPcbMode(1);
    }
    switch (state) {
    case 1:
        fader.p->Step();
        if (fader.p->Done()) {
            coins = CreditMgr_GetCoinCount(0, -1);
            noCredit = IsNoCredit();
            state = 2;
            SpritePairOwner_FadeIn(prompt.p);
        }
        break;
    case 2:
        Select();
        break;
    case 3:
        if (InputMgr_GetPlayer(GetInputManager(), 0)->GetPressed(0x2000)) {
            PCBComm_SetEntryPressed();
        }
        timeLeft = PcbSyncTable_LookupValueByState(g_localPcbRole);
        UiSE_CountdownTick((int)timeLeft);
        clTimerDisp_SetTime(ItemMsg_Get(), timeLeft);
        if (waiter->CountFlagged() == 0 && waiting == 0) {
            waiting = 1;
            unused38 = 0;
            waitStart = OSGetTime();
            waiter->BeginClose();
        }
        if (waiting > 0) {
            if ((float)OSTicksToMilliseconds(OSGetTime() - waitStart) / lbl_806DC058 >= lbl_806DC05C) {
                if (PCBComm_ConfirmHostBattle() == 1) {
                    CourseBanner *p = panel.p;
                    if (p->state == 0 || p->state == 1) {
                        p->state = 2;
                        p->timer = 0;
                    }
                    g_continueChosen = 1;
                    UiSE_Decide2();
                    g_continueAsBattleGuest = g_localPcbRole != 0;
                    state = 8;
                    waitStart = OSGetTime();
                    {
                        RankLog *log = GetRankLog();
                        if (log) {
                            RankLog_OnRoundComplete(log);
                            TitleStats_ResetRaceStagingState(log);
                        }
                    }
                }
            }
        }
        break;
    case 4:
        Cancel();
        break;
    case 5:
        Confirm();
        break;
    case 6:
        CoinCounter_Draw(counter);
        if (counter->done == 1) {
            state = 2;
        }
        break;
    case 8:
        if ((float)OSTicksToMilliseconds(OSGetTime() - waitStart) / lbl_806DC058 >= lbl_806DC060) {
            waiter->BeginClose();
            state = 9;
        }
        break;
    case 9:
        ChoicePanel_Close(detail);
        SpritePairOwner_FadeOut(prompt.p);
        ItemMsg_Get()->Reset();
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
        state = 10;
        break;
    case -1:
    case 0:
    case 7:
        break;
    case 10:
        if (list.p->entries.count <= 0 && detail->Closed() == 1) {
            finishState = 1;
            state = -1;
        }
        break;
    }
    waiter->Update();
    list.p->Update();
    SpritePairOwner_Tick(prompt.p);
    if (detail) {
        if (state == 6) {
            ChoicePanel_Update(detail, 0, 0);
        } else {
            ChoicePanel_Update(detail, in->dir, 0);
        }
    }
    CoinCounter_Draw(counter);
    CourseBanner_Update(panel.p);
}


void clRsContinueTaskBT::Draw() {
    waiter->Draw();
    list.p->Draw();
    SpritePairOwner_Draw(prompt.p);
    if (detail) {
        ChoicePanel_Draw(detail);
    }
    if (counter) {
        CoinCounter_Update(counter);
    }
    {
        CourseBanner *p = panel.p;
        if (p->state != 3) {
            SpriteHandle_DrawOnce(&p->main, 6);
            SpriteHandle_DrawOnce(&p->labels[0], 6);
            SpriteHandle_DrawOnce(&p->labels[1], 6);
        }
    }
}
