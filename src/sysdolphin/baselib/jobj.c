#include "mkgp2_names.h"
/* A file setting (this unit's build option in the original): with it the six
 * function-local inline_max_size pragmas (600, one 550) are not needed; the
 * default size, 300, 400, 512 and 1000 do not match (12-23). */
#pragma inline_max_size(600)
/* mkgp2's HSD 1.3 jobj.h has non-static inlines: their outlined copies are
 * weak and the linker keeps the global ones from the jobj*.c TUs above. */
#define HSD_JObjMtxIsDirty jobj_header_mtx_is_dirty
#define HSD_JObjSetupMatrix jobj_header_setup_matrix
#define HSD_CObjGetViewingMtxPtrDirect jobj_header_viewing_matrix
#include "jobj.h"

#include <math.h>
#include <string.h>

#include "aobj.h"
#include "class.h"
#include "cobj.h"
#define HSD_JObjDisp jobj_displayfunc_disp
#include "displayfunc.h"
#undef HSD_JObjDisp
#include "dobj.h"
#include "fobj.h"
#include "id.h"
#include "mobj.h"
#include "mtx.h"
#include "pobj.h"
#include "robj.h"
#include "spline.h"
#include <dolphin/mtx.h>
#undef HSD_JObjMtxIsDirty
#undef HSD_JObjSetupMatrix
#undef HSD_CObjGetViewingMtxPtrDirect

/* mkgp2 passes the u32 flags straight through (no HSD_TrspMask narrowing). */
void HSD_JObjDisp(HSD_JObj* jobj, MtxPtr vmtx, u32 flags, u32 rendermode);

/* Defined (out of line) after HSD_JObjDispAll, where the target has them. */
void HSD_JObjSetupMatrix(HSD_JObj* jobj);
MtxPtr HSD_CObjGetViewingMtxPtrDirect(HSD_CObj* cobj);

/* jobj.h's HSD_JObjMtxIsDirty, as a non-static inline (its asserts name jobj.h). */
inline bool HSD_JObjMtxIsDirty(HSD_JObj* jobj)
{
    bool result;
    (jobj) ? ((void) 0) : __assert("jobj.h", 605, "jobj");
    result = false;
    if (!(jobj->flags & JOBJ_USER_DEF_MTX) && (jobj->flags & JOBJ_MTX_DIRTY)) {
        result = true;
    }
    return result;
}

void HSD_JObjCheckDepend(HSD_JObj* jobj)
{
    if (jobj == NULL || HSD_JObjMtxIsDirty(jobj)) {
        return;
    }
    if ((jobj->flags & JOBJ_USER_DEF_MTX)) {
        if (!(jobj->flags & JOBJ_MTX_INDEP_PARENT) && jobj->parent != NULL &&
            HSD_JObjMtxIsDirty(jobj->parent))
        {
            jobj->flags |= JOBJ_MTX_DIRTY;
        }
    } else if ((jobj->parent != NULL &&
                (jobj->parent->flags & JOBJ_MTX_DIRTY)) ||
               (jobj->flags & JOBJ_EFFECTOR) == JOBJ_JOINT1 ||
               (jobj->flags & JOBJ_EFFECTOR) == JOBJ_JOINT2 ||
               (jobj->flags & JOBJ_EFFECTOR) == JOBJ_EFFECTOR ||
               jobj->robj != NULL)
    {
        jobj->flags |= JOBJ_MTX_DIRTY;
    }
}

void HSD_JObjCheckDependAll(HSD_JObj* jobj)
{
    HSD_JObj* child;

    if (jobj == NULL) {
        return;
    }
    HSD_JObjCheckDepend(jobj);
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        for (child = jobj->child; child != NULL; child = child->next) {
            HSD_JObjCheckDependAll(child);
        }
    }
}

/* C library function: no header this unit includes declares it, and an implicit declaration changes the image (checked 12-25) */
double acos(double);

void JObjInfoInit(void);
HSD_JObjInfo hsdJObj = { JObjInfoInit };

/* CW lays these out in reverse declaration order. */
static HSD_JObj* current_jobj;
static void (*ptcltgt_callback)(HSD_JObj*, s32);
static void (*jsound_callback)(s32);
static void (*dptcl_callback)(int, int lo, int hi, HSD_JObj* jobj);
static HSD_SList* ufc_callbacks;
static HSD_ClassInfo* default_class;

void(HSD_JObjSetMtxDirty)(HSD_JObj* jobj)
{
    if (jobj == NULL || HSD_JObjMtxIsDirty(jobj)) {
        return;
    }
    HSD_JObjSetMtxDirtySub(jobj);
}

void JObjResetRST(HSD_JObj* jobj, HSD_Joint* joint)
{
    if (jobj == NULL || joint == NULL) {
        return;
    }
    jobj->rotate.x = joint->rotation.x;
    jobj->rotate.y = joint->rotation.y;
    jobj->rotate.z = joint->rotation.z;
    jobj->scale = joint->scale;
    jobj->translate = joint->position;
    if (!(jobj->flags & JOBJ_MTX_INDEP_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

void HSD_JObjResetRST(HSD_JObj* jobj, HSD_Joint* joint)
{
    if (jobj == NULL || joint == NULL) {
        return;
    }
    JObjResetRST(jobj, joint);
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        HSD_JObj* child_jobj = jobj->child;
        HSD_Joint* child_joint = joint->child;
        while (child_jobj != NULL) {
            HSD_JObjResetRST(child_jobj, child_joint);
            child_jobj = child_jobj->next;
            child_joint = child_joint != NULL ? child_joint->next : NULL;
        }
    }
}

void HSD_JObjWalkTree0(HSD_JObj* jobj, HSD_JObjWalkTreeCallback cb,
                       f32** cb_args)
{
    u32 type;

    if (jobj == NULL) {
        return;
    }
    HSD_ASSERT(0xAE, jobj->parent);
    type = jobj->parent->child == jobj ? 1 : 2;
    if (cb != NULL) {
        cb(jobj, cb_args, type);
    }
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        HSD_JObj* child = jobj->child;
        while (child != NULL) {
            HSD_JObjWalkTree0(child, cb, cb_args);
            child = child->next;
        }
    }
}

void HSD_JObjWalkTree(HSD_JObj* jobj, HSD_JObjWalkTreeCallback cb,
                      f32** cb_args)
{
    if (jobj == NULL) {
        return;
    }
    if (cb != NULL) {
        cb(jobj, cb_args, 0);
    }
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        HSD_JObj* child = jobj->child;
        while (child != NULL) {
            HSD_JObjWalkTree0(child, cb, cb_args);
            child = child->next;
        }
    }
}

static inline bool has_scl(HSD_JObj* jobj)
{
    bool result = false;
    if (jobj != NULL && jobj->scl != NULL) {
        result = true;
    }
    return result;
}

