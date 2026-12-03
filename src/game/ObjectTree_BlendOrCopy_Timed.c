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
