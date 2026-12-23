#include <vector>
/* The panel as the class it is (game/ChoicePanelInline.h). */
#define CHOICEPANEL_INLINE
struct Sprite;
struct TextManager;
#define CHOICEPANEL_SPRITE_LIST std::vector<Sprite *>
#define CHOICEPANEL_TEXT_LIST std::vector<TextManager *>
#define RESULTSCENE_INLINE_SPRITE_HOLDER
#include "game/types/SpriteHolder.h"
/* TextManager with its inline destructor, as the panel's destructor needs it
 * to stay out of line here (its estimate, 513, is above the limit only with
 * that destructor counted). */
#include "game/types/TextManager.h"
#define CHOICEPANEL_PART SpriteHolder
#include "game/NetJoin_private.h"
#include "game/ChoicePanelInline.h"

/* The countdown length (read + 1 below): a dynamic const, so the file ends
 * with its static initializer. */
extern "C" {
extern const int lbl_806DA85C;
extern const int g_nextRaceCountdownFrames = lbl_806DA85C;
}

void clCSSceneNextRaceBT::Draw() {
    waiter->Draw();
    FlowPanel_Draw(panel);
    TextRenderer_Draw(TextRenderer_GetInstance(), text->tm(), 1);
    prompt->Draw();
    list->Draw();
    if (popup) {
        popup->Draw();
    }
}

