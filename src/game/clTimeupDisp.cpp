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
 * functions live elsewhere, so this TU emits no tables or records for them.
 */

#define CLCTASKMANAGER_MEMBERS /* this unit generates Add and KillAll */
/* clTimeupInterface leaves Finish/Update/Draw pure: its table holds null
 * slots, so the interfaces are declared with pure slots here. */
#define CLYTASK_EMIT_VTABLES
#include "game/types/clCTaskManager.h"
#include "game/FlowScene.h"
#include "game/types/clFloatCntScheduler.h"

extern "C" {
extern const float lbl_806DACD8;
extern const float lbl_806DACDC;
extern const float lbl_806DACE0;
extern const float lbl_806DACE4;
extern const float lbl_806DACE8;
extern const float lbl_806DACEC;
extern const float lbl_806DACF0;
extern const float lbl_806DACF4;
extern const float lbl_806DACF8;
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void ReleaseResource(int);
void PreloadResource(int);
}

class clTimeupInterface : public clCTaskInterface {
public:
    clTimeupInterface(int layer_, int id_) : clCTaskInterface(id_), layer(layer_) {}
    virtual ~clTimeupInterface() {}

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

class clTimeupDisp : public clCTaskInterface {
public:
    clTimeupDisp(int layer_, int id_) : clCTaskInterface(id_), layer(layer_), list(new clCTaskManager) {
        clCTaskManager *l = list.p;
        l->Add(new clTimeupTime(layer_, 0), 0);
    }
    virtual ~clTimeupDisp();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    static void Unload();
    static void Preload();

    int layer;
    VHolder<clCTaskManager> list;
};

clTimeupTime::clTimeupTime(int layer_, int id_) : clTimeupInterface(layer_, id_) {
    key1.Reset(new clFloatCntSchedule(11, lbl_806DACE0, lbl_806DACE4));
    key1.p->Append(8, lbl_806DACE8);
    key1.p->Append(7, lbl_806DACE4);
    key1.p->Append(0x5A, lbl_806DACE4);
    key2.Reset(new clFloatCntSchedule(11, lbl_806DACDC, lbl_806DACEC));
    key2.p->Append(8, lbl_806DACF0);
    key2.p->Append(7, lbl_806DACDC);
    key2.p->Append(0x5A, lbl_806DACDC);
    key3.Reset(new clFloatCntSchedule(11, lbl_806DACDC, lbl_806DACF4));
    key3.p->Append(8, lbl_806DACF8);
    key3.p->Append(7, lbl_806DACDC);
    key3.p->Append(0x5A, lbl_806DACDC);
    seq1.Reset(new clFloatCntScheduler(key1.p, false));
    seq2.Reset(new clFloatCntScheduler(key2.p, false));
    seq3.Reset(new clFloatCntScheduler(key3.p, false));
}

/* The key function, in a file of its own: under -sym on its .text section
 * is created when it is generated, after clCTaskManager.h's. */
#include "src/game/clTimeupDisp_dtor.inc"

void clTimeupTime::Finish() {
    delete this;
}

void clTimeupTime::Update() {
    ResCtrl rc;
    rc.resId = 0x2AFA;
    rc.Show(lbl_806DACD8, seq1.p->tween.p->Value(), lbl_806DACDC);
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
