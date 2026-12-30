/* 0x80112BE4..0x80113114: the super star (ITEM_SUPER_STAR), a microphone
 * held in the hand (it_w_06_microphone.dat). */
#include "game/DegToRad.h"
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
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemStateInline.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTicks.h"
#include "game/GameIds.h"
#include "game/DrawEffectFreeInline.h"

/* The unit's initialised small data (.sdata 0x806CF3E8..0x806CF400). */
unsigned int g_superStarModelIndex = ITEMMODEL_IT_W_06_MICROPHONE;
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

SparkOffsets g_superStarHandOffsets = {
    { 0.0f, 0.5f, 0.0f }, { 0.0f, DEG_TO_RAD(150.0f), 0.0f }, { 0.0f, 3.0f, 0.0f },
};

/* Defined below. */
void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *work);

/* In the hand until used (then it circles the kart, kept at its offset) or
 * discarded. */
static void HeldTick(ItemObject *self, ItemWorkCommon *work, SparkOffsets *offsets) {
    self->HoldInHand(offsets->hand, offsets->handRot, ITEMHOLD_FADE_IN, g_superStarHandScale);
    switch (work->launch) {
    case ITEM_LAUNCH_RELEASE:
        work->launch = 0;
        self->sprite.SetMatrixSourceEnabled(0);
        self->sprite.alpha = 1.0f;
        if (work->driver) {
            float m[4][4];
            work->driver->GetRootMatrix44(m, m);
            Mtx44_TransformVec3(&work->anchor, m, self->position);
        }
        self->SetState(ITEM_STATE_REACT);
        break;
    case ITEM_LAUNCH_DISCARD:
        work->launch = 0;
        self->SetState(ITEM_STATE_DONE);
        break;
    }
}

/* The star's tick: in the hand, then circling the kart; keeps its spark
 * spray on it. */
void Item_Tick_SuperStar(ItemObject *self) {
    SparkOffsets *offsets = &g_superStarHandOffsets;
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_superStarModelIndex);
        self->sprite.alpha = 0.0f;
        work->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        self->sprite.SetMatrixSourceEnabled(1);
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        HeldTick(self, work, offsets);
        break;
    case ITEM_STATE_REACT:
        Item_SuperStar_OrbitKart(self, work);
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FinishAndClear(&work->fx);
        self->FreeToPool();
        return;
    }
    self->HideInFirstPerson(work->driver);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    if (work->fx) {
        Vec pos;
        Vec3_Add_DestFirst(&pos, &self->position, &offsets->spark);
        if (self->sprite.animated) {
            work->fx->SparkSpray_PlaceChildren(pos, self->scale * g_superStarSparkScale,
                                            self->sprite.alpha);
        } else {
            work->fx->SparkSpray_PlaceChildren(pos, self->scale * g_superStarSparkScale, 0.0f);
        }
    }
    Timers_Tick(work->timers);
}

/* The steps of the used super star (0 is ITEM_STEP_SETUP). */
enum SuperStarStep {
    SUPERSTAR_SPIN = 1, /* two turns */
    SUPERSTAR_RISE = 2
};

/* The super star (ITEM_SUPER_STAR): a microphone held in the hand with a
 * spark spray around it (Item_Tick_SuperStar). Used (ITEM_LAUNCH_RELEASE), it
 * stays at the spot by the kart where it was let go, spins two turns, then
 * rises, dropping a spark (Effect_KartOrbitSpark_Update) every 5 frames and
 * easing to g_superStarOrbitScale. The fade test of the rise compares
 * g_superStarFadeHeight with phase, which the spin left at 0.
 * ITEM_LAUNCH_DISCARD removes it at once. */
void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->height = 0.0f;
        work->phase = 0.0f;
        work->timers[0] = 0;
        self->step++;
    case SUPERSTAR_SPIN:
        work->phase += DEG_TO_RAD(40.0f);
        if (DEG_TO_RAD(730.0f) < work->phase) {
            work->phase = 0.0f;
            work->speed = 0.0f;
            self->step++;
        }
        break;
    case SUPERSTAR_RISE:
        work->speed += g_superStarRiseAccel;
        work->height += work->speed;
        if (g_superStarFadeHeight < work->phase) {
            if (self->FadeStep(0.1f)) {
                self->Finish();
                return;
            }
        }
        break;
    }
    if (work->timers[0] == 0) {
        DrawEffect *spark = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (spark) {
            Vec3_Copy(&spark->pos, &self->position);
            spark->work.driver = work->driver;
        }
        work->timers[0] = 5;
    }
    self->EaseScale(g_superStarOrbitScale);
    if (work->driver) {
        float m[4][4];
        Vec place;
        Vec3_Copy(&place, &work->anchor);
        place.y += work->height;
        work->driver->GetRootMatrix44(m);
        Mtx44_TransformVec3(&self->position, m, place);
        self->rotation.y = Angle_Wrap(DEG_TO_RAD(180.0f) + Mtx44_GetYawOfPosZ(m) + work->phase);
    }
}
