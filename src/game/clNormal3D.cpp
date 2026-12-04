/* clNormal3D: a model loaded from a .dat archive, 0x80030D24..0x80034A3C.
 * One file: its float and short-string pool (.sdata2 0x806D2340..0x806D2380)
 * and its strings (.rodata 0x802E9780..0x802E9800) come out in the target's
 * order only when every function below is compiled together. The
 * "---- name ----" lines are the units this was split into before
 * 2026-12-04. */
#include "game/types/HSD_JObj.h"
#include "game/types/AnimRow.h"
#include "game/types/clNormal3D.h"
#include "game/types/TObjView.h"
#include "game/types/MObjView.h"
#include "game/types/DObjView.h"
#include "game/types/Quat.h"
#include "game/types/ScopedTimer.h"
#include "game/types/size_t.h"
#include "game/types/Vec3.h"

/* ---- LinkedNode_GetField10_OrFallback.c ---- */
extern "C" {
/* LinkedNode_GetField10_OrFallback: the first child of `target`, or of the
 * model's root joint (at 0x2C of the model object) when target is null. */

HSD_JObj *LinkedNode_GetField10_OrFallback(clNormal3D *self, HSD_JObj *target)
{
    if (target == 0) {
        target = self->root;
    }
    if (target == 0) {
        return 0;
    }
    return target->child;
}
}

/* ---- Object.c ---- */
extern "C" {
/* ---- clNormal3D_Tree.c ---- */
/* JObj tree walkers for clNormal3D, 0x80030D48..0x80031408: texture matrix
 * offset and recursive render-mode flag set. */
typedef float Mtx[3][4];







DObjView *HSD_JObjGetDObj(HSD_JObj *jobj);
extern unsigned int HSD_JObjGetFlags(void *);
TObjView *HSD_MObjGetTObj(MObjView *mobj);
TObjView *HSD_TObjGetNext(TObjView *tobj);
void PSMTXTrans(Mtx m, float x, float y, float z);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
HSD_JObj *JObj_GetNext(HSD_JObj *jobj);
HSD_JObj *JObj_GetChild(HSD_JObj *jobj);
DObjView *DObj_GetNext(DObjView *dobj);

static inline HSD_JObj *jobj_next(HSD_JObj *jobj) {
    if (jobj == 0) {
        return 0;
    }
    return jobj->next;
}

static inline HSD_JObj *jobj_child(HSD_JObj *jobj) {
    if (jobj == 0) {
        return 0;
    }
    return jobj->child;
}

static inline DObjView *dobj_next(DObjView *dobj) {
    DObjView *n;
    if (dobj != 0) {
        n = dobj->next;
    } else {
        n = 0;
    }
    return n;
}

static inline MObjView *dobj_mobj(DObjView *dobj) {
    if (dobj != 0) {
        return dobj->mobj;
    }
    return 0;
}


void JObjTree_TranslateAndMul(clNormal3D *self, float x, float y, HSD_JObj *jobj)
{
    if (!self->enabled) {
        return;
    }
    if (jobj != 0) {
        Mtx m;
        DObjView *dobj = HSD_JObjGetDObj(jobj);

        PSMTXTrans(m, x, y, 0.0f);
        for (; dobj != 0; dobj = dobj_next(dobj)) {
            MObjView *mobj = dobj_mobj(dobj);
            if (mobj != 0) {
                TObjView *tobj;
                for (tobj = HSD_MObjGetTObj(mobj); tobj != 0; tobj = HSD_TObjGetNext(tobj)) {
                    if ((tobj->flags & 0xF) == 0) {
                        PSMTXConcat(m, tobj->mtx, tobj->mtx);
                    }
                }
            }
        }
        if (!(HSD_JObjGetFlags(jobj) & 0x1000) && jobj_child(jobj) != 0) {
            JObjTree_TranslateAndMul(self, x, y, jobj_child(jobj));
        }
        if (jobj_next(jobj) != 0) {
            JObjTree_TranslateAndMul(self, x, y, jobj_next(jobj));
        }
    } else {
        int i;
        for (i = 0; i < self->count; i++) {
            Mtx m;
            DObjView *dobj = HSD_JObjGetDObj(self->table[i]);

            PSMTXTrans(m, x, y, 0.0f);
            for (; dobj != 0; dobj = dobj_next(dobj)) {
                MObjView *mobj = dobj_mobj(dobj);
                if (mobj != 0) {
                    TObjView *tobj;
                    for (tobj = HSD_MObjGetTObj(mobj); tobj != 0; tobj = HSD_TObjGetNext(tobj)) {
                        if ((tobj->flags & 0xF) == 0) {
                            PSMTXConcat(m, tobj->mtx, tobj->mtx);
                        }
                    }
                }
            }
        }
    }
}

void clNormal3D_SetFlags(clNormal3D *self, unsigned int flags, HSD_JObj *jobj);

/* Third level: the target calls the out-of-line accessors here. */
static inline void SetFlags_L3(clNormal3D *self, unsigned int flags, HSD_JObj *jobj)
{
    DObjView *dobj;

    if (jobj == 0) {
        jobj = self->root;
    }
    for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = DObj_GetNext(dobj)) {
        dobj->mobj->rendermode |= flags;
    }
    if (!(HSD_JObjGetFlags(jobj) & 0x1000) && JObj_GetChild(jobj) != 0) {
        clNormal3D_SetFlags(self, flags, JObj_GetChild(jobj));
    }
    if (JObj_GetNext(jobj) != 0) {
        clNormal3D_SetFlags(self, flags, JObj_GetNext(jobj));
    }
}

static inline void SetFlags_L2(clNormal3D *self, unsigned int flags, HSD_JObj *jobj)
{
    DObjView *dobj;

    if (jobj == 0) {
        jobj = self->root;
    }
    for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = dobj_next(dobj)) {
        dobj->mobj->rendermode |= flags;
    }
    if (!(HSD_JObjGetFlags(jobj) & 0x1000) && jobj_child(jobj) != 0) {
        SetFlags_L3(self, flags, JObj_GetChild(jobj));
    }
    if (jobj_next(jobj) != 0) {
        SetFlags_L3(self, flags, JObj_GetNext(jobj));
    }
}

void clNormal3D_SetFlags(clNormal3D *self, unsigned int flags, HSD_JObj *jobj)
{
    DObjView *dobj;

    if (jobj == 0) {
        jobj = self->root;
    }
    for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = dobj_next(dobj)) {
        dobj->mobj->rendermode |= flags;
    }
    if (!(HSD_JObjGetFlags(jobj) & 0x1000) && jobj_child(jobj) != 0) {
        SetFlags_L2(self, flags, jobj_child(jobj));
    }
    if (jobj_next(jobj) != 0) {
        SetFlags_L2(self, flags, jobj_next(jobj));
    }
}

