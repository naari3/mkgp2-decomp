#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void TripleBladeRing_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern float Vec3_PitchTo(void *a, void *b);
extern float Vec3_HorizontalYawTo(void *a, void *b);
extern void Matrix4_Identity(float *m);
extern void Mtx44_Scale_Uniform(float *m, float *src, float s);
extern void Matrix4_PreMultiplyRotX(float *m, float *src, float a);
extern void Matrix4_PreMultiplyRotY(float *m, float *src, float a);
extern void Mtx44_Translate(float *m, float *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);
#ifdef __MWERKS__
extern void TripleBladeRing_SetWorldYaw(unsigned char *e, void *mtx, float yaw);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void TripleBladeRing_SetWorldYaw(unsigned char *, float, void *);
static inline void TripleBladeRing_SetWorldYaw_Reordered(unsigned char *e, void *mtx, float yaw) { TripleBladeRing_SetWorldYaw(e, yaw, mtx); }
#define TripleBladeRing_SetWorldYaw TripleBladeRing_SetWorldYaw_Reordered
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);
extern unsigned char lbl_805DF3D0[];
extern float lbl_806D6BF0;
extern float lbl_806D6BF4;

void fn_80119234(ItemObject *self)
{
    Vec pos;
    float m[16];
    unsigned char *cam;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x94);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D6BF0;
        *(unsigned char **)(self->work + 0x4C) = DrawEffect_SpawnDirect(TripleBladeRing_Update);
        self->state = 1;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(self, 1, lbl_806D6BF4, lbl_806D6BF0, lbl_806D6BF4);
        cam = lbl_805DF3D0 + 0x80;
        self->rotation.x = Vec3_PitchTo(cam, &self->position);
        self->rotation.y = Vec3_HorizontalYawTo(cam, &self->position);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(m, m, self->scale);
        Matrix4_PreMultiplyRotX(m, m, self->rotation.x);
        Matrix4_PreMultiplyRotY(m, m, self->rotation.y);
        pos = self->position;
        Mtx44_Translate(m, m, &pos);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        if (FinalLapCoinJump_CheckActiveForObject(*(void **)(self->work + 0x98))) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (*(unsigned char **)(self->work + 0x4C)) {
            if (self->sprite.animated) {
                TripleBladeRing_SetWorldYaw(*(unsigned char **)(self->work + 0x4C), self->sprite.matrix, self->sprite.alpha);
            } else {
                TripleBladeRing_SetWorldYaw(*(unsigned char **)(self->work + 0x4C), self->sprite.matrix, lbl_806D6BF0);
            }
        }
        if (*(signed char *)(self->work + 0xA0)) {
            if (*(unsigned char **)(self->work + 0x4C)) {
                (*(unsigned char **)(self->work + 0x4C))[0xC9] = 1;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
