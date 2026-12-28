/*
 * 0x802253EC..0x8022664C: clCSSceneNextRaceBT, the scene before the next
 * versus race on linked cabinets: a scrolling "waiting for host" text, the
 * player icons of clCSPartsContPlayerBT, a countdown and the coin popup
 * (NetJoinPopup) the player can open while waiting.
 * Built with -inline deferred: the functions stand in the reverse of their
 * .text order. */
#include "game/FlowPanelMsg.h"
#include "game/GameIds.h"
#include "game/types/FlowPanel.h"
#include "game/types/ResCtrl.h"
#include "game/ChoicePanelClass.h"
#include "game/ChoicePanelInline.h"
#include "game/clMnSetting.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/ChoicePanel.h"
#include "game/sprite/Sprite.h"
#include "game/types/clButtonLamp.h"
#include "game/FlowScene.h"
#include "game/TextRenderer.h"
#include "game/types/Sprite.h"
#include "game/types/TextManager.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clCSPartsContPlayerBT.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clTimerDisp.h"
#include "game/clFlowItem.h"
#include "game/clGame.h"
#include "game/PCBCheck.h"
#include "game/PlayStats.h"
#include "game/GetLangText.h"
#include "game/UISeHelpers.h"
#include "game/SpriteHandle.h"
#include "game/types/SpriteBox.h"
#include "game/singleton/TimerDisp.h"
#include "game/types/clSceneInterface.h"
#include "game/os_time.h"

/*
 * 0x802253EC..0x8022664C: clCSSceneNextRaceBT, the next versus race scene (vtable
 * __vt__19clCSSceneNextRaceBT, base clSceneInterface __vt__16clSceneInterface). Scrolls a "waiting
 * for host" text, waits for the host PCB through a clCSPartsContPlayerBT and lets the
 * player open a coin popup (NetJoinPopup) while waiting.
 */

typedef long long OSTime;
#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

struct SpriteBox;

extern "C" {
extern unsigned char g_continueChosen;
extern unsigned char g_continueAsBattleGuest;
/* fn_80226640 sets this timeout to 1200 at startup. MWCC sees the
 * original const object here; the host declaration follows the C initializer. */
extern const int g_nextRaceCountdownFrames;
void SpriteLayer_SetResource(int sprite, int id);
}

class clRankLog;

struct NetJoinPopup {
    /* state: the join prompt's steps */
    enum State {
        STATE_OPEN = 0,
        STATE_CHOOSE = 1,       /* the ChoicePanel; ok is its answer */
        STATE_CLOSE_PANEL = 2,
        STATE_CLOSE = 3,
        STATE_DONE = 4
    };
    int state;
    int timer;
    bool ok;
    ChoicePanel *popup;
    Sprite *spr;
    SpriteBox *boxes[3];
    NetJoinPopup();
    ~NetJoinPopup();
    void Draw();
    void Update();
};

struct clCSSceneNextRaceBT : clSceneInterface {
    /* state: Update's steps between two battles */
    enum State {
        STATE_INTRO = 0,
        STATE_WAIT = 1,         /* until the host confirms the next battle */
        STATE_JOIN_POPUP = 2,   /* NetJoinPopup asks this cabinet to join */
        STATE_DECIDED = 3,
        STATE_DONE = 4
    };
    int state;
    float time;
    /* unused10..18: written by the constructor, never read */
    int unused10;
    int unused14;
    int unused18;
    unsigned char x1c;
    float scroll;
    unsigned char joined;
    float scrollMin;
    char pad2C[4];
    OSTime t0;
    unsigned char timing;
    int count;
    clMnTaskManager *list;
    clCSPartsContPlayerBT *waiter;
    FlowPanel *panel;
    SpriteBox *box;
    TextManager *text;
    SpritePairOwner *prompt;
    NetJoinPopup *popup;
    clCSSceneNextRaceBT();
    ~clCSSceneNextRaceBT();
    void Destroy();
    void Update();
    void Draw();
};

/* The countdown length (read + 1 below): a dynamic const, so the file ends
 * with its static initializer. */
