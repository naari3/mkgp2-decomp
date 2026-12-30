#ifndef GAME_DRAWEFFECTSLOTINLINE_H
#define GAME_DRAWEFFECTSLOTINLINE_H

#include "game/GameIds.h"
#include "game/DegToRad.h"
#include "game/Item.h"

/* Updates of a draw effect's VFX slot that the effect ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/DrawEffectPool.h"
#include "game/MathLib.h"
#include "game/types/DrawEffect.h"

#include "game/types/KartDriver.h"

/* Copy the effect's roll and uniform scale into its slot. */
inline void DrawEffect::UpdateSlotRotScale()
{
    slot.SetRotationZ(rot.z);
    slot.SetScaleUniform(scale);
}

/* The slot follows the effect: position, rotation and scale. */
inline void DrawEffect::PlaceSlot()
{
    slot.SetPositionFromVec(pos);
    UpdateSlotRotScale();
}

/* The same without the rotation. */
inline void DrawEffect::PlaceSlotUnturned()
{
    slot.SetPositionFromVec(pos);
    slot.SetScaleUniform(scale);
}

/* The same two for a parent's `children[i]`, which the game reads again for
 * each step: the pointer goes by reference. */
static inline void DrawEffect_PlaceChild(DrawEffect *&child)
{
    child->slot.SetPositionFromVec(child->pos);
    child->slot.SetRotationZ(child->rot.z);
    child->slot.SetScaleUniform(child->scale);
}
static inline void DrawEffect_PlaceChildUnturned(DrawEffect *&child)
{
    child->slot.SetPositionFromVec(child->pos);
    child->slot.SetScaleUniform(child->scale);
}

/* Moves the effect by its velocity. */
inline void DrawEffect::Move()
{
    Vec3_Add_DestFirst(&pos, &pos, &vel);
}

/* The same for its place on what it sits on. */
inline void DrawEffect::MoveOffset()
{
    Vec3_Add_DestFirst(&work.offset, &work.offset, &vel);
}

/* Notes how far the effect is from `anchor`, so that StayByAnchor can carry
 * it along when the anchor moves. */
inline void DrawEffect::KeepOffsetFrom(Vec &anchor)
{
    Vec3_Subtract_DestFirst(&work.offset, &pos, &anchor);
}

inline void DrawEffect::StayByAnchor(Vec &anchor)
{
    Vec3_Add_DestFirst(&pos, &anchor, &work.offset);
}

inline void DrawEffect::UpdateGrownScale()
{
    scale = work.scaled.base * work.scaled.grow;
}

/* Turns the sprite by up to `range` degrees to either side. */
inline void DrawEffect::TiltAtRandom(float range)
{
    rot.z = DEG_TO_RAD(Rand_RangeFloat(-range, range));
}

/* Hide the slot while the race is seen from `kart`'s driver seat (the
 * first-person view), show it otherwise. */
inline void DrawEffect::HideInFirstPerson(struct KartDriver *kart)
{
    if (kart->IsFirstPersonViewer()) slot.visible = 0;
    else slot.visible = 1;
}

inline void DrawEffect::HideInFirstPerson()
{
    HideInFirstPerson(work.driver);
}

/* Hide the effect's slot and give the effect back to the pool. */
inline void DrawEffect::HideAndFree()
{
    slot.visible = 0;
    Free();
}

/* Enters `state` at its first step. */
inline void DrawEffect::GoTo(int state)
{
    this->state = state;
    step = 0;
}

/* Brings the effect `distance` nearer to the camera, in front of what it
 * marks. */
inline void DrawEffect::MoveTowardCamera(float distance)
{
    Vec towardCamera;
    Vec3_Subtract_DestFirst(&towardCamera, &g_drawEffectCamera.eye, &pos);
    Vec3_SetLength(&towardCamera, &towardCamera, distance);
    Vec3_Add_DestFirst(&pos, &pos, &towardCamera);
}

/* Gives the effect one of two models, picked at random. */
inline void DrawEffect::BindEither(int a, int b)
{
    if (Rand_RangeIntMax(16) % 2) {
        slot.BindResourceEx(a);
    } else {
        slot.BindResourceEx(b);
    }
}

/* One of the three musical notes, at random. */
inline void DrawEffect::BindNote()
{
    switch (Rand_RangeIntMax(15) % 3) {
    case 0:
        slot.BindResourceEx(FXMODEL_KLAXON_NOTE1);
        break;
    case 1:
        slot.BindResourceEx(FXMODEL_KLAXON_NOTE2);
        break;
    case 2:
        slot.BindResourceEx(FXMODEL_KLAXON_NOTE3);
        break;
    }
}

/* Finishes the matrix of an effect that lies on the ground: tilted with it
 * (rot.x and rot.z) and moved to pos. */
inline void DrawEffect::LayOnGround(float (*matrix)[4])
{
    Matrix4_PreMultiplyRotZ(rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotX(rot.x, matrix, matrix);
    Mtx44_Translate(matrix, matrix, pos);
    slot.SetMatrix(matrix);
}

/* Fades the slot out by `step`; 1 once it is gone. */
inline int DrawEffect::FadeStep(float step)
{
    slot.alpha -= step;
    if (slot.alpha < 0.0f) return 1;
    return 0;
}

/* The same, gone already at exactly 0. */
inline int DrawEffect::FadeStepToZero(float step)
{
    slot.alpha -= step;
    if (slot.alpha <= 0.0f) return 1;
    return 0;
}

/* Fades the slot out by `step` and leaves it transparent. */
inline void DrawEffect::FadeOut(float step)
{
    slot.alpha -= step;
    if (slot.alpha < 0.0f) slot.alpha = 0.0f;
}

/* Fades the slot in by `step`, up to opaque. */
inline void DrawEffect::FadeIn(float step)
{
    slot.alpha += step;
    if (1.0f < slot.alpha) slot.alpha = 1.0f;
}

/* Moves `pos` as far as the kart went since it stood at `last`. */
static inline void FollowKart(KartDriver *driver, Vec &pos, Vec &last, Vec &now, Vec &delta)
{
    driver->GetRootPosition(&now);
    Vec3_Subtract_DestFirst(&delta, &now, &last);
    Vec3_Add_DestFirst(&pos, &pos, &delta);
    Vec3_Copy(&last, &now);
}

/* Moves the piece along with the kart it was thrown off; `work.offset` keeps
 * where that kart stood last. */
inline void DrawEffect::MoveWithKart(Vec &now, Vec &delta)
{
    FollowKart(work.driver, pos, work.offset, now, delta);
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
inline void DrawEffect::StandByKart(Vec &kart)
{
    work.driver->GetRootPosition(&kart);
    Vec3_Add_DestFirst(&pos, &kart, &work.offset);
}

#endif /* GAME_DRAWEFFECTSLOTINLINE_H */
