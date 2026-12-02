#ifndef GAME_JOBJEVALINLINE_H
#define GAME_JOBJEVALINLINE_H

/* sysdolphin jobj.h helpers that CourseEnvironment.cpp defines out of line;
 * their .text lands after the file's own under -sym on. */

static inline unsigned char NeedsEval(HSD_JObj *joint) {
    if (!joint) __assert(lbl_806D2684, 0x25D, lbl_806D268C);
    unsigned char dirty = 0;
    if (!(joint->flags & 0x800000) && (joint->flags & 0x40)) dirty = 1;
    return dirty;
}
extern "C" {
void *JObj_EvalIfDirtyAndGetMtxPtr(HSD_JObj *joint) {
    if (!joint) __assert(lbl_806D2684, 0x47C, lbl_806D268C);
    if (joint && NeedsEval(joint)) HSD_JObjSetupMatrixSub(joint);
    return (char *)joint + 0x44;
}
void JObj_EvalIfDirty(HSD_JObj *joint) {
    if (!joint || !NeedsEval(joint)) return;
    HSD_JObjSetupMatrixSub(joint);
}
int JObj_NeedsEval(HSD_JObj *joint) { return NeedsEval(joint); }
}

#endif /* GAME_JOBJEVALINLINE_H */
