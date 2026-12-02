#include "game/types/ItemObject.h"
#include "game/types/BobItemWork.h"
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int a, float x, float y, float z);
extern double sin(double);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
extern void Matrix4_Identity(float *m);
extern void Matrix4_PreMultiplyRotY(float *m, float *src, float a);
extern void Matrix4_Multiply(float *a, float *b, float *dst);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_InitLaunchFromKart(ItemObject *self, int a, float x, float y);

void fn_80118230(ItemObject *self, BobItemWork *sub)
{
    float m1[16];
    float m0[16];

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = 0.0f;
        sub->phase = 0.0f;
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 7.0f, 2.6179933547973633f, 0.30000001192092896f);
        sub->phase += 0.004166666883975267f;
        if (1.0f <= sub->phase) {
            sub->phase = 0.0f;
        }
        self->rotation.y = 0.20000000298023224f * (float)sin(0.017453288659453392f * (360.0f * sub->phase)) + self->rotation.y;
        if (self->rotation.y < 6.283184051513672f) {
            self->rotation.y += 6.283184051513672f;
        }
        if (6.283184051513672f <= self->rotation.y) {
            self->rotation.y -= 6.283184051513672f;
        }
        Mtx_TransposeToMtx44(m1, self->sprite.matrix);
        Matrix4_Identity(m0);
        Matrix4_PreMultiplyRotY(m0, m0, self->rotation.y);
        Matrix4_Multiply(m1, m0, m1);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m1);
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        switch (sub->launch) {
        case 1:
            self->sprite.animated = 1;
            sub->launch = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            Item_InitLaunchFromKart(self, 0, 1.0f, 0.0f);
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
}
