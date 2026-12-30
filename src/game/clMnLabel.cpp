/*
 * clMnLabel: the menu's title label (one of the kMnLabelResIds sprites).
 * clMnLabel_Select switches it, sliding the old title out and the new one in;
 * the card menu (clMnCardT0) picks MNLABEL_RENEW_CARD .. MNLABEL_HAVE_CARD.
 */

#include "game/FlowCountdown.h"
#include "game/GameIds.h"
#include "game/clMnLabel.h"
#include "game/types/clMnTaskManager.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/SafeDelete.h"
extern "C" const unsigned int kMnLabelResIds[MNLABEL_COUNT] = {
    RES_SEL_NEXT_ROUND_QUESTION, RES_SEL_NEXT_ROUND_QUESTION, RES_SEL_SAVE_WHERE, RES_SEL_SAVE_TIME,
    RES_SEL_ALLOW_JOIN, RES_SEL_CONTINUE, RES_TITLE_ENTER_NAME, RES_SEL_CHOOSE_CHARACTER, RES_SEL_CHOOSE_MODE,
    RES_SEL_DECIDE_ITEMS, RES_SEL_CHOOSE_ROUND, RES_SEL_CHOOSE_COURSE, RES_SEL_WHICH_CUP, RES_SEL_WHICH_STAGE,
    RES_SEL_WHICH_STAGE_RACE, RES_SEL_CHECK_CARD, RES_SEL_RENEW_CARD, RES_SEL_MAKE_CARD, RES_SEL_HAVE_CARD,
    RES_SEL_CHOOSE_ITEM_PACK, RES_SEL_CHOOSE_ITEMS, RES_TITLE_MARIO_COIN
};
extern "C" {
clMnTaskManager *g_labelTasks;
int g_labelLayer;
}

/* The title label task (vtable __vt__9clMnLabel). */
struct clMnLabel : clMnTaskInterface {
    std::auto_ptr<clMnTaskManager> list;
    int cur;
    int prev;
    int layer;
    std::auto_ptr<clFloatCounter> fade; /* set once, never read */
    std::auto_ptr<clFloatCounter> slideOut;
    std::auto_ptr<clFloatCounter> slideIn;
    std::auto_ptr<clFloatCounter> scale;
    clFloatCounter *bg; /* [2], set once, never read */
    clMnLabel(int cur_, int layer_, int id);
    ~clMnLabel();
    virtual void Finish();
    virtual void run();
    virtual void Draw();
};

static void HoldOne(clFloatCounter *c);
static void HoldZero(clFloatCounter *c);
static void StartFade(clFloatCounter *c);

void clMnLabelManager_Load(int layer) {
    if (g_labelTasks == 0) {
        g_labelTasks = new clMnTaskManager;
    }
    g_labelLayer = layer;
    PreloadResource(RES_SEL_MARIO_KART_GLOW);
    PreloadResource(RES_SEL_SPARKLE);
    PreloadResource(RES_SEL_NEXT_ROUND_QUESTION);
}

void clMnLabelManager_Free(void) {
    SAFE_DELETE(g_labelTasks);
    g_labelLayer = 0;
    ReleaseResource(RES_SEL_MARIO_KART_GLOW);
    ReleaseResource(RES_SEL_SPARKLE);
    ReleaseResource(RES_SEL_NEXT_ROUND_QUESTION);
}

int clMnLabel_Add(int cur) {
    if (g_labelTasks == 0) {
        return 0;
    }
    int layer = g_labelLayer;
    g_labelTasks->Add(new clMnLabel(cur, layer, 0), 2);
    return 1;
}

/* Switches the title to label sel, sliding the old one out. The range
 * check tests the old label, not sel (original_bugs.md); every caller
 * passes a valid label. */
