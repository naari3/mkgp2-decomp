#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern float BuildOrientationFromYaw(float a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern const float lbl_806D6754;
extern const float lbl_806D6758;
extern const float lbl_806D675C;
extern const float lbl_806D6760;
extern const float lbl_806D6748;
extern const float lbl_806D6750;
extern const float lbl_806D674C;

void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec t;
    Vec dir;
    Vec pos;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[1]);
        self->step++;
    case 1:
        dir = sub->anchor;
        Vec3_AddNormalizedXZ(self, &sub->vel, &dir);
        if (sub->timers[1] == 0) {
            if (sub->directHit) {
                ItemHit_Dispatch(self, 0, 0, sub->target);
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0xCB, &pos, 0);
            self->step++;
            self->subStep = 0;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            sub->anchor.y = lbl_806D6754;
            sub->anchor.x *= lbl_806D6758;
            sub->anchor.z *= lbl_806D6758;
            sub->timers[1] = 10;
            self->subStep++;
        case 1:
            break;
        }
        sub->anchor.y += lbl_806D675C;
        Vec3_Add_DestFirst(&sub->vel, &sub->vel, &sub->anchor);
        if (sub->timers[1] == 0) {
            self->sprite.alpha = self->sprite.alpha - lbl_806D6760;
            if (self->sprite.alpha < lbl_806D6748) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    self->rotation.y = BuildOrientationFromYaw(lbl_806D6750 + self->rotation.y);
    Item_DecayVelocityScalar(self, lbl_806D674C);
    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
