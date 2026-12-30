#ifndef GAME_ITEMPLACEINLINE_H
#define GAME_ITEMPLACEINLINE_H

/* Placing an item's sprite by a matrix. In its own header so that only its
 * users carry the inlines. */

#include "game/MathLib.h"
#include "game/ItemObjectManager.h"
#include "game/types/ItemObject.h"

/* Draws the item by mtx at the item's scale, and keeps where that is. */
inline void ItemObject::PlaceScaled(float (*mtx)[4], float (*work)[4])
{
    Matrix4_Identity(work);
    Mtx44_Scale_Uniform(scale, work, work);
    Matrix4_Multiply(mtx, work, mtx);
    sprite.SetMatrix(mtx);
    Mtx44_GetTranslation_RowMajor(&position, sprite.matrix);
}

/* Stretches the item's sprite where it is by `stretch`, one factor an axis. */
inline void ItemObject::Stretch(float (*mtx)[4], float (*work)[4], const float *stretch)
{
    Mtx_TransposeToMtx44(mtx, sprite.matrix);
    Matrix4_Identity(work);
    Mtx44_Scale_PerAxis(work, work, stretch[0], stretch[1], stretch[2]);
    Matrix4_Multiply(mtx, work, mtx);
    sprite.SetMatrix(mtx);
}

/* Draws the item at its own place, turned by pitch and yaw. */
inline void ItemObject::PlaceTurned(float (*work)[4], float pitch, float yaw)
{
    Matrix4_Identity(work);
    Mtx44_Scale_Uniform(scale, work, work);
    Matrix4_PreMultiplyRotZ(rotation.z, work, work);
    Matrix4_PreMultiplyRotX(pitch, work, work);
    Matrix4_PreMultiplyRotY(yaw, work, work);
    Mtx44_Translate(work, work, position);
    sprite.SetMatrix(work);
}

/* Draws the item at its own place, turn and scale. */
inline void ItemObject::Place(float (*work)[4])
{
    Matrix4_Identity(work);
    Mtx44_Scale_Uniform(scale, work, work);
    Matrix4_RotateZXY(work, rotation);
    Mtx44_Translate(work, work, position);
    sprite.SetMatrix(work);
}

/* The ground under the item is at `ground` now and was at `last`: the item
 * goes up or down with it. */
inline void ItemObject::RideGround(float &ground, float &last)
{
    position.y += ground - last;
    last = ground;
}

/* The same, wherever there is ground. */
inline void ItemObject::FollowGround(float &ground, float &last)
{
    if (ItemObject_GetGroundTypeAt(position, &ground)) {
        RideGround(ground, last);
    }
}

/* Puts the item where its sprite was last drawn. */
inline void ItemObject::PositionFromMatrix()
{
    Mtx44_GetTranslation_RowMajor(&position, sprite.matrix);
}

/* The item's matrix in the row order of the item and effect code. */
inline void ItemObject::GetMatrix44(float (*out)[4])
{
    Mtx_TransposeToMtx44(out, sprite.matrix);
}

#endif /* GAME_ITEMPLACEINLINE_H */
