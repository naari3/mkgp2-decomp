/*
 * Message popups (0x80202F54..0x802041C4): clMnPopup, clMnPopupCoin and the
 * popup service (clMnPopupManager::free/load and the open/close/update/draw
 * entry points). The texts are in game/clMnPopupText.cpp, clMnTaskManager in
 * game/clMnTaskInterface.cpp. Built with -inline deferred: the functions are
 * written highest address first. docs/notes/rtti_classes.md, "clMnPopup".
 */
#include "game/FlowScene.h"
#include "game/clMnPopup.h"
#include "game/GameIds.h"
#include "game/clMnPopupText.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
#include "game/types/MsgPopupState.h"
#include "game/types/clMnTaskManager.h"
#include "game/SpriteHandle.h"
#include <list>

extern "C" {
#include "game/clFloatCntScheduler.h"
#include "game/Debug.h"
class clMnTaskManager;
extern "C" {
clMnTaskManager *g_popupTasks;
int g_popupLayer;
}
int g_popupCoinValue;
#include "game/types/BackupData.h"
}

inline clMnTaskInterface *clMnTaskManager::FindTask(int id) {
    return Find(id);
}

inline void clMnTaskManager::InsertTask(clMnTaskInterface *task, int mode) {
    Add(task, mode);
}

/* Message popup window. */
class clMnPopup : public clMnTaskInterface {
public:
    /* state: Update's steps; a second request closes it (STATE_CLOSE) */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_OPEN = 2,      /* the window stretches open */
        STATE_SHOWN = 3,
        STATE_CLOSE = 4,
        STATE_FADE_OUT = 5,
        STATE_FINISH = 6
    };
    TextManager *texts;
    int msgId;
    int layer;
    int counter;
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clFloatCounter> scaleX;
    std::auto_ptr<clFloatCounter> scaleY;
    std::auto_ptr<clFloatCounter> scale;
    ResCtrl *ctrls;
    int state;
    float x;
    float y;
    int picture;
    clMnPopup(int msg, int layer_, int id);
    virtual ~clMnPopup() {
        delete[] texts;
        delete[] ctrls;
    }
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void UpdatePicture();
    void LayoutTexts(float s, int &line);
};

/* Popup used for POPUP_INSERT_N_COINS (the coin message). */
class clMnPopupCoin : public clMnPopup {
public:
    clMnPopupCoin(int msg, int layer_, int id) : clMnPopup(msg, layer_, id) {}
    virtual ~clMnPopupCoin();
    virtual void Update();
};

MsgPopupState g_popupState = { -1, -1 };

/* ---- clMnPopupCoin ---- */

/* ---- clMnPopup ---- */

struct PopupTextCursor {
    int dy;
    int index;
    PopupTextCursor() : dy(0), index(0) {}
    TextManager *Get(TextManager *texts) const {
        return &texts[index];
    }
    void Next() {
        dy += 30;
        index++;
    }
};

/* `line` is a local of Update passed by reference: a named local of the
 * compiled function keeps its own `li 0`, an inline local would be CSEd into
 * `mr` (regalloc_patterns 67). */
inline void clMnPopup::LayoutTexts(float s, int &line) {
    float ts = s;
    if (msgId == 4) {
        ts *= 1.2f;
    }
    PopupTextCursor cursor;
    float ox = -200.0f * s;
    float base = -40.0f;
    for (line = 0; line < 4; cursor.Next(), ++line) {
        float yy = s * (base + (float)cursor.dy);
        (cursor.Get(texts))->SetPos(x + ox, y + yy);
        (cursor.Get(texts))->SetScale(ts, ts);
    }
}

/* ---- popup service ---- */

/* ---- functions, highest address first (-inline deferred) ---- */
/* clMnPopupManager::load() */
extern "C" void clMnPopupManager_Load(int layer) {
    DebugPrintf("clMnPopupManager::load()\n");
    if (g_popupTasks == 0) {
        g_popupTasks = new clMnTaskManager;
    }
    g_popupLayer = layer;
    PreloadResource(RES_SEL3_SHADOW);
    PreloadResource(RES_SEL3_WINDOW_WIDE);
}

/* clMnPopupManager::free() */
extern "C" void clMnPopupManager_Free(void) {
    g_popupState.cur = -1;
    g_popupState.pending = -1;
    if (g_popupTasks) {
        delete g_popupTasks;
        g_popupTasks = 0;
    }
    g_popupLayer = 0;
    ReleaseResource(RES_SEL3_SHADOW);
    ReleaseResource(RES_SEL3_WINDOW_WIDE);
    DebugPrintf("clMnPopupManager::free()\n");
}

