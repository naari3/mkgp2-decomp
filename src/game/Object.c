/* ---- clNormal3D_Tree.c ---- */
/* JObj tree walkers for clNormal3D, 0x80030D48..0x80031408: texture matrix
 * offset and recursive render-mode flag set. */
typedef float Mtx[3][4];

#include "game/types/TObjView.h"

#include "game/types/MObjView.h"

#include "game/types/DObjView.h"

typedef struct JObjView {
    unsigned char pad00[8];
    struct JObjView *next; /* 0x08 */
    unsigned char pad0C[4];
    struct JObjView *child; /* 0x10 */
} JObjView;

typedef struct clNormal3DTree {
    unsigned char pad00[0x2C];
    JObjView *root; /* 0x2C */
    unsigned char pad30[0x10];
    JObjView **parts; /* 0x40 */
    int numParts; /* 0x44 */
    unsigned char enabled; /* 0x48 */
} clNormal3DTree;

extern const float lbl_806D2340;

DObjView *HSD_JObjGetDObj(JObjView *jobj);
extern unsigned int HSD_JObjGetFlags(void *);
TObjView *HSD_MObjGetTObj(MObjView *mobj);
TObjView *HSD_TObjGetNext(TObjView *tobj);
void PSMTXTrans(Mtx m, float x, float y, float z);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
JObjView *JObj_GetNext(JObjView *jobj);
JObjView *JObj_GetChild(JObjView *jobj);
DObjView *DObj_GetNext(DObjView *dobj);

static inline JObjView *jobj_next(JObjView *jobj) {
    if (jobj == 0) {
        return 0;
    }
    return jobj->next;
}

static inline JObjView *jobj_child(JObjView *jobj) {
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

#pragma exceptions on

void JObjTree_TranslateAndMul(clNormal3DTree *self, float x, float y, JObjView *jobj)
{
    if (!self->enabled) {
        return;
    }
    if (jobj != 0) {
        Mtx m;
        DObjView *dobj = HSD_JObjGetDObj(jobj);

        PSMTXTrans(m, x, y, lbl_806D2340);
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
        for (i = 0; i < self->numParts; i++) {
            Mtx m;
            DObjView *dobj = HSD_JObjGetDObj(self->parts[i]);

            PSMTXTrans(m, x, y, lbl_806D2340);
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

void clNormal3D_SetFlags(clNormal3DTree *self, unsigned int flags, JObjView *jobj);

/* Third level: the target calls the out-of-line accessors here. */
static inline void SetFlags_L3(clNormal3DTree *self, unsigned int flags, JObjView *jobj)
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

static inline void SetFlags_L2(clNormal3DTree *self, unsigned int flags, JObjView *jobj)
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

void clNormal3D_SetFlags(clNormal3DTree *self, unsigned int flags, JObjView *jobj)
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
typedef struct ColorObject {
    char pad0[0x2c];
    void *model;
    void *altModel;
    char pad34[0x4c - 0x34];
    float r;
    float g;
    float b;
    float a;
} ColorObject;

extern void MJObj_SetColorRGBA_Float(void *model, float r, float g, float b, float a);

#pragma exceptions on

void Object_SetColorRGBA(ColorObject *obj, void *model, float r, float g, float b, float a) {
    if (obj->r != r || obj->g != g || obj->b != b || obj->a != a) {
        obj->r = r;
        obj->g = g;
        obj->b = b;
        obj->a = a;
        if (model == 0) {
            model = obj->altModel ? obj->altModel : obj->model;
        }
        MJObj_SetColorRGBA_Float(model, r, g, b, a);
    }
}

void Object_SetColorAlphaOnly(ColorObject *obj, float a, void *model) {
    if (model == 0) {
        model = obj->altModel ? obj->altModel : obj->model;
    }
    if (1.0f != obj->r || 1.0f != obj->g || 1.0f != obj->b || obj->a != a) {
        obj->r = 1.0f;
        obj->g = 1.0f;
        obj->b = 1.0f;
        obj->a = a;
        MJObj_SetColorRGBA_Float(model, 1.0f, 1.0f, 1.0f, a);
    }
}

/* ---- JObj_SetScale.c ---- */
#include "game/types/HSD_JObj.h"

extern char lbl_806D2348[7];
extern char lbl_806D2350[5];
extern void __assert(char *, int, char *);
extern void HSD_JObjSetMtxDirtySub(HSD_JObj *);

static inline void set_mtx_dirty(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char skip;

    if (!(jobj->flags & 0x02000000) && jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x25D, lbl_806D2350);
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
        __assert(lbl_806D2348, 0x325, lbl_806D2350);
    }
    jobj->scale.x = x;
    set_mtx_dirty(jobj);
}

static inline void set_scale_y(HSD_JObj *jobj, float y) {
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x333, lbl_806D2350);
    }
    jobj->scale.y = y;
    set_mtx_dirty(jobj);
}

static inline void set_scale_z(HSD_JObj *jobj, float z) {
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x341, lbl_806D2350);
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

#pragma exceptions on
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

#include "game/types/ObjectJObjView.h"

#pragma exceptions on
void Object_JObjUpdate_be4(ObjectJObjView *object, unsigned int flags) {
    if (object->jobj != 0) {
        HSD_JObjClearFlagsAll(object->jobj, flags);
    }
}

void Object_JObjUpdate_870(ObjectJObjView *object, unsigned int flags) {
    if (object->jobj != 0) {
        HSD_JObjSetFlagsAll(object->jobj, flags);
    }
}

/* ---- JObj_SetRotationQuat.c ---- */
#include "game/types/Quat.h"

#include "game/types/HSD_JObj.h"

#include "game/types/ObjectJObjView.h"

extern const Quat JObj_SetRotationQuat_rodata_802E9780;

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

void JObj_SetRotationQuat(ObjectJObjView *object, float x, float y, float z) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        Quat quat = JObj_SetRotationQuat_rodata_802E9780;

        quat.x = x;
        quat.y = y;
        quat.z = z;
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x290, lbl_806D2350);
        }
        jobj->rotate.x = quat.x;
        jobj->rotate.y = quat.y;
        jobj->rotate.z = quat.z;
        jobj->rotate.w = quat.w;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

