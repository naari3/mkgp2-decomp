#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"

#ifdef __MWERKS__
extern void Effect_KartOrbitSpark_Update(void);
#else /* with its parameter, as the definition has it */
#include "game/DrawEffectHitFx.h"
#endif
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Mtx44_GetYawOfPosZ(float *m);
extern float BuildOrientationFromYaw(float a);
extern float g_superStarRiseAccel;
extern float g_superStarFadeHeight;
extern float g_superStarVelDecay;

void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *sub)
{
    float m[16];
    Vec v;
    unsigned char *e;

    switch (self->step) {
    case 0:
        sub->u14.f = 0.0f;
        sub->u18.f = 0.0f;
        sub->timers[0] = 0;
        self->step++;
    case 1:
        sub->u18.f += 0.69813156f;
        if (12.740901f < sub->u18.f) {
            sub->u18.f = 0.0f;
            sub->u1C.f = 0.0f;
            self->step++;
        }
        break;
    case 2:
        sub->u1C.f += g_superStarRiseAccel;
        sub->u14.f += sub->u1C.f;
        if (g_superStarFadeHeight < sub->u18.f) {
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                return;
            }
        }
        break;
    }
    if (sub->timers[0] == 0) {
        e = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (e) {
            Vec3_Copy(e + 0x8C, &self->position);
            *(void **)(e + 0x11C) = sub->driver;
        }
        sub->timers[0] = 5;
    }
    Item_DecayVelocityScalar(self, g_superStarVelDecay);
    if (sub->driver) {
        Vec3_Copy(&v, &sub->anchor);
        v.y += sub->u14.f;
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
        Mtx44_TransformVec3(&self->position, m, v);
        self->rotation.y = BuildOrientationFromYaw(sub->u18.f + (3.141592f + Mtx44_GetYawOfPosZ(m)));
    }
}

typedef struct SparkOffsets {
    Vec hand;
    Vec handRot;
    Vec spark;
} SparkOffsets;

#ifdef __MWERKS__ /* elsewhere DrawEffectHitFx.h declares it with its parameter */
extern void Effect_SparkSprayCompound_Update(void);
#endif
#ifdef __MWERKS__
extern void Effect_SparkSpray_PlaceChildren(unsigned char *effect, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#include "game/DrawEffectHitFx.h"
static inline void Effect_SparkSpray_PlaceChildren_ByValue(unsigned char *effect, Vec pos, float scale, float alpha) { Effect_SparkSpray_PlaceChildren(effect, &pos, scale, alpha); }
#define Effect_SparkSpray_PlaceChildren Effect_SparkSpray_PlaceChildren_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec pos, Vec rot, int flag, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec pos, Vec rot, int flag, float scale) { Item_RenderHandheldByCharacter(self, &pos, &rot, flag, scale); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern void Mtx44_Inverse_GaussJordan(float *dst, float *src);
extern void SpriteSlot_InitNonLoop(void *slot, unsigned char id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void Vec3_Add_DestFirst(Vec *dst, void *a, void *b);
extern void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *sub);
extern unsigned int g_superStarSpriteClass;
extern float g_superStarHandScale;
extern float g_superStarSparkScale;
SparkOffsets g_superStarHandOffsets = {
    { 0.0f, 0.5f, 0.0f }, { 0.0f, 2.6179934f, 0.0f }, { 0.0f, 3.0f, 0.0f },
};

static inline void HeldTick(ItemObject *self, ItemWorkCommon *sub, SparkOffsets *offsets)
{
    Item_RenderHandheldByCharacter(self, offsets->hand, offsets->handRot, 1, g_superStarHandScale);
    switch (sub->launch) {
    case 1:
        sub->launch = 0;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
        self->sprite.alpha = 1.0f;
        if (sub->driver) {
            float m[16];
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
            Mtx44_Inverse_GaussJordan(m, m);
            Mtx44_TransformVec3(&sub->anchor, m, self->position);
        }
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        break;
    case 2:
        sub->launch = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
        break;
    }
}

void Item_Tick_SuperStar(ItemObject *self)
{
    SparkOffsets *offsets = &g_superStarHandOffsets;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, g_superStarSpriteClass);
        self->sprite.alpha = 0.0f;
        sub->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        HeldTick(self, sub, offsets);
        break;
    case ITEM_STATE_REACT:
        Item_SuperStar_OrbitKart(self, sub);
        break;
    case ITEM_STATE_DONE:
        if (sub->fx) {
            (sub->fx)[0xC9] = 1;
        }
        sub->fx = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    if (sub->fx) {
        Vec pos;
        Vec3_Add_DestFirst(&pos, &self->position, &offsets->spark);
        if (self->sprite.animated) {
            Effect_SparkSpray_PlaceChildren(sub->fx, pos, self->scale * g_superStarSparkScale, self->sprite.alpha);
        } else {
            Effect_SparkSpray_PlaceChildren(sub->fx, pos, self->scale * g_superStarSparkScale, 0.0f);
        }
    }
    if (sub->timers[0]) (sub->timers[0])--;
    if (sub->timers[1]) (sub->timers[1])--;
    if (sub->timers[2]) (sub->timers[2])--;
    if (sub->timers[3]) (sub->timers[3])--;
}