extern "C" {
extern const int g_nextRaceCountdownFrames = g_countdownFrames;
}

/* The "play by yourself?" yes/no popup of the versus next-race screen. ok is
 * the answer once state reaches STATE_DONE. */
NetJoinPopup::NetJoinPopup() {
    state = STATE_OPEN;
    timer = 0;
    ok = 1;
    popup = 0;
    spr = 0;
    spr = new Sprite(0x12, 1, 0);
    spr->SetPos(320.0f, 250.0f);
    spr->layer = 2;
    ResCtrl rc;
    boxes[2] = rc.MakeDim();
    rc.Clear();
    rc.resId = RES_PLATE_BLUE_LARGE;
    rc.Show(320.0f, 250.0f, 1.0f);
    boxes[0] = new SpriteBox(&rc, 2);
    boxes[0]->SetActive(0);
    boxes[1] = rc.MakeTitle();
    boxes[1]->SetActive(0);
    for (int i = 0; i < 3; i++) {
        boxes[i]->Cull();
    }
    if (teSingleton<clRankLog>::GetInstance()) {
        teSingleton<clRankLog>::GetInstance()->ResetRaceStagingState();
    }
    ButtonLamp_SetMode1(LAMP_OFF);
}

NetJoinPopup::~NetJoinPopup() {
    if (popup) {
        delete popup;
        popup = 0;
    }
    if (spr) {
        delete spr;
        spr = 0;
    }
    for (int i = 0; i < 3; i++) {
        if (boxes[i]) {
            delete boxes[i];
            boxes[i] = 0;
        }
    }
}

void NetJoinPopup::Update() {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    bool pressed = in->held == 1;
    switch (state) {
    case STATE_OPEN:
        if (timer <= 10) {
            boxes[2]->SetAlpha(128.0f * (timer / 10.0f));
        }
        if (!spr->IsPlaying()) {
            boxes[0]->SetActive(1);
            boxes[1]->SetActive(1);
            spr->alpha = 0.0f;
            popup = new ChoicePanel(0, 1, 9);
            state = STATE_CHOOSE;
            timer = 0;
        }
        break;
    case STATE_CHOOSE:
        ok = popup->Choice() == 0;
        if (popup->Choice() != 2) {
            state = STATE_CLOSE_PANEL;
            timer = 0;
        }
        break;
    case STATE_CLOSE_PANEL:
        if (popup->Closed() == 1) {
            spr->SetupAnim(0x11, 1, 0);
            boxes[0]->SetActive(0);
            boxes[1]->SetActive(0);
            state = STATE_CLOSE;
            timer = 0;
        }
        break;
    case STATE_CLOSE:
        if (timer <= 10) {
            boxes[2]->SetAlpha(128.0f * (1.0f - timer / 10.0f));
        }
        if (timer >= 10 && !spr->IsPlaying()) {
            state = STATE_DONE;
            timer = 0;
        }
        break;
    }
    timer++;
    if (popup) {
        popup->Update(in->dir, pressed);
    }
    if (spr) {
        spr->AdvanceAnim(0.0165f);
    }
    for (int i = 0; i < 3; i++) {
        if (boxes[i]) {
            boxes[i]->Cull();
        }
    }
}

inline SpriteBox *ResCtrl::MakeTitle() {
    Clear();
    resId = RES_SOLO_PLAY_QUESTION;
    Show(320.0f, 130.0f, 1.0f);
    return new SpriteBox(this, 2);
}

/* Both helpers are expanded in the NetJoinPopup constructor; their stand-alone
 * copies are emitted here (480, 240 and 130 sit in the float pool before
 * Update's values, the constructor's own 250 after them) and dropped by the
 * linker. */
inline SpriteBox *ResCtrl::MakeDim() {
    mode = RESCTRL_TEV_COLOR;
    SetSize(640.0f, 480.0f);
    Show(320.0f, 240.0f, 1.0f);
    SetColor(0);
    return new SpriteBox(this, 2);
}

