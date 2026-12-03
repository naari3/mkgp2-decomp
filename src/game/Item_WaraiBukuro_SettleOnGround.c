/* Item_WaraiBukuro_SettleOnGround (0x80104ED4): bounce-off/settle motion of a dropped item.
 * Bound to a kart it keeps its offset and falls; free it settles on the
 * ground. It fades out after 10 frames (immediately for kind 5) and spins
 * by kind. */
#include "game/DrawEffectAccess.h"

#include "game/types/ItemObject.h"
#include "game/types/StickyItemWork.h"

extern const float lbl_806D65E0; /* 0.0 */
extern const float lbl_806D65E4; /* 1.0 */
extern const float lbl_806D65F4; /* 10 deg */
extern const float lbl_806D65FC; /* 0.05 */
extern const float lbl_806D6624; /* -0.1 */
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

void Item_WaraiBukuro_SettleOnGround(ItemObject *self, StickyItemWork *w)
{
    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(*&self->position, &w->u14.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = lbl_806D65E0;
        }
        if (w->target != 0) {
            Vec kartPos;
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &kartPos);
            Vec3_Copy(&w->vel, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D65E0, lbl_806D65E0, lbl_806D65E0);
        }
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, lbl_806D65E0);
        SpriteSlot_SetScale(&self->sprite, lbl_806D65E4);
        self->step++;
    case 1:
        break;
    }

    if (w->timers[0] == 0) {
        self->sprite.alpha -= lbl_806D65FC;
        if (self->sprite.alpha < lbl_806D65E0) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (w->target == 0) {
        float groundY;
        if (self->mode != 5) {
            self->velocity.y += lbl_806D6624;
        }
        if (ItemObject_GetGroundTypeAt(*&self->position, &groundY, 0)) {
            self->position.y += groundY - w->u14.groundY;
            w->u14.groundY = groundY;
        }
    } else {
        Vec kartPos;
        w->vel.y += lbl_806D6624;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->vel);
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
        Vec3_Add_DestFirst(&self->position, &kartPos, &w->offset);
    }
    switch (self->mode) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D65F4);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D65F4);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D65F4);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D65F4 + self->rotation.x);
        break;
    }
}
