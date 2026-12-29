/* clPCFruit (0x8018CD68..0x8018D068): the fruits of the Pac-Man course
 * (PCA_anim_fruits.dat). Each child of PC_land_anim_fruits_joint turns 2
 * degrees about Y per frame and is drawn when its position is in view. */
#include "sysdolphin/baselib/debug.h"
#include "game/DegToRad.h"
#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/Debug.h"
#include "game/types/clPCFruit.h"
#include "game/clNormal3D.h"
#include "game/JObjNav.h"
#include "game/JObjInline.h"
extern "C" {
#include "game/Cull_SphereInFrustum.h"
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
    if (model == 0 || joint == 0) {
        return;
    }
    for (HSD_JObj *jobj = HSD_JObjGetChild(joint); jobj != 0; jobj = HSD_JObjGetNext(jobj)) {
        HSD_JObjAddRotationY(jobj, MTXDegToRad(2.0f));
    }
}
void clPCFruit::Draw() {
    Vec v;

    if (model == 0 || joint == 0) {
        return;
    }
    for (HSD_JObj *jobj = HSD_JObjGetChild(joint); jobj != 0; jobj = HSD_JObjGetNext(jobj)) {
        HSD_JObjGetTranslation(jobj, &v);
        if (Cull_SphereVisible(&v, 200.0f)) {
            model->RenderJObjEx(jobj, 7);
        }
    }
}
