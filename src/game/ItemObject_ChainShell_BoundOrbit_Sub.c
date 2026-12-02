/* ItemObject_ChainShell_BoundOrbit_Sub (0x800E5380): per-frame motion of a
 * chain shell bound to a kart. State 0 picks a hit rebound or captures the
 * launch offset, state 1 slides along the bound direction, state 2 bounces
 * up once and then fades out. The world position is always the kart
 * position plus the stored offset. */
#include "game/DrawEffectAccess.h"

#include "game/types/ItemObject.h"
#include "game/types/ChainShellWork.h"

extern const float lbl_806D5CD0; /* 0.0 */
extern const float lbl_806D5CD4; /* 1.0 */
extern const float lbl_806D5CE4; /* 2.0 */
extern const float lbl_806D5CE8; /* 0.02 */
extern const float lbl_806D5CEC; /* 0.05 */
extern const float lbl_806D5CF0; /* -0.1 */
extern const float lbl_806D5CF4; /* 3 deg */
extern void Item_PrepareHitRebound(ItemObject *self, Vec *offset, Vec *vel, unsigned int *timer);
extern void Vec3_AddNormalizedXZ(ItemObject *self, Vec *dst, Vec *dir);
extern void ItemHit_Dispatch(ItemObject *self, int kind, Vec *pos, void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void ItemObject_ChainShell_BoundOrbit_Sub(ItemObject *self, ChainShellWork *w)
{
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
    switch (self->step) {
    case 0:
        if (w->rebound) {
            Item_PrepareHitRebound(self, &w->offset, &w->u34.vel, &w->timers[0]);
            self->step = 1;
            self->subStep = 0;
        } else {
            Vec3_Copy(&w->u34.vel, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D5CD0, lbl_806D5CD0, lbl_806D5CD0);
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &kartPos);
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 1: {
        Vec dir = w->u34.vel;
        Vec3_AddNormalizedXZ(self, &w->offset, &dir);
        if (w->timers[0] == 0) {
            self->step = 2;
            self->subStep = 0;
        }
        break;
    }
    case 2:
        switch (self->subStep) {
        case 0:
            if (w->phase) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            w->u34.vel.y = lbl_806D5CE4;
            w->u34.vel.x *= lbl_806D5CE8;
            w->u34.vel.z *= lbl_806D5CE8;
            w->timers[0] = 10;
            self->subStep++;
        case 1:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= lbl_806D5CEC;
            if (self->sprite.alpha < lbl_806D5CD0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        w->u34.vel.y += lbl_806D5CF0;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->u34.vel);
        self->rotation.x = BuildOrientationFromYaw(lbl_806D5CF4 + self->rotation.x);
        break;
    }
    Vec3_Add_DestFirst(&self->position, &kartPos, &w->offset);
    Item_DecayVelocityScalar(self, lbl_806D5CD4);
    if (FinalLapCoinJump_CheckActiveForObject(w->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
