/* clKPCandle, 0x8016D79C..0x8016DA30: the candle flames of the Bowser
 * castle course. One looping billboard (candlefire.dat) is drawn 8 units
 * above each child of the course joint passed in, when it is in view.
 * Deferred generation puts the definitions in reverse address order.
 * RTTI, the base list and the virtual table are compiler generated.
 */
#include "sysdolphin/baselib/debug.h"
#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/clMapEffectParts.h"

#include "game/types/clKPCandle.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
#include "game/Cull_SphereInFrustum.h"
#include "game/clNormal3D.h"
#include "game/Debug.h"
#include "sysdolphin/baselib/jobj.h"
}

#include "game/JObjInline.h"

clKPCandle::clKPCandle(HSD_JObj *src) {
    DebugPrintf(" CreateMapEffect : clKPCandle\n");
    model = 0;
    chain = 0;
    model = new clNormal3D("candlefire.dat", 0);
    if (model == 0) {
        return;
    }
    HSD_JObjClearFlagsAll(model->GetRootJObj(), JOBJ_BILLBOARD_MASK);
    HSD_JObjSetFlagsAll(model->GetRootJObj(), JOBJ_VBILLBOARD);
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    model->SetJObjScaleXYZ(1.5f, 1.5f, 1.5f);
    chain = src == 0 ? 0 : src->child;
}

clKPCandle::~clKPCandle() {
    if (model) {
        delete model;
    }
    DebugPrintf(" DeleteMapEffect : clKPCandle\n");
}

void clKPCandle::Update() {
    if (model) {
        model->Exec();
    }
}

void clKPCandle::Draw() {
    HSD_JObj *jobj;
    Vec pos;

    if (model == 0) {
        return;
    }
    for (jobj = chain; jobj != 0; jobj = jobj->next) {
        HSD_JObjGetTranslation(jobj, &pos);
        pos.y += 8.0f;
        if (Cull_SphereVisible(&pos, 10.0f)) {
            model->SetJObjPositionVec(&pos);
            model->RenderJObjTree(7);
        }
    }
}
