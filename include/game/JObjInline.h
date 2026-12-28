#ifndef GAME_JOBJINLINE_H
#define GAME_JOBJINLINE_H
/*
 * The sysdolphin jobj.h inlines the game uses, under their HSD names. The
 * assert lines ("jobj.h", 0x25D / 0x47C) are the original header's, as
 * the game's copies of the strings show.
 * Include this only where they are used: every inline in a widely included
 * header shifts the @N numbers of the TUs that include it, and their data
 * keys with them (tools/data_key_check.py --write).
 */
#include "game/types/HSD_JObj.h"
#include "game/JObjNav.h"

extern "C" {
#include "game/types/mtx_fns.h"
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
}
/* __assert must be declared before this point: the game's headers declare
 * it with and without const, and the two do not overload. */

/* HSD_ASSERT of sysdolphin's debug.h with jobj.h as the file. It is an
 * expression: with the address of a local as the condition the compiler
 * folds it before it makes the string, where an `if` leaves the string in the
 * unit's pool. That is why some units have "translate" or "scale" and
 * others do not. */
#define HSD_JOBJ_ASSERT(line, cond) ((cond) ? ((void)0) : __assert("jobj.h", line, #cond))

static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned int flags;
    unsigned char dirty;
    HSD_JOBJ_ASSERT(0x25D, jobj);
    flags = jobj->flags;
    dirty = 0;
    if (!(flags & JOBJ_USER_DEFINED_MTX) && (flags & JOBJ_MTX_DIRTY)) {
        dirty = 1;
    }
    return dirty;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x47C, jobj);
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

static inline void HSD_JObjSetRotation(HSD_JObj *jobj, Quat *rotate)
{
    HSD_JOBJ_ASSERT(0x290, jobj);
    HSD_JOBJ_ASSERT(0x291, rotate);
    jobj->rotate = *rotate;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjGetRotation(HSD_JObj *jobj, Quat *rotate)
{
    HSD_JOBJ_ASSERT(0x2dd, jobj);
    HSD_JOBJ_ASSERT(0x2de, rotate);
    *rotate = jobj->rotate;
}

static inline void HSD_JObjSetScale(HSD_JObj *jobj, const Vec *scale)
{
    HSD_JOBJ_ASSERT(0x316, jobj);
    HSD_JOBJ_ASSERT(0x317, scale);
    jobj->scale = *scale;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjGetScale(HSD_JObj *jobj, Vec *scale)
{
    HSD_JOBJ_ASSERT(0x351, jobj);
    HSD_JOBJ_ASSERT(0x352, scale);
    *scale = jobj->scale;
}

static inline void HSD_JObjSetTranslate(HSD_JObj *jobj, const Vec *translate)
{
    HSD_JOBJ_ASSERT(0x3a9, jobj);
    HSD_JOBJ_ASSERT(0x3aa, translate);
    jobj->translate = *translate;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjGetTranslation(HSD_JObj *jobj, Vec *translate)
{
    HSD_JOBJ_ASSERT(0x3e4, jobj);
    HSD_JOBJ_ASSERT(0x3e5, translate);
    *translate = jobj->translate;
}

static inline void HSD_JObjSetRotationX(HSD_JObj *jobj, float x)
{
    HSD_JOBJ_ASSERT(0x2a4, jobj);
    HSD_JOBJ_ASSERT(0x2a5, !(jobj->flags & JOBJ_USE_QUATERNION));
    jobj->rotate.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y)
{
    HSD_JOBJ_ASSERT(0x2b8, jobj);
    HSD_JOBJ_ASSERT(0x2b9, !(jobj->flags & JOBJ_USE_QUATERNION));
    jobj->rotate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetRotationZ(HSD_JObj *jobj, float z)
{
    HSD_JOBJ_ASSERT(0x2cc, jobj);
    HSD_JOBJ_ASSERT(0x2cd, !(jobj->flags & JOBJ_USE_QUATERNION));
    jobj->rotate.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScaleX(HSD_JObj *jobj, float x)
{
    HSD_JOBJ_ASSERT(0x325, jobj);
    jobj->scale.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScaleY(HSD_JObj *jobj, float y)
{
    HSD_JOBJ_ASSERT(0x333, jobj);
    jobj->scale.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScaleZ(HSD_JObj *jobj, float z)
{
    HSD_JOBJ_ASSERT(0x341, jobj);
    jobj->scale.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslateX(HSD_JObj *jobj, float x)
{
    HSD_JOBJ_ASSERT(0x3b8, jobj);
    jobj->translate.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y)
{
    HSD_JOBJ_ASSERT(0x3c6, jobj);
    jobj->translate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetTranslateZ(HSD_JObj *jobj, float z)
{
    HSD_JOBJ_ASSERT(0x3d4, jobj);
    jobj->translate.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline float HSD_JObjGetTranslationX(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x3f1, jobj);
    return jobj->translate.x;
}

static inline float HSD_JObjGetTranslationY(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x3fd, jobj);
    return jobj->translate.y;
}

static inline float HSD_JObjGetTranslationZ(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x409, jobj);
    return jobj->translate.z;
}

static inline float HSD_JObjGetRotationX(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x2ec, jobj);
    return jobj->rotate.x;
}

static inline float HSD_JObjGetRotationY(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x2fa, jobj);
    return jobj->rotate.y;
}

static inline float HSD_JObjGetRotationZ(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x308, jobj);
    return jobj->rotate.z;
}

static inline float HSD_JObjGetScaleX(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x383, jobj);
    return jobj->scale.x;
}

static inline float HSD_JObjGetScaleY(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x38f, jobj);
    return jobj->scale.y;
}

static inline float HSD_JObjGetScaleZ(HSD_JObj *jobj)
{
    HSD_JOBJ_ASSERT(0x39b, jobj);
    return jobj->scale.z;
}

static inline void HSD_JObjAddRotationY(HSD_JObj *jobj, float y)
{
    HSD_JOBJ_ASSERT(0x41d, jobj);
    jobj->rotate.y += y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjCopyMtx(HSD_JObj *jobj, float (*mtx)[4])
{
    HSD_JOBJ_ASSERT(0x495, jobj);
    HSD_JOBJ_ASSERT(0x496, mtx);
    PSMTXCopy(mtx, jobj->mtx);
}

static inline void HSD_JObjSetUserMtx(HSD_JObj *jobj, float (*mtx)[4]) {
    HSD_JObjCopyMtx(jobj, mtx);
    jobj->flags |= (JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT);
    HSD_JObjSetMtxDirty(jobj);
}

#endif /* GAME_JOBJINLINE_H */
