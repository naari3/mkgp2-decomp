/* The card menu (0x801F9F04..0x801FAB58): clMnCard, the scene, and
 * clMnCardT0, which opens and then runs the read (clMnCardT00), buy
 * (clMnCardT01) or renew (clMnCardT02) screen. */
#include "game/GameIds.h"
#include "game/FlowScene.h"
#include "game/types/clButtonLamp.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clMnSetting.h"
#include "game/types/clMnCardT02.h"
#include "game/types/clMnCardT01.h"
#include "game/types/clMnCardT00.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/clMnPedalTasks.h"
#include "game/clMnYesNoWindow.h"
extern "C" {
int g_cardMenuStep;
#include "game/clGame.h"
#include "game/TextRenderer_Draw.h"
#include "game/SpriteHandle.h"
#include "game/clMnPopup.h"
/* sysdolphin state functions: no header in include/ declares them */
#include "sysdolphin/baselib/state.h"
}
struct clMnCardT0 : clMnTaskInterface {
    /* Steps of the card menu: open, show a notice (service mode / receipt
     * test) or fade in, then run the read (clMnCardT00), save (clMnCardT01)
     * or renew (clMnCardT02) screen until it removes itself. */
    enum State {
        STATE_DONE = -1,
        STATE_OPEN = 0,
        STATE_NOTICE = 1,
        STATE_FADE_IN = 2,
        STATE_READ = 3,
        STATE_SAVE = 4,
        STATE_RENEW = 5,
        STATE_CLOSE = 8,
        STATE_CLOSING = 9
    };
    /* Ids of the tasks in seq (Add / Find). */
    enum Task {
        TASK_READ = 2,
        TASK_SAVE = 3,
        TASK_RENEW = 4,
        TASK_TIMER = 8,
        TASK_PEDAL = 9,
        TASK_HANDLE = 10
    };
    std::auto_ptr<FlowSceneList> seq;
    std::auto_ptr<clIntCounter> fade;
    int state, result;
    virtual ~clMnCardT0();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void Start();
    void Advance();
    void Close();
    clMnCardT0() : clMnTaskInterface(0), seq(new clMnTaskManager), fade(new clIntCounter), state(STATE_OPEN), result(0) {
        PreloadResource(0x1ECD);
        PreloadResource(0x72F);
        PreloadResource(0x734);
        PreloadResource(0x730);
        fade->Set(0, 0, 1);
    }
};

#include "game/types/clInputInterface.h"
#include "game/clMnLabel.h"
#include "game/clMnBackTask.h"
extern "C" {
#include "game/clMnSetting.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/Sci2CardRW.h"
#include "game/clMnCardT01.h"
#include "game/BootDispatcher.h"
#include "game/clMnCardT00.h"
}

void clMnCardT0::Finish() { delete this; }
clMnCardT0::~clMnCardT0() {
    seq->KillAll();
    ReleaseResource(0x72F);
    ReleaseResource(0x734);
    ReleaseResource(0x730);
}
/* Start reads the members through `self`: with `this->` the function
 * comes out longer. */
void clMnCardT0::Start() {
    clMnCardT0 *self = this;

    int mode;
    clMnTaskInterface *p;

    if (CardRwOff_Get()) {
        self->fade->Set(0, 0x78, 0x78);
        MsgPopup_Open(POPUP_CARDS_UNAVAILABLE);
        self->state = STATE_NOTICE;
        return;
    }
    mode = clMnSetting_GetInstance()->mode;
    /* The list pointers are const locals: a const local keeps its own
     * register number (below `mode`, so mode is coloured first and takes
     * r30), where a plain local is replaced by get()'s temporary, which is
     * numbered above mode (docs/thread_tips.md, "A const local is not
     * replaced by the value it copies"). */
    {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnTimeSprTask_Create(0, TASK_TIMER), 0);
    }
    p = self->seq->Find(TASK_TIMER);
    if (p != 0) {
        clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(p), g_cardMenuTimeouts[0] + 1);
    }
    {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnPedalSprTask_Create(0, 0, TASK_PEDAL), 0x32);
    }
    {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnHandleTask_Create(0, TASK_HANDLE), 0x32);
    }
    if (mode == GAMEMODE_VS) {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnCardT00_Create(TASK_READ), 0x28);
    } else if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
        FlowSceneList *list = self->seq.get();
        list->Add(new clMnCardT02(0, TASK_RENEW), 0x28);
    } else {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnCardT00_Create(TASK_READ), 0x28);
    }
    self->fade->Set(0, 0x3C, 0x3C);
    self->state = STATE_FADE_IN;
}

inline void clMnCardT0::Close() {
    clMnTaskManager_Kill(seq.get(), TASK_TIMER);
    clMnTaskInterface *p = seq->Find(TASK_PEDAL);
    if (p) {
        clMnPedalSprTask_Close(dynamic_cast<clMnPedalSprTask *>(p));
    }
    p = seq->Find(TASK_HANDLE);
    if (p) {
        clMnHandleTask_Close(dynamic_cast<clMnHandleTask *>(p));
    }
    MsgPopup_Close();
    state = STATE_CLOSING;
}