/* ---- Object_Color.c ---- */

extern void MJObj_SetColorRGBA_Float(void *model, float r, float g, float b, float a);


void Object_SetColorRGBA(clNormal3D *obj, void *model, float r, float g, float b, float a) {
    if (obj->colorR != r || obj->colorG != g || obj->colorB != b || obj->colorA != a) {
        obj->colorR = r;
        obj->colorG = g;
        obj->colorB = b;
        obj->colorA = a;
        if (model == 0) {
            model = obj->model ? obj->model : obj->root;
        }
        MJObj_SetColorRGBA_Float(model, r, g, b, a);
    }
}

void Object_SetColorAlphaOnly(clNormal3D *obj, float a, void *model) {
    if (model == 0) {
        model = obj->model ? obj->model : obj->root;
    }
    if (1.0f != obj->colorR || 1.0f != obj->colorG || 1.0f != obj->colorB || obj->colorA != a) {
        obj->colorR = 1.0f;
        obj->colorG = 1.0f;
        obj->colorB = 1.0f;
        obj->colorA = a;
        MJObj_SetColorRGBA_Float(model, 1.0f, 1.0f, 1.0f, a);
    }
}

/* ---- JObj_SetScale.c ---- */

extern void __assert(char *, int, char *);
extern void HSD_JObjSetMtxDirtySub(HSD_JObj *);

static inline void set_mtx_dirty(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char skip;

    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x25D, "jobj");
        }
        flags = jobj->flags;
        skip = 0;
        if (!(flags & 0x00800000) && (flags & 0x40)) {
            skip = 1;
        }
        if (!skip) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

static inline void set_scale_x(HSD_JObj *jobj, float x) {
    if (jobj == 0) {
        __assert("jobj.h", 0x325, "jobj");
    }
    jobj->scale.x = x;
    set_mtx_dirty(jobj);
}

static inline void set_scale_y(HSD_JObj *jobj, float y) {
    if (jobj == 0) {
        __assert("jobj.h", 0x333, "jobj");
    }
    jobj->scale.y = y;
    set_mtx_dirty(jobj);
}

static inline void set_scale_z(HSD_JObj *jobj, float z) {
    if (jobj == 0) {
        __assert("jobj.h", 0x341, "jobj");
    }
    jobj->scale.z = z;
    set_mtx_dirty(jobj);
}

void JObj_SetScale(void *object, HSD_JObj *jobj, float x, float y, float z) {
    if (jobj != 0) {
        set_scale_x(jobj, x);
        set_scale_y(jobj, y);
        set_scale_z(jobj, z);
    }
}

/* ---- JObj_Visibility.c ---- */
/* JObj_Show / JObj_Hide
 *
 * 0x800316B8 (size 0x30) and 0x800316E8 (size 0x30). Conditional tail-call
 * wrappers around HSD_JObj show/hide implementations.
 *
 * Calling convention quirk: r3 (first arg) is passed in but unused, and the
 * callee is invoked with the JObj pointer in r3 and flags in r4. To reproduce
 * this CW codegen, declare a leading unused argument so the parameters land in
 * r4 / r5 and CW emits the mr r3,r4 / mr r4,r5 shift before the bl.
 *
 * Both fns have extab/extabindex entries with the "Large Frame: Yes" flag, so
 * emit via #pragma exceptions on / reset.
 */

extern void HSD_JObjClearFlagsAll(void *jobj, unsigned int flags);
extern void HSD_JObjSetFlagsAll(void *jobj, unsigned int flags);

void JObj_Show(void *unused, void *jobj, unsigned int flags) {
    if (jobj != 0) {
        HSD_JObjClearFlagsAll(jobj, flags);
    }
}

void JObj_Hide(void *unused, void *jobj, unsigned int flags) {
    if (jobj != 0) {
        HSD_JObjSetFlagsAll(jobj, flags);
    }
}

/* ---- Object_JObjUpdate.c ---- */
/* Small Object wrappers around the HSD_JObj flag update helpers. */


void Object_JObjUpdate_be4(clNormal3D *object, unsigned int flags) {
    if (object->root != 0) {
        HSD_JObjClearFlagsAll(object->root, flags);
    }
}

void Object_JObjUpdate_870(clNormal3D *object, unsigned int flags) {
    if (object->root != 0) {
        HSD_JObjSetFlagsAll(object->root, flags);
    }
}

/* ---- JObj_SetRotationQuat.c ---- */




static inline void update_matrix(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char skip;

    flags = jobj->flags;
    skip = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        skip = 1;
    }
    if (!skip) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

void JObj_SetRotationQuat(clNormal3D *object, float x, float y, float z) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        Quat quat = { 0.0f, 0.0f, 0.0f, 0.0f };

        quat.x = x;
        quat.y = y;
        quat.z = z;
        if (jobj == 0) {
            __assert("jobj.h", 0x290, "jobj");
        }
        jobj->rotate.x = quat.x;
        jobj->rotate.y = quat.y;
        jobj->rotate.z = quat.z;
        jobj->rotate.w = quat.w;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

/* ---- Object_SetJObjRotation.c ---- */



void Object_SetJObjRotationZ(clNormal3D *object, float rotation) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x2CC, "jobj");
        }
        if (jobj->flags & 0x00020000) {
            __assert("jobj.h", 0x2CD, "!(jobj->flags & JOBJ_USE_QUATERNION)");
        }
        jobj->rotate.z = rotation;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjRotationY(clNormal3D *object, float rotation) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x2B8, "jobj");
        }
        if (jobj->flags & 0x00020000) {
            __assert("jobj.h", 0x2B9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
        }
        jobj->rotate.y = rotation;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjRotationX(clNormal3D *object, float rotation) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x2A4, "jobj");
        }
        if (jobj->flags & 0x00020000) {
            __assert("jobj.h", 0x2A5, "!(jobj->flags & JOBJ_USE_QUATERNION)");
        }
        jobj->rotate.x = rotation;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjScaleXYZ(clNormal3D *object, float scale_x, float scale_y,
                            float scale_z) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x316, "jobj");
        }
        jobj->scale.x = scale_x;
        jobj->scale.y = scale_y;
        jobj->scale.z = scale_z;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjScaleVec(clNormal3D *object, float *scale) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x316, "jobj");
        }
        if (scale == 0) {
            __assert("jobj.h", 0x317, "scale");
        }
        jobj->scale.x = scale[0];
        jobj->scale.y = scale[1];
        jobj->scale.z = scale[2];
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjField40(clNormal3D *object, float value) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x3D4, "jobj");
        }
        jobj->translate.z = value;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjPositionY(clNormal3D *object, float position) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x3C6, "jobj");
        }
        jobj->translate.y = position;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjPositionX(clNormal3D *object, float position) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x3B8, "jobj");
        }
        jobj->translate.x = position;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjPositionXYZ(clNormal3D *object, float position_x,
                               float position_y, float position_z) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x3A9, "jobj");
        }
        jobj->translate.x = position_x;
        jobj->translate.y = position_y;
        jobj->translate.z = position_z;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

