/* 0x80112BE4..0x80113114: the super star (ITEM_SUPER_STAR), a microphone
 * held in the hand (it_w_06_microphone.dat). */
#include "game/ItemTimer.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"

#ifdef __MWERKS__
#include "game/DrawEffectHitFx.h"
#else /* with its parameter, as the definition has it */
#include "game/DrawEffectHitFx.h"
#endif
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemStateInline.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTicks.h"
/* The unit's initialised small data (.sdata 0x806CF3E8..0x806CF400). */
unsigned int g_superStarModelIndex = 0x93; /* it_w_06_microphone.dat */
float g_superStarHandScale = 1.5f;
float g_superStarSparkScale = 1.5f;
float g_superStarRiseAccel = 0.02f;
float g_superStarFadeHeight = 10.0f;
float g_superStarOrbitScale = 1.8000001f;

struct SparkOffsets {
    Vec hand;
    Vec handRot;
    Vec spark;
};

struct SpriteSlot;
SparkOffsets g_superStarHandOffsets = {
    { 0.0f, 0.5f, 0.0f }, { 0.0f, 2.6179934f, 0.0f }, { 0.0f, 3.0f, 0.0f },
};

/* Defined below. */
void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *sub);

/* In the hand until used (then it circles the kart, kept at its offset) or
 * discarded. */
static inline void HeldTick(ItemObject *self, ItemWorkCommon *sub, SparkOffsets *offsets) {
    Item_RenderHandheldByCharacter(self, offsets->hand, offsets->handRot, 1, g_superStarHandScale);
    switch (sub->launch) {
    case ITEM_LAUNCH_RELEASE:
        sub->launch = 0;
        self->sprite.SetMatrixSourceEnabled(0);
        self->sprite.alpha = 1.0f;
        if (sub->driver) {
            float m[4][4];
            Mtx_TransposeToMtx44(m, sub->driver->GetKartRootMtx());
            Mtx44_Inverse_GaussJordan(m, m);
            Mtx44_TransformVec3(&sub->anchor, m, self->position);
        }
        Item_SetState(self, ITEM_STATE_REACT);
        break;
    case ITEM_LAUNCH_DISCARD:
        sub->launch = 0;
        Item_SetState(self, ITEM_STATE_DONE);
        break;
    }
}

/* The star's tick: in the hand, then circling the kart; keeps its spark
 * spray on it. */
void Item_Tick_SuperStar(ItemObject *self) {
    SparkOffsets *offsets = &g_superStarHandOffsets;
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_superStarModelIndex);
        self->sprite.alpha = 0.0f;
        sub->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        self->sprite.SetMatrixSourceEnabled(1);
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
    Item_HideInFirstPerson(self, sub->driver);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    if (sub->fx) {
        Vec pos;
        Vec3_Add_DestFirst(&pos, &self->position, &offsets->spark);
        if (self->sprite.animated) {
            Effect_SparkSpray_PlaceChildren(sub->fx, pos, self->scale * g_superStarSparkScale,
                                            self->sprite.alpha);
        } else {
            Effect_SparkSpray_PlaceChildren(sub->fx, pos, self->scale * g_superStarSparkScale, 0.0f);
        }
    }
    ItemObject_TickTimers(sub->timers);
}

/* The steps of the used super star (0 is ITEM_STEP_SETUP). */
enum SuperStarStep {
    SUPERSTAR_SPIN = 1, /* two turns */
    SUPERSTAR_RISE = 2
};

/* The super star (ITEM_SUPER_STAR): a microphone held in the hand with a
 * spark spray around it (Item_Tick_SuperStar). Used (launch 1), it stays at
 * the spot by the kart where it was let go, spins two turns, then rises,
 * dropping a spark (Effect_KartOrbitSpark_Update) every 5 frames and easing
 * to g_superStarOrbitScale. The fade test of the rise compares
 * g_superStarFadeHeight with u18.f, which the spin left at 0. launch 2 drops
 * it at once. */
void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *sub) {
    float m[4][4];
    Vec v;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->u14.height = 0.0f;
        sub->u18.f = 0.0f;
        sub->timers[0] = 0;
        self->step++;
    case SUPERSTAR_SPIN:
        sub->u18.f += 0.69813156f;
        if (12.740901f < sub->u18.f) {
            sub->u18.f = 0.0f;
            sub->u1C.speed = 0.0f;
            self->step++;
        }
        break;
    case SUPERSTAR_RISE:
        sub->u1C.speed += g_superStarRiseAccel;
        sub->u14.height += sub->u1C.speed;
        if (g_superStarFadeHeight < sub->u18.f) {
            if (Item_FadeStep(self, 0.1f)) {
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
    Item_EaseScale(self, g_superStarOrbitScale);
    if (sub->driver) {
        Vec3_Copy(&v, &sub->anchor);
        v.y += sub->u14.height;
        Mtx_TransposeToMtx44(m, sub->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, m, v);
        self->rotation.y = Angle_Wrap(sub->u18.f + (3.141592f + Mtx44_GetYawOfPosZ(m)));
    }
}
