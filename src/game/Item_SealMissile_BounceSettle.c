/* Item_SealMissile_BounceSettle (0x801022E0): bounce-off/settle motion of a dropped item.
 * Bound to a kart it keeps its offset and falls; free it settles on the
 * ground. It fades out after 10 frames (immediately for kind 5) and spins
 * by kind. */
#include "game/DrawEffectAccess.h"

#include "game/types/ItemObject.h"
#include "game/types/SealMissileWork.h"

extern const float lbl_806D64E8; /* 0.0 */
extern const float lbl_806D64EC; /* 1.0 */
extern const float lbl_806D64F0; /* 2.0 */
extern const float lbl_806D64F4; /* 1.5 */
extern const float lbl_806D6500; /* 3 deg */
extern const float lbl_806D6548; /* 0.05 */
extern const float lbl_806D6544; /* -0.2 */
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);

void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *w)
{
    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->u14.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = lbl_806D64E8;
        }
        if (w->target != 0) {
            Vec kartPos;
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &kartPos);
            Vec3_Copy(&w->motion, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D64E8, lbl_806D64E8, lbl_806D64E8);
        }
        if (self->sprite.anim == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, lbl_806D64E8);
            SpriteSlot_SetScale(&self->sprite, lbl_806D64EC);
        }
        self->step++;
    case 1:
        break;
    }

    if (w->timers[0] == 0) {
        self->sprite.alpha -= lbl_806D6548;
        if (self->sprite.alpha < lbl_806D64E8) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (w->target == 0) {
        float groundY;
        if (self->mode != 5) {
            self->velocity.y += lbl_806D6544;
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            self->position.y += groundY - w->u14.groundY;
            w->u14.groundY = groundY;
        }
    } else {
        Vec kartPos;
        w->motion.y += lbl_806D6544;
        Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
        Vec3_Add_DestFirst(&self->position, &kartPos, &w->anchor);
    }
    switch (self->mode) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6500);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6500);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6500);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D6500 + self->rotation.x);
        break;
    }
    if (self->kind == 0x59) {
        Item_DecayVelocityScalar(self, lbl_806D64F0);
    } else {
        Item_DecayVelocityScalar(self, lbl_806D64F4);
    }
}