/* ---- Object_GetJObjRotation.c ---- */



void Object_SetJObjPositionVec(clNormal3D *object, float *position) {
    HSD_JObj *jobj = object->root;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x3A9, "jobj");
        }
        if (position == 0) {
            __assert("jobj.h", 0x3AA, "translate");
        }
        jobj->translate.x = position[0];
        jobj->translate.y = position[1];
        jobj->translate.z = position[2];
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert("jobj.h", 0x25D, "jobj");
            }
            update_matrix(jobj);
        }
    }
}

float Object_GetJObjRotationZ(clNormal3D *object) {
    HSD_JObj *jobj = object->root;

    if (jobj == 0) {
        return 0.0f;
    }
    if (jobj == 0) {
        __assert("jobj.h", 0x308, "jobj");
    }
    return jobj->rotate.z;
}

float Object_GetJObjRotationY(clNormal3D *object) {
    HSD_JObj *jobj = object->root;

    if (jobj == 0) {
        return 0.0f;
    }
    if (jobj == 0) {
        __assert("jobj.h", 0x2FA, "jobj");
    }
    return jobj->rotate.y;
}

float Object_GetJObjRotationX(clNormal3D *object) {
    HSD_JObj *jobj = object->root;

    if (jobj == 0) {
        return 0.0f;
    }
    if (jobj == 0) {
        __assert("jobj.h", 0x2EC, "jobj");
    }
    return jobj->rotate.x;
}

/* ---- Object_SetByte48.c ---- */

void Object_SetByte48(clNormal3D *object, unsigned char value)
{
    object->enabled = value;
}

/* ---- Object_GetJObjPositionVec.c ---- */


extern void HSD_MtxGetTranslate(void *, float *);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *);

static inline unsigned char mtx_is_dirty(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char dirty;

    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    flags = jobj->flags;
    dirty = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        dirty = 1;
    }
    return dirty;
}

int Object_GetJObjPositionVec(clNormal3D *object, float *position) {
    HSD_JObj *jobj = object->root;

    if (jobj == 0) {
        return 0;
    }
    if (object->mtx_18 != 0) {
        HSD_MtxGetTranslate(object->mtx_18, position);
    } else {
        if (jobj == 0) {
            __assert("jobj.h", 0x3E4, "jobj");
        }
        if (position == 0) {
            __assert("jobj.h", 0x3E5, "translate");
        }
        position[0] = jobj->translate.x;
        position[1] = jobj->translate.y;
        position[2] = jobj->translate.z;
    }
    return 1;
}

