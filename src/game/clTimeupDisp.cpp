/*
 * clTimeupDisp (0x8020E2D8..0x8020F02C): the "time up" logo task (resource
 * 0x2AFA) and the clTimeupTime task it runs in a clCTaskManager.
 *
 * Real classes: the compiler emits the base lists, vtables and RTTI of
 * clTimeupDisp, clTimeupTime and clTimeupInterface, the weak
 * clYTaskManager<clCTaskInterface> table (804ECAC0) and the template members
 * KillAll/Add. Definitions are in reverse generation order (-inline
 * deferred). The code is not in generation order, but -sym on gives it:
 * each file's functions land in that file's .text section, sections in the
 * order they are created (this file, FlowScene.h, clCTaskManager.h, then
 * the included clTimeupDisp_dtor.inc with the key destructor;
 * docs/notes/rtti_classes.md, "clTimeupDisp").
 *
 * clTimeupTime's keyframes and schedulers are the real clFloatCntSchedule /
 * clFloatCntScheduler (game/types/clFloatCntScheduler.h); their key
 * functions live elsewhere. The weak copies of clCntScheduleInterface's
 * table, record and destructor that the inline constructors pull in are
 * dropped by the linker (clFloatCntSchedule.cpp's are kept).
 */

#define CLCTASKMANAGER_MEMBERS /* this unit generates Add and KillAll */
/* clTimeupInterface leaves Finish/Update/Draw pure: its table holds null
 * slots, so the interfaces are declared with pure slots here. */
#define CLYTASK_EMIT_VTABLES
#include "game/types/clCTaskManager.h"
#include "game/FlowScene.h"
#include "game/types/clFloatCntScheduler.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void ReleaseResource(int);
}

class clTimeupInterface : public clCTaskInterface {
public:
    clTimeupInterface(int layer_, int id_) : clCTaskInterface(id_), layer(layer_) {}
    virtual ~clTimeupInterface();

    int layer;
};

class clTimeupTime : public clTimeupInterface {
public:
    clTimeupTime(int layer_, int id_);
    virtual ~clTimeupTime();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();

    VHolder<clFloatCntSchedule> key1;
    VHolder<clFloatCntScheduler> seq1;
    VHolder<clFloatCntSchedule> key2;
    VHolder<clFloatCntScheduler> seq2;
    VHolder<clFloatCntSchedule> key3;
    VHolder<clFloatCntScheduler> seq3;
};

#include "game/types/clTimeupDisp.h"

inline clTimeupDisp::clTimeupDisp(int layer_, int id_) : clCTaskInterface(id_), layer(layer_), list(new clCTaskManager) {
    clCTaskManager *l = list.p;
    l->Add(new clTimeupTime(layer_, 0), 0);
}

/* Not inline: clTimeupInterface's key function, so its table, base list and
 * record are queued here, in front of clTimeupTime's. The default inliner
 * still expands it in ~clTimeupTime. */
clTimeupInterface::~clTimeupInterface() {
}

clTimeupTime::clTimeupTime(int layer_, int id_) : clTimeupInterface(layer_, id_) {
    key1.Reset(new clFloatCntSchedule(11, (-5.0f), 310.0f));
    key1.p->Append(8, 280.0f);
    key1.p->Append(7, 310.0f);
    key1.p->Append(0x5A, 310.0f);
    key2.Reset(new clFloatCntSchedule(11, 1.0f, 1.2f));
    key2.p->Append(8, 0.8f);
    key2.p->Append(7, 1.0f);
    key2.p->Append(0x5A, 1.0f);
    key3.Reset(new clFloatCntSchedule(11, 1.0f, 0.6f));
    key3.p->Append(8, 1.25f);
    key3.p->Append(7, 1.0f);
    key3.p->Append(0x5A, 1.0f);
    seq1.Reset(new clFloatCntScheduler(key1.p, false));
    seq2.Reset(new clFloatCntScheduler(key2.p, false));
    seq3.Reset(new clFloatCntScheduler(key3.p, false));
}

/* The key function, in a file of its own: under -sym on its .text section
 * is created when it is generated, after clCTaskManager.h's. */
#include "src/game/clTimeupDisp_dtor.inc"
#include "game/SpriteHandle.h"

void clTimeupTime::Finish() {
    delete this;
}

void clTimeupTime::Update() {
    ResCtrl rc;
    rc.resId = 0x2AFA;
    rc.Show(320.0f, seq1.p->tween.p->Value(), 1.0f);
    rc.SetScaleXY(seq2.p->tween.p->Value(), seq3.p->tween.p->Value());
    SpriteHandle_DrawOnce(&rc, layer);
    seq1.p->Update();
    seq2.p->Update();
    seq3.p->Update();
    if (seq1.p->Done()) {
        finishState = 1;
    }
}

void clTimeupTime::Draw() {
}

clTimeupDisp::~clTimeupDisp() {
}

extern "C" clTimeupDisp *clTimeupDisp_Create(int layer, int id) {
    return new clTimeupDisp(layer, id);
}

void clTimeupDisp::Preload() {
    PreloadResource(0x2AFA);
}

void clTimeupDisp::Unload() {
    ReleaseResource(0x2AFA);
}

void clTimeupDisp::Finish() {
    delete this;
}

void clTimeupDisp::Update() {
    if (list.p->Count() <= 0) {
        finishState = 1;
    }
    list.p->Update();
}

void clTimeupDisp::Draw() {
    list.p->Draw();
}
