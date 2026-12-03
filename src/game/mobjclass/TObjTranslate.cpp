/* Shift the texture matrices of one texture object, of a display-object
 * list, and of a whole joint tree.
 *
 * Built with -inline deferred, which lets a function inline callees defined
 * after it and emits the functions in reverse source order: the file reads
 * from JObjTranslateDObjs (0x80182E18) down to TObjTranslate (0x80182A5C). */
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_JObj.h"

extern "C" {
extern const float lbl_806D927C;
void PSMTXTrans(float m[3][4], float x, float y, float z);
void PSMTXConcat(float a[3][4], float b[3][4], float ab[3][4]);
HSD_TObj *HSD_MObjGetTObj(void *mobj);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);

void TObjTranslate(HSD_TObj *tobj, float x, float y);
void DObjsTranslate(HSD_DObj *dobj, float x, float y);
}

inline void *DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}

extern "C" void JObjTranslateDObjs(HSD_JObj *jobj, float x, float y) {
    if (jobj != 0) {
        DObjsTranslate(HSD_JObjGetDObj(jobj), x, y);
    }
}

extern "C" void JObjTree_TranslateTObjs(HSD_JObj *jobj, float x, float y) {
    if (jobj == 0) {
        return;
    }
    JObjTranslateDObjs(jobj, x, y);
    if (!(jobj->flags & 0x1000)) {
        for (jobj = jobj->child; jobj != 0; jobj = jobj->next) {
            JObjTree_TranslateTObjs(jobj, x, y);
        }
    }
}

extern "C" void DObjsTranslate(HSD_DObj *dobj, float x, float y) {
    for (; dobj != 0; dobj = dobj->next) {
        TObjTranslate(HSD_MObjGetTObj(DObjGetMObj(dobj)), x, y);
    }
}

extern "C" void TObjTranslate(HSD_TObj *tobj, float x, float y) {
    float m[3][4];
    if (tobj != 0) {
        PSMTXTrans(m, x, y, lbl_806D927C);
        PSMTXConcat(m, tobj->mtx, tobj->mtx);
    }
}
