#ifndef GAME_SPRITESLOT_H
#define GAME_SPRITESLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#include "game/JointByName.h"

#ifdef __cplusplus
extern "C" {
#endif

void SpriteSlot_InitLoop(struct SpriteSlot *self, unsigned char modelIndex);
void SpriteSlot_InitNonLoop(struct SpriteSlot *self, unsigned char modelIndex);
struct SpriteSlot;
void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int anim, float frame);
void SpriteSlot_SetJointScaleByName(struct SpriteSlot *slot, const char *name, float x, float y, float z);
void SpriteSlot_SetJointVisibilityByName(struct SpriteSlot *self, const char *name, int flag, signed char hide);
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, signed char enabled);
void SpriteSlot_SetPositionFromVec(struct SpriteSlot *slot, struct Vec *pos);
void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);
void SpriteSlot_SetTransform(struct SpriteSlot *slot, const struct Vec *pos, const struct Vec *rot, float scale);
void SpriteSlot_SetTranslateDxDy(struct SpriteSlot *slot, float dx, float dy);
void SpriteSlot_TickAnim(struct SpriteSlot *slot);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITESLOT_H */
