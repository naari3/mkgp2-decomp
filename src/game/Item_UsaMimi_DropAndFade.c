#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outY, int a);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern float BuildOrientationFromYaw(float a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D6A74;
extern const float lbl_806D6A78;
extern const float lbl_806D6A68;
extern const float lbl_806D6A7C;
extern const float lbl_806D6A80;
extern const float lbl_806D6A6C;

void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec pos;
    float groundY;
    float h;

    switch (self->step) {
    case 0:
        self->step++;
    case 1:
        self->velocity.y += lbl_806D6A74;
        pos = self->position;
        if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0)) {
            if (self->position.y - lbl_806D6A78 * self->scale < groundY) {
                self->position.y = groundY + lbl_806D6A78 * self->scale;
                GetSpawnPosition(&self->velocity, lbl_806D6A68, lbl_806D6A68, lbl_806D6A68);
                sub->timers[0] = 10;
                self->step++;
            }
        } else {
            self->step = 3;
        }
        break;
    case 2:
        self->rotation.y = BuildOrientationFromYaw(lbl_806D6A7C + self->rotation.y);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - lbl_806D6A80;
            if (self->sprite.alpha < lbl_806D6A68) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    case 3:
        self->velocity.y += lbl_806D6A74;
        self->sprite.alpha = self->sprite.alpha - lbl_806D6A80;
        if (self->sprite.alpha < lbl_806D6A68) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D6A6C);
}