/* ---- Object_SetJObjRotation.c ---- */
#include "game/types/HSD_JObj.h"

typedef struct ObjectRotationView {
    unsigned char pad[0x2C];
    HSD_JObj *jobj;
} ObjectRotationView;

extern char lbl_806D2358[4];
extern char lbl_802E9790[0x25];

#pragma exceptions on
void Object_SetJObjRotationZ(ObjectRotationView *object, float rotation) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x2CC, lbl_806D2350);
        }
        if (jobj->flags & 0x00020000) {
            __assert(lbl_806D2348, 0x2CD, lbl_802E9790);
        }
        jobj->rotate.z = rotation;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjRotationY(ObjectRotationView *object, float rotation) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x2B8, lbl_806D2350);
        }
        if (jobj->flags & 0x00020000) {
            __assert(lbl_806D2348, 0x2B9, lbl_802E9790);
        }
        jobj->rotate.y = rotation;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjRotationX(ObjectRotationView *object, float rotation) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x2A4, lbl_806D2350);
        }
        if (jobj->flags & 0x00020000) {
            __assert(lbl_806D2348, 0x2A5, lbl_802E9790);
        }
        jobj->rotate.x = rotation;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjScaleXYZ(ObjectRotationView *object, float scale_x, float scale_y,
                            float scale_z) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x316, lbl_806D2350);
        }
        jobj->scale.x = scale_x;
        jobj->scale.y = scale_y;
        jobj->scale.z = scale_z;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjScaleVec(ObjectRotationView *object, float *scale) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x316, lbl_806D2350);
        }
        if (scale == 0) {
            __assert(lbl_806D2348, 0x317, lbl_806D2358);
        }
        jobj->scale.x = scale[0];
        jobj->scale.y = scale[1];
        jobj->scale.z = scale[2];
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjField40(ObjectRotationView *object, float value) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x3D4, lbl_806D2350);
        }
        jobj->translate.z = value;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjPositionY(ObjectRotationView *object, float position) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x3C6, lbl_806D2350);
        }
        jobj->translate.y = position;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjPositionX(ObjectRotationView *object, float position) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x3B8, lbl_806D2350);
        }
        jobj->translate.x = position;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

void Object_SetJObjPositionXYZ(ObjectRotationView *object, float position_x,
                               float position_y, float position_z) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x3A9, lbl_806D2350);
        }
        jobj->translate.x = position_x;
        jobj->translate.y = position_y;
        jobj->translate.z = position_z;
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

/* ---- Object_GetJObjRotation.c ---- */
#include "game/types/HSD_JObj.h"

#include "game/types/ObjectJObjView.h"

extern char lbl_802E97B8[0xA];

