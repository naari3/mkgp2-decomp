#ifndef GAME_JOBJEVALINLINE_H
#define GAME_JOBJEVALINLINE_H

/* The jobj.h matrix accessor (HSD_JObjGetMtxPtr, HSD_JObjSetupMatrix and
 * the dirty test) as inlines that keep out-of-line copies.
 * CourseEnvironment.cpp expands them until the inline depth runs out and
 * calls the rest. The copies' .text lands after the file's own under
 * -sym on, because the bodies come from a header. */

#include "game/JObjInline.h"

inline int JObj_NeedsEval(HSD_JObj *joint) { return HSD_JObjMtxIsDirty(joint); }

inline void JObj_EvalIfDirty(HSD_JObj *joint)
{
    if (!joint || !JObj_NeedsEval(joint)) return;
    HSD_JObjSetupMatrixSub(joint);
}

inline float (*JObj_EvalIfDirtyAndGetMtxPtr(HSD_JObj *joint))[4]
{
    if (!joint) __assert("jobj.h", 0x47C, "jobj");
    JObj_EvalIfDirty(joint);
    return joint->mtx;
}

#endif /* GAME_JOBJEVALINLINE_H */