void *Object_GetJObjLocalMatrix(clNormal3D *object) {
    HSD_JObj *jobj = object->root;

    if (jobj == 0) {
        return 0;
    }
    if (object->mtx_18 != 0) {
        return object->mtx_18;
    }
    if (jobj == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (jobj != 0 && mtx_is_dirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
    return jobj->mtx;
}

int Object_SetField14_IfValid(clNormal3D *object, float end_frame) {
    if (object->root == 0) {
        return 0;
    }
    if (object->frame < 0.0f) {
        return 0;
    }
    if (end_frame < 0.0f) {
        return 0;
    }
    object->x = end_frame;
    return 1;
}

int Object_SetField8_AndDirty(clNormal3D *object, float frame) {
    if (object->root == 0) {
        return 0;
    }
    if (object->frame < 0.0f) {
        return 0;
    }
    if (frame < 0.0f) {
        return 0;
    }
    object->changed = 1;
    object->frame = frame;
    return 1;
}

float Object_GetField8(clNormal3D *object) {
    float frame;

    if (object->root == 0) {
        return 0.0f;
    }
    frame = object->frame;
    if (frame < 0.0f) {
        return 0.0f;
    }
    return frame;
}

/* ---- ObjectTree_BlendOrCopy.c ---- */
/* ObjectTree_BlendOrCopy (0x800322F8): walk two (or three) parallel JObj
 * trees, blending the transforms of src/dst with blend (quaternion lerp)
 * or copying src's rotation/scale/position onto dst.
 *
 * Object_CopyFieldsRotPosScale is an inline function: MWCC inlines it into
 * the top level, inlines the self-recursive call once, and leaves the copy
 * inside that inlined level as a real call. Its out-of-line copy is emitted
 * at the next top-level declaration after the function that needs it, so
 * everything ObjectTree_BlendOrCopy_Timed needs is declared in front of it
 * and the copy lands behind _Timed (0x8003267C), as in the target. */

extern void ObjectTree_BlendQuatLerp(void *object, HSD_JObj *src, HSD_JObj *dst,
                                     HSD_JObj *blend, float weight);
/* ---- ObjectTree_BlendOrCopy_Timed.c ---- */
/* Timed blend/copy and the inlined HSD JObj matrix-dirty guard.
 * Automatic EH references the canonical cross-TU ScopedTimer destructor;
 * the compiler's weak destructor copy is discarded by the linker. */
extern "C" {
void ObjectTree_BlendOrCopy_Timed(void *object, HSD_JObj *source, HSD_JObj *destination, float weight, HSD_JObj *blend);
void ObjectTree_BlendOrCopy(void *object, HSD_JObj *src, HSD_JObj *dst, HSD_JObj *blend, float weight);
}


static inline unsigned char JObj_IsMatrixIndependent(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    return !(jobj->flags & 0x00800000) && (jobj->flags & 0x40);
}

static inline void JObj_RequestMatrixDirty(HSD_JObj *jobj)
{
    if (jobj != 0) {
        if (!JObj_IsMatrixIndependent(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}
extern "C" inline void Object_CopyFieldsRotPosScale(void *object, HSD_JObj *src, HSD_JObj *dst)
{
    dst->translate.x = src->translate.x;
    dst->translate.y = src->translate.y;
    dst->translate.z = src->translate.z;
    dst->rotate.x = src->rotate.x;
    dst->rotate.y = src->rotate.y;
    dst->rotate.z = src->rotate.z;
    dst->rotate.w = src->rotate.w;
    dst->scale.x = src->scale.x;
    dst->scale.y = src->scale.y;
    dst->scale.z = src->scale.z;
}

extern "C" void ObjectTree_BlendOrCopy(void *object, HSD_JObj *src, HSD_JObj *dst,
                            HSD_JObj *blend, float weight)
{
    HSD_JObj *s;
    HSD_JObj *d;
    HSD_JObj *b;

    if (src == 0 || dst == 0) {
        return;
    }
    if (blend != 0) {
        ObjectTree_BlendQuatLerp(object, src, dst, blend, weight);
    } else {
        Object_CopyFieldsRotPosScale(object, src, dst);
    }
    if (HSD_JObjGetFlags(src) & 0x1000) {
        return;
    }
    if (blend != 0) {
        for (s = src->child, d = dst->child, b = blend->child; s != 0;
             s = s->next, d = d->next, b = b->next) {
            ObjectTree_BlendOrCopy(object, s, d, b, weight);
        }
    } else {
        for (s = src->child, d = dst->child; s != 0; s = s->next, d = d->next) {
            ObjectTree_BlendOrCopy(object, s, d, 0, 0.0f);
        }
    }
}

extern "C" void ObjectTree_BlendOrCopy_Timed(void *object, HSD_JObj *source, HSD_JObj *destination, float weight, HSD_JObj *blend)
{
    ScopedTimer timer(9);
    ObjectTree_BlendOrCopy(object, source, destination, blend, weight);
    if (blend != 0 && !(blend->flags & 0x02000000)) {
        JObj_RequestMatrixDirty(blend);
    }
}
#ifdef __MWERKS__
#endif

/* ---- ObjectTree_BlendQuatLerp.c ---- */
/* ObjectTree_BlendQuatLerp (0x800326D0): blend two JObj transforms into a
 * third one.  Position and scale are linearly interpolated; the rotation is
 * lerped along the shorter arc (src's quaternion is compared against dst's
 * and dst's is negated when the sum is shorter than the difference). */

extern void PSQUATAdd(const Quat *p, const Quat *q, Quat *r);
extern void PSQUATSubtract(const Quat *p, const Quat *q, Quat *r);
extern float PSQUATDotProduct(const Quat *p, const Quat *q);
extern void C_QUATLerp(const Quat *p, const Quat *q, Quat *r, float t);

static inline void HSD_JObjGetRotation(HSD_JObj *jobj, Quat *quat)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x2DD, "jobj");
    }
    quat->x = jobj->rotate.x;
    quat->y = jobj->rotate.y;
    quat->z = jobj->rotate.z;
    quat->w = jobj->rotate.w;
}

void ObjectTree_BlendQuatLerp(void *object, HSD_JObj *src, HSD_JObj *dst,
                              HSD_JObj *blend, float weight)
{
    Quat q0;
    Quat q1;
    Quat tmp;
    float diff;

    blend->translate.x = src->translate.x * (1.0f - weight) + dst->translate.x * weight;
    blend->translate.y = src->translate.y * (1.0f - weight) + dst->translate.y * weight;
    blend->translate.z = src->translate.z * (1.0f - weight) + dst->translate.z * weight;
    blend->scale.x = src->scale.x * (1.0f - weight) + dst->scale.x * weight;
    blend->scale.y = src->scale.y * (1.0f - weight) + dst->scale.y * weight;
    blend->scale.z = src->scale.z * (1.0f - weight) + dst->scale.z * weight;

    HSD_JObjGetRotation(src, &q0);
    HSD_JObjGetRotation(dst, &q1);
    PSQUATSubtract(&q0, &q1, &tmp);
    diff = PSQUATDotProduct(&tmp, &tmp);
    PSQUATAdd(&q0, &q1, &tmp);
    if (diff > PSQUATDotProduct(&tmp, &tmp)) {
        q1.x = -q1.x;
        q1.y = -q1.y;
        q1.z = -q1.z;
        q1.w = -q1.w;
    }
    C_QUATLerp(&q0, &q1, &blend->rotate, weight);
}

/* ---- clNormal3D.c ---- */

int clNormal3D_CountJObjs(clNormal3D *self, HSD_JObj *jobj, int count)
{
    HSD_JObj *child;

    if (jobj != 0) {
        count++;
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != 0; child = child->next) {
                count = clNormal3D_CountJObjs(self, child, count);
            }
        }
    }
    return count;
}

/* ---- Object_SetField8_10_14.c ---- */


/* 0x80032A70: set three float fields if the object is bound and a >= min. */
int Object_SetField8_10_14(clNormal3D *obj, float a, float b, float c)
{
    if (obj->root == 0) {
        return 0;
    }
    if (a < 0.0f) {
        return 0;
    }
    obj->frame = a;
    obj->x = b;
    obj->z = c;
    return 1;
}


/* ---- clNormal3D_Exec ---- */
/* clNormal3D_Exec (0x80032AAC): per-frame update of a clNormal3D model.
 * Advances and loops the animation frame, then requests and runs the
 * joint/material/shape animation under the profiler timers. When the
 * rotations were converted to quaternions (see Object_DriveAnimAndSkin),
 * the saved rotations are restored first and converted again afterwards. */
