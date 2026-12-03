/* ObjectTree_BlendOrCopy (0x800322F8): walk two (or three) parallel JObj
 * trees, blending the transforms of src/dst with blend (quaternion lerp)
 * or copying src's rotation/scale/position onto dst.
 *
 * Object_CopyFieldsRotPosScale lives in its own TU now but was a sibling of
 * this function in the original file: MWCC inlines it into the top level,
 * inlines the self-recursive call once, and leaves the copy inside that
 * inlined level as a real call. `extern inline` reproduces this without
 * emitting a second definition. */
#include "game/types/HSD_JObj.h"

extern const float lbl_806D2340;

extern unsigned int HSD_JObjGetFlags(HSD_JObj *jobj);
extern void ObjectTree_BlendQuatLerp(void *object, HSD_JObj *src, HSD_JObj *dst,
                                     HSD_JObj *blend, float weight);
extern inline void Object_CopyFieldsRotPosScale(void *object, HSD_JObj *src, HSD_JObj *dst)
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
void ObjectTree_BlendOrCopy(void *object, HSD_JObj *src, HSD_JObj *dst,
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
