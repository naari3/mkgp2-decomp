/*
 * clTimeupDisp: the "time up" logo task (resource RES_TIMEUP_LOGO) and the
 * clTimeupTime task it runs in a clCTaskManager.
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
 * clFloatCntScheduler (game/clFloatCntScheduler.h); their key
 * functions live elsewhere. The weak copies of clCntScheduleInterface's
 * table, record and destructor that the inline constructors pull in are
 * dropped by the linker (clFloatCntSchedule.cpp's are kept).
 */

/* clTimeupInterface leaves Finish/Update/Draw pure: its table holds null
 * slots, so the interfaces are declared with pure slots here. */
#include "game/types/clCTaskManager.h"
#include "game/FlowScene.h"
#include "game/clFloatCntScheduler.h"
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
    virtual void run();
    virtual void Draw();

    std::auto_ptr<clFloatCntSchedule> yKeys;
    std::auto_ptr<clFloatCntScheduler> yAnim;
    std::auto_ptr<clFloatCntSchedule> scaleXKeys;
    std::auto_ptr<clFloatCntScheduler> scaleXAnim;
    std::auto_ptr<clFloatCntSchedule> scaleYKeys;
    std::auto_ptr<clFloatCntScheduler> scaleYAnim;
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

/* The time-up word's motion: it drops from y -5 to 310 and bounces back to 280,
 * squashing and stretching as it lands, then stays for 90 frames. */
clTimeupTime::clTimeupTime(int layer_, int id_) : clTimeupInterface(layer_, id_) {
    yKeys.reset(new clFloatCntSchedule(11, -5.0f, 310.0f));
    yKeys->Append(8, 280.0f);
    yKeys->Append(7, 310.0f);
    yKeys->Append(0x5A, 310.0f);
    scaleXKeys.reset(new clFloatCntSchedule(11, 1.0f, 1.2f));
    scaleXKeys->Append(8, 0.8f);
    scaleXKeys->Append(7, 1.0f);
    scaleXKeys->Append(0x5A, 1.0f);
    scaleYKeys.reset(new clFloatCntSchedule(11, 1.0f, 0.6f));
    scaleYKeys->Append(8, 1.25f);
    scaleYKeys->Append(7, 1.0f);
    scaleYKeys->Append(0x5A, 1.0f);
    yAnim.reset(new clFloatCntScheduler(yKeys.get(), false));
    scaleXAnim.reset(new clFloatCntScheduler(scaleXKeys.get(), false));
    scaleYAnim.reset(new clFloatCntScheduler(scaleYKeys.get(), false));
}

/* The key function, in a file of its own: under -sym on its .text section
 * is created when it is generated, after clCTaskManager.h's. */
#include "src/game/clTimeupDisp_dtor.inc"

void clTimeupTime::Finish() { delete this; }

/* Draws "TIME UP" moving and stretching along its schedules; done when
 * the movement ends. */
void clTimeupTime::run() {
    ResCtrl rc;
    rc.resId = RES_TIMEUP_LOGO;
    rc.Show(320.0f, yAnim->tween->Value());
    rc.SetScaleXY(scaleXAnim->tween->Value(), scaleYAnim->tween->Value());
    rc.DrawOnce(layer);
    yAnim->Update();
    scaleXAnim->Update();
    scaleYAnim->Update();
    if (yAnim->Done()) {
        finishState = 1;
    }
}

void clTimeupTime::Draw() {}

clTimeupDisp::~clTimeupDisp() {}

clTimeupDisp *clTimeupDisp::Create(int layer, int id) { return new clTimeupDisp(layer, id); }

void clTimeupDisp::Preload() { PreloadResource(RES_TIMEUP_LOGO); }

void clTimeupDisp::Unload() { ReleaseResource(RES_TIMEUP_LOGO); }

void clTimeupDisp::Finish() { delete this; }

void clTimeupDisp::run() {
    if (list->Count() <= 0) {
        finishState = 1;
    }
    list->Update();
}

void clTimeupDisp::Draw() { list->Draw(); }