void HSD_JObjMakeMatrix(HSD_JObj* jobj)
{
    Vec3* scl;

    jobj_header_setup_matrix(jobj->parent);
    if (jobj->flags & 8) {
        if (jobj->parent != NULL && jobj->parent->scl != NULL) {
            if (jobj->scl == NULL) {
                jobj->scl = HSD_VecAlloc();
            }
            *jobj->scl = *jobj->parent->scl;
        } else {
            if (jobj->scl != NULL) {
                HSD_VecFree(jobj->scl);
                jobj->scl = NULL;
            }
        }
    } else {
        if (jobj->scl == NULL) {
            jobj->scl = HSD_VecAlloc();
        }
        if (jobj->parent != NULL && jobj->parent->scl != NULL) {
            jobj->scl->x = jobj->scale.x * jobj->parent->scl->x;
            jobj->scl->y = jobj->scale.y * jobj->parent->scl->y;
            jobj->scl->z = jobj->scale.z * jobj->parent->scl->z;
        } else {
            *jobj->scl = jobj->scale;
        }
    }
    if (jobj->flags & 0x20000) {
        if (has_scl(jobj->parent)) {
            scl = jobj->parent->scl;
        } else {
            scl = NULL;
        }
        HSD_MtxSRTQuat(jobj->mtx, &jobj->scale, &jobj->rotate,
                       &jobj->translate, scl);
    } else {
        if (has_scl(jobj->parent)) {
            scl = jobj->parent->scl;
        } else {
            scl = NULL;
        }
        HSD_MtxSRT(jobj->mtx, &jobj->scale, (Vec3*) &jobj->rotate,
                   &jobj->translate, scl);
    }
    if (jobj->parent != NULL) {
        PSMTXConcat(jobj->parent->mtx, jobj->mtx, jobj->mtx);
    }
    if (jobj->aobj != NULL && jobj->aobj->jobj != NULL) {
        Vec3 vec;
        HSD_JObj* aobj_jobj = jobj->aobj->jobj;
        jobj_header_setup_matrix(jobj->aobj->jobj);
        MTXMultVec(aobj_jobj->mtx, &jobj->translate, &vec);
        jobj->mtx[0][3] = vec.x;
        jobj->mtx[1][3] = vec.y;
        jobj->mtx[2][3] = vec.z;
    }
}

void HSD_JObjRemoveAnimByFlags(HSD_JObj* jobj, u32 flags)
{
    if (jobj != NULL) {
        if (flags & 1) {
            HSD_AObjRemove(jobj->aobj);
            jobj->aobj = NULL;
        }
        if (union_type_dobj(jobj)) {
            HSD_DObjRemoveAnimAllByFlags(jobj->u.dobj, flags);
        }
        HSD_RObjRemoveAnimAllByFlags(jobj->robj, flags);
    }
}

void HSD_JObjRemoveAnimAllByFlags(HSD_JObj* jobj, u32 flags)
{
    if (jobj != NULL) {
        HSD_JObjRemoveAnimByFlags(jobj, flags);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            HSD_JObj* child = jobj->child;
            while (child != NULL) {
                HSD_JObjRemoveAnimAllByFlags(child, flags);
                child = child->next;
            }
        }
    }
}

void HSD_JObjRemoveAnim(HSD_JObj* jobj)
{
    HSD_JObjRemoveAnimByFlags(jobj, 0x7FF);
}

void HSD_JObjRemoveAnimAll(HSD_JObj* jobj)
{
    HSD_JObjRemoveAnimAllByFlags(jobj, 0x7FF);
}

void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, u32 flags, f32 frame)
{
    bool has_dobj;
    if (jobj != NULL) {
        if (flags & 1) {
            HSD_AObjReqAnim(jobj->aobj, frame);
        }
        if (jobj->flags & (JOBJ_PTCL | JOBJ_SPLINE)) {
            has_dobj = false;
        } else {
            has_dobj = true;
        }
        if (has_dobj) {
            HSD_DObjReqAnimAllByFlags(jobj->u.dobj, frame, flags);
        }
        HSD_RObjReqAnimAllByFlags(jobj->robj, frame, flags);
    }
}

/* The child walk is inlined five levels deep in the target, which needs a
 * larger auto-inline size budget than the default. */
void HSD_JObjReqAnimAllByFlags(HSD_JObj* jobj, u32 flags, f32 frame)
{
    HSD_JObj* child;

    if (jobj == NULL) {
        return;
    }
    HSD_JObjReqAnimByFlags(jobj, flags, frame);
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        for (child = jobj->child; child != NULL; child = child->next) {
            HSD_JObjReqAnimAllByFlags(child, flags, frame);
        }
    }
}

void HSD_JObjReqAnimAll(HSD_JObj* jobj, f32 frame)
{
    HSD_JObjReqAnimAllByFlags(jobj, 0x7FF, frame);
}

void HSD_JObjReqAnim(HSD_JObj* jobj, f32 frame)
{
    HSD_JObjReqAnimByFlags(jobj, 0x7FF, frame);
}

void JObjSortAnim(HSD_AObj* aobj)
{
    HSD_FObj* fobj;
    HSD_FObj** fobj_ptr;

    if (aobj == NULL || aobj->fobj == NULL) {
        return;
    }
    for (fobj_ptr = &aobj->fobj; *fobj_ptr != NULL; fobj_ptr = &fobj->next) {
        fobj = *fobj_ptr;
        if (fobj->obj_type == TYPE_JOBJ) {
            *fobj_ptr = fobj->next;
            fobj->next = aobj->fobj;
            aobj->fobj = fobj;
            break;
        }
    }
}

void HSD_JObjAddAnim(HSD_JObj* jobj, HSD_AnimJoint* an_joint,
                     HSD_MatAnimJoint* mat_joint, HSD_ShapeAnimJoint* sh_joint)
{
    if (jobj != NULL) {
        if (an_joint != NULL) {
            if (jobj->aobj != NULL) {
                HSD_AObjRemove(jobj->aobj);
            }
            jobj->aobj = HSD_AObjLoadDesc(an_joint->aobjdesc);
            JObjSortAnim(jobj->aobj);
            HSD_RObjAddAnimAll(jobj->robj, an_joint->robj_anim);
            if (an_joint->flags & 1) {
                HSD_JObjSetFlags(jobj, JOBJ_CLASSICAL_SCALE);
            } else {
                HSD_JObjClearFlags(jobj, JOBJ_CLASSICAL_SCALE);
            }
        }
        if (union_type_dobj(jobj)) {
            HSD_DObjAddAnimAll(
                jobj->u.dobj, mat_joint != NULL ? mat_joint->matanim : NULL,
                sh_joint != NULL ? sh_joint->shapeanimdobj : NULL);
        }
    }
}

void HSD_JObjAddAnimAll(HSD_JObj* jobj, HSD_AnimJoint* ajoint,
                        HSD_MatAnimJoint* mjoint, HSD_ShapeAnimJoint* sjoint)
{
    HSD_JObj* jp;
    HSD_AnimJoint* aj;
    HSD_MatAnimJoint* mj;
    HSD_ShapeAnimJoint* sj;

    if (jobj != NULL) {
        HSD_JObjAddAnim(jobj, ajoint, mjoint, sjoint);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            jp = jobj->child;
            aj = ajoint != NULL ? ajoint->child : NULL;
            mj = mjoint != NULL ? mjoint->child : NULL;
            sj = sjoint != NULL ? sjoint->child : NULL;
            while (jp != NULL) {
                HSD_JObjAddAnimAll(jp, aj, mj, sj);
                jp = jp->next;
                aj = aj != NULL ? aj->next : NULL;
                mj = mj != NULL ? mj->next : NULL;
                sj = sj != NULL ? sj->next : NULL;
            }
        }
    }
}

typedef void (*ufc_callback)(HSD_JObj*, u32, f32);

/* Two inline helpers melee does not have: with melee's in-place PATH code
 * and callback loops (while or for), JObjUpdateFunc swaps r27/r28 (12-23). */