/* Opens message popup msg (POPUP_*). With one already open the message waits
 * (one only); 0 when that place is taken too. */
extern "C" int MsgPopup_Open(int msg) {
    if (g_popupTasks == 0) {
        return 0;
    }
    bool open = 0;
    if (g_popupState.cur == -1) {
        open = 1;
    } else if (g_popupState.pending == -1) {
        g_popupState.pending = msg;
    } else {
        return 0;
    }
    if (open) {
        g_popupState.cur = msg;
        if (msg == POPUP_INSERT_N_COINS) {
            int layer = g_popupLayer;
            g_popupTasks->InsertTask(new clMnPopupCoin(msg, layer, 0), 0);
        } else {
            int layer = g_popupLayer;
            g_popupTasks->InsertTask(new clMnPopup(msg, layer, 0), 0);
        }
        clMnTaskInterface *t = g_popupTasks->FindTask(0);
        if (t) {
            clMnPopup *p = dynamic_cast<clMnPopup *>(t);
            p->x = 320.0f;
            p->y = 262.0f;
        }
        return 1;
    }
    return 0;
}

/* Plays the closing animation of the open popup. */
extern "C" int MsgPopup_Close(void) {
    if (g_popupTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_popupTasks->FindTask(0);
    if (t) {
        clMnPopup *p = dynamic_cast<clMnPopup *>(t);
        if (p->state < clMnPopup::STATE_CLOSE) {
            p->scaleX.get()->Set(1.8f, 2.0f, 5);
            p->scaleY.get()->Set(0.57f, 0.63f, 5);
            p->scale.get()->Set(1.0f, 1.1f, 5);
            p->state = clMnPopup::STATE_CLOSE;
        }
        return 1;
    }
    return 0;
}

extern "C" int MsgPopup_Finish(void) {
    if (g_popupTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_popupTasks->FindTask(0);
    if (t) {
        t->finishState = 1;
        return 1;
    }
    return 0;
}

/* The state is read through a const pointer: by name the compiler folds the
 * early `li -1; blr` exit into the other return (docs/thread_tips.md, "A
 * const pointer local"). */
extern "C" int MsgPopup_GetCurrent(void) {
    if (g_popupTasks == 0) {
        return -1;
    }
    const MsgPopupState *const state = &g_popupState;
    return state->cur;
}

/* Once a frame: a waiting message first closes the open popup, then opens. */
extern "C" void clMnPopupManager_Update(void) {
    clMnTaskInterface *t = g_popupTasks->FindTask(0);
    if (t == 0) {
        g_popupState.cur = -1;
    }
    if (g_popupState.pending != -1) {
        if (t) {
            MsgPopup_Close();
        } else {
            int msg = g_popupState.pending;
            g_popupState.pending = -1;
            MsgPopup_Open(msg);
        }
    }
    if (g_popupTasks) {
        g_popupTasks->Update();
    }
}

extern "C" void clMnPopupManager_Draw(void) {
    if (g_popupTasks) {
        g_popupTasks->Draw();
    }
}

clMnPopup::clMnPopup(int msg, int layer_, int id)
    : clMnTaskInterface(id), msgId(msg), layer(layer_), counter(0), fade(new clIntCounter),
      scaleX(new clFloatCounter), scaleY(new clFloatCounter),
      scale(new clFloatCounter), state(STATE_INIT), x(0.0f), y(0.0f),
      picture(MsgPopup_GetPicture(msg)) {
    int i;
    fade->Set(0, 0x7F, 0xA);
    scaleX.get()->Set(1.1f, 2.0f, 0xA);
    scaleY.get()->Set(0.35f, 0.63f, 0xA);
    scale.get()->Set(0.4f, 1.1f, 0xA);
    ctrls = new ResCtrl[4];
    ctrls[0].mode = RESCTRL_TEV_COLOR;
    ctrls[0].SetSize(640.0f, 480.0f);
    ctrls[0].Show(320.0f, 240.0f, 1.0f);
    ctrls[1].resId = RES_SEL3_SHADOW;
    ctrls[2].resId = RES_SEL3_WINDOW_WIDE;
    texts = new TextManager[4];
    for (i = 0; i < 4; i++) {
        texts[i].font = 1;
        texts[i].SetTexture(MsgPopup_GetText(msg, i));
    }
}

void clMnPopup::Finish() {
    delete this;
}

/* The picture beside the text; while saving it is a 4-frame writing animation. */
void clMnPopup::UpdatePicture() {
    ResCtrl unused;
    float s = scale.get()->Value();
    int b = picture;
    if (msgId != POPUP_SAVING) {
        if (b != 0) {
            ctrls[3].resId = b;
            ctrls[3].SetScale(s);
            ctrls[3].Show(134.0f * s + x, y, 1.0f);
        }
    } else {
        /* POPUP_SAVING: the picture is a four-frame animation */
        int res;
        int c = counter;
        if (c >= 0 && c < 12) {
            res = RES_SEL_PIC_WRITING_0;
        } else if (c >= 12 && c < 24) {
            res = RES_SEL_PIC_WRITING_0 + 1;
        } else if (c >= 24 && c < 36) {
            res = RES_SEL_PIC_WRITING_0 + 2;
        } else if (c >= 36 && c < 48) {
            res = RES_SEL_PIC_WRITING_0 + 3;
        } else {
            res = RES_SEL_PIC_WRITING_0 + 1;
        }
        ctrls[3].resId = res;
        ctrls[3].SetScale(s);
        ctrls[3].Show(134.0f * s + x, y, 1.0f);
        counter++;
        if (counter >= 60) {
            counter = 0;
        }
    }
}

/* The popup pops open (overshoot and back), stays, and pops shut, then fades. */
void clMnPopup::Update() {
    int line;
    switch (state) {
    case STATE_INIT:
        state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        if (fade->Done()) {
            state = STATE_OPEN;
        }
        break;
    case STATE_OPEN:
        if (scaleX->Done()) {
            if (2.0f == scaleX.get()->Value()) {
                scaleX.get()->Set(2.0f, 1.8f, 5);
                scaleY.get()->Set(0.63f, 0.57f, 5);
                scale.get()->Set(1.1f, 1.0f, 5);
            } else {
                state = STATE_SHOWN;
            }
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_CLOSE:
        if (scaleX->Done()) {
            if (2.0f == scaleX.get()->Value()) {
                scaleX.get()->Set(2.0f, 0.11f, 0xA);
                scaleY.get()->Set(0.63f, 0.35f, 0xA);
                scale.get()->Set(1.1f, 0.4f, 0xA);
            } else {
                fade->Set(0x7F, 0, 0xA);
                state = STATE_FADE_OUT;
            }
        }
        break;
    case STATE_FADE_OUT:
        if (fade->Done()) {
            state = STATE_FINISH;
        }
        break;
    case STATE_FINISH:
        finishState = 1;
        state = -1;
        break;
    }
    float s;
    float sx = scaleX.get()->Value();
    float sy = scaleY.get()->Value();
    s = scale.get()->Value();
    ResCtrl unused;
    ctrls[0].SetColor(fade->Value());
    float off = 10.0f * s;
    ctrls[1].SetScaleXY(sx, sy);
    {
        float px = x + off;
        float py = y + off;
        ctrls[1].Show(px, py, 1.0f);
    }
    ctrls[2].SetScale(s);
    {
        float px = x;
        float py = y;
        ctrls[2].Show(px, py, 1.0f);
    }
    UpdatePicture();
    LayoutTexts(s, line);
    fade->Step();
    scaleX->Step();
    scaleY->Step();
    scale->Step();
}

void clMnPopup::Draw() {
    if (state < STATE_FINISH) {
        int msg = msgId;
        if (msg != POPUP_CARD_OUT && msg != POPUP_TAKE_CARD) {
            ctrls[0].DrawOnce(layer);
        }
        if (state < STATE_FADE_OUT) {
            int i;
            ctrls[1].DrawOnce(layer);
            ctrls[2].DrawOnce(layer);
            if (picture != 0) {
                ctrls[3].DrawOnce(layer);
            }
            for (i = 0; i < 4; i++) {
                TextRenderer_Draw(TextRenderer_GetInstance(), &texts[i], layer);
            }
        }
    }
}

void clMnPopupCoin::Update() {
    texts[1].SetTexture(MsgPopup_GetText(msgId + (g_backupData.options.coin != 0), 1), g_popupCoinValue);
    clMnPopup::Update();
}

clMnPopupCoin::~clMnPopupCoin() {
}
