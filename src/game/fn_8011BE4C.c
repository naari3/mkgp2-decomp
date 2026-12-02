#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Effect_BindRes25_Init(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *e, Vec pos, float scale, float yaw);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *e, Vec pos, float scale, float yaw) { Effect_BuildYawPitchScaleMtx_48(e, &pos, scale, yaw); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);
extern int lbl_806CF440;
extern float lbl_806D6CD0;
extern float lbl_806D14E8;
extern float lbl_806CF444;
extern float lbl_806CF448;
extern float lbl_806CF44C;
extern float lbl_806CF450;

void fn_8011BE4C(ItemObject *self)
{
    float m[16];
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)lbl_806CF440);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = lbl_806D6CD0;
        *(unsigned char **)(self->work + 0x4C) = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
        self->state = 1;
    case 1:
        break;
    }
    GabyouItem_BuildLocalTransformFromHandJoint(self, 1, lbl_806D14E8, lbl_806CF444, lbl_806CF448);
    if (FinalLapCoinJump_CheckActiveForObject(*(void **)(self->work + 0x98))) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (*(unsigned char **)(self->work + 0x4C)) {
        GetSpawnPosition(&pos, lbl_806D6CD0, lbl_806CF44C, lbl_806D6CD0);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(*(unsigned char **)(self->work + 0x4C), pos,
                self->scale * lbl_806CF450, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(*(unsigned char **)(self->work + 0x4C), pos,
                self->scale * lbl_806CF450, lbl_806D6CD0);
        }
    }
    if (*(signed char *)(self->work + 0xA0)) {
        if (*(unsigned char **)(self->work + 0x4C)) {
            (*(unsigned char **)(self->work + 0x4C))[0xC9] = 1;
        }
        *(unsigned char **)(self->work + 0x4C) = 0;
        SpriteSlot_Container_Free(self);
    }
}
