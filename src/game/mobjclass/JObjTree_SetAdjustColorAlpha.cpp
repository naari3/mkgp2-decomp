#include "game/types/HSD_MObj.h"

#include "game/types/HSD_DObj.h"

#include "game/types/HSD_JObj.h"

extern "C" {
extern unsigned char g_adjustColorMObjClass[];
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
int hsdObjIsDescendantOf(void *obj, void *info);
}

inline HSD_DObj *DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : 0;
}

inline HSD_MObj *DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}

inline void SetMObjFlag(HSD_MObj *mobj, unsigned char v) {
    if (hsdObjIsDescendantOf(mobj, g_adjustColorMObjClass)) {
        mobj->x23 = v;
    }
}

inline void SetJObjDObjsFlag(HSD_JObj *jobj, unsigned char v) {
    HSD_DObj *dobj;
    for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = DObjGetNext(dobj)) {
        SetMObjFlag(DObjGetMObj(dobj), v);
    }
}

extern "C" void JObjTree_SetAdjustColorAlpha(HSD_JObj *jobj, unsigned char v) {
    if (jobj == 0) {
        return;
    }
    SetJObjDObjsFlag(jobj, v);
    if (!(jobj->flags & 0x1000)) {
        for (jobj = jobj->child; jobj != 0; jobj = jobj->next) {
            JObjTree_SetAdjustColorAlpha(jobj, v);
        }
    }
}
