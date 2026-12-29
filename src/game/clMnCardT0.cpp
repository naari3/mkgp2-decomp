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
#include "game/types/clInputInterface.h"
#include "game/clMnLabel.h"
#include "game/clMnBackTask.h"
#include "game/clGame.h"
#include "game/TextRenderer_Draw.h"
#include "game/SpriteHandle.h"
#include "game/clMnPopup.h"
#include "sysdolphin/baselib/state.h"
#include "game/clMnSetting.h"
#include "game/InputMgr.h"
#include "game/Sci2CardRW.h"
#include "game/clMnCardT01.h"
#include "game/BootDispatcher.h"
#include "game/clMnCardT00.h"
extern "C" {
int g_cardMenuStep;
}
struct clMnCardT0 : clMnTaskInterface {
    /* Steps of the card menu: open, show a notice (cards off, or no new
     * cards in the dispenser) or fade in, then run the read (clMnCardT00),
     * buy (clMnCardT01) or renew (clMnCardT02) screen until it removes
     * itself. */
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
    std::auto_ptr<clMnTaskManager> seq;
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
        PreloadResource(RES_BLANK);
        PreloadResource(RES_SEL3_SHADOW);
        PreloadResource(RES_SEL_CARD_MARIO);
        PreloadResource(RES_SEL3_GLOW);
        fade->Set(0, 0, 1);
    }
};

extern "C" {
struct InputManager;
}

void clMnCardT0::Finish() {
    delete this;
}
clMnCardT0::~clMnCardT0() {
    seq->KillAll();
    ReleaseResource(RES_SEL3_SHADOW);
    ReleaseResource(RES_SEL_CARD_MARIO);
    ReleaseResource(RES_SEL3_GLOW);
}
/* `setting` is a named local: without it Start is small enough to be
 * inlined into Update, which the target calls. */
void clMnCardT0::Start() {
    if (CardRwOff_Get()) {
        fade->Set(0, 120, 120);
        MsgPopup_Open(POPUP_CARDS_UNAVAILABLE);
        state = STATE_NOTICE;
        return;
    }
    clMnSetting *setting = clMnSetting_GetInstance();
    int mode = setting->mode;
    /* The list pointers are const locals: a const local keeps its own
     * register number (below `mode`, so mode is coloured first and takes
     * r30), where a plain local is replaced by get()'s temporary, which is
     * numbered above mode (docs/thread_tips.md, "A const local is not
     * replaced by the value it copies"). */
    {
        clMnTaskManager *const tasks = seq.get();
        tasks->Add(clMnTimeSprTask_Create(0, TASK_TIMER), 0);
    }
    clMnTaskInterface *p = seq->Find(TASK_TIMER);
    if (p != 0) {
        dynamic_cast<clMnTimeSprTask *>(p)->SetTimer(g_cardMenuTimeouts[0] + 1);
    }
    {
        clMnTaskManager *const tasks = seq.get();
        tasks->Add(clMnPedalSprTask_Create(PEDALS_OK, 0, TASK_PEDAL), 50);
    }
    {
        clMnTaskManager *const tasks = seq.get();
        tasks->Add(clMnHandleTask_Create(0, TASK_HANDLE), 50);
    }
    if (mode == GAMEMODE_VS) {
        clMnTaskManager *const tasks = seq.get();
        tasks->Add(clMnCardT00_Create(TASK_READ), 40);
    } else if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
        clMnTaskManager *tasks = seq.get();
        tasks->Add(new clMnCardT02(0, TASK_RENEW), 40);
    } else {
        clMnTaskManager *const tasks = seq.get();
        tasks->Add(clMnCardT00_Create(TASK_READ), 40);
    }
    fade->Set(0, 60, 60);
    state = STATE_FADE_IN;
}

/* Removes the timer, closes the pedal and wheel prompts and the popup, and
 * starts closing the screen. */
