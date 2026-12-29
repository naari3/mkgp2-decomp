/*
 * clTimeupDisp (0x8020E2D8..0x8020F02C): the "time up" logo task (resource
 * RES_TIMEUP_LOGO) and the clTimeupTime task it runs in a clCTaskManager.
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

/* clTimeupInterface leaves Finish/Update/Draw pure: its table holds null
 * slots, so the interfaces are declared with pure slots here. */
#include "game/types/clCTaskManager.h"
#include "game/FlowScene.h"
#include "game/types/clFloatCntScheduler.h"
#include "game/types/clTimeupDisp.h"
#include "game/SpriteHandle.h"
#include "game/GameIds.h"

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

    std::auto_ptr<clFloatCntSchedule> key1;
    std::auto_ptr<clFloatCntScheduler> seq1;
    std::auto_ptr<clFloatCntSchedule> key2;
    std::auto_ptr<clFloatCntScheduler> seq2;
    std::auto_ptr<clFloatCntSchedule> key3;
    std::auto_ptr<clFloatCntScheduler> seq3;
};

inline clTimeupDisp::clTimeupDisp(int layer_, int id_)
    : clCTaskInterface(id_), layer(layer_), list(new clCTaskManager) {
    clCTaskManager *l = list.get();
    l->Add(new clTimeupTime(layer_, 0), 0);
}

/* Not inline: clTimeupInterface's key function, so its table, base list and
 * record are queued here, in front of clTimeupTime's. The default inliner
 * still expands it in ~clTimeupTime. */
clTimeupInterface::~clTimeupInterface() {}

/* The time-up word's motion: key1 moves it from -5 to 310 with a bounce back
 * to 280, key2/key3 squash and stretch it as it lands, then all hold 90
 * frames. */
clTimeupTime::clTimeupTime(int layer_, int id_) : clTimeupInterface(layer_, id_) {
    key1.reset(new clFloatCntSchedule(11, -5.0f, 310.0f));
    key1->Append(8, 280.0f);
    key1->Append(7, 310.0f);
    key1->Append(0x5A, 310.0f);
    key2.reset(new clFloatCntSchedule(11, 1.0f, 1.2f));
    key2->Append(8, 0.8f);
    key2->Append(7, 1.0f);
    key2->Append(0x5A, 1.0f);
    key3.reset(new clFloatCntSchedule(11, 1.0f, 0.6f));
    key3->Append(8, 1.25f);
    key3->Append(7, 1.0f);
    key3->Append(0x5A, 1.0f);
    seq1.reset(new clFloatCntScheduler(key1.get(), false));
    seq2.reset(new clFloatCntScheduler(key2.get(), false));
    seq3.reset(new clFloatCntScheduler(key3.get(), false));
}

/* The key function, in a file of its own: under -sym on its .text section
 * is created when it is generated, after clCTaskManager.h's. */
#include "src/game/clTimeupDisp_dtor.inc"

void clTimeupTime::Finish() { delete this; }

/* Draws "TIME UP" moving and stretching along its schedules; done when
 * the movement ends. */
void clTimeupTime::Update() {
    ResCtrl rc;
    rc.resId = RES_TIMEUP_LOGO;
    rc.Show(320.0f, seq1->tween->Value());
    rc.SetScaleXY(seq2->tween->Value(), seq3->tween->Value());
    rc.DrawOnce(layer);
    seq1->Update();
    seq2->Update();
    seq3->Update();
    if (seq1->Done()) {
        finishState = 1;
    }
}

void clTimeupTime::Draw() {}

clTimeupDisp::~clTimeupDisp() {}

clTimeupDisp *clTimeupDisp::Create(int layer, int id) { return new clTimeupDisp(layer, id); }

void clTimeupDisp::Preload() { PreloadResource(RES_TIMEUP_LOGO); }

void clTimeupDisp::Unload() { ReleaseResource(RES_TIMEUP_LOGO); }

void clTimeupDisp::Finish() { delete this; }

void clTimeupDisp::Update() {
    if (list->Count() <= 0) {
        finishState = 1;
    }
    list->Update();
}

void clTimeupDisp::Draw() { list->Draw(); }
