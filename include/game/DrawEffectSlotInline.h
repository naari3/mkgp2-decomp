#ifndef GAME_DRAWEFFECTSLOTINLINE_H
#define GAME_DRAWEFFECTSLOTINLINE_H

#include "game/Item.h"

/* Updates of a draw effect's VFX slot that the effect ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/DrawEffect.h"

#include "game/types/KartDriver.h"

/* Copy the effect's roll and uniform scale into its slot. */
static inline void DrawEffect_UpdateSlotRotScale(DrawEffect *e)
{
    e->slot.SetRotationZ(e->rot.z);
    e->slot.SetScaleUniform(e->scale);
}

/* The slot follows the effect: position, rotation and scale. */
static inline void DrawEffect_PlaceSlot(DrawEffect *e)
{
    e->slot.SetPositionFromVec(e->pos);
    DrawEffect_UpdateSlotRotScale(e);
}

/* Hide the slot while the race is seen from `kart`'s driver seat (the
 * first-person view), show it otherwise. */
static inline void DrawEffect_HideInFirstPerson(DrawEffect *e, struct KartDriver *kart)
{
    if (kart->IsFirstPersonViewer()) e->slot.visible = 0;
    else e->slot.visible = 1;
}

/* Hide the effect's slot and give the effect back to the pool. */
static inline void DrawEffect_HideAndFree(DrawEffect *e)
{
    e->slot.visible = 0;
    e->Free();
}

#endif /* GAME_DRAWEFFECTSLOTINLINE_H */
