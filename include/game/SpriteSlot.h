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
/* The definition takes pos and rot by address. SPRITESLOT_TRANSFORM_BY_VALUE
 * gives the by-value view that most item units were matched with (MWCC
 * passes the address of a copy, so the call is the same). */
#ifdef SPRITESLOT_TRANSFORM_BY_VALUE
void SpriteSlot_SetTransform(struct SpriteSlot *slot, struct Vec pos, struct Vec rot, float scale);
#else
void SpriteSlot_SetTransform(struct SpriteSlot *slot, const struct Vec *pos, const struct Vec *rot, float scale);
#endif
void SpriteSlot_SetTranslateDxDy(struct SpriteSlot *slot, float dx, float dy);
void SpriteSlot_TickAnim(struct SpriteSlot *slot);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/SpriteSlot.h"
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

int JointByName_GetWorldPosition(Vec *out, SpriteSlot *holder, const char *name);
void SpriteSlot_RegisterDraw(SpriteSlot *self);
void SpriteSlot_SetRotationQuat(SpriteSlot *slot, float x, float y, float z);
void SpriteSlot_SetScaleUniform(SpriteSlot *slot, float scale);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITESLOT_H */
