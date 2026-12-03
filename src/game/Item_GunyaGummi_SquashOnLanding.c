#include "game/types/ItemObject.h"
#include "game/types/BounceItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outY, int a);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Matrix4_Identity(float *m);
extern void Mtx44_Scale_PerAxis(float *m, float *src, float x, float y, float z);
extern void Matrix4_PreMultiplyRotX(float a, float *m, float *src);
extern void Matrix4_PreMultiplyRotY(float a, float *m, float *src);
extern void Mtx44_Translate(float *m, float *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);

void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *sub)
{
    float m[16];
    Vec pos;
    Vec tpos;
    float groundY;

    switch (self->step) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->u14.groundY = 0.0f;
        self->step++;
    case 1:
        self->velocity.y += -0.10000000149011612f;
        self->rotation.x += 0.034906577318906784f;
        if (1.570796012878418f < self->rotation.x) {
            self->rotation.x = 1.570796012878418f;
        }
        pos = self->position;
        if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0)) {
            if (self->position.y < groundY) {
                self->rotation.x = 1.570796012878418f;
                self->position.y = 1.0f + groundY;
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->step++;
            }
        } else {
            self->step = 3;
        }
        break;
    case 2:
        sub->u14.groundY += 0.30000001192092896f;
        if (0.9900000095367432f < sub->u14.groundY) {
            sub->u14.groundY = 0.9900000095367432f;
        }
        self->sprite.alpha = self->sprite.alpha - 0.05000000074505806f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    case 3:
        self->velocity.y += -0.10000000149011612f;
        self->rotation.x += 0.034906577318906784f;
        if (1.570796012878418f < self->rotation.x) {
            self->rotation.x = 1.570796012878418f;
        }
        self->sprite.alpha = self->sprite.alpha - 0.10000000149011612f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    Matrix4_Identity(m);
    Mtx44_Scale_PerAxis(m, m, self->scale, self->scale, self->scale);
    Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
    Mtx44_Scale_PerAxis(m, m, 1.0f + sub->u14.groundY, 1.0f - sub->u14.groundY, 1.0f + sub->u14.groundY);
    Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
    tpos = self->position;
    Mtx44_Translate(m, m, &tpos);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
}