void clCSSceneNextRaceBT::Update() {
    if (done == 1) {
        return;
    }
    if (state == 4) {
        done = 1;
        return;
    }
    if (count < 30) {
        if (++count == 30) {
            SetSyncTarget(0x32);
        }
    }
    bool pressed;
    InputState *in;
    float t = PcbSyncTable_LookupValueByState(g_localPcbRole);
    in = GetInput();
    pressed = in->held == 1;
    if (state >= 1) {
        if (pressed == 1) {
            SetPcbMode(4);
        } else {
            SetPcbMode(1);
        }
    }
    switch (state) {
    case 0:
        if (time >= 30.0f) {
            time = 0.0f;
            state = 1;
            SetPcbSub(1);
        }
        break;
    case 1:
        if (pressed) {
            SetPcbMode(4);
            PCBComm_SetEntryPressed();
        }
        if (in->held == 3 && t >= 1.5f && timing == 0) {
            SetPcbSub(4);
            state = 2;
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
        if (timing == 1 && (float)OSTicksToMilliseconds(OSGetTime() - t0) / 1000.0f >= 0.5f && PCBComm_ConfirmHostBattle() == 1) {
            t0 = OSGetTime();
            time = 0.0f;
            state = 3;
            FlowPanel_Close(panel);
            if (g_localPcbRole != 0) {
                g_continueAsBattleGuest = 1;
            } else {
                g_continueAsBattleGuest = 0;
            }
        }
        break;
    case 2:
        if (waiter->CountFlagged() == 0 && timing == 0) {
            timing = 1;
            t0 = OSGetTime();
            time = 0.0f;
            state = 1;
            joined = 0;
            if (popup) {
                delete popup;
                popup = 0;
            }
            break;
        }
        if (popup->state == 4) {
            joined = 0;
            if (popup->ok == 1) {
                joined = 1;
                state = 3;
                time = 0.0f;
                t0 = 0;
                FlowPanel_Close(panel);
            } else {
                SetInput(1);
                state = 1;
                time = 0.0f;
                SetPcbSub(1);
            }
            if (popup) {
                delete popup;
                popup = 0;
            }
            break;
        }
        if (t <= 1.5f) {
            time = 0.0f;
            state = 1;
            joined = 0;
            if (popup) {
                delete popup;
                popup = 0;
            }
        }
        break;
    case 3:
        if (panel->state == 0 && (float)OSTicksToMilliseconds(OSGetTime() - t0) / 1000.0f >= 0.6f) {
            g_continueChosen = 1;
            UiSE_Decide2();
            if (joined == 1) {
                SetSyncTarget(0xD);
                SetLocalPcbRole(0);
                g_continueAsBattleGuest = 0;
            }
            waiter->BeginClose();
            RankLog *log = GetRankLog();
            if (log) {
                RankLog_OnRoundComplete(log);
                TitleStats_ResetRaceStagingState(log);
            }
            time = 0.0f;
            state = 4;
            SetPcbMode(0);
            SetPcbSub(0);
        }
        break;
    }
    if (popup == 0) {
        scroll -= 2.0f;
        if (scroll <= -scrollMin) {
            scroll = scrollMin;
        }
        TexMgr_SetPos(text->tm(), scroll, 320.0f);
        waiter->Update();
        FlowPanel_Update(panel, 0);
        box->Cull();
        prompt->Tick();
        list->Update();
    } else {
        popup->Update();
    }
    if (state >= 3) {
        t = -1.0f;
    } else {
        UiSE_CountdownTick((int)t);
    }
    clTimerDisp_SetTime(ItemMsg_Get(), t);
    time += 1.0f;
}

clCSSceneNextRaceBT::~clCSSceneNextRaceBT() {
    SetInput(0);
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
        FlowPanel_Destroy(panel, 1);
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

clCSSceneNextRaceBT::clCSSceneNextRaceBT() {
    state = 0;
    time = 0.0f;
    x10 = 0;
    x14 = 1;
    x18 = g_nextRaceCountdownFrames + 1;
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
    SetInput(1);
    waiter = new clCSPartsContPlayerBT;
    waiter->SetLayer(1);
    panel = new FlowPanel;
    clFlowKart_SetupTextLayout(panel, 0xE);
    FlowPanel_SetPos(panel, 320.0f, 180.0f);
    panel->autoClose = 0;
    FlowPanel_SetLayer(panel, 1);
    ResCtrl rc;
    rc.resId = 0x157C;
    rc.Show(320.0f, 320.0f, 1.0f);
    rc.SetScaleXY(1.25f, 1.0f);
    box = new SpriteBox(&rc, 1);
    box->Cull();
    text = new TextSprite;
    text->font = 1;
    TexMgr_SetTexture((TextManager *)text, GetTextureByIdAndLang(0x74, -1));
    TexMgr_SetPos(text->tm(), scroll, 320.0f);
    prompt = new SpritePairOwner(0x73, 0x14, 0x1B1F, 0x1B1E, 1);
    SpritePairOwner_SetFrontPos(prompt, 170.0f, 450.0f);
    SpritePairOwner_SetFrontHandlePos(prompt, 254.0f, 452.0f);
    SpritePairOwner_SetBackPos(prompt, 347.0f, 450.0f);
    SpritePairOwner_SetBackHandlePos(prompt, 433.0f, 452.0f);
    SpritePairOwner_Reset(prompt);
    SpritePairOwner_FadeIn(prompt);
    TexMgr_SetAlign(text->tm(), 2);
    TexMgr_ApplyAlign(text->tm());
    scrollMin = -text->cursorX;
    TexMgr_SetAlign(text->tm(), 0);
    TexMgr_ApplyAlign(text->tm());
    SetSyncTarget(0x31);
    SetLocalPcbRole(5);
    PlayStats_IncPlayCount();
}

void clCSSceneNextRaceBT::Destroy() {
    delete this;
}

extern "C" clCSSceneNextRaceBT *clCSSceneNextRaceBT_Create(void) {
    return new clCSSceneNextRaceBT;
}

void NetJoinPopup::Draw() {
    if (spr) {
        SpriteAnim_Draw(spr);
    }
    if (popup) {
        ChoicePanel_Draw(popup);
    }
}

/* Both helpers are expanded in the NetJoinPopup constructor; their stand-alone
 * copies are emitted here (480, 240 and 130 sit in the float pool before
 * Update's values, the constructor's own 250 after them) and dropped by the
 * linker. */
static SpriteBox *MakeDim(ResCtrl *rc) {
    rc->mode = 2;
    rc->SetSize(640.0f, 480.0f);
    rc->Show(320.0f, 240.0f, 1.0f);
    rc->SetColor(0);
    return new SpriteBox(rc, 2);
}

static SpriteBox *MakeTitle(ResCtrl *rc) {
    ResCtrl_Clear(rc);
    rc->resId = 0x1AEA;
    rc->Show(320.0f, 130.0f, 1.0f);
    return new SpriteBox(rc, 2);
}

void NetJoinPopup::Update() {
    InputState *in = GetInput();
    bool pressed = in->held == 1;
    switch (state) {
    case 0:
        if (timer <= 10) {
            boxes[2]->SetAlpha((int)(128.0f * (timer / 10.0f)));
        }
        if (!SpriteAnim_IsPlaying(spr)) {
            boxes[0]->SetActive(1);
            boxes[1]->SetActive(1);
            spr->alpha = 0.0f;
            popup = new ChoicePanel(0, 1, 9);
            state = 1;
            timer = 0;
        }
        break;
    case 1:
        ok = popup->Choice() == 0;
        if (popup->Choice() != 2) {
            state = 2;
            timer = 0;
        }
        break;
    case 2:
        if (popup->Closed() == 1) {
            Sprite_SetupAnim(spr, 0x11, 1, 0);
            boxes[0]->SetActive(0);
            boxes[1]->SetActive(0);
            state = 3;
            timer = 0;
        }
        break;
    case 3:
        if (timer <= 10) {
            boxes[2]->SetAlpha((int)(128.0f * (1.0f - timer / 10.0f)));
        }
        if (timer >= 10 && !SpriteAnim_IsPlaying(spr)) {
            state = 4;
            timer = 0;
        }
        break;
    }
    timer++;
    if (popup) {
        ChoicePanel_Update(popup, in->dir, pressed);
    }
    if (spr) {
        Sprite_AdvanceAnim(spr, 0.0165f);
    }
    for (int i = 0; i < 3; i++) {
        if (boxes[i]) {
            boxes[i]->Cull();
        }
    }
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

NetJoinPopup::NetJoinPopup() {
    state = 0;
    timer = 0;
    ok = 1;
    popup = 0;
    spr = 0;
    spr = new Sprite(0x12, 1, 0);
    spr->SetPos(320.0f, 250.0f);
    spr->layer = 2;
    ResCtrl rc;
    boxes[2] = MakeDim(&rc);
    ResCtrl_Clear(&rc);
    rc.resId = 0x1E88;
    rc.Show(320.0f, 250.0f, 1.0f);
    boxes[0] = new SpriteBox(&rc, 2);
    boxes[0]->SetActive(0);
    boxes[1] = MakeTitle(&rc);
    boxes[1]->SetActive(0);
    for (int i = 0; i < 3; i++) {
        boxes[i]->Cull();
    }
    if (GetRankLog()) {
        TitleStats_ResetRaceStagingState(GetRankLog());
    }
    SetPcbSub(0);
}
