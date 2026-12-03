#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Effect_BindRes25_Init(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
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
extern int g_mameDrinkSpriteClass;
extern float lbl_806D6CD0;
extern float g_mameDrinkHandHeight;
extern float g_mameDrinkHandYaw;
extern float g_mameDrinkHandScale;
extern float g_mameDrinkFxHeight;
extern float g_mameDrinkFxScale;

void Item_Tick_MameDrink(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    float m[16];
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_mameDrinkSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = lbl_806D6CD0;
        w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
        self->state = 1;
    case 1:
        break;
    }
    GabyouItem_BuildLocalTransformFromHandJoint(g_mameDrinkHandHeight, g_mameDrinkHandYaw, g_mameDrinkHandScale, self, 1);
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (w->fx) {
        GetSpawnPosition(&pos, lbl_806D6CD0, g_mameDrinkFxHeight, lbl_806D6CD0);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_mameDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_mameDrinkFxScale, lbl_806D6CD0);
        }
    }
    if (w->launch) {
        if (w->fx) {
            (w->fx)[0xC9] = 1;
        }
        w->fx = 0;
        SpriteSlot_Container_Free(self);
    }
}