static inline void JObjGetPathPoint(HSD_JObj* jobj, HSD_ObjData* val,
                                    Vec3* p)
{
    HSD_JObj* jp;

    if (val->fv < 0.0L) {
        val->fv = 0.0F;
    }
    if (1.0L < val->fv) {
        val->fv = 1.0F;
    }
    HSD_ASSERT(590, jobj->aobj);
    jp = jobj->aobj->jobj;
    HSD_ASSERT(592, jp);
    HSD_ASSERT(593, jp->u.spline);
    splArcLengthPoint(p, jp->u.spline, val->fv);
}

static inline void JObjCallUpdateCallbacks(HSD_JObj* jobj, enum_t type,
                                           HSD_ObjData* val, int is_byte)
{
    HSD_SList* node;
    for (node = ufc_callbacks; node != NULL; node = node->next) {
        ufc_callback cb = node->data;
        if (is_byte) {
            cb(jobj, type, val->iv);
        } else {
            cb(jobj, type, val->fv);
        }
    }
}

void JObjUpdateFunc(void* obj, enum_t type, HSD_ObjData* val)
{
    HSD_JObj* jobj = obj;
    Vec3 p;
    HSD_RObj* robj;
    Mtx mtx;

    if (jobj != NULL) {
        switch (type) {
        case HSD_A_J_PATH:
            JObjGetPathPoint(jobj, val, &p);
            HSD_JObjSetTranslateX(jobj, p.x);
            HSD_JObjSetTranslateY(jobj, p.y);
            HSD_JObjSetTranslateZ(jobj, p.z);
            break;
        case HSD_A_J_ROTX:
            if (jobj->flags & JOBJ_JOINT1) {
                robj = HSD_RObjGetByType(jobj->robj, REFTYPE_IKHINT, 0);
                if (robj != NULL) {
                    robj->u.ik_hint.rotate_x = val->fv;
                }
            }
            HSD_JObjSetRotationX(jobj, val->fv);
            break;
        case HSD_A_J_ROTY:
            HSD_JObjSetRotationY(jobj, val->fv);
            break;
        case HSD_A_J_ROTZ:
            HSD_JObjSetRotationZ(jobj, val->fv);
            break;
        case HSD_A_J_TRAX:
            HSD_JObjSetTranslateX(jobj, val->fv);
            break;
        case HSD_A_J_TRAY:
            HSD_JObjSetTranslateY(jobj, val->fv);
            break;
        case HSD_A_J_TRAZ:
            HSD_JObjSetTranslateZ(jobj, val->fv);
            break;
        case HSD_A_J_SCAX:
            HSD_JObjSetScaleX(jobj, val->fv);
            break;
        case HSD_A_J_SCAY:
            HSD_JObjSetScaleY(jobj, val->fv);
            break;
        case HSD_A_J_SCAZ:
            HSD_JObjSetScaleZ(jobj, val->fv);
            break;
        case HSD_A_J_BRANCH:
            if (val->fv > 0.5) {
                HSD_JObjClearFlagsAll(jobj, JOBJ_HIDDEN);
            } else {
                HSD_JObjSetFlagsAll(jobj, JOBJ_HIDDEN);
            }
            break;
        case HSD_A_J_NODE:
            if (val->fv > 0.5) {
                HSD_JObjClearFlags(jobj, JOBJ_HIDDEN);
            } else {
                HSD_JObjSetFlags(jobj, JOBJ_HIDDEN);
            }
            break;
        case HSD_A_J_SETBYTE0:
        case HSD_A_J_SETBYTE1:
        case HSD_A_J_SETBYTE2:
        case HSD_A_J_SETBYTE3:
        case HSD_A_J_SETBYTE4:
        case HSD_A_J_SETBYTE5:
        case HSD_A_J_SETBYTE6:
        case HSD_A_J_SETBYTE7:
        case HSD_A_J_SETBYTE8:
        case HSD_A_J_SETBYTE9: {
            JObjCallUpdateCallbacks(jobj, type, val, 1);
            break;
        }
        case HSD_A_J_SETFLOAT0:
        case HSD_A_J_SETFLOAT1:
        case HSD_A_J_SETFLOAT2:
        case HSD_A_J_SETFLOAT3:
        case HSD_A_J_SETFLOAT4:
        case HSD_A_J_SETFLOAT5:
        case HSD_A_J_SETFLOAT6:
        case HSD_A_J_SETFLOAT7:
        case HSD_A_J_SETFLOAT8:
        case HSD_A_J_SETFLOAT9: {
            JObjCallUpdateCallbacks(jobj, type, val, 0);
            break;
        }
        case 0x28: {
            s32 iv = val->iv;
            s32 lo = iv & 0x3F;
            s32 hi = iv >> 6 & 0xFFFFFF;
            if (dptcl_callback != NULL) {
                dptcl_callback(0, lo, hi, jobj);
            }
        } break;
        case 0x29:
            if (jsound_callback != NULL) {
                jsound_callback(val->iv);
            }
            break;
        case 0x2A:
            if (ptcltgt_callback != NULL) {
                ptcltgt_callback(jobj, val->iv);
            }
            break;
        case 0x32:
            jobj->mtx[0][0] = val->p.x;
            jobj->mtx[1][0] = val->p.y;
            jobj->mtx[2][0] = val->p.z;
            break;
        case 0x33:
            jobj->mtx[0][1] = val->p.x;
            jobj->mtx[1][1] = val->p.y;
            jobj->mtx[2][1] = val->p.z;
            break;
        case 0x34:
            jobj->mtx[0][2] = val->p.x;
            jobj->mtx[1][2] = val->p.y;
            jobj->mtx[2][2] = val->p.z;
            break;
        case 0x35:
            jobj->mtx[0][3] = val->p.x;
            jobj->mtx[1][3] = val->p.y;
            jobj->mtx[2][3] = val->p.z;
            break;
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
            if (jobj->parent != NULL) {
                HSD_MtxInverseConcat(jobj->parent->mtx, jobj->mtx, mtx);
            } else {
                PSMTXCopy(jobj->mtx, mtx);
            }
            if (type == 0x36U || type == 0x38U) {
                HSD_MtxGetTranslate(mtx, &jobj->translate);
            }
            if (type == 0x36U || type == 0x37U) {
                HSD_MtxGetRotation(mtx, (Vec3*) &jobj->rotate);
            }
            if (type == 0x36U || type == 0x39U) {
                HSD_MtxGetScale(mtx, &jobj->scale);
            }
            break;
        }
    }
}

void HSD_JObjAnim(HSD_JObj* jobj)
{
    if (jobj != NULL) {
        HSD_JObjCheckDepend(jobj);
        HSD_AObjInterpretAnim(jobj->aobj, jobj, HSD_JOBJ_METHOD(jobj)->update);
        HSD_RObjAnimAll(jobj->robj);
        if (union_type_dobj(jobj)) {
            HSD_DObjAnimAll(jobj->u.dobj);
        }
    }
}

void JObjAnimAll(HSD_JObj* jobj)
{
    HSD_JObj* child;
    if (jobj != NULL) {
        HSD_JObjAnim(jobj);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            child = jobj->child;
            while (child != NULL) {
                JObjAnimAll(child);
                child = child->next;
            }
        }
    }
}