void NetJoinPopup::Draw() {
    if (spr) {
        spr->Draw();
    }
    if (popup) {
        popup->Draw();
    }
}

extern "C" clSceneInterface *clCSSceneNextRaceBT_Create(void) { return new clCSSceneNextRaceBT; }

void clCSSceneNextRaceBT::Destroy() { delete this; }

clCSSceneNextRaceBT::clCSSceneNextRaceBT() {
    state = STATE_INTRO;
    time = 0.0f;
    unused10 = 0;
    unused14 = 1;
    unused18 = g_nextRaceCountdownFrames + 1;
    x1c = 0;
    scroll = 640.0f;
    joined = 0;
    scrollMin = 0.0f;
    t0 = 0;
    timing = 0;
    count = 0;
    list = new clMnTaskManager;
    waiter = 0;
    panel = 0;
    box = 0;
    prompt = 0;
    popup = 0;
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    waiter = new clCSPartsContPlayerBT;
    waiter->SetLayer(1);
    panel = new FlowPanel;
    panel->SetLayout(FLOWMSG_PICTURE_18CF);
    panel->SetPos(320.0f, 180.0f);
    panel->autoClose = 0;
    panel->SetLayer(1);
    ResCtrl rc;
    rc.resId = RES_POPUP_BAR;
    rc.Show(320.0f, 320.0f, 1.0f);
    rc.SetScaleXY(1.25f, 1.0f);
    box = new SpriteBox(&rc, 1);
    box->Cull();
    text = new TextManager;
    text->font = 1;
    text
        ->SetTexture(GetLangText(
            LANG_WAIT_OTHERS, -1)); /* not tm(): one more inline call here changes the image (checked 12-25) */
    text->SetPos(scroll, 320.0f);
    prompt = new SpritePairOwner(0x73, 0x14, 0x1B1F, 0x1B1E, 1);
    prompt->SetFrontPos(170.0f, 450.0f);
    prompt->SetFrontHandlePos(254.0f, 452.0f);
    prompt->SetBackPos(347.0f, 450.0f);
    prompt->SetBackHandlePos(433.0f, 452.0f);
    prompt->Reset();
    prompt->FadeIn();
    text->SetAlign(2);
    text->ApplyAlign();
    scrollMin = -text->cursorX;
    text->SetAlign(0);
    text->ApplyAlign();
    SetSyncTarget(FLOW_ENTRY_BT);
    SetLocalPcbRole(5);
    PlayStats_IncPlayCount();
}

clCSSceneNextRaceBT::~clCSSceneNextRaceBT() {
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    if (popup) {
        delete popup;
        popup = 0;
    }
    if (prompt) {
        delete prompt;
        prompt = 0;
    }
    if (text) {
        delete text;
        text = 0;
    }
    if (panel) {
        delete panel;
        panel = 0;
    }
    if (box) {
        delete box;
        box = 0;
    }
    if (waiter) {
        delete waiter;
        waiter = 0;
    }
    if (list) {
        delete list;
        list = 0;
    }
}

/* Versus "waiting for the others" screen after a race. Pressing the button
 * enters the next battle; once no cabinet is still deciding (and the host
 * confirms) the battle goes ahead, with this cabinet as a guest unless it is
 * the host. With time left (t >= 1.5) the player can instead open the popup
 * and choose to play alone, which leaves the group (role 0) and goes to the
 * character select. */