void clMnCardT0::Advance() {

    int mode;
    clMnTaskInterface *p = seq->Find(TASK_READ);
    if (p) {
        result = dynamic_cast<clMnCardT00 *>(p)->cursor;
    }
    int n = 0;
    if (p) {
        n = dynamic_cast<clMnCardT00 *>(p)->timer;
    }
    clMnTaskInterface *o = seq->Find(TASK_TIMER);
    if (o) {
        clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(o), n);
    }
    if (!p) {
        mode = clMnSetting_GetInstance()->mode;
        if (result == 0) {
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
                if (mode == GAMEMODE_VS) {
                    state = STATE_CLOSE;
                } else {
                    FlowSceneList *list = seq.get();
                    list->Add(new clMnCardT02(0, TASK_RENEW), 0);
                    clMnLabel_Select(0x10);
                    state = STATE_RENEW;
                }
            } else {
                state = STATE_CLOSE;
            }
        } else if (mode == GAMEMODE_VS) {
            state = STATE_CLOSE;
        } else if (Sci2Card_GetReceiptTestFlag()) {
            fade->Set(0, 0x78, 0x78);
            MsgPopup_Open(POPUP_NO_NEW_CARDS);
            state = STATE_NOTICE;
        } else {
            FlowSceneList *list = seq.get();
            list->Add((clMnTaskInterface *)clMnCardT01_Create(TASK_SAVE), 0);
            state = STATE_SAVE;
            clMnLabel_Select(0x11);
        }
    }
}

void clMnCardT0::Update() {

    int saveTimer;
    clMnTaskInterface *saveTask;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (state) {
    case STATE_OPEN:
        Start();
        break;
    case STATE_NOTICE:
        if (input->IsPressed(g_mnProceedButtons[0])) {
            ButtonLamp_SetMode(LAMP_OFF);
        } else {
            ButtonLamp_SetMode(LAMP_ON);
        }
        fade->Step();
        if (input->IsPressed(g_mnProceedButtons[0]) || fade->frame >= fade->duration) {
            MsgPopup_Close();
            state = STATE_CLOSE;
        }
        break;
    case STATE_FADE_IN:
        fade->Step();
        if (fade->frame >= fade->duration) {
            fade->Set(0, 0, 1);
            if (seq->Find(TASK_RENEW)) {
                state = STATE_RENEW;
                clMnLabel_Select(0x10);
            } else {
                state = STATE_READ;
                clMnLabel_Select(0x12);
            }
        }
        break;
    case STATE_READ:
        Advance();
        break;
    case STATE_SAVE: {
        saveTask = seq->Find(TASK_SAVE);
        if (saveTask) {
            result = dynamic_cast<clMnCardT01 *>(saveTask)->cursor;
        }
        saveTimer = 0;
        if (saveTask) {
            saveTimer = dynamic_cast<clMnCardT01 *>(saveTask)->timer;
        }
        clMnTaskInterface *q = seq->Find(TASK_TIMER);
        if (q) {
            clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(q), saveTimer);
        }
        if (!saveTask) {
            state = STATE_CLOSE;
        }
        break;
    }
    case STATE_RENEW: {
        int n;
        clMnTaskInterface *p = seq->Find(TASK_RENEW);
        if (p) {
            result = dynamic_cast<clMnCardT02 *>(p)->cursor;
        }
        n = 0;
        if (p) {
            n = dynamic_cast<clMnCardT02 *>(p)->timer;
        }
        clMnTaskInterface *q = seq->Find(TASK_TIMER);
        if (q) {
            clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(q), n);
        }
        if (!p) {
            state = STATE_CLOSE;
        }
        break;
    }
    case STATE_CLOSE:
        Close();
        break;
    case STATE_CLOSING:
        if (seq->Count() <= 0 && MsgPopup_GetCurrent() == -1) {
            finishState = 1;
            state = STATE_DONE;
        }
        break;
    }
    seq->Update();
}

void clMnCardT0::Draw() { seq->Draw(); }

struct clMnCard : clSceneInterface {
    virtual ~clMnCard();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<FlowSceneList> seq;
    int step;
    clMnCard() : seq(new clMnTaskManager), step(0) {
        SetSyncTarget(FLOW_CARD);
        g_cardMenuStep = 0;
        TextRenderer_GetInstance();
        clMnYesNoManager_Load(6);
        clMnPopupManager_Load(7);
        FlowSceneList *list = seq.get();
        list->Add((clMnTaskInterface *)new clMnCardT0, 0);
        clMnTaskInterface *task = seq->Find(0);
        if (task) {
            int n = step;
            dynamic_cast<clMnCardT0 *>((clMnTaskInterface *)task)->result = n;
        }
    }
};

clMnCard::~clMnCard() {
    seq->KillAll();
    clMnPopupManager_Free();
    clMnYesNoManager_Free();
    CardName_ReleaseTexture();
}
extern "C" clMnCard *clMnCard_Create() { return new clMnCard; }
void clMnCard::Destroy() { delete this; }
void clMnCard::Update() {
    if (done == 0) {
        clMnTaskInterface *p = seq->Find(0);
        if (p != 0) {
            step = dynamic_cast<clMnCardT0 *>(p)->result;
        }
        if (seq->Count() <= 0) {
            done = 1;
        }
        seq->Update();
        clMnYesNoManager_Update();
        clMnPopupManager_Update();
    }
}
void clMnCard::Draw() {
    if (done == 0) {
        seq->Draw();
        clMnYesNoManager_Draw();
        clMnPopupManager_Draw();
        SpriteHandle_DrawAllLayersThunk2();
        HSD_StateInvalidate(-1);
    }
}
