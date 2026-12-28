#ifndef GAME_DRAWEFFECTSLOTINLINE_H
#define GAME_DRAWEFFECTSLOTINLINE_H

/* Updates of a draw effect's VFX slot that the effect ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/DrawEffect.h"

struct KartDriver;

extern "C" {
unsigned char Kart_IsFirstPersonViewer(struct KartDriver *kart);
}

/* Copy the effect's roll and uniform scale into its slot. */
static inline void DrawEffect_UpdateSlotRotScale(DrawEffect *e)
{
    e->slot.SetRotationZ(e->rot.z);
    e->slot.SetScaleUniform(e->scale);
}

/* Hide the slot while the race is seen from `kart`'s driver seat (the
 * first-person view), show it otherwise. */
static inline void DrawEffect_HideInFirstPerson(DrawEffect *e, struct KartDriver *kart)
{
    if (Kart_IsFirstPersonViewer(kart)) e->slot.visible = 0;
    else e->slot.visible = 1;
}

/* Hide the effect's slot and give the effect back to the pool. */
static inline void DrawEffect_HideAndFree(DrawEffect *e)
{
    e->slot.visible = 0;
    e->Free();
}

#endif /* GAME_DRAWEFFECTSLOTINLINE_H */
