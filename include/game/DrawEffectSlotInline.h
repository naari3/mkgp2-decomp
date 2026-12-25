#ifndef GAME_DRAWEFFECTSLOTINLINE_H
#define GAME_DRAWEFFECTSLOTINLINE_H

/* Updates of a draw effect's VFX slot that the effect ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/DrawEffect.h"

struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif
void VfxSlot_SetRotationZ(float angle, struct VfxSlot *slot);
void VfxSlot_SetScaleUniform(float scale, struct VfxSlot *slot);
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *kart);
void DrawEffect_Free(struct DrawEffect *self);
#ifdef __cplusplus
}
#endif

/* Copy the effect's roll and uniform scale into its slot. */
static inline void DrawEffect_UpdateSlotRotScale(DrawEffect *e)
{
    VfxSlot_SetRotationZ(e->rot.z, &e->slot);
    VfxSlot_SetScaleUniform(e->scale, &e->slot);
}

/* Hide the slot while `kart` is in its final-lap coin jump, show it
 * otherwise. */
static inline void DrawEffect_HideDuringCoinJump(DrawEffect *e, struct KartDriver *kart)
{
    if (FinalLapCoinJump_CheckActiveForObject(kart)) e->slot.visible = 0;
    else e->slot.visible = 1;
}

/* Hide the effect's slot and give the effect back to the pool. */
static inline void DrawEffect_HideAndFree(DrawEffect *e)
{
    e->slot.visible = 0;
    DrawEffect_Free(e);
}

#endif /* GAME_DRAWEFFECTSLOTINLINE_H */