#pragma exceptions on
void Object_SetJObjPositionVec(ObjectJObjView *object, float *position) {
    HSD_JObj *jobj = object->jobj;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x3A9, lbl_806D2350);
        }
        if (position == 0) {
            __assert(lbl_806D2348, 0x3AA, lbl_802E97B8);
        }
        jobj->translate.x = position[0];
        jobj->translate.y = position[1];
        jobj->translate.z = position[2];
        if (!(jobj->flags & 0x02000000) && jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D2348, 0x25D, lbl_806D2350);
            }
            update_matrix(jobj);
        }
    }
}

float Object_GetJObjRotationZ(ObjectJObjView *object) {
    HSD_JObj *jobj = object->jobj;

    if (jobj == 0) {
        return 0.0f;
    }
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x308, lbl_806D2350);
    }
    return jobj->rotate.z;
}

float Object_GetJObjRotationY(ObjectJObjView *object) {
    HSD_JObj *jobj = object->jobj;

    if (jobj == 0) {
        return 0.0f;
    }
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x2FA, lbl_806D2350);
    }
    return jobj->rotate.y;
}

float Object_GetJObjRotationX(ObjectJObjView *object) {
    HSD_JObj *jobj = object->jobj;

    if (jobj == 0) {
        return 0.0f;
    }
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x2EC, lbl_806D2350);
    }
    return jobj->rotate.x;
}

/* ---- Object_SetByte48.c ---- */
#include "game/types/ObjectJObjView.h"

void Object_SetByte48(ObjectJObjView *object, unsigned char value)
{
    object->flag48 = value;
}

/* ---- Object_GetJObjPositionVec.c ---- */
#include "game/types/HSD_JObj.h"

#include "game/types/ObjectJObjView.h"

extern void HSD_MtxGetTranslate(void *, float *);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *);

static inline unsigned char mtx_is_dirty(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char dirty;

    if (jobj == 0) {
        __assert(lbl_806D2348, 0x25D, lbl_806D2350);
    }
    flags = jobj->flags;
    dirty = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        dirty = 1;
    }
    return dirty;
}

#pragma exceptions on
int Object_GetJObjPositionVec(ObjectJObjView *object, float *position) {
    HSD_JObj *jobj = object->jobj;

    if (jobj == 0) {
        return 0;
    }
    if (object->override != 0) {
        HSD_MtxGetTranslate(object->override, position);
    } else {
        if (jobj == 0) {
            __assert(lbl_806D2348, 0x3E4, lbl_806D2350);
        }
        if (position == 0) {
            __assert(lbl_806D2348, 0x3E5, lbl_802E97B8);
        }
        position[0] = jobj->translate.x;
        position[1] = jobj->translate.y;
        position[2] = jobj->translate.z;
    }
    return 1;
}

void *Object_GetJObjLocalMatrix(ObjectJObjView *object) {
    HSD_JObj *jobj = object->jobj;

    if (jobj == 0) {
        return 0;
    }
    if (object->override != 0) {
        return object->override;
    }
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x47C, lbl_806D2350);
    }
    if (jobj != 0 && mtx_is_dirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
    return jobj->mtx;
}

int Object_SetField14_IfValid(ObjectJObjView *object, float end_frame) {
    if (object->jobj == 0) {
        return 0;
    }
    if (object->frame < 0.0f) {
        return 0;
    }
    if (end_frame < 0.0f) {
        return 0;
    }
    object->end_frame = end_frame;
    return 1;
}

int Object_SetField8_AndDirty(ObjectJObjView *object, float frame) {
    if (object->jobj == 0) {
        return 0;
    }
    if (object->frame < 0.0f) {
        return 0;
    }
    if (frame < 0.0f) {
        return 0;
    }
    object->dirty = 1;
    object->frame = frame;
    return 1;
}