void HSD_JObjAnimAll(HSD_JObj* jobj)
{
    if (jobj != NULL) {
        HSD_AObjInitEndCallBack();
        JObjAnimAll(jobj);
        HSD_AObjInvokeCallBacks();
    }
}

/* mkgp2: an instance is drawn with the caller's view matrix when given,
 * otherwise with the current camera's. HSD_JObjDispAll inlines this and
 * itself; written `if (vmtx)`, CW folds the test where vmtx is the caller's
 * local matrix (with `vmtx != NULL` it does not). */
void JObjMakeInstanceMtx(MtxPtr vmtx, HSD_JObj* jobj, Mtx mtx)
{
    HSD_CObj* cobj;

    jobj_header_setup_matrix(jobj);
    jobj_header_setup_matrix(jobj->child);
    PSMTXInverse(jobj->child->mtx, mtx);
    PSMTXConcat(jobj->mtx, mtx, mtx);
    if (vmtx) {
        PSMTXConcat(vmtx, mtx, mtx);
    } else {
        cobj = HSD_CObjGetCurrent();
        if (cobj != NULL) {
            PSMTXConcat(jobj_header_viewing_matrix(cobj), mtx, mtx);
        }
    }
}

void HSD_JObjDispAll(HSD_JObj* jobj, Mtx vmtx, u32 flags, u32 rendermode)
{
    if (jobj == NULL) {
        return;
    }
    if (jobj->flags & JOBJ_INSTANCE) {
        if (!(jobj->flags & JOBJ_HIDDEN)) {
            Mtx mtx;
            JObjMakeInstanceMtx(vmtx, jobj, mtx);
            HSD_JObjDispAll(jobj->child, mtx, flags, rendermode);
        }
    } else {
        if (jobj->flags & (flags << 18)) {
            HSD_JObjDisp(jobj, vmtx, flags, rendermode);
        }
        if (jobj->flags & (flags << 28)) {
            for (jobj = jobj->child; jobj != NULL; jobj = jobj->next) {
                HSD_JObjDispAll(jobj, vmtx, flags, rendermode);
            }
        }
    }
}

MtxPtr HSD_CObjGetViewingMtxPtrDirect(HSD_CObj* cobj)
{
    return cobj->view_mtx;
}

void HSD_JObjSetupMatrix(HSD_JObj* jobj)
{
    if (!jobj || !HSD_JObjMtxIsDirty(jobj)) {
        return;
    }
    HSD_JObjSetupMatrixSub(jobj);
}

void HSD_JObjSetDefaultClass(HSD_ClassInfo* info)
{
    if (info != NULL) {
        HSD_ASSERT(0x3A5, hsdIsDescendantOf(info, &hsdJObj));
    }
    default_class = info;
}

static inline HSD_JObj* JObjLoadJointSub(HSD_Joint* joint, HSD_JObj* parent)
{
    HSD_JObj* jobj;
    HSD_ClassInfo* info;
    if (joint == NULL) {
        return NULL;
    }
    if (joint->class_name == NULL ||
        !(info = hsdSearchClassInfo(joint->class_name)))
    {
        jobj = HSD_JObjAlloc();
    } else {
        jobj = hsdNew(info);
        HSD_ASSERT(981, jobj);
    }
    HSD_JOBJ_METHOD(jobj)->load(jobj, joint, parent);
    return jobj;
}

s32 JObjLoad(HSD_JObj* jobj, HSD_Joint* joint, HSD_JObj* parent)
{
    HSD_Joint* cjoint;

    jobj->child = NULL;
    jobj->next = NULL;
    jobj->parent = NULL;
    jobj->flags |= joint->flags;
    if (union_type_spline(jobj)) {
        jobj->u.spline = joint->u.spline;
    } else if (union_type_ptcl(jobj)) {
        HSD_SList* slist;
        jobj->u.ptcl = joint->u.ptcl;
        slist = joint->u.ptcl;
        while (slist != NULL) {
            *(u32*) &slist->data |= 0x80000000;
            slist = slist->next;
        }
    } else {
        jobj->u.dobj = HSD_DObjLoadDesc(joint->u.dobjdesc);
    }
    jobj->robj = HSD_RObjLoadDesc(joint->robjdesc);
    jobj->rotate.x = joint->rotation.x;
    jobj->rotate.y = joint->rotation.y;
    jobj->rotate.z = joint->rotation.z;
    jobj->scale = joint->scale;
    jobj->translate = joint->position;
    PSMTXIdentity(jobj->mtx);
    jobj->scl = NULL;
    if (joint->mtx != NULL) {
        jobj->envelopemtx = HSD_MtxAlloc();
        memcpy(jobj->envelopemtx, joint->mtx, sizeof(Mtx));
    }
    HSD_IDInsertToTable(NULL, (HSD_IDKey) joint, jobj);
    jobj->id = (HSD_IDKey) joint;
    if (!(joint->flags & JOBJ_INSTANCE)) {
        for (cjoint = joint->child; cjoint != NULL; cjoint = cjoint->next) {
            HSD_JObj* child = JObjLoadJointSub(cjoint, jobj);
            if (child == NULL) {
                return -1;
            }
            HSD_JObjAddChild(jobj, child);
        }
    }
    return 0;
}

/* mkgp2: find the jobj built from `joint` in a tree loaded from joint_root. */
HSD_JObj* HSD_JObjFindByJoint(HSD_Joint* joint, HSD_Joint* joint_root,
                      HSD_JObj* jobj_root)
{
    HSD_Joint* jnt;
    HSD_JObj* jp;
    HSD_JObj* found;

    if (joint_root != NULL) {
        HSD_ASSERT(1059, jobj_root);
        jnt = joint_root;
        jp = jobj_root;
        while (jnt != NULL) {
            HSD_ASSERT(1061, jp);
            if (jnt == joint) {
                return jp;
            }
            if (!(jp->flags & JOBJ_INSTANCE)) {
                found = HSD_JObjFindByJoint(joint, jnt->child, jp->child);
                if (found != NULL) {
                    return found;
                }
            }
            jnt = jnt->next;
            jp = jp->next;
        }
    } else {
        HSD_ASSERT(1070, jobj_root == NULL);
    }
    return NULL;
}

HSD_JObj* HSD_JObjLoadJoint(HSD_Joint* joint)
{
    HSD_JObj* jobj = JObjLoadJointSub(joint, 0);
    HSD_JObjResolveRefsAll(jobj, joint);
    return jobj;
}

void HSD_JObjResolveRefs(HSD_JObj* jobj, HSD_Joint* joint)
{
    u8 _[4];

    if (jobj == NULL || joint == NULL) {
        return;
    }

    HSD_RObjResolveRefsAll(jobj->robj, joint->robjdesc);
    if (!!(jobj->flags & JOBJ_INSTANCE)) {
        HSD_JObjUnref(jobj->child);
        jobj->child =
            HSD_IDGetData((HSD_IDKey) joint->child, NULL);
        HSD_ASSERT(1119, jobj->child);
        HSD_JObjRef(jobj->child);
    }
    if (union_type_dobj(jobj)) {
        HSD_DObjResolveRefsAll(jobj->u.dobj, joint->u.dobjdesc);
    }
}

void HSD_JObjResolveRefsAll(HSD_JObj* jobj, HSD_Joint* joint)
{
    u8 _[4];

    while (jobj != NULL && joint != NULL) {
        HSD_JObjResolveRefs(jobj, joint);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            HSD_JObjResolveRefsAll(jobj->child, joint->child);
        }
        jobj = jobj->next;
        joint = joint->next;
    }
}

