/* clKPCandle: course candle markers, 0x8016D79C..0x8016DA30.
 * Deferred generation puts the definitions in reverse address order.
 * RTTI, the base list and the virtual table are compiler generated.
 */
#include "game/types/Vec3f.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/clMapEffectParts.h"

#include "game/types/clKPCandle.h"

extern "C" {
void __assert(char *, int, char *);
#include "game/Cull_SphereInFrustum.h"
void Object_SetJObjPositionVec(struct clNormal3D *object, const struct Vec *position);
int Object_RenderJObjTree(struct clNormal3D *self, int mode);
int clNormal3D_Exec(struct clNormal3D *self);
void DebugPrintf(const char *, ...);
HSD_JObj *Archive_GetRootJObj(clNormal3D *);
void HSD_JObjClearFlagsAll(HSD_JObj *, int);
void HSD_JObjSetFlagsAll(HSD_JObj *, int);
int clNormal3D_SetAnimLoop(struct clNormal3D *self, float frame, struct clNormal3D *source, float speed, float loopFrame, float endFrame);
void Object_SetJObjScaleXYZ(clNormal3D *, float, float, float);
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
    HSD_JObjClearFlagsAll(Archive_GetRootJObj(model), JOBJ_BILLBOARD_MASK);
    HSD_JObjSetFlagsAll(Archive_GetRootJObj(model), JOBJ_VBILLBOARD);
    clNormal3D_SetAnimLoop(model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(model, 1.5f, 1.5f, 1.5f);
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
        clNormal3D_Exec(model);
    }
}

void clKPCandle::Draw() {
    HSD_JObj *jobj;
    Vec3f pos;

    if (model == 0) {
        return;
    }
    for (jobj = chain; jobj != 0; jobj = jobj->next) {
        HSD_JObjGetTranslation(jobj, &pos);
        pos.y += 8.0f;
        if (Cull_SphereVisible(&pos, 10.0f)) {
            Object_SetJObjPositionVec(model, &pos);
            Object_RenderJObjTree(model, 7);
        }
    }
}
