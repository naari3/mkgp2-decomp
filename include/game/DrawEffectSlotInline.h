#ifndef GAME_DRAWEFFECTSLOTINLINE_H
#define GAME_DRAWEFFECTSLOTINLINE_H

/* Updates of a draw effect's VFX slot that the effect ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/DrawEffect.h"

#ifdef __cplusplus
extern "C" {
#endif
void VfxSlot_SetRotationZ(float angle, struct VfxSlot *slot);
void VfxSlot_SetScaleUniform(float scale, struct VfxSlot *slot);
#ifdef __cplusplus
}
#endif

/* Copy the effect's roll and uniform scale into its slot. */
static inline void DrawEffect_UpdateSlotRotScale(DrawEffect *e)
{
    VfxSlot_SetRotationZ(e->rot.z, &e->slot);
    VfxSlot_SetScaleUniform(e->scale, &e->slot);
}

#endif /* GAME_DRAWEFFECTSLOTINLINE_H */