inline void clMnCardT0::Close() {
    seq->Kill(TASK_TIMER);
    clMnTaskInterface *p = seq->Find(TASK_PEDAL);
    if (p) {
        dynamic_cast<clMnPedalSprTask *>(p)->Close();
    }
    p = seq->Find(TASK_HANDLE);
    if (p) {
        dynamic_cast<clMnHandleTask *>(p)->Close();
    }
    MsgPopup_Close();
    state = STATE_CLOSING;
}

/* STATE_READ: mirrors the read screen's choice and timer. When it has
 * ended: after yes (choice 0, a card was read), a card with no plays left
 * gets the renew screen (clMnCardT02), except in versus, and any other card
 * closes the menu. After no: versus closes; an empty dispenser shows the
 * no-new-cards notice; otherwise the buy screen (clMnCardT01) opens. */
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
        dynamic_cast<clMnTimeSprTask *>(o)->SetTimer(n);
    }
    if (!p) {
        mode = clMnSetting_GetInstance()->mode;
        if (result == 0) {
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
                if (mode == GAMEMODE_VS) {
                    state = STATE_CLOSE;
                } else {
                    clMnTaskManager *list = seq.get();
                    list->Add(new clMnCardT02(0, TASK_RENEW), 0);
                    clMnLabel_Select(MNLABEL_RENEW_CARD);
                    state = STATE_RENEW;
                }
            } else {
                state = STATE_CLOSE;
            }
        } else if (mode == GAMEMODE_VS) {
            state = STATE_CLOSE;
        } else if (Sci2Card_IsDispenserEmpty()) {
            fade->Set(0, 120, 120);
            MsgPopup_Open(POPUP_NO_NEW_CARDS);
            state = STATE_NOTICE;
        } else {
            seq.get()->Add(clMnCardT01_Create(TASK_SAVE), 0);
            state = STATE_SAVE;
            clMnLabel_Select(MNLABEL_MAKE_CARD);
        }
    }
}

/* Opens, fades in to the read (or a renew screen already queued), then
 * follows the running screen, copying its choice to result and its timer
 * to the timer sprite, and closes once that screen has ended. Sets
 * finishState when every task and popup is gone. */
void clMnCardT0::Update() {

    int saveTimer;
    clMnTaskInterface *saveTask;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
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
                clMnLabel_Select(MNLABEL_RENEW_CARD);
            } else {
                state = STATE_READ;
                clMnLabel_Select(MNLABEL_HAVE_CARD);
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
            dynamic_cast<clMnTimeSprTask *>(q)->SetTimer(saveTimer);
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
            dynamic_cast<clMnTimeSprTask *>(q)->SetTimer(n);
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

void clMnCardT0::Draw() {
    seq->Draw();
}

struct clMnCard : clSceneInterface {
    virtual ~clMnCard();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<clMnTaskManager> seq;
    int step;
    clMnCard() : seq(new clMnTaskManager), step(0) {
        SetSyncTarget(FLOW_CARD);
        g_cardMenuStep = 0;
        TextRenderer::GetInstance();
        clMnYesNoManager_Load(6);
        clMnPopupManager_Load(7);
        clMnTaskManager *list = seq.get();
        list->Add(new clMnCardT0, 0);
        clMnTaskInterface *task = seq->Find(0);
        if (task) {
            int n = step;
            dynamic_cast<clMnCardT0 *>(task)->result = n;
        }
    }
};

clMnCard::~clMnCard() {
    seq->KillAll();
    clMnPopupManager_Free();
    clMnYesNoManager_Free();
    CardName_ReleaseTexture();
}
extern "C" clSceneInterface *clMnCard_Create() { return new clMnCard; }
void clMnCard::Destroy() {
    delete this;
}
/* Runs the card menu's tasks, the yes/no windows and the popups, taking the
 * result of the first task; done once no task is left. */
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
/* The card menu's screens, then its yes/no windows and popups. */
void clMnCard::Draw() {
    if (done == 0) {
        seq->Draw();
        clMnYesNoManager_Draw();
        clMnPopupManager_Draw();
        SpriteHandle_DrawAllLayersThunk2();
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}