typedef void (*AnimCallback)(void);
extern "C" {
unsigned long OSGetTick(void);
void Profiler_RecordFrame(int, float);
void HSD_JObjAddAnimAll(HSD_JObj *, void *, void *, void *);
void HSD_JObjReqAnimByFlags(HSD_JObj *, unsigned int, float);
void HSD_AObjInitEndCallBack(void);
void HSD_AObjInvokeCallBacks(void);
void HSD_AObjInterpretAnim(void *, HSD_JObj *, AnimCallback);
void HSD_DObjAnimAll(void *);
void HSD_JObjCheckDepend(HSD_JObj *);
}
static inline void *First(void **list) { if (list == 0) return 0; return list[0]; }
static inline void Attach(clNormal3D *self, AnimRow *row) {
    void *joint = First(row->joint);
    void *material = First(row->material);
    void *shape = First(row->shape);
    HSD_JObjAddAnimAll(self->root, joint, material, shape);
}
static inline void Request(clNormal3D *self, clNormal3D *source) {
    int count;
    int i;
    HSD_JObj **cursor;
    float frame;
    cursor = self->table;
    frame = source->frame;
    count = self->count;
    if (cursor != 0) {
        for (i = 0; i < count; ++cursor, ++i)
            HSD_JObjReqAnimByFlags(*cursor, 0x7FF, frame);
    }
}
static inline bool HasDObj(HSD_JObj *node) { return !(node->flags & 0x4020); }
static inline void Animate(HSD_JObj **table, int count) {
    if (table != 0) {
        HSD_JObj **cursor = table;
        for (int i = 0; i < count; ++cursor, ++i) {
            HSD_JObj *node = *cursor;
            if (node != 0) {
                HSD_AObjInterpretAnim(node->aobj, node, node->class_info->animate);
                if (HasDObj(node) == true) HSD_DObjAnimAll(node->dobj);
            }
        }
        HSD_JObjCheckDepend(*table);
    }
}
extern "C" {
void *AllocArray(unsigned int);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void EulerToQuat(Vec3 *, Quat *);
void __assert(char *, int, char *);
}
static inline unsigned char Dirty(HSD_JObj *j) {
    unsigned char result=0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) result=1;
    return result;
}
static inline void SetDirty(HSD_JObj *j) {
    if (j) {
        if (!j) __assert("jobj.h",0x25D,"jobj");
        if (!Dirty(j)) HSD_JObjSetMtxDirtySub(j);
    }
}
static inline void GetRotation(HSD_JObj *j, Quat *q) {
    if (!j) __assert("jobj.h",0x2DD,"jobj");
    if (!q) __assert("jobj.h",0x2DE,"rotate");
    q->x=j->rotate.x; q->y=j->rotate.y; q->z=j->rotate.z; q->w=j->rotate.w;
}
static inline void SetRotation(HSD_JObj *j, Quat *q) {
    if (!j) __assert("jobj.h",0x290,"jobj");
    if (!q) __assert("jobj.h",0x291,"rotate");
    j->rotate.x=q->x; j->rotate.y=q->y; j->rotate.z=q->z; j->rotate.w=q->w;
    if (!(j->flags & 0x2000000)) SetDirty(j);
}

static inline void RequestAnimationFrame(clNormal3D *self, HSD_JObj **&cursor, int &index, int &count) {
    cursor = self->table;
    float frame = self->frame;
    count = self->count;
    if (cursor) {
        for (index = 0; index < count; ++cursor, ++index)
            HSD_JObjReqAnimByFlags(*cursor, 0x7FF, frame);
    }
}

static inline void RequestCurrentFrame(clNormal3D *self, HSD_JObj **&cursor) {
    int index;
    int count;
    RequestAnimationFrame(self, cursor, index, count);
}

static inline void RequestRestoredFrame(clNormal3D *self, HSD_JObj **&cursor) {
    int count;
    int index;
    RequestAnimationFrame(self, cursor, index, count);
}
static inline void ConvertRotationLoop(clNormal3D *self, size_t &offset) {
    int index = 0;
    offset = index;
    for (; index < self->count; offset += sizeof(*self->table), ++index) {
        HSD_JObj *joint = *reinterpret_cast<HSD_JObj *const *>(
            reinterpret_cast<const unsigned char *>(self->table) + offset);
        if (joint) {
            Vec3 angles;
            Quat rotation;
            GetRotation(joint, &rotation);
            angles.x = rotation.x;
            angles.y = rotation.y;
            angles.z = rotation.z;
            EulerToQuat(&angles, &rotation);
            SetRotation(joint, &rotation);
            HSD_JObjSetFlags(joint, 0x20000);
        }
    }
}

static inline void ConvertRotations(clNormal3D *self, size_t &offset) {
    ConvertRotationLoop(self, offset);
    self->flag_01 = 1;
}

static inline int HasDObjExec(HSD_JObj *joint) {
    if (joint->flags & 0x4020) return 0;
    return 1;
}

/* fakematch: separate passes keep the original lifetime of each cursor. MWCC
 * scalarizes these fields in first-use order, including the offset used to
 * revisit the joint table after running animation callbacks. */
struct JointAnimationPass {
    HSD_JObj **table;
    int count;
    HSD_JObj **requestCursor;
    HSD_JObj **cursor;
    HSD_JObj *joint;
    int index;
    size_t rotationOffset;
};

static inline void RunAnimation(clNormal3D *self, JointAnimationPass &pass) {
    pass.table = self->table;
    pass.count = self->count;
    if (pass.table) {
        HSD_AObjInitEndCallBack();
        if (pass.table) {
            pass.cursor = pass.table;
            for (pass.index = 0; pass.index < pass.count; ++pass.cursor, ++pass.index) {
                pass.joint = *pass.cursor;
                if (pass.joint) {
                    HSD_AObjInterpretAnim(pass.joint->aobj, pass.joint, pass.joint->class_info->animate);
                    if (HasDObjExec(pass.joint)) HSD_DObjAnimAll(pass.joint->dobj);
                }
            }
            HSD_JObjCheckDepend(*pass.table);
        }
        HSD_AObjInvokeCallBacks();
    }
}
static inline void ClearFlagsAndRestoreRotations(clNormal3D *self, int &index,
        HSD_JObj *&joint, size_t &rotationOffset) {
    size_t clearOffset;
    Quat *rotation;
    index = 0;
    clearOffset = index;
    for (; index < self->count; clearOffset += sizeof(*self->table), ++index) {
        HSD_JObj *current = *reinterpret_cast<HSD_JObj *const *>(
            reinterpret_cast<const unsigned char *>(self->table) + clearOffset);
        if (current) HSD_JObjClearFlags(current, 0x20000);
    }

    index = 0;
    self->flag_01 = index;
    rotationOffset = index;
    rotation = self->savedRotation;
    for (; index < self->count; ++rotation, rotationOffset += sizeof(*self->table), ++index) {
        joint = *reinterpret_cast<HSD_JObj *const *>(
            reinterpret_cast<const unsigned char *>(self->table) + rotationOffset);
        SetRotation(joint, rotation);
    }
}

static inline void RestoreJointTable(clNormal3D *self, int &index, HSD_JObj *&joint) {
    size_t offset;
    ClearFlagsAndRestoreRotations(self, index, joint, offset);
}

static inline void RestoreAnimationState(clNormal3D *self) {
    int index;
    HSD_JObj *joint;
    RestoreJointTable(self, index, joint);
}

