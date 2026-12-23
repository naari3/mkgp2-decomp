#ifndef GAME_JOBJEVALINLINE_H
#define GAME_JOBJEVALINLINE_H

/* sysdolphin jobj.h helpers that CourseEnvironment.cpp defines out of line;
 * their .text lands after the file's own under -sym on. */

#include "game/JObjInline.h"

extern "C" {
void *JObj_EvalIfDirtyAndGetMtxPtr(HSD_JObj *joint) {
    if (!joint) __assert("jobj.h", 0x47C, "jobj");
    if (joint && HSD_JObjMtxIsDirty(joint)) HSD_JObjSetupMatrixSub(joint);
    return (char *)joint + 0x44;
}
void JObj_EvalIfDirty(HSD_JObj *joint) {
    if (!joint || !HSD_JObjMtxIsDirty(joint)) return;
    HSD_JObjSetupMatrixSub(joint);
}
int JObj_NeedsEval(HSD_JObj *joint) { return HSD_JObjMtxIsDirty(joint); }
}

#endif /* GAME_JOBJEVALINLINE_H */