int clMnLabel_Select(int sel) {
    if (g_labelTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_labelTasks->Find(0);
    if (t) {
        clMnLabel *c = dynamic_cast<clMnLabel *>(t);
        int next = 0;
        int old = c->cur;
        if (old > -1 && old < MNLABEL_COUNT) {
            next = sel;
        }
        c->prev = old;
        c->cur = next;
        if (c->prev != c->cur) {
            c->slideOut->Set(0.0f, 50.0f, 7);
            c->slideIn->Set(640.0f, 640.0f, 10);
            c->scale->Set(1.0f, 0.94f, 7);
        }
        return 1;
    }
    return 0;
}

void clMnLabelManager_Update(void) {
    if (g_labelTasks) {
        g_labelTasks->Update();
    }
}

void clMnLabelManager_Draw(void) {
    if (g_labelTasks) {
        g_labelTasks->Draw();
    }
}

clMnLabel::clMnLabel(int cur_, int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), cur(cur_), prev(cur_), layer(layer_),
      fade(new clFloatCounter), slideOut(new clFloatCounter), slideIn(new clFloatCounter),
      scale(new clFloatCounter) {
    if (g_ccClass != CCCLASS_50) {
        PreloadResource(RES_SEL_150CC_BAND);
    }
    bg = new clFloatCounter[2];
    bg->Set(320.0f, -320.0f, 480);
    bg[1].Set(960.0f, 320.0f, 480);
    StartFade(fade.get());
    HoldZero(slideOut.get());
    HoldZero(slideIn.get());
    HoldOne(scale.get());
}

clMnLabel::~clMnLabel() {
    if (g_ccClass != CCCLASS_50) {
        ReleaseResource(RES_SEL_150CC_BAND);
    }
    list->KillAll();
    delete[] bg;
}

void clMnLabel::Finish() { delete this; }

/* 1 to 0.6 over a second, for `fade`, which nothing reads; plain static,
 * generated before the ctor that inlines it. */
static void StartFade(clFloatCounter *c) { c->Set(1.0f, 0.6f, 60); }

/* The menu heading at the top. When the label changes, the old one swings 50 to
 * the right and slides out to the left (with a squash) while the new one slides
 * in from the right; the first label (kMnLabelResIds[0], the menu's starting
 * one) is drawn with alpha 0, so not seen. Note: the slide in jumps from -20
 * straight to -2 for its last step. */
void clMnLabel::run() {
    ResCtrl ctrl;
    int col = 0xFFFFFFFF; /* the first label is drawn with alpha 0 */
    if (cur == 0) {
        col = 0xFFFFFF00;
    }
    if (prev != cur) {
        int res = kMnLabelResIds[prev];
        float px = 284.0f + slideOut->Value();
        float s = scale->Value();
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(px, 60.0f);
        ctrl.SetScaleXY(s, 1.0f);
        if (prev == 0) {
            ctrl.SetColor(0xFFFFFF00);
        } else {
            ctrl.SetColor(0xFFFFFFFF);
        }
        ctrl.DrawOnce(layer);
        res = kMnLabelResIds[cur];
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(284.0f + slideIn->Value(), 60.0f);
        ctrl.SetColor(col);
        ctrl.DrawOnce(layer);
    } else {
        int res = kMnLabelResIds[cur];
        ctrl.Clear();
        ctrl.resId = res;
        ctrl.Show(284.0f, 60.0f);
        ctrl.SetColor(col);
        ctrl.DrawOnce(layer);
    }
    slideOut->Step();
    slideIn->Step();
    scale->Step();
    if (slideOut->Done()) {
        float reached = slideOut->Value();
        if (reached == 50.0f) {
            slideOut->Set(50.0f, -117.0f, 6);
            scale->Set(0.94f, 1.0f, 6);
        } else if (reached == -117.0f) {
            slideOut->Set(-117.0f, -309.0f, 4);
            HoldOne(scale.get());
        } else if (reached == -309.0f) {
            slideOut->Set(-309.0f, -640.0f, 3);
        } else if (reached == -640.0f) {
            slideOut->Set(-640.0f, -641.0f, 10);
        } else if (reached == -641.0f) {
            HoldZero(slideOut.get());
        }
    }
    if (slideIn->Done()) {
        float reached = slideIn->Value();
        if (reached == 640.0f) {
            slideIn->Set(640.0f, -20.0f, 15);
        } else if (reached == -20.0f) {
            slideIn->Set(-2.0f, 0.1f, 5);
        } else if (reached == 0.1f) {
            HoldZero(slideIn.get());
            prev = cur;
        }
    }
    list->Update();
}

void clMnLabel::Draw() { list->Draw(); }

static void HoldZero(clFloatCounter *c) { c->Set(0.0f, 0.0f, 1); }

/* Hold a counter at 1, or (HoldZero) at 0. Plain static: generated here, so 1.0
 * and 0.0 open the pool, then inlined into Update and the ctor. */
static void HoldOne(clFloatCounter *c) { c->Set(1.0f, 1.0f, 1); }
