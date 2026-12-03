#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outY, int a);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern float BuildOrientationFromYaw(float a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D6788;
extern const float lbl_806D679C;
extern const float lbl_806D67BC;
extern const float lbl_806D67AC;
extern const float lbl_806D678C;

void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec kpos;
    Vec root;
    Vec pos0;
    float groundY;
    Vec pos;

    switch (self->step) {
    case 0:
        pos0 = self->position;
        ItemObject_GetGroundTypeAt(&pos0, &sub->u14.groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = lbl_806D6788;
        }
        if (sub->target) {
            Mtx44_GetTranslation_RowMajor(&kpos, KartDriver_GetKartRootMtx(sub->target));
            Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &kpos);
            Vec3_Copy(&sub->vel, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D6788, lbl_806D6788, lbl_806D6788);
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D679C;
        if (self->sprite.alpha < lbl_806D6788) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (sub->target == 0) {
        if (self->mode != 5) {
            self->velocity.y += lbl_806D67BC;
        }
        pos = self->position;
        if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0)) {
            self->position.y = self->position.y + (groundY - sub->u14.groundY);
            sub->u14.groundY = groundY;
        }
    } else {
        sub->vel.y += lbl_806D67BC;
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->position, &root, &sub->anchor);
    }
    switch (self->mode) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D67AC);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D67AC);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D67AC);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D67AC + self->rotation.x);
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D678C);
}