/* The clear and restore loops reuse the same index. */
#pragma push
#pragma opt_lifetimes off
extern "C" int clNormal3D_Exec(clNormal3D *self)
{
    if (!self->root) return 0;
    if (self->frame < 0.0f) return 0;
    if (self->changed) {
        self->changed=0;
    } else {
        self->frame=self->frame+self->x;
        if (0.0f < self->z && self->z < self->frame) self->frame=self->y;
    }
    AnimRow *row=self->row;
    if (!First(row->joint) && !First(row->material) && !First(row->shape)) return 1;
    if (!self->flag_01) {
        JointAnimationPass pass;
        pass.cursor = 0;
        pass.joint = 0;
        pass.index = 0;
        { ScopedTimer timer(11); RequestCurrentFrame(self, pass.requestCursor); }
        { ScopedTimer timer(7); RunAnimation(self, pass); }
    } else if (self->savedRotation) {
        JointAnimationPass pass;
        pass.joint = 0;
        pass.index = 0;
        pass.count = 0;
        RestoreAnimationState(self);
        { ScopedTimer timer(8); Attach(self, self->row); }
        { ScopedTimer timer(11); RequestRestoredFrame(self, pass.requestCursor); }
        { ScopedTimer timer(7); RunAnimation(self, pass); }
        ConvertRotations(self, pass.rotationOffset);
    }
    return 1;
}
#pragma pop
}

/* ---- Object_DriveAnimAndSkin.cpp ---- */

static inline void SaveRotations(clNormal3D *self, HSD_JObj *&joint, int &index) {
    Quat *rotation = self->savedRotation;
    if (rotation) {
        size_t offset;
        index = 0;
        offset = index;
        for (; index < self->count; offset += sizeof(*self->table), ++index) {
            joint = *reinterpret_cast<HSD_JObj *const *>(
                reinterpret_cast<const unsigned char *>(self->table) + offset);
            GetRotation(joint, &rotation[index]);
        }
    }
}
static inline void RestoreRotations(clNormal3D *self) {
    int i=0;
    HSD_JObj *joint;
    self->flag_01=i;
    Quat *rotation=self->savedRotation;
    for (;i<self->count;rotation++,i++) {
        joint=self->table[i];
        SetRotation(joint,rotation);
    }
}
static inline void ClearRotationFlags(clNormal3D *self, int &index) {
    size_t offset;
    index = 0;
    offset = index;
    for (; index < self->count; offset += sizeof(*self->table), ++index) {
        HSD_JObj *joint = *reinterpret_cast<HSD_JObj *const *>(
                reinterpret_cast<const unsigned char *>(self->table) + offset);
        if (joint) HSD_JObjClearFlags(joint, 0x20000);
    }
}

static inline void PrepareRotations(clNormal3D *self) {
    if (!self->savedRotation) {
        HSD_JObj *joint;
        int index;
        /* fakematch (hand): clNormal3D_CountJObjs is recursive and defined
         * above in this file; MWCC does not inline a function that calls it
         * by name, and writing this block in Object_DriveAnimAndSkin itself
         * gives the clear loop r28 where the target has r29. The call through
         * a local pointer compiles to the same `bl`.
         * natural: self->jointCount = clNormal3D_CountJObjs(self, self->root, 0); */
        int (*count)(clNormal3D *, HSD_JObj *, int) = clNormal3D_CountJObjs;
        self->jointCount=count(self,self->root,0);
        self->savedRotation=(Quat *)AllocArray(self->jointCount * sizeof(Quat));
        SaveRotations(self, joint, index);
    } else {
        int clearIndex;
        ClearRotationFlags(self, clearIndex);
        RestoreRotations(self);
    }
}
static inline void ConvertRotations(clNormal3D *self) {
    int i;
    for (i=0;i<self->count;i++) {
        HSD_JObj *j=self->table[i];
        if (j) {
            Vec3 v;
            Quat q;
            GetRotation(j,&q);
            v.x=q.x; v.y=q.y; v.z=q.z;
            EulerToQuat(&v,&q);
            SetRotation(j,&q);
            HSD_JObjSetFlags(j,0x20000);
        }
    }
}
static inline int HasDObjDrive(HSD_JObj *node) { if (node->flags & 0x4020) return 0; return 1; }
static inline void AnimateDrive(HSD_JObj **table, int count, int &index) {
    if (table != 0) {
        HSD_JObj **cursor = table;
        for (index = 0; index < count; ++cursor, ++index) {
            HSD_JObj *node = *cursor;
            if (node != 0) {
                HSD_AObjInterpretAnim(node->aobj, node, node->class_info->animate);
                if (HasDObjDrive(node)) HSD_DObjAnimAll(node->dobj);
            }
        }
        HSD_JObjCheckDepend(*table);
    }
}
static inline void RequestDrive(HSD_JObj **&cursor, int count, float frame) {
    if (cursor != 0) {
        for (int i=0;i<count;++cursor,++i)
            HSD_JObjReqAnimByFlags(*cursor,0x7FF,frame);
    }
}
static inline void AnimateAllDrive(clNormal3D *self) {
    int count;
    HSD_JObj **table;
    int index;
    table = self->table;
    count = self->count;
    if (table) {
        HSD_AObjInitEndCallBack();
        AnimateDrive(table, count, index);
        HSD_AObjInvokeCallBacks();
    }
}
extern "C" int Object_DriveAnimAndSkin(clNormal3D *self, float frame, float speed, clNormal3D *source)
{
    if (!self->root) return 0;
    PrepareRotations(self);
    self->changed=1;
    self->x=speed;
    if (!source) {
        if (frame>=0.0f) self->frame=frame;
        { ScopedTimer timer(8); Attach(self,self->row); }
        {
            ScopedTimer timer(11);
            HSD_JObj **cursor = self->table;
            RequestDrive(cursor, self->count, self->frame);
        }
    } else {
        if (frame>=0.0f) source->frame=frame;
        { ScopedTimer timer(8); Attach(self,source->row); }
        {
            ScopedTimer timer(11);
            HSD_JObj **cursor = self->table;
            RequestDrive(cursor, self->count, source->frame);
        }
    }
    {
        ScopedTimer timer(7);
        AnimateAllDrive(self);
    }
    ConvertRotations(self);
    self->flag_01=1;
    return 1;
}

