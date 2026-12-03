#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void TripleBladeRing_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern float Vec3_PitchTo(void *a, void *b);
extern float Vec3_HorizontalYawTo(void *a, void *b);
extern void Matrix4_Identity(float *m);
extern void Mtx44_Scale_Uniform(float s, float *m, float *src);
extern void Matrix4_PreMultiplyRotX(float a, float *m, float *src);
extern void Matrix4_PreMultiplyRotY(float a, float *m, float *src);
extern void Mtx44_Translate(float *m, float *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);
extern void TripleBladeRing_SetWorldYaw(unsigned char *e, void *mtx, float yaw);
extern void SpriteSlot_Container_Free(ItemObject *self);
#include "game/types/CameraView.h"
extern CameraView lbl_805DF3D0;
extern float lbl_806D6BF0;
extern float lbl_806D6BF4;

void Item_Tick_Magnet(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;
    float m[16];
    Vec *cam;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x94);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D6BF0;
        w->fx = DrawEffect_SpawnDirect(TripleBladeRing_Update);
        self->state = 1;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6BF4, lbl_806D6BF0, lbl_806D6BF4, self, 1);
        cam = &lbl_805DF3D0.eye;
        self->rotation.x = Vec3_PitchTo(cam, &self->position);
        self->rotation.y = Vec3_HorizontalYawTo(cam, &self->position);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        pos = self->position;
        Mtx44_Translate(m, m, &pos);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (w->fx) {
            if (self->sprite.animated) {
                TripleBladeRing_SetWorldYaw(w->fx, self->sprite.matrix, self->sprite.alpha);
            } else {
                TripleBladeRing_SetWorldYaw(w->fx, self->sprite.matrix, lbl_806D6BF0);
            }
        }
        if (w->launch) {
            if (w->fx) {
                (w->fx)[0xC9] = 1;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