void HSD_JObjUnref(HSD_JObj* jobj)
{
    if (jobj != NULL && ref_DEC(jobj)) {
        if (iref_CNT(jobj) - 1 < 0) {
            hsdDelete(jobj);
        } else {
            iref_INC(jobj);
            HSD_JOBJ_METHOD(jobj)->release_child(jobj);
            if (iref_DEC(jobj)) {
                hsdDelete(jobj);
            }
        }
    }
}

void HSD_JObjUnrefThis(HSD_JObj* jobj)
{
    if (jobj != NULL && iref_DEC(jobj) && ref_CNT(jobj) < 0) {
        hsdDelete(jobj);
    }
}

HSD_JObj* HSD_JObjGetPrev(HSD_JObj*);

HSD_JObj* HSD_JObjRemove(HSD_JObj* jobj)
{
    HSD_JObj* child;
    HSD_JObj* next;
    HSD_JObj* prev;

    if (jobj == NULL) {
        return 0;
    }
    child = jobj->child;
    if (child != NULL) {
        HSD_ASSERT(1216, child->next == NULL);
    }

    next = child != NULL ? child : jobj->next;

    prev = HSD_JObjGetPrev(jobj);
    if (prev != NULL) {
        prev->next = next;
    } else if (jobj->parent != NULL) {
        jobj->parent->child = next;
    }
    if (next != NULL && next == child) {
        next->next = jobj->next;
        next->parent = jobj->parent;
    }
    jobj->parent = NULL;
    jobj->child = NULL;
    jobj->next = NULL;
    HSD_JObjUnref(jobj);
    return child;
}

void HSD_JObjRemoveAll(HSD_JObj* jobj)
{
    HSD_JObj* prev;
    HSD_JObj* next;

    if (jobj == NULL) {
        return;
    }
    if (jobj->parent != NULL) {
        prev = HSD_JObjGetPrev(jobj);
        if (prev != NULL) {
            prev->next = NULL;
        } else {
            jobj->parent->child = NULL;
        }
    }
    while (jobj != NULL) {
        next = jobj->next;
        jobj->parent = NULL;
        jobj->next = NULL;
        HSD_JObjUnref(jobj);
        jobj = next;
    }
}

void RecalcParentTrspBits(HSD_JObj* jobj)
{
    while (jobj != NULL) {
        HSD_JObj* child = jobj->child;
        u32 flags = ~JOBJ_ROOT_MASK;
        while (child != NULL) {
            flags |= (child->flags | child->flags << 10) & JOBJ_ROOT_MASK;
            child = child->next;
        }
        if (!(jobj->flags & ~flags)) {
            break;
        }
        jobj->flags &= flags;
        jobj = jobj->next;
    }
}

static void UpdateParentTrspBits(HSD_JObj* jobj, HSD_JObj* child)
{
    u32 flags = (child->flags | (child->flags << 10)) & JOBJ_ROOT_MASK;
    while (jobj != NULL) {
        if (!(flags & ~jobj->flags)) {
            break;
        }
        jobj->flags |= flags;
        jobj = jobj->parent;
    }
}

void HSD_JObjAddChild(HSD_JObj* jobj, HSD_JObj* child)
{
    HSD_JObj* last;

    if (jobj == NULL || child == NULL) {
        return;
    }
    HSD_ASSERTREPORT(1353, child->parent == NULL,
                     "child should be a orphan.\n");
    HSD_ASSERTREPORT(1354, child->next == NULL,
                     "child should not have siblings");
    if (jobj->child == NULL) {
        jobj->child = child;
    } else {
        HSD_ASSERT(1360, !(jobj->flags & JOBJ_INSTANCE));
        last = jobj->child;
        while (last->next != NULL) {
            HSD_ASSERT(1363, last != child);
            last = last->next;
        }
        last->next = child;
    }
    child->parent = jobj;
    UpdateParentTrspBits(jobj, child);
}

HSD_JObj* HSD_JObjReparent(HSD_JObj* jobj, HSD_JObj* parent)
{
    HSD_JObj* next;

    if (jobj == NULL) {
        return NULL;
    }
    next = jobj->next;
    if (jobj->parent != NULL) {
        if (jobj->parent->child == jobj) {
            jobj->parent->child = next;
        } else {
            HSD_JObj* prev = HSD_JObjGetPrev(jobj);
            HSD_ASSERT(1394, prev);
            prev->next = next;
        }
        RecalcParentTrspBits(jobj->parent);
        jobj->parent = NULL;
    }
    jobj->next = NULL;
    HSD_JObjAddChild(parent, jobj);
    return next;
}

void HSD_JObjAddNext(HSD_JObj* jobj, HSD_JObj* next)
{
    HSD_JObj* cur;

    if (jobj == NULL || next == NULL) {
        return;
    }
    if (jobj->parent != NULL) {
        cur = jobj->parent->child;
        jobj->parent->child = NULL;
        jobj->flags &= ~JOBJ_ROOT_MASK;
    } else {
        cur = jobj;
    }
    HSD_JObjReparent(next, jobj->parent);
    if (next->child != NULL) {
        HSD_JObj* child = next->child;
        while (child->next != NULL) {
            child = child->next;
        }
        child->next = cur;
    } else {
        next->child = cur;
    }
    while (cur != NULL) {
        cur->parent = next;
        UpdateParentTrspBits(next, cur);
        cur = cur->next;
    }
}

HSD_JObj* HSD_JObjGetPrev(HSD_JObj* jobj)
{
    HSD_JObj* cur;

    if (jobj == NULL || jobj->parent == NULL) {
        return NULL;
    }
    if (jobj == jobj->parent->child) {
        return NULL;
    }
    cur = jobj->parent->child;
    while (cur != NULL) {
        if (cur->next == jobj) {
            return cur;
        }
        cur = cur->next;
    }
    HSD_Panic(__FILE__, 1519,
              "can not find specified jobj. maybe jobj tree is broken.\n");
    return NULL;
}

HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj)
{
    if (jobj == NULL || !union_type_dobj(jobj)) {
        return NULL;
    }
    return jobj->u.dobj;
}

void HSD_JObjAddDObj(HSD_JObj* jobj, HSD_DObj* dobj)
{
    if (jobj == NULL || dobj == NULL || !union_type_dobj(jobj)) {
        return;
    }
    dobj->next = jobj->u.dobj;
    jobj->u.dobj = dobj;
}

static inline HSD_RObj* robj_set_next(HSD_RObj* robj, HSD_RObj* next)
{
    if (robj == NULL) {
        return next;
    }
    robj->next = next;
    return robj;
}

void HSD_JObjPrependRObj(HSD_JObj* jobj, HSD_RObj* robj)
{
    if (jobj == NULL || robj == NULL) {
        return;
    }
    jobj->robj = robj_set_next(robj, jobj->robj);
}

void HSD_JObjDeleteRObj(HSD_JObj* jobj, HSD_RObj* robj)
{
    if (jobj == NULL || robj == NULL) {
        return;
    }
    if (robj != NULL) {
        HSD_RObj** cur_ptr = &jobj->robj;
        HSD_RObj* cur;
        while (*cur_ptr != NULL) {
            cur = *cur_ptr;
            if (cur == robj) {
                *cur_ptr = cur->next;
                robj->next = NULL;
                return;
            }
            cur_ptr = &cur->next;
        }
    }
}