/* ---- Normal3DScale.c ---- */
extern "C" {
typedef void (*AnimCallback)(void);
extern "C" {
void HSD_JObjAddAnimAll(HSD_JObj *, void *, void *, void *);
void HSD_JObjReqAnimByFlags(HSD_JObj *, unsigned int, float);
void HSD_AObjInitEndCallBack(void);
void HSD_AObjInvokeCallBacks(void);
void HSD_AObjInterpretAnim(void *, HSD_JObj *, AnimCallback);
void HSD_DObjAnimAll(void *);
void HSD_JObjCheckDepend(HSD_JObj *);
}
static inline void RequestSelf(clNormal3D *self) {
    HSD_JObj **cursor;
    float frame;
    int i;
    int count;
    cursor = self->table;
    frame = self->frame;
    count = self->count;
    if (cursor != 0) {
        for (i = 0; i < count; ++cursor, ++i)
            HSD_JObjReqAnimByFlags(*cursor, 0x7FF, frame);
    }
}
static inline int HasDObjScale(HSD_JObj *node) { if (node->flags & 0x4020) return 0; return 1; }
extern "C" int clNormal3D_SetScale(clNormal3D *self, float frame,
    clNormal3D *source, float x, float y, float z)
{
    if (self->root == 0) return 0;
    self->changed = 1;
    self->x = x;
    self->y = y;
    self->z = z;
    unsigned char updated = 0;
    if (source == 0) {
        if (frame >= 0.0f) self->frame = frame;
        if (First(self->row->joint) || First(self->row->material) || First(self->row->shape)) {
            {
                ScopedTimer timer(8);
                Attach(self, self->row);
            }
            {
                ScopedTimer timer(11);
                RequestSelf(self);
            }
            self->animated = 1;
            updated = 1;
        }
    } else {
        if (frame >= 0.0f) source->frame = frame;
        if (First(source->row->joint) || First(source->row->material) || First(source->row->shape)) {
            {
                ScopedTimer timer(8);
                Attach(self, source->row);
            }
            {
                ScopedTimer timer(11);
                Request(self, source);
            }
            self->animated = 1;
            updated = 1;
        }
    }
    if (updated == 1) {
        ScopedTimer timer(7);
        /* Animate() written out: cursor has to be a named local declared
           after table and count so that it is coloured last (opens r27). */
        HSD_JObj *node;
        int i;
        HSD_JObj **table;
        int count;
        HSD_JObj **cursor;
        table = self->table;
        count = self->count;
        if (table != 0) {
            HSD_AObjInitEndCallBack();
            if (table != 0) {
                cursor = table;
                for (i = 0; i < count; ++cursor, ++i) {
                    node = *cursor;
                    if (node != 0) {
                        HSD_AObjInterpretAnim(node->aobj, node, node->class_info->animate);
                        if (HasDObjScale(node)) HSD_DObjAnimAll(node->dobj);
                    }
                }
                HSD_JObjCheckDepend(*table);
            }
            HSD_AObjInvokeCallBacks();
        }
    }
    return 1;
}
}

/* ---- Object_AnimBinding.cpp ---- */
/* ---- ResolveJointByName.c ---- */


extern "C" void *Archive_GetCurrent(void *);
extern "C" void *HSD_ArchiveGetPublicAddress(void *archive, const char *name);
extern "C" void *HSD_JObjFindByJoint(void *symbol, void *root, void *jobj);

extern "C" void *ResolveJointByName(clNormal3D *owner, char *name) {
    void *jobj;
    AnimRows *model;
    void *archive;
    void *result;

    if (owner->root == 0) {
        return 0;
    }
    archive = Archive_GetCurrent(owner->archive);
    jobj = owner->root;
    model = jobj == 0 ? 0 : owner->sceneData;
    if (jobj == 0) {
        jobj = 0;
    }
    result = HSD_JObjFindByJoint(HSD_ArchiveGetPublicAddress(archive, name), (*model->rows)->descriptor, jobj);
    if (result == owner->root) {
        return 0;
    }
    return result;
}

/* ---- Archive.c ---- */

/* Archive_GetRootJObj: the model's root joint. */
extern "C" HSD_JObj *Archive_GetRootJObj(clNormal3D *archive) {
    HSD_JObj *root = archive->root;
    if (root != 0) return root;
    return 0;
}

/* ---- Object_AnimBinding.cpp ---- */
/* Object JObj binding helpers, 0x80033F10..0x80034508: animation/matrix
 * source binding, JObj display, and the per-frame matrix drive (timed). */
extern "C" {
}


extern "C" {
void __assert(char *file, int line, char *cond);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjCheckDependAll(HSD_JObj *jobj);
void HSD_JObjDispAll(HSD_JObj *jobj, void *mtx, int mode, int rendermode);
void PSMTXCopy(float (*src)[4], float (*dst)[4]);
}

struct ObjectView {
    unsigned char pad00[3];
    unsigned char noDepend; /* 0x03 */
    unsigned char pad04[0x14];
    float (*mtxA)[4]; /* 0x18 */
    float (*mtxB)[4]; /* 0x1C */
    unsigned char pad20[0xC];
    HSD_JObj *root; /* 0x2C */
    unsigned char pad30[0xC];
    HSD_JObj *bound; /* 0x3C */
};


static inline unsigned char jobj_mtx_is_dirty(HSD_JObj *jobj)
{
    unsigned char result = 0;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}

static inline void jobj_set_mtx_dirty(HSD_JObj *jobj)
{
    if (jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x25D, "jobj");
        }
        if (!jobj_mtx_is_dirty(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

static inline void jobj_clear_flags(HSD_JObj *jobj, unsigned int flags)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x4AF, "jobj");
    }
    jobj->flags &= ~flags;
}

static inline void jobj_copy_mtx(HSD_JObj *jobj, float (*mtx)[4])
{
    if (jobj == 0) {
        __assert("jobj.h", 0x495, "jobj");
    }
    if (mtx == 0) {
        __assert("jobj.h", 0x496, "mtx");
    }
    PSMTXCopy(mtx, jobj->mtx);
    jobj->flags |= 0x03800000;
    jobj_set_mtx_dirty(jobj);
}

extern "C" int Object_ClearAnimBinding(ObjectView *self)
{
    HSD_JObj *jobj;

    if (self->root == 0) {
        return 0;
    }
    self->mtxA = 0;
    self->mtxB = 0;
    jobj = self->bound;
    if (jobj != 0) {
        jobj_clear_flags(jobj, 0x03800000);
        jobj_set_mtx_dirty(jobj);
    }
    self->bound = 0;
    return 1;
}

