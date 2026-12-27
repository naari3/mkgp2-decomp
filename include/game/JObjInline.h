#ifndef GAME_JOBJINLINE_H
#define GAME_JOBJINLINE_H
/*
 * The sysdolphin jobj.h inlines the game uses, under their HSD names. The
 * assert lines ("jobj.h", 0x25D / 0x47C) are the original header's, as
 * the game's copies of the strings show.
 * Some TUs also assert the second pointer ("scale" 0x317, "translate"
 * 0x3aa / 0x3e5) and copy the vector whole; clCGameMR's calls match only
 * without those, so such TUs keep their own copies for now.
 * Include this only where they are used: every inline in a widely included
 * header shifts the @N numbers of the TUs that include it, and their data
 * keys with them (tools/data_key_check.py --write).
 */
#include "game/types/HSD_JObj.h"
#include "game/JObjNav.h"

#ifdef __cplusplus
extern "C" {
#endif
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
#ifdef __cplusplus
}
#endif
/* __assert must be declared before this point: the game's headers declare
 * it with and without const, and the two do not overload. */

static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned int flags;
    unsigned char dirty;
    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    flags = jobj->flags;
    dirty = 0;
    if (!(flags & JOBJ_USER_DEFINED_MTX) && (flags & JOBJ_MTX_DIRTY)) {
        dirty = 1;
    }
    return dirty;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (jobj != 0) {
        if (HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

/* The joint's matrix, brought up to date first. */
static inline float (*HSD_JObjGetMtxPtr(HSD_JObj *jobj))[4]
{
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx;
}

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj)
{
    if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void HSD_JObjSetRotation(HSD_JObj *jobj, Quat *q)
{
    if (!jobj) {
        __assert("jobj.h", 0x290, "jobj");
    }
    jobj->rotate.x = q->x;
    jobj->rotate.y = q->y;
    jobj->rotate.z = q->z;
    jobj->rotate.w = q->w;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjGetRotation(HSD_JObj *jobj, Quat *q)
{
    if (!jobj) {
        __assert("jobj.h", 0x2dd, "jobj");
    }
    q->x = jobj->rotate.x;
    q->y = jobj->rotate.y;
    q->z = jobj->rotate.z;
    q->w = jobj->rotate.w;
}

static inline void HSD_JObjSetScale(HSD_JObj *jobj, Vec *s)
{
    if (!jobj) {
        __assert("jobj.h", 0x316, "jobj");
    }
    jobj->scale.x = s->x;
    jobj->scale.y = s->y;
    jobj->scale.z = s->z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjGetScale(HSD_JObj *jobj, Vec *s)
{
    if (!jobj) {
        __assert("jobj.h", 0x351, "jobj");
    }
    s->x = jobj->scale.x;
    s->y = jobj->scale.y;
    s->z = jobj->scale.z;
}

static inline void HSD_JObjSetTranslate(HSD_JObj *jobj, Vec *t)
{
    if (!jobj) {
        __assert("jobj.h", 0x3a9, "jobj");
    }
    jobj->translate.x = t->x;
    jobj->translate.y = t->y;
    jobj->translate.z = t->z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjGetTranslation(HSD_JObj *jobj, Vec *t)
{
    if (!jobj) {
        __assert("jobj.h", 0x3e4, "jobj");
    }
    t->x = jobj->translate.x;
    t->y = jobj->translate.y;
    t->z = jobj->translate.z;
}

static inline void HSD_JObjSetRotationX(HSD_JObj *jobj, float x)
{
    if (!jobj) {
        __assert("jobj.h", 0x2a4, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2a5, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y)
{
    if (!jobj) {
        __assert("jobj.h", 0x2b8, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2b9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetRotationZ(HSD_JObj *jobj, float z)
{
    if (!jobj) {
        __assert("jobj.h", 0x2cc, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2cd, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScaleX(HSD_JObj *jobj, float x)
{
    if (!jobj) {
        __assert("jobj.h", 0x325, "jobj");
    }
    jobj->scale.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScaleY(HSD_JObj *jobj, float y)
{
    if (!jobj) {
        __assert("jobj.h", 0x333, "jobj");
    }
    jobj->scale.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScaleZ(HSD_JObj *jobj, float z)
{
    if (!jobj) {
        __assert("jobj.h", 0x341, "jobj");
    }
    jobj->scale.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslateX(HSD_JObj *jobj, float x)
{
    if (!jobj) {
        __assert("jobj.h", 0x3b8, "jobj");
    }
    jobj->translate.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y)
{
    if (!jobj) {
        __assert("jobj.h", 0x3c6, "jobj");
    }
    jobj->translate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslateZ(HSD_JObj *jobj, float z)
{
    if (!jobj) {
        __assert("jobj.h", 0x3d4, "jobj");
    }
    jobj->translate.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline float HSD_JObjGetTranslationX(HSD_JObj *jobj)
{
    if (!jobj) {
        __assert("jobj.h", 0x3f1, "jobj");
    }
    return jobj->translate.x;
}

static inline float HSD_JObjGetTranslationY(HSD_JObj *jobj)
{
    if (!jobj) {
        __assert("jobj.h", 0x3fd, "jobj");
    }
    return jobj->translate.y;
}

static inline float HSD_JObjGetTranslationZ(HSD_JObj *jobj)
{
    if (!jobj) {
        __assert("jobj.h", 0x409, "jobj");
    }
    return jobj->translate.z;
}

#endif /* GAME_JOBJINLINE_H */