u32 HSD_JObjGetFlags(HSD_JObj* jobj)
{
    if (jobj != NULL) {
        return jobj->flags;
    }
    return 0;
}

void HSD_JObjSetFlags(HSD_JObj* jobj, u32 flags)
{
    if (jobj != NULL) {
        if ((jobj->flags ^ flags) & JOBJ_CLASSICAL_SCALE) {
            (HSD_JObjSetMtxDirty)(jobj);
        }
        jobj->flags |= flags;
    }
}

void HSD_JObjSetFlagsAll(HSD_JObj* jobj, u32 flags)
{
    if (jobj != NULL) {
        HSD_JObjSetFlags(jobj, flags);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            HSD_JObj* i;
            for (i = jobj->child; i != NULL; i = i->next) {
                HSD_JObjSetFlagsAll(i, flags);
            }
        }
    }
}

void HSD_JObjClearFlags(HSD_JObj* jobj, u32 mask)
{
    if (jobj != NULL) {
        if ((jobj->flags ^ mask) & JOBJ_CLASSICAL_SCALE) {
            (HSD_JObjSetMtxDirty)(jobj);
        }
        jobj->flags &= ~mask;
    }
}

void HSD_JObjClearFlagsAll(HSD_JObj* jobj, u32 flags)
{
    if (jobj != NULL) {
        HSD_JObjClearFlags(jobj, flags);
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            HSD_JObj* i;
            for (i = jobj->child; i != NULL; i = i->next) {
                HSD_JObjClearFlagsAll(i, flags);
            }
        }
    }
}

/* mkgp2: destroys the object through its class without releasing it first. */
void HSD_JObjDestroy(HSD_JObj* jobj)
{
    if (jobj != NULL) {
        HSD_CLASS_METHOD(jobj)->destroy((HSD_Class*) jobj);
    }
}

HSD_JObj* HSD_JObjAlloc(void)
{
    HSD_JObj* jobj =
        hsdNew(default_class != NULL ? default_class : &hsdJObj.parent.parent);
    HSD_ASSERT(2006, jobj);
    return jobj;
}

void HSD_JObjSetCurrent(HSD_JObj* jobj)
{
    HSD_JObjRef(jobj);
    HSD_JObjUnref(current_jobj);
    current_jobj = jobj;
}

HSD_JObj* HSD_JObjGetCurrent(void)
{
    return current_jobj;
}

static inline HSD_JObj* jobj_get_joint2(HSD_JObj* jobj)
{
    while (jobj != NULL) {
        if ((jobj->flags & JOBJ_EFFECTOR) == JOBJ_JOINT2) {
            return jobj;
        }
        jobj = jobj->next;
    }
    return NULL;
}

static inline HSD_JObj* jobj_get_effector(HSD_JObj* jobj)
{
    while (jobj != NULL) {
        if ((jobj->flags & JOBJ_EFFECTOR) == JOBJ_EFFECTOR) {
            return jobj;
        }
        jobj = jobj->next;
    }
    return NULL;
}

/// Note: this must not be declared inline, so that
/// the "eff" assertion string data is placed before "robj".
HSD_JObj* jobj_get_effector_checked(HSD_JObj* eff)
{
    eff = jobj_get_effector(eff);
    HSD_ASSERT(2084, eff);
    if (HSD_RObjGetByType(eff->robj, REFTYPE_JOBJ, 1) != NULL) {
        return eff;
    } else {
        return NULL;
    }
}


/// @todo Variables @c hSq and @c len2Sq are used uninitialized
///       whenever 'if' condition is false.
void resolveIKJoint1(HSD_JObj* jobj)
{
    HSD_JObj* parent;
    HSD_JObj* effector;
    HSD_JObj* joint2;
    Vec3* scl;
    f32 lenDiff;
    f32 temp_f1_8;
    f32 distSq;
    f32 len1;
    f32 len1Sq;
    f32 alongSq;
    Vec3 scale = { 1.0F, 1.0F, 1.0F };
    static const Vec3 zero_vec = { 0.0F, 0.0F, 0.0F };
    f32 along;
    f32 len2;
    f32 height;
    f32 len2Sq;
    f32 hSq;
    f32 twist;
    f32 sideInvLen;
    f32 upInvLen;
    Vec3 origin;

    u8 _[4];

    f32 alongInvLen;
    f32 xInvLen;
    f32 k;
    s32 flip;
    HSD_RObj* robj;
    Vec3 xAxis;
    Vec3 toEffector;
    Vec3 sideN;
    HSD_IKHint* new_var;
    Vec3 upN;
    Vec3 dir;
    Vec3 up;
    Vec3 side;
    Mtx rot;

    flip = 0;
    len2 = 0.0F;
    joint2 = jobj_get_joint2(jobj->child);
    origin = zero_vec;
    scl = jobj->scl;
    k = 1e-8F;
    if (scl != NULL) {
        scale = *scl;
    }
    robj = HSD_RObjGetByType(jobj->robj, REFTYPE_IKHINT, 0);
    HSD_ASSERT(0x853, robj);
    new_var = &robj->u.ik_hint;
    twist = new_var->rotate_x;
    len1 = new_var->bone_length * scale.x;
    if (joint2 != NULL) {
        robj = HSD_RObjGetByType(joint2->robj, REFTYPE_IKHINT, 0);
        HSD_ASSERT(0x85E, robj);
        len2 = robj->u.ik_hint.bone_length * joint2->scale.x * scale.x;
        flip = robj->flags & 4 ? 1 : 0;
        effector = jobj_get_effector_checked(joint2->child);
    } else {
        effector = jobj_get_effector_checked(jobj->child);
    }
    if (effector != NULL) {
        if ((HSD_RObjGetByType(jobj->robj, REFTYPE_JOBJ, 3) == NULL) &&
            (jobj != NULL))
        {
            if (jobj->robj != NULL) {
                HSD_RObjUpdateAll(jobj->robj, jobj, HSD_JOBJ_METHOD(jobj)->update);
                if (HSD_JObjMtxIsDirty(jobj)) {
                    HSD_JOBJ_METHOD(jobj)->make_mtx(jobj);
                    jobj->flags &= 0xFFFFFFBF;
                }
            }
        }
        parent = jobj->parent;
        if (parent != NULL) {
            HSD_MtxGetTranslate(parent->mtx, &origin);
        }
        HSD_RObjGetGlobalPosition(effector->robj, 1, &effector->translate);
        VECSubtract(&effector->translate, &origin, &toEffector);
        distSq = VECDotProduct(&toEffector, &toEffector);

        if (distSq > k) {
            dir = toEffector;
            if (HSD_RObjGetGlobalPosition(jobj->robj, 3, &up)) {
                VECSubtract(&up, &origin, &up);
                if (twist != 0.0F) {
                    PSMTXRotAxisRad(rot, &dir, twist);
                    MTXMultVec(rot, &up, &up);
                }
                VECCrossProduct(&dir, &up, &side);
                VECCrossProduct(&side, &dir, &up);
            } else {
                side.x = jobj->mtx[0][2];
                side.y = jobj->mtx[1][2];
                side.z = jobj->mtx[2][2];
                VECCrossProduct(&side, &dir, &up);
                VECCrossProduct(&dir, &up, &side);
            }
            sideInvLen = sqrtf(1.0F / (1e-10F + VECDotProduct(&side, &side)));
            VECScale(&side, &sideN, sideInvLen);
            upInvLen = sqrtf(1.0F / (1e-10F + VECDotProduct(&up, &up)));
            VECScale(&up, &upN, upInvLen);
            len1Sq = len1 * len1;
            len2Sq = len2 * len2;
            lenDiff = len1Sq - len2Sq;
            hSq = 0.25F * (((2.0F * (len1Sq + len2Sq)) - distSq) -
                               ((lenDiff * lenDiff) / distSq));
            if (hSq < 0.0F) {
                hSq = 0.0F;
            }
            alongSq = (len1Sq - hSq) / distSq;
            alongInvLen = sqrtf(1.0F / (1e-10F + alongSq));
            along = alongSq * alongInvLen;
            k = sqrtf(1.0F / (1e-10F + hSq));
            height = hSq * k;
        } else {
            along = 0.0F;
            height = len1;
        }
        if (flip != 0) {
            height = -height;
        }
        if ((len2Sq - hSq) < distSq) {
            VECScale(&toEffector, &xAxis, along);
        } else {
            VECScale(&toEffector, &xAxis, -along);
        }
        VECScale(&upN, &up, height);
        VECAdd(&xAxis, &up, &xAxis);
        xInvLen = sqrtf(1.0F / (1e-10F + PSVECDotProduct(&xAxis, &xAxis)));
        VECScale(&xAxis, &xAxis, xInvLen);
        jobj->mtx[0][0] = xAxis.x * scale.x;
        jobj->mtx[1][0] = xAxis.y * scale.x;
        jobj->mtx[2][0] = xAxis.z * scale.x;
        VECCrossProduct(&sideN, &xAxis, &up);
        jobj->mtx[0][1] = up.x * scale.y;
        jobj->mtx[1][1] = up.y * scale.y;
        jobj->mtx[2][1] = up.z * scale.y;
        jobj->mtx[0][2] = sideN.x * scale.z;
        jobj->mtx[1][2] = sideN.y * scale.z;
        jobj->mtx[2][2] = sideN.z * scale.z;
        jobj->mtx[0][3] = origin.x;
        jobj->mtx[1][3] = origin.y;
        jobj->mtx[2][3] = origin.z;
    }
}