extern "C" int Object_SetAnimBinding(ObjectView *self, float (*mtx)[4], HSD_JObj *jobj)
{
    if (self->root == 0) {
        return 0;
    }
    if (self->bound != 0) {
        Object_ClearAnimBinding(self);
    }
    self->mtxA = 0;
    self->mtxB = mtx;
    self->bound = jobj == 0 ? self->root : jobj;
    return 1;
}

extern "C" int Object_BindMatrixSource(ObjectView *self, float (*mtx)[4], HSD_JObj *jobj)
{
    if (self->root == 0) {
        return 0;
    }
    if (self->bound != 0) {
        Object_ClearAnimBinding(self);
    }
    self->mtxA = mtx;
    self->mtxB = 0;
    self->bound = jobj == 0 ? self->root : jobj;
    return 1;
}

extern "C" int Object_RenderJObjEx(ObjectView *self, HSD_JObj *jobj, int mode)
{
    if (jobj == 0) {
        return 0;
    }
    HSD_JObjDispAll(jobj, 0, mode, 0);
    return 1;
}

extern "C" int Object_RenderJObjTree(ObjectView *self, int mode)
{
    if (self->root == 0) {
        return 0;
    }
    HSD_JObjDispAll(self->root, 0, mode, 0);
    return 1;
}

extern "C" int Object_DriveAnimMatrix(ObjectView *self)
{
    ScopedTimer timer(10);

    if (self->root == 0) {
        return 0;
    }
    if (self->mtxA != 0) {
        jobj_copy_mtx(self->bound, self->mtxA);
    } else if (self->mtxB != 0) {
        jobj_copy_mtx(self->bound, self->mtxB);
    } else if (!self->noDepend) {
        HSD_JObjCheckDependAll(self->root);
    }
    return 1;
}

/* ---- Normal3DLoad.c ---- */
extern "C" {
/* Observed Normal3D loading fields and asset-row pointer layout only. */

extern void* FileLoader_Open(const char*);
extern void clModelM_Construct(AnimRow*, void**, HSD_JObj**);
extern HSD_JObj* HSD_JObjLoadJoint(void*);
extern int clNormal3D_FlattenJObjTree(HSD_JObj*, HSD_JObj**, int);
extern void DebugPrintf(const char*, ...);

static inline void* FirstAnimation(void** list)
{
    if (list == 0) return 0;
    return list[0];
}

int clNormal3D_Load(clNormal3D* self, const char* path,
                    int slot, int construct)
{
    AnimRow** rows;
    AnimRow** cursor;
    int i;
    int flattened;
    if (self->root != 0) return 0;
    self->archive = FileLoader_Open(path);
    if (self->archive == 0) return 0;
    self->sceneData = (AnimRows*)HSD_ArchiveGetPublicAddress(
        Archive_GetCurrent(self->archive), "scene_data");
    rows = self->sceneData->rows;
    if (rows == 0) return 0;
    for (cursor = rows, i = 0; i < slot; ++i, ++cursor) {
        if (*cursor == 0) return 0;
    }
    self->row = rows[slot];
    if ((unsigned char)construct == 1) {
        clModelM_Construct(self->row, &self->model, &self->root);
        clNormal3D_SetFlags(self, 0x40000000, 0);
    } else {
        self->root = HSD_JObjLoadJoint(self->row->descriptor);
    }
    self->count = clNormal3D_CountJObjs(self, self->root, 0);
    self->table = (HSD_JObj**)AllocArray(self->count * 4);
    flattened = clNormal3D_FlattenJObjTree(self->root, self->table, 0);
    if (flattened != self->count) {
        DebugPrintf("clNormal3D::load::lGetJObjList is over member\n");
        for (;;) {}
    }
    if (FirstAnimation(self->row->joint) != 0 ||
        FirstAnimation(self->row->material) != 0 ||
        FirstAnimation(self->row->shape) != 0) {
        self->animated = 1;
    }
    return 1;
}
}

/* ---- Object_DtorWithGXSync.c ---- */
extern "C" {

extern void GXDrawDone(void);
extern void HSD_JObjUnref(void *);
extern void clRom_Release(void *);
extern void MemoryManager_Free(void *);
extern void MemoryManager_TimedFree(void *);

clNormal3D *Object_DtorWithGXSync(clNormal3D *self, short flags) {
    if (self != 0) {
        GXDrawDone();
        if (self->archive != 0 || self->flag_39 == 1) {
            if (self->model != 0) {
                HSD_JObjUnref(self->model);
            } else if (self->root != 0) {
                HSD_JObjUnref(self->root);
            }
            if (self->archive != 0) {
                clRom_Release(self->archive);
            }
        }
        if (self->savedRotation != 0) {
            MemoryManager_Free(self->savedRotation);
        }
        MemoryManager_Free(self->table);
        if (flags > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
}

/* ---- clNormal3D_Construct.c ---- */
extern "C" {
/* Observed 92-byte storage only. Real constructor preserves implicit return-this.
 * Prior six plain-C schedule/local/register probes are not repeated.
 * Ghidra unavailable: authoritative target and full Load ASM establish the ABI.
 * filename and the full incoming useSkin word are forwarded; Load masks its byte.
 */




clNormal3D::clNormal3D(const char *filename, int useSkinModel) {
    float defaultF = -1.0f;

    archive    = (void *)0;
    sceneData  = 0;
    root       = 0;
    frame      = defaultF;
    animated   = 0;
    mtx_18     = 0;
    pos_1c     = 0;
    savedRotation = 0;
    flag_01    = 0;
    root       = 0;   /* intentional double-store */
    model      = (void *)0;
    flag_38    = 0;
    flag_39    = 0;
    table      = 0;
    count      = -1;
    animIdx    = 0;
    enabled    = 1;
    colorR   = defaultF;
    colorG   = defaultF;
    colorB   = defaultF;
    colorA   = defaultF;
    clNormal3D_Load(this, filename, 0, useSkinModel);
}
}

/* ---- Normal3DFlatten.c ---- */
extern "C" {

int clNormal3D_FlattenJObjTree(HSD_JObj* jobj, HSD_JObj** table, int index)
{
    HSD_JObj* child;
    if (jobj != 0) {
        table[index++] = jobj;
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != 0; child = child->next) {
                index = clNormal3D_FlattenJObjTree(child, table, index);
            }
        }
    }
    return index;
}
}

/* ---- Object_ReleaseAnimResource.c ---- */
extern "C" {

extern void Object_ReleaseAnimResource_Impl(void *anim_resource);

void Object_ReleaseAnimResource(clNormal3D *object)
{
    if (object->archive != 0) {
        Object_ReleaseAnimResource_Impl(object->archive);
    }
}
}
