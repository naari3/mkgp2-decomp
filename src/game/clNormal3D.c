/* ---- ObjectTree_BlendOrCopy_Timed.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Timed blend/copy and the inlined HSD JObj matrix-dirty guard.
 * Automatic EH references the canonical cross-TU ScopedTimer destructor;
 * the compiler's weak destructor copy is discarded by the linker. */
typedef struct JObjFlagsView {
    unsigned char reserved[0x14];
    unsigned int flags;
} JObjFlagsView;

C_REGION_END
#pragma cplusplus on
extern "C" {
void ObjectTree_BlendOrCopy(void *object, void *source, void *destination,
                            JObjFlagsView *blend, float weight);
void HSD_JObjSetMtxDirtySub(JObjFlagsView *jobj);
void __assert(const char *file, int line, const char *expression);
extern const char lbl_806D2348[7];
extern const char lbl_806D2350[5];
extern const float lbl_806D2360;
}

#include "game/types/ScopedTimer.h"

static inline unsigned char JObj_IsMatrixIndependent(JObjFlagsView *jobj)
{
    if (jobj == 0) {
        __assert(lbl_806D2348, 0x25D, lbl_806D2350);
    }
    return !(jobj->flags & 0x00800000) && (jobj->flags & 0x40);
}

static inline void JObj_RequestMatrixDirty(JObjFlagsView *jobj)
{
    if (jobj != 0) {
        if (!JObj_IsMatrixIndependent(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

extern "C" void ObjectTree_BlendOrCopy_Timed(void *object, void *source, void *destination, float weight, JObjFlagsView *blend)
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

/* ---- Object_CopyFieldsRotPosScale.c ---- */
#include "game/types/HSD_JObj.h"

void Object_CopyFieldsRotPosScale(void *object, HSD_JObj *src, HSD_JObj *dst) {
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

/* ---- ObjectTree_BlendQuatLerp.c ---- */
/* ObjectTree_BlendQuatLerp (0x800326D0): blend two JObj transforms into a
 * third one.  Position and scale are linearly interpolated; the rotation is
 * lerped along the shorter arc (src's quaternion is compared against dst's
 * and dst's is negated when the sum is shorter than the difference). */
#include "game/types/HSD_JObj.h"

extern const float lbl_806D2344; /* 1.0f */
extern const char lbl_806D2348[7];
extern const char lbl_806D2350[5];
extern void __assert(const char *file, int line, const char *expression);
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

