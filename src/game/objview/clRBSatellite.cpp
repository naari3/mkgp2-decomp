/*
 * 0x8018E37C..0x8018E538: clRBSatellite, the satellites circling above the
 * Rainbow course: every child joint of the model is turned about Y by one
 * shared angle. The model is drawn elsewhere (Draw is clMapEffectParts's).
 *
 * One TU (was objview/fn_8018E37C.c, fn_8018E4B4.c and fn_8018E510.cpp),
 * compiled with -inline deferred: the definitions are in reverse address
 * order. It owns .rodata 0x80378078..0x803780C8, .data 0x80495E80..0x80495EA8
 * and .sdata 0x806CFC30..0x806CFC40; the compiler emits the class name,
 * RTTI, base list and __vt__9clCGameKP.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"

extern "C" {
extern char lbl_806D9428[7];
extern char lbl_806D9430[5];
void __assert(char *, int, char *);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
}

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char clean;

    if (jobj == 0) {
        __assert(lbl_806D9428, 0x25D, lbl_806D9430);
    }
    flags = jobj->flags;
    clean = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        clean = 1;
    }
    if (!clean) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y) {
    if (jobj == 0) {
        __assert(lbl_806D9428, 0x2B8, lbl_806D9430);
    }
    if (jobj->flags & 0x20000) {
        __assert(lbl_806D9428, 0x2B9, (char *)"!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline HSD_JObj *HSD_JObjGetChild(HSD_JObj *jobj) {
    if (jobj == 0) return 0;
    return jobj->child;
}

static inline HSD_JObj *HSD_JObjGetNext(HSD_JObj *jobj) {
    if (jobj == 0) return 0;
    return jobj->next;
}

class clRBSatellite : public clMapEffectParts {
public:
    HSD_JObj *root;
    float angle;

    clRBSatellite(HSD_JObj *root);
    virtual ~clRBSatellite();
    virtual void Update();
};

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clRBSatellite::clRBSatellite(HSD_JObj *root) : root(root), angle(0.0f) {}

clRBSatellite::~clRBSatellite() {}

void clRBSatellite::Update() {
    HSD_JObj *j;
    angle += 0.005f;
    if (angle >= 6.2831855f) angle -= 6.2831855f;
    for (j = HSD_JObjGetChild(root); j != 0; j = HSD_JObjGetNext(j)) {
        HSD_JObjSetRotationY(j, angle);
    }
}
