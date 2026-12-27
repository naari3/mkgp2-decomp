#include "game/ItemTimer.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/Mtx_TransposeToMtx44.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"

#ifdef __MWERKS__
extern void Effect_KartOrbitSpark_Update(struct DrawEffect *); /* with DrawEffectHitFx.h in place of this copy the unit does not build the same */
#else /* with its parameter, as the definition has it */
#include "game/DrawEffectHitFx.h"
#endif
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
/* The unit's initialised small data (.sdata 0x806CF3E8..0x806CF400). */
unsigned int g_superStarSpriteClass = 0x93;
float g_superStarHandScale = 1.5f;
float g_superStarSparkScale = 1.5f;
float g_superStarRiseAccel = 0.02f;
float g_superStarFadeHeight = 10.0f;
float g_superStarVelDecay = 1.8000001f;

void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *sub)
{
    float m[4][4];
    Vec v;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->u14.height = 0.0f;
        sub->u18.f = 0.0f;
        sub->timers[0] = 0;
        self->step++;
    case ITEM_STEP_RUN:
        sub->u18.f += 0.69813156f;
        if (12.740901f < sub->u18.f) {
            sub->u18.f = 0.0f;
            sub->u1C.speed = 0.0f;
            self->step++;
        }
        break;
    case 2:
        sub->u1C.speed += g_superStarRiseAccel;
        sub->u14.height += sub->u1C.speed;
        if (g_superStarFadeHeight < sub->u18.f) {
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                Item_Finish(self);
                return;
            }
        }
        break;
    }
    if (sub->timers[0] == 0) {
        e = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (e) {
            Vec3_Copy(&e->pos, &self->position);
            e->work.driver = sub->driver;
        }
        sub->timers[0] = 5;
    }
    Item_EaseScale(self, g_superStarVelDecay);
    if (sub->driver) {
        Vec3_Copy(&v, &sub->anchor);
        v.y += sub->u14.height;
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
extern void Effect_SparkSprayCompound_Update(struct DrawEffect *);
#endif
extern void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, Vec pos, float scale, float alpha);
#include "game/ItemStateInline.h"
struct SpriteSlot;
#include "game/SpriteSlot.h"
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
            float m[4][4];
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
            Mtx44_Inverse_GaussJordan(m, m);
            Mtx44_TransformVec3(&sub->anchor, m, self->position);
        }
        Item_SetState(self, ITEM_STATE_REACT);
        break;
    case 2:
        sub->launch = 0;
        Item_SetState(self, ITEM_STATE_DONE);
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
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        HeldTick(self, sub, offsets);
        break;
    case ITEM_STATE_REACT:
        Item_SuperStar_OrbitKart(self, sub);
        break;
    case ITEM_STATE_DONE:
        if (sub->fx) {
            sub->fx->finished = 1;
        }
        sub->fx = 0;
        ItemObject_FreeToPool(self);
        return;
    }
    Item_HideDuringCoinJump(self, sub->driver);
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
    ItemObject_TickTimers(sub->timers);
}

