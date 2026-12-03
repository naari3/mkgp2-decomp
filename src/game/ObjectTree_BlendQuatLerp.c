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