static const Vec3 unit_scale = { 1.0F, 1.0F, 1.0F };

void resolveIKJoint2(HSD_JObj* jobj)
{
    f32 angle;
    Vec3 scale;
    Vec3 origin;
    Vec3 parentPos;
    Vec3 xAxis;
    Vec3 yAxis;
    Vec3 zAxis;
    Mtx rot;
    Vec3 parentX;
    Vec3 parentZ;

    u8 _[4];

    HSD_JObj* effector;
    f32 cosAngle;
    f32 bend;
    f32 parentScaleX;
    f32 xInvLen;
    f32 yInvLen;
    s32 clamped;
    s32 flip;
    HSD_RObj* minLimit;
    HSD_RObj* maxLimit;
    HSD_RObj* robj;

    parentScaleX = 1.0F;
    scale = unit_scale;
    effector = jobj_get_effector_checked(jobj->child);
    if (effector == NULL || jobj->parent == NULL) {
        return;
    }
    if (jobj->scl != NULL) {
        scale = *jobj->scl;
    }
    {
        MtxPtr mtx = jobj->parent->mtx;
        parentPos.x = mtx[0][3];
        parentPos.y = mtx[1][3];
        parentPos.z = mtx[2][3];
    }
    {
        MtxPtr mtx = jobj->parent->mtx;
        xAxis.x = mtx[0][0];
        xAxis.y = mtx[1][0];
        xAxis.z = mtx[2][0];
    }
    xInvLen = sqrtf(1.0F / (1e-10F + VECDotProduct(&xAxis, &xAxis)));
    VECScale(&xAxis, &xAxis, xInvLen);
    if (jobj->parent->scl != NULL) {
        parentScaleX = jobj->parent->scl->x;
    }
    robj = HSD_RObjGetByType(jobj->parent->robj, REFTYPE_IKHINT, 0);
    HSD_ASSERT(0x8FC, robj);
    VECScale(&xAxis, &xAxis, robj->u.ik_hint.bone_length * parentScaleX);
    VECAdd(&parentPos, &xAxis, &origin);
    VECSubtract(&effector->translate, &origin, &xAxis);
    VECScale(&xAxis, &xAxis,
             sqrtf(1.0F / (1e-10F + VECDotProduct(&xAxis, &xAxis))));
    minLimit = HSD_RObjGetByType(jobj->robj, 0x20000000, 5);
    maxLimit = HSD_RObjGetByType(jobj->robj, 0x20000000, 6);
    if ((minLimit != NULL) || (maxLimit != NULL)) {
        clamped = 0;
        robj = HSD_RObjGetByType(jobj->robj, REFTYPE_IKHINT, 0);
        HSD_ASSERT(0x91E, robj);
        flip = robj->flags & 4 ? 1 : 0;
        {
            MtxPtr mtx = jobj->parent->mtx;
            parentX.x = mtx[0][0];
            parentX.y = mtx[1][0];
            parentX.z = mtx[2][0];
        }
        VECNormalize(&parentX, &parentX);
        cosAngle = VECDotProduct(&parentX, &xAxis);
        if (cosAngle >= 1.0F) {
            angle = 0.0F;
        } else if (cosAngle <= -1.0F) {
            angle = M_PI;
        } else {
            angle = acos(cosAngle);
        }
        bend = angle;
        if (flip == 0) {
            bend = -angle;
        }
        if (minLimit != NULL && bend < minLimit->u.limit) {
            bend = minLimit->u.limit;
            clamped = 1;
        } else if (maxLimit != NULL) {
            if (maxLimit->u.limit < bend) {
                bend = maxLimit->u.limit;
                clamped = 1;
            }
        }
        if (clamped != 0) {
            {
                MtxPtr mtx = jobj->parent->mtx;
                parentZ.x = mtx[0][2];
                parentZ.y = mtx[1][2];
                parentZ.z = mtx[2][2];
            }
            PSMTXRotAxisRad(rot, &parentZ, bend);
            MTXMultVec(rot, &parentX, &xAxis);
        }
    }
    {
        MtxPtr mtx = jobj->parent->mtx;
        zAxis.x = mtx[0][2];
        zAxis.y = mtx[1][2];
        zAxis.z = mtx[2][2];
    }
    VECCrossProduct(&zAxis, &xAxis, &yAxis);
    yInvLen = sqrtf(1.0F / (1e-10F + VECDotProduct(&yAxis, &yAxis)));
    VECScale(&yAxis, &yAxis, yInvLen);
    VECCrossProduct(&xAxis, &yAxis, &zAxis);
    jobj->mtx[0][0] = xAxis.x * scale.x;
    jobj->mtx[1][0] = xAxis.y * scale.x;
    jobj->mtx[2][0] = xAxis.z * scale.x;
    jobj->mtx[0][1] = yAxis.x * scale.y;
    jobj->mtx[1][1] = yAxis.y * scale.y;
    jobj->mtx[2][1] = yAxis.z * scale.y;
    jobj->mtx[0][2] = zAxis.x * scale.z;
    jobj->mtx[1][2] = zAxis.y * scale.z;
    jobj->mtx[2][2] = zAxis.z * scale.z;
    jobj->mtx[0][3] = origin.x;
    jobj->mtx[1][3] = origin.y;
    jobj->mtx[2][3] = origin.z;
}

