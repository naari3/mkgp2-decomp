/* clPCFruit (0x8018CD68..0x8018D068): the fruits of the Pac-Man course
 * (PCA_anim_fruits.dat). Each child of PC_land_anim_fruits_joint turns 2
 * degrees about Y per frame and is drawn when its position is in view. */
#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void __assert(const char *, int, const char *);
#include "game/Cull_SphereInFrustum.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/Debug.h"
}
#include "game/types/clPCFruit.h"
#include "game/clNormal3D.h"
#include "game/JObjNav.h"


#include "game/JObjInline.h"

static inline void JObjAddRotationY(HSD_JObj *jobj, float z) {
    if (!jobj) {
        __assert("jobj.h", 0x41d, "jobj");
    }
    jobj->rotate.y += z;
    if (!(jobj->flags & 0x2000000)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

clPCFruit::clPCFruit() {
    DebugPrintf(" CreateMapEffect : clPCFruit\n");
    model = 0;
    joint = 0;
    model = new clNormal3D("PCA_anim_fruits.dat", 0);
    joint = model->ResolveJointByName("PC_land_anim_fruits_joint");
}
clPCFruit::~clPCFruit() {
    if (model != 0) {
        delete model;
    }
    DebugPrintf(" DeleteMapEffect : clPCFruit\n");
}
void clPCFruit::Update() {
    HSD_JObj *jobj;

    if (model == 0 || joint == 0) {
        return;
    }
    for (jobj = HSD_JObjGetChild(joint); jobj != 0; jobj = HSD_JObjGetNext(jobj)) {
        JObjAddRotationY(jobj, 0.034906585f);
    }
}
void clPCFruit::Draw() {
    HSD_JObj *jobj;
    Vec v;

    if (model == 0 || joint == 0) {
        return;
    }
    for (jobj = HSD_JObjGetChild(joint); jobj != 0; jobj = HSD_JObjGetNext(jobj)) {
        HSD_JObjGetTranslation(jobj, &v);
        if (Cull_SphereVisible(&v, 200.0f)) {
            model->RenderJObjEx(jobj, 7);
        }
    }
}