void clCSSceneNextRaceBT::Update() {
    if (done == 1) {
        return;
    }
    if (state == STATE_DONE) {
        done = 1;
        return;
    }
    if (count < 30) {
        if (++count == 30) {
            SetSyncTarget(SYNC_NEXT_RACE);
        }
    }
    bool pressed;
    clMenuInput *in;
    float t = PcbSyncTable_LookupValueByState(g_localPcbRole);
    in = teSingleton<clMenuInput>::GetInstance();
    pressed = in->held == 1;
    if (state >= STATE_WAIT) {
        if (pressed == 1) {
            ButtonLamp_SetMode(LAMP_FLICKER);
        } else {
            ButtonLamp_SetMode(LAMP_ON);
        }
    }
    switch (state) {
    case STATE_INTRO:
        if (time >= 30.0f) {
            time = 0.0f;
            state = STATE_WAIT;
            ButtonLamp_SetMode1(LAMP_ON);
        }
        break;
    case STATE_WAIT:
        if (pressed) {
            ButtonLamp_SetMode(LAMP_FLICKER);
            PCBComm_SetEntryPressed();
        }
        if (in->held == 3 && t >= 1.5f && timing == 0) {
            ButtonLamp_SetMode1(LAMP_FLICKER);
            state = STATE_JOIN_POPUP;
            joined = 1;
            if (popup == 0) {
                popup = new NetJoinPopup;
            }
            break;
        }
        if (waiter->CountFlagged() == 0 && timing == 0) {
            timing = 1;
            t0 = OSGetTime();
            waiter->BeginClose();
        }
        if (timing == 1 && (float)OSTicksToMilliseconds(OSGetTime() - t0) / 1000.0f >= 0.5f &&
            PCBComm_ConfirmHostBattle() == 1) {
            t0 = OSGetTime();
            time = 0.0f;
            state = STATE_DECIDED;
            panel->Close();
            if (g_localPcbRole != 0) {
                g_continueAsBattleGuest = 1;
            } else {
                g_continueAsBattleGuest = 0;
            }
        }
        break;
    case STATE_JOIN_POPUP:
        if (waiter->CountFlagged() == 0 && timing == 0) {
            timing = 1;
            t0 = OSGetTime();
            time = 0.0f;
            state = STATE_WAIT;
            joined = 0;
            if (popup) {
                delete popup;
                popup = 0;
            }
            break;
        }
        if (popup->state == NetJoinPopup::STATE_DONE) {
            joined = 0;
            if (popup->ok == 1) {
                joined = 1;
                state = STATE_DECIDED;
                time = 0.0f;
                t0 = 0;
                panel->Close();
            } else {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
                state = STATE_WAIT;
                time = 0.0f;
                ButtonLamp_SetMode1(LAMP_ON);
            }
            if (popup) {
                delete popup;
                popup = 0;
            }
            break;
        }
        if (t <= 1.5f) {
            time = 0.0f;
            state = STATE_WAIT;
            joined = 0;
            if (popup) {
                delete popup;
                popup = 0;
            }
        }
        break;
    case STATE_DECIDED:
        if (panel->state == FlowPanel::STATE_CLOSED &&
            (float)OSTicksToMilliseconds(OSGetTime() - t0) / 1000.0f >= 0.6f) {
            g_continueChosen = 1;
            UiSE_Decide2();
            if (joined == 1) {
                SetSyncTarget(FLOW_CHARA);
                SetLocalPcbRole(0);
                g_continueAsBattleGuest = 0;
            }
            waiter->BeginClose();
            clRankLog *log = teSingleton<clRankLog>::GetInstance();
            if (log) {
                log->OnRoundComplete();
                log->ResetRaceStagingState();
            }
            time = 0.0f;
            state = STATE_DONE;
            ButtonLamp_SetMode(LAMP_OFF);
            ButtonLamp_SetMode1(LAMP_OFF);
        }
        break;
    }
    if (popup == 0) {
        scroll -= 2.0f;
        if (scroll <= -scrollMin) {
            scroll = scrollMin;
        }
        text->SetPos(scroll, 320.0f);
        waiter->Update();
        panel->Update(0);
        box->Cull();
        prompt->Tick();
        list->Update();
    } else {
        popup->Update();
    }
    if (state >= STATE_DECIDED) {
        t = -1.0f;
    } else {
        UiSE_CountdownTick((int)t);
    }
    TimerDisp_GetOrCreate()->SetTime(t);
    time += 1.0f;
}

void clCSSceneNextRaceBT::Draw() {
    waiter->Draw();
    panel->Draw();
    TextRenderer_Draw(TextRenderer_GetInstance(), text, 1);
    prompt->Draw();
    list->Draw();
    if (popup) {
        popup->Draw();
    }
}
