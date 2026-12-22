#ifndef GAME_VFXSLOT_H
#define GAME_VFXSLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void VfxSlot_BindResourceEx(void *slot, unsigned int res, int flags);
void VfxSlot_Release(void *slot);
void VfxSlot_ResolveJoint(void *slot, const char *name);
void VfxSlot_SetAnimFrame(void *slot, float frame);
void VfxSlot_SetAnimSpeed(void *slot, float speed);
void VfxSlot_SetPositionFromVec(void *slot, const struct Vec *pos);
void VfxSlot_SetRotationZ(float angle, void *slot);
void VfxSlot_SetScaleUniform(float scale, void *slot);
void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
void VfxSlot_SetUVScroll(void *slot, float u, float v);
void VfxSlot_TickAnim(void *slot, int step);

#ifdef __cplusplus
}
#endif

#endif /* GAME_VFXSLOT_H */
