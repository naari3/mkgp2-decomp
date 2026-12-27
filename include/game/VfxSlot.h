#ifndef GAME_VFXSLOT_H
#define GAME_VFXSLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

struct VfxSlot;
#ifndef VFXSLOT_OWNER /* the callers' view; VfxSlot.c defines it as `void VfxSlot_BindResourceEx(VfxSlot *self, int resource, int lit)` */
void VfxSlot_BindResourceEx(struct VfxSlot *slot, unsigned int res, int flags);
#endif
void VfxSlot_Release(struct VfxSlot *slot);
#ifndef VFXSLOT_OWNER /* the callers' view; VfxSlot.c defines it as `void VfxSlot_ResolveJoint(VfxSlot* vfx, void* joint)` */
void VfxSlot_ResolveJoint(struct VfxSlot *slot, const char *name);
#endif
void VfxSlot_SetAnimFrame(struct VfxSlot *slot, float frame);
void VfxSlot_SetAnimSpeed(struct VfxSlot *slot, float speed);
void VfxSlot_SetPositionFromVec(struct VfxSlot *slot, Vec pos);
void VfxSlot_SetRotationZ(float angle, struct VfxSlot *slot);
void VfxSlot_SetScaleUniform(float scale, struct VfxSlot *slot);
void VfxSlot_SetScaleVec3(struct VfxSlot *slot, float x, float y, float z);
void VfxSlot_SetUVScroll(void *slot, float u, float v);
void VfxSlot_TickAnim(struct VfxSlot *slot, int step);

#ifdef __cplusplus
}
#endif

#endif /* GAME_VFXSLOT_H */