float Object_GetField8(ObjectJObjView *object) {
    float frame;

    if (object->jobj == 0) {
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
#include "game/types/HSD_JObj.h"

extern void ObjectTree_BlendQuatLerp(void *object, HSD_JObj *src, HSD_JObj *dst,
                                     HSD_JObj *blend, float weight);
/* ---- ObjectTree_BlendOrCopy_Timed.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Timed blend/copy and the inlined HSD JObj matrix-dirty guard.
 * Automatic EH references the canonical cross-TU ScopedTimer destructor;
 * the compiler's weak destructor copy is discarded by the linker. */
C_REGION_END
#pragma cplusplus on
extern "C" {
extern const float lbl_806D2360;
void ObjectTree_BlendOrCopy_Timed(void *object, HSD_JObj *source, HSD_JObj *destination, float weight, HSD_JObj *blend);
void ObjectTree_BlendOrCopy(void *object, HSD_JObj *src, HSD_JObj *dst, HSD_JObj *blend, float weight);
}

#include "game/types/ScopedTimer.h"

static inline unsigned char JObj_IsMatrixIndependent(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x25D, lbl_806D2350);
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

#pragma exceptions on
#pragma use_lmw_stmw on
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
            ObjectTree_BlendOrCopy(object, s, d, 0, lbl_806D2340);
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
#pragma cplusplus reset
#endif

/* ---- ObjectTree_BlendQuatLerp.c ---- */
/* ObjectTree_BlendQuatLerp (0x800326D0): blend two JObj transforms into a
 * third one.  Position and scale are linearly interpolated; the rotation is
 * lerped along the shorter arc (src's quaternion is compared against dst's
 * and dst's is negated when the sum is shorter than the difference). */
#include "game/types/HSD_JObj.h"

extern const float lbl_806D2344; /* 1.0f */
extern void PSQUATAdd(const Quat *p, const Quat *q, Quat *r);
extern void PSQUATSubtract(const Quat *p, const Quat *q, Quat *r);
extern float PSQUATDotProduct(const Quat *p, const Quat *q);
extern void C_QUATLerp(const Quat *p, const Quat *q, Quat *r, float t);

static inline void HSD_JObjGetRotation(HSD_JObj *jobj, Quat *quat)
{
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x2DD, lbl_806D2350);
    }
    quat->x = jobj->rotate.x;
    quat->y = jobj->rotate.y;
    quat->z = jobj->rotate.z;
    quat->w = jobj->rotate.w;
}

#pragma exceptions on
void ObjectTree_BlendQuatLerp(void *object, HSD_JObj *src, HSD_JObj *dst,
                              HSD_JObj *blend, float weight)
{
    Quat q0;
    Quat q1;
    Quat tmp;
    float diff;

    blend->translate.x = src->translate.x * (lbl_806D2344 - weight) + dst->translate.x * weight;
    blend->translate.y = src->translate.y * (lbl_806D2344 - weight) + dst->translate.y * weight;
    blend->translate.z = src->translate.z * (lbl_806D2344 - weight) + dst->translate.z * weight;
    blend->scale.x = src->scale.x * (lbl_806D2344 - weight) + dst->scale.x * weight;
    blend->scale.y = src->scale.y * (lbl_806D2344 - weight) + dst->scale.y * weight;
    blend->scale.z = src->scale.z * (lbl_806D2344 - weight) + dst->scale.z * weight;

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
#include "game/types/HSD_JObj.h"

int clNormal3D_CountJObjs(void *self, HSD_JObj *jobj, int count)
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
extern const float lbl_806D2340;

typedef struct Object_SetField8_10_14_Obj {
    unsigned char pad_0[8];
    float f8;
    unsigned char pad_C[4];
    float f10;
    float f14;
    unsigned char pad_18[0x14];
    void *p2C;
} Object_SetField8_10_14_Obj;

/* 0x80032A70: set three float fields if the object is bound and a >= min. */
int Object_SetField8_10_14(Object_SetField8_10_14_Obj *obj, float a, float b, float c)
{
    if (obj->p2C == 0) {
        return 0;
    }
    if (a < lbl_806D2340) {
        return 0;
    }
    obj->f8 = a;
    obj->f14 = b;
    obj->f10 = c;
    return 1;
}


/* ---- clNormal3D_Exec ---- */
#pragma cplusplus on
/* clNormal3D_Exec (0x80032AAC): per-frame update of a clNormal3D model.
 * Advances and loops the animation frame, then requests and runs the
 * joint/material/shape animation under the profiler timers. When the
 * rotations were converted to quaternions (see Object_DriveAnimAndSkin),
 * the saved rotations are restored first and converted again afterwards. */
#include "game/types/size_t.h"
#include "game/ObjectDrivePrivate.h"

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
#pragma opt_lifetimes off
extern "C" int clNormal3D_Exec(clNormal3D *self)
{
    if (!self->root) return 0;
    if (self->frame < lbl_806D2340) return 0;
    if (self->changed) {
        self->changed=0;
    } else {
        self->frame=self->frame+self->x;
        if (lbl_806D2340 < self->z && self->z < self->frame) self->frame=self->y;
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
#pragma cplusplus reset
