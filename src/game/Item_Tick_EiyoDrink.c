#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

typedef float Mtx44[4][4];

extern void GetSpawnPosition(void *, float x, float y, float z);
extern void Mtx_TransposeToMtx44(Mtx44 dst, void *src);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Effect_BindRes25_Init(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float (*m)[4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float (*)[4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float (*m)[4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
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
extern int g_eiyoDrinkSpriteClass;
extern float g_eiyoDrinkHandHeight;
extern float g_eiyoDrinkHandYaw;
extern float g_eiyoDrinkHandScale;
extern float g_eiyoDrinkFxHeight;
extern float g_eiyoDrinkFxScale;

void Item_Tick_EiyoDrink(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_eiyoDrinkSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
        self->state = 1;
    case 1:
        break;
    }
    GabyouItem_BuildLocalTransformFromHandJoint(g_eiyoDrinkHandHeight, g_eiyoDrinkHandYaw, g_eiyoDrinkHandScale, self, 1);
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (w->fx) {
        GetSpawnPosition(&pos, 0.0f, g_eiyoDrinkFxHeight, 0.0f);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_eiyoDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_eiyoDrinkFxScale, 0.0f);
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
