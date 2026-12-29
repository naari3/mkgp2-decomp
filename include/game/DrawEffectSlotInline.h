#ifndef GAME_DRAWEFFECTSLOTINLINE_H
#define GAME_DRAWEFFECTSLOTINLINE_H

#include "game/Item.h"

/* Updates of a draw effect's VFX slot that the effect ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/DrawEffect.h"

#include "game/types/KartDriver.h"

/* The effect goes by reference: a parent's `children[i]` is read again for
 * each step, as the game's code does. */

/* Copy the effect's roll and uniform scale into its slot. */
static inline void DrawEffect_UpdateSlotRotScale(DrawEffect *const &e)
{
    e->slot.SetRotationZ(e->rot.z);
    e->slot.SetScaleUniform(e->scale);
}

/* The slot follows the effect: position, rotation and scale. */
static inline void DrawEffect_PlaceSlot(DrawEffect *const &e)
{
    e->slot.SetPositionFromVec(e->pos);
    DrawEffect_UpdateSlotRotScale(e);
}

/* The same without the rotation. */
static inline void DrawEffect_PlaceSlotUnturned(DrawEffect *const &e)
{
    e->slot.SetPositionFromVec(e->pos);
    e->slot.SetScaleUniform(e->scale);
}

/* Hide the slot while the race is seen from `kart`'s driver seat (the
 * first-person view), show it otherwise. */
static inline void DrawEffect_HideInFirstPerson(DrawEffect *const &e, struct KartDriver *kart)
{
    if (kart->IsFirstPersonViewer()) e->slot.visible = 0;
    else e->slot.visible = 1;
}

/* Hide the effect's slot and give the effect back to the pool. */
static inline void DrawEffect_HideAndFree(DrawEffect *const &e)
{
    e->slot.visible = 0;
    e->Free();
}

/* Fades the slot out by `step`; 1 once it is gone. */
static inline int DrawEffect_FadeStep(DrawEffect *const &e, float step)
{
    e->slot.alpha -= step;
    if (e->slot.alpha < 0.0f) return 1;
    return 0;
}

/* The same, gone already at exactly 0. */
static inline int DrawEffect_FadeStepToZero(DrawEffect *const &e, float step)
{
    e->slot.alpha -= step;
    if (e->slot.alpha <= 0.0f) return 1;
    return 0;
}

/* Fades the slot in by `step`, up to opaque. */
static inline void DrawEffect_FadeIn(DrawEffect *const &e, float step)
{
    e->slot.alpha += step;
    if (1.0f < e->slot.alpha) e->slot.alpha = 1.0f;
}

/* Moves the piece along with the kart it was thrown off; `work.offset` keeps
 * where that kart stood last. */
static inline void DrawEffect_MoveWithKart(DrawEffect *&self, Vec &now, Vec &delta)
{
    Mtx44_GetTranslation_RowMajor(&now, self->work.driver->GetKartRootMtx());
    Vec3_Subtract_DestFirst(&delta, &now, &self->work.offset);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
    Vec3_Copy(&self->work.offset, &now);
}

/* Frees the effect's three children. */
template <class G>
static inline void DrawEffect_FreeThreeChildren(G *&group)
{
    group->children[0]->Free();
    group->children[1]->Free();
    group->children[2]->Free();
    group->children[0] = 0;
    group->children[1] = 0;
    group->children[2] = 0;
}

/* Frees the effect's two children. */
template <class G>
static inline void DrawEffect_FreeTwoChildren(G *&group)
{
    group->children[0]->Free();
    group->children[1]->Free();
    group->children[0] = 0;
    group->children[1] = 0;
}

/* Puts the piece at `work.offset` from its kart; `kart` receives where that is. */
static inline void DrawEffect_StandByKart(DrawEffect *&self, Vec &kart)
{
    Mtx44_GetTranslation_RowMajor(&kart, self->work.driver->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->pos, &kart, &self->work.offset);
}

#endif /* GAME_DRAWEFFECTSLOTINLINE_H */
