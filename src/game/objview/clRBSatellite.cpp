/*
 * 0x8018E37C..0x8018E538: clRBSatellite, the satellites circling above the
 * Rainbow course: every child joint of the model is turned about Y by one
 * shared angle. The model is drawn elsewhere (Draw is clMapEffectParts's).
 *
 * One TU (was objview/fn_8018E37C.c, fn_8018E4B4.c and fn_8018E510.cpp),
 * compiled with -inline deferred: the definitions are in reverse address
 * order. It owns .rodata 0x80378078..0x803780C8, .data 0x80495E80..0x80495EA8
 * and .sdata 0x806CFC30..0x806CFC40; the compiler emits the class name,
 * RTTI, base list and vtable.
 */
#include "game/types/clMapEffectParts.h"
#include "game/JObjTree.h"
#include "game/types/HSD_JObj.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void __assert(char *, int, char *);
#include "sysdolphin/baselib/jobj.h"
}

#include "game/JObjMtxDirty.h"

static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y) {
    if (jobj == 0) {
        __assert("jobj.h", 0x2B8, "jobj");
    }
    if (jobj->flags & 0x20000) {
        __assert("jobj.h", 0x2B9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        JObj_SetMtxDirtyAsserted(jobj);
    }
}

#include "game/types/clRBSatellite.h"

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clRBSatellite::clRBSatellite(HSD_JObj *root) : root(root), angle(0.0f) {}

clRBSatellite::~clRBSatellite() {}

void clRBSatellite::Update() {
    HSD_JObj *j;
    angle += 0.005f;
    if (angle >= 6.2831855f) {
        angle -= 6.2831855f;
    }
    for (j = JObjChild(root); j != 0; j = JObjNext(j)) {
        HSD_JObjSetRotationY(j, angle);
    }
}
