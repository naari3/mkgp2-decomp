#ifndef GAME_SPRITESLOT_H
#define GAME_SPRITESLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void JointByName_GetLocalMatrix4x3(float *, void *, const char *);
void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
void JointByName_GetWorldPosition(struct Vec *out, void *slot, const char *name);
void SpriteSlot_InitLoop(void *slot, int id);
void SpriteSlot_InitNonLoop(void *slot, int animId);
struct SpriteSlot;
void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int frame, float scale);
void SpriteSlot_SetJointScaleByName(struct SpriteSlot *slot, const char *name, float x, float y, float z);
void SpriteSlot_SetJointVisibilityByName(struct SpriteSlot *slot, const char *name, int a, int b);
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, int en);
void SpriteSlot_SetPositionFromVec(struct SpriteSlot *slot, struct Vec *pos);
void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);
void SpriteSlot_SetTransform(struct SpriteSlot *slot, const struct Vec *pos, const struct Vec *rot, float scale);
void SpriteSlot_SetTranslateDxDy(struct SpriteSlot *slot, float dx, float dy);
void SpriteSlot_TickAnim(struct SpriteSlot *slot);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITESLOT_H */