void HSD_JObjSetupMatrixSub(HSD_JObj* jobj)
{
    Vec3 tip;
    Vec3 origin;
    Vec3 axis;
    HSD_JObj* parent;
    HSD_RObj* robj;
    f32 x_scale;

    HSD_JOBJ_METHOD(jobj)->make_mtx(jobj);
    jobj->flags &= ~JOBJ_MTX_DIRTY;
    if (!(jobj->flags & JOBJ_USER_DEF_MTX)) {
        switch (jobj->flags & JOBJ_JOINT) {
        case JOBJ_JOINT1:
            resolveIKJoint1(jobj);
            break;
        case JOBJ_JOINT2:
            resolveIKJoint2(jobj);
            break;
        case JOBJ_EFFECTOR:
            parent = jobj->parent;
            x_scale = 1.0F;
            if (parent != NULL) {
                robj = HSD_RObjGetByType(parent->robj, REFTYPE_IKHINT, 0);
                if (robj != NULL) {
                    origin.x = parent->mtx[0][3];
                    origin.y = parent->mtx[1][3];
                    origin.z = parent->mtx[2][3];
                    axis.x = parent->mtx[0][0];
                    axis.y = parent->mtx[1][0];
                    axis.z = parent->mtx[2][0];
                    VECScale(
                        &axis, &axis,
                        sqrtf(1.0F / (1e-10F + VECDotProduct(&axis, &axis))));
                    if (parent->scl != NULL) {
                        x_scale = parent->scl->x;
                    }
                    VECScale(&axis, &axis,
                             robj->u.ik_hint.bone_length * x_scale);
                    VECAdd(&origin, &axis, &tip);
                    jobj->mtx[0][3] = tip.x;
                    jobj->mtx[1][3] = tip.y;
                    jobj->mtx[2][3] = tip.z;
                }
            }
            break;
        default:
            if (jobj->robj != NULL && jobj != NULL && jobj->robj != NULL) {
                HSD_RObjUpdateAll(jobj->robj, jobj, HSD_JOBJ_METHOD(jobj)->update);
                if (HSD_JObjMtxIsDirty(jobj)) {
                    HSD_JOBJ_METHOD(jobj)->make_mtx(jobj);
                    jobj->flags &= ~JOBJ_MTX_DIRTY;
                }
            }
            break;
        }
        jobj->flags &= ~JOBJ_MTX_DIRTY;
    }
}

void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj)
{
    jobj->flags |= 0x40;
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        HSD_JObj* child = jobj->child;
        while (child != NULL) {
            if (!(child->flags & JOBJ_MTX_INDEP_PARENT)) {
                if (!HSD_JObjMtxIsDirty(child)) {
                    HSD_JObjSetMtxDirtySub(child);
                }
            }
            child = child->next;
        }
    }
}

void HSD_JObjSetDPtclCallback(DPCtlCallback cb)
{
    dptcl_callback = cb;
}

int JObjInit(HSD_Class* o)
{
    int status = HSD_OBJECT_PARENT_INFO(&hsdJObj)->init(o);
    if (status >= 0) {
        HSD_JObj* jobj = (HSD_JObj*) o;
        status = 0;
        jobj->flags = JOBJ_MTX_DIRTY;
        jobj->scale.x = 1.0F;
        jobj->scale.y = 1.0F;
        jobj->scale.z = 1.0F;
    }
    return status;
}

void JObjReleaseChild(HSD_JObj* jobj)
{
    HSD_JObj* child;
    if ((child = jobj->child) != NULL) {
        if (jobj->flags & JOBJ_INSTANCE) {
            HSD_JObjUnref(child);
        } else {
            child->parent = NULL;
            HSD_JObjRemoveAll(jobj->child);
        }
        jobj->child = NULL;
    }
    if (jobj->parent != NULL) {
        HSD_JObjReparent(jobj, NULL);
    }
    if (union_type_dobj(jobj)) {
        if (jobj->u.dobj != NULL) {
            HSD_DObjRemoveAll(jobj->u.dobj);
            jobj->u.dobj = NULL;
        }
    }
    if (jobj->robj != NULL) {
        HSD_RObjRemoveAll(jobj->robj);
        jobj->robj = NULL;
    }
    if (jobj->aobj != NULL) {
        HSD_AObjRemove(jobj->aobj);
        jobj->aobj = NULL;
    }
}

void JObjRelease(HSD_Class* o)
{
    HSD_JObj* jobj = (HSD_JObj*) o;
    HSD_JOBJ_METHOD(jobj)->release_child(jobj);

    if (HSD_IDGetDataFromTable(NULL, jobj->id, NULL) == jobj) {
        HSD_IDKey id = jobj->id;
        HSD_IDRemoveByIDFromTable(NULL, id);
    }
    if (jobj->scl != NULL) {
        HSD_VecFree(jobj->scl);
    }
    if (jobj->envelopemtx != NULL) {
        HSD_MtxFree(jobj->envelopemtx);
    }
    HSD_OBJECT_PARENT_INFO(&hsdJObj)->release(o);
}

void JObjAmnesia(HSD_ClassInfo* info)
{
    if (info == HSD_CLASS_INFO(default_class)) {
        default_class = NULL;
    }
    if (info == HSD_CLASS_INFO(&hsdJObj)) {
        ufc_callbacks = NULL;
        current_jobj = NULL;
    }
    HSD_OBJECT_PARENT_INFO(&hsdJObj)->amnesia(info);
}

#ifdef MUST_MATCH
static char unused3[] = "jobj[%d,%d]";
static char unused4[] = "SKELETON_ROOT ";
static char unused5[] = "SKELETON ";
static char unused6[] = "ENVELOPE_MODEL ";
static char unused7[] = "EFFECTOR ";
static char unused8[] = "  rot(L): ";
static char unused9[] = "  sca(L): ";
static char unused10[] = "  tra(L): ";
static char unused11[] = "  rot(G): ";
static char unused12[] = "  sca(G): ";
static char unused13[] = "  tra(G): ";
#endif

void JObjInfoInit(void)
{
    hsdInitClassInfo(HSD_CLASS_INFO(&hsdJObj), HSD_CLASS_INFO(&hsdObj),
                     "sysdolphin_base_library", "hsd_jobj",
                     sizeof(HSD_JObjInfo), sizeof(HSD_JObj));
    HSD_CLASS_INFO(&hsdJObj)->init = JObjInit;
    HSD_CLASS_INFO(&hsdJObj)->release = JObjRelease;
    HSD_CLASS_INFO(&hsdJObj)->amnesia = JObjAmnesia;
    HSD_JOBJ_INFO(&hsdJObj)->make_mtx = HSD_JObjMakeMatrix;
    HSD_JOBJ_INFO(&hsdJObj)->make_pmtx = HSD_JObjMakePositionMtx;
    HSD_JOBJ_INFO(&hsdJObj)->disp = HSD_JObjDispSub;
    HSD_JOBJ_INFO(&hsdJObj)->load = JObjLoad;
    HSD_JOBJ_INFO(&hsdJObj)->release_child = JObjReleaseChild;
    HSD_JOBJ_INFO(&hsdJObj)->update = JObjUpdateFunc;
}

#ifdef MUST_MATCH
static u32 unused14[6] = { 0 };
#endif
