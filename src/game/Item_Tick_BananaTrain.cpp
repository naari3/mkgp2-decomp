/* --- owned .data 0x804220C8..0x80422188 (tools/own_data.py) --- */
char g_bananaTrainJointNames[3][64] = { "item_banana_yura3_joint", "item_banana_yura2_joint", "item_banana_yura1_joint" };
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemSpriteInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/types/MtxTypes.h"

#include "game/MathLib.h"
/* The banana train (ITEM_BANANA_TRAIN, it_k_03_triple_banana.dat): three
 * bananas (ITEM_BANANA_TRAIN_CAR) on strings, held in the hand
 * (Item_BananaTrain_Held), then dragged behind the kart for up to 600 frames,
 * each kept within 25 units of the one in front (Item_BananaTrain_Trail).
 * When one hits or is hit, all three come loose (Item_BananaTrainScatter_Update,
 * or Item_BananaTrainOrbit_Update around the kart that hit them) and the kart
 * gets ITEMFX_BANANA_TRAIN_DONE; at the end of the time, or once the kart
 * loses ITEMFX_BANANA_TRAIN, they just scatter. */
struct ItemObject;
#include "game/Item.h"
struct KartDriver;
#include "game/ItemAlias.h"
struct Vec;
#include "game/ItemObjectManager.h"
#include "game/ItemStateInline.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/ItemTicks.h"

/* Defined below. */
void Item_BananaTrain_Trail(ItemObject *self, GabyouTripleWork *sub);
void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *sub);

/* The banana train's tick: spawns its three cars (ITEM_BANANA_TRAIN_CAR,
 * linked to it as parent), held, then trailing; frees the cars at the end. */
void Item_Tick_BananaTrain(ItemObject *self) {
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_K_03_TRIPLE_BANANA_95);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.SetAnim(3, 0.0f);
        self->sprite.flags = 4;
        self->sprite.animated = 0;
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            sub->items[i] = ItemObject_SpawnWithAlias(ITEM_BANANA_TRAIN_CAR, 0xFF);
            if (sub->items[i] != 0) {
                sub->items[i]->common.owner = sub->owner;
                sub->items[i]->common.driver = sub->driver;
                sub->items[i]->parent = self;
                sub->items[i]->sprite.Init(ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96);
                sub->items[i]->sprite.flags = 4;
                sub->items[i]->hitPriority = 3;
                sub->items[i]->hitState = ITEMHIT_OFF;
            }
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_BananaTrain_Held(self, sub);
            break;
        case ITEM_STEP_RUN:
            Item_BananaTrain_Trail(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (sub->items[i] != 0) {
                ItemObject_FreeToPool(sub->items[i]);
            }
            sub->items[i] = 0;
        }
        ItemObject_FreeToPool(self);
        return;
    }

    for (i = 0; i < TRIPLE_ITEMS; i++) {
        if (sub->items[i] != 0) {
            sub->items[i]->sprite.TickAnim();
        }
    }
    ItemObject_TickTimers(sub->timers);
}

/* In the hand: each car rides its sway joint of the train model (only the
 * first shows the head); on release the cars go free. */
void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *sub) {
    Mtx44 m;
    int i;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.alpha = 0.0f;
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (sub->items[i] != 0) {
                sub->items[i]->sprite.SetMatrixSourceEnabled(1);
                if (i != 0) {
                    sub->items[i]->sprite.SetJointVisibilityByName("item_banana_head_joint", JOBJ_HIDDEN, 1);
                }
            }
        }
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(0.0f, 2.9670591f, 1.0f, self, 1);
        self->sprite.animated = 1;
        self->sprite.TickAnim();
        self->sprite.animated = 0;
        Item_HideInFirstPerson(self, sub->driver);
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (sub->items[i] != 0) {
                JointByName_GetMatrix(sub->items[i]->sprite.matrix, &self->sprite,
                                              g_bananaTrainJointNames[i]);
                Mtx44_GetTranslation_RowMajor(&sub->items[i]->position, sub->items[i]->sprite.matrix);
                sub->items[i]->sprite.alpha = self->sprite.alpha;
                sub->items[i]->sprite.animated = self->sprite.animated;
            }
        }
        switch (sub->launch) {
        case ITEM_LAUNCH_RELEASE:
            sub->launch = 0;
            self->rotation.y = Vec3_ToYaw(&sub->launchDir);
            for (i = 0; i < TRIPLE_ITEMS; i++) {
                if (sub->items[i] != 0) {
                    sub->items[i]->sprite.SetMatrixSourceEnabled(0);
                    sub->items[i]->sprite.SetJointVisibilityByName("item_banana_head_joint", JOBJ_HIDDEN, 0);
                    sub->items[i]->sprite.alpha = 1.0f;
                    Mtx_TransposeToMtx44(m, sub->items[i]->sprite.matrix);
                    sub->items[i]->rotation.y = Mtx44_GetYawOfPosZ(m);
                    sub->items[i]->scale = Mtx44_GetZAxisScale(m);
                    Item_BendVelocityByGroundProbe(&sub->items[i]->velocity, sub->items[i]->position,
                                                   self->rotation.y, 5.0f, -0.5235987f);
                }
            }
            Item_NextStep(self);
            break;
        case ITEM_LAUNCH_DISCARD:
            sub->launch = 0;
            Item_SetState(self, ITEM_STATE_DONE);
            break;
        }
        break;
    }
}

static void BananaTrain_SetLength(Vec *out, const Vec *v, float d, float len) {
    Vec3_Scale((1.0f / d) * len, out, v);
}

/* Released: the cars trail behind the kart on the ground, the first kept
 * within 25 of a point 3 behind it and each other within 25 of the car
 * ahead, for up to 600 frames or until the kart loses ITEMFX_BANANA_TRAIN;
 * then (or when a car hits) they scatter and the kart gets
 * ITEMFX_BANANA_TRAIN_DONE. */
void Item_BananaTrain_Trail(ItemObject *self, GabyouTripleWork *sub) {
    int landed;
    Vec tgt;
    Vec diff;
    Vec save;
    Mtx44 m;
    float dist;
    int i;
    int hit;
    ItemObject *n;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (sub->items[i] != 0) {
                ItemTracker_AcquireLock(sub->items[i]);
                ItemTracker_SetTrackPhase(sub->items[i], 1);
                sub->items[i]->hitState = ITEMHIT_ACTIVE;
                sub->items[i]->sprite.castShadow = 1;
                sub->items[i]->common.timers[0] = 0;
            }
        }
        sub->timers[0] = 600;
        sub->timers[1] = 60;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }

    Item_HideInFirstPerson(self, sub->driver);

    for (i = 0; i < TRIPLE_ITEMS; i++) {
        if (sub->items[i] == 0) {
            continue;
        }
        sub->items[i]->sprite.animated = self->sprite.animated;
        hit = ItemCollision_Check(sub->items[i]);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->hitKart = ItemTracker_GetTargetKart(sub->items[i]);
            ItemHit_Dispatch(sub->items[i], 0, 0, 0);
            for (int j = 0; j < TRIPLE_ITEMS; j++) {
                if (sub->items[j] != 0) {
                    n = ItemObject_AllocFromPool(Item_BananaTrainScatter_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &sub->items[j]->position);
                        Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                        n->scale = sub->items[j]->scale;
                        n->common.target = sub->hitKart;
                    }
                    ItemTracker_ReleaseLock(sub->items[j]);
                    sub->items[j]->hitState = ITEMHIT_OFF;
                    sub->items[j]->sprite.animated = 0;
                }
            }
            sub->driver->itemBus->OrMask(ITEMFX_BANANA_TRAIN_DONE);
            self->state = ITEM_STATE_DONE;
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            ItemTracker_SetTrackPhase(sub->items[i], 0);
            sub->items[i]->common.timers[0] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(sub->items[i], 1);
            break;
        }

        if (sub->items[i]->common.timers[0] == 0) {
            ItemTracker_SetTrackPhase(sub->items[i], 1);
        }
        if (sub->items[i]->common.timers[0] != 0) {
            sub->items[i]->common.timers[0]--;
        }

        if (sub->items[i]->hitState == ITEMHIT_HIT) {
            for (int j = 0; j < TRIPLE_ITEMS; j++) {
                if (sub->items[j] != 0) {
                    if (sub->items[i]->hitSource == ITEMHIT_SRC_ITEM) {
                        n = ItemObject_AllocFromPool(Item_BananaTrainScatter_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &sub->items[j]->position);
                            Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                            n->scale = sub->items[j]->scale;
                        }
                    } else {
                        n = ItemObject_AllocFromPool(Item_BananaTrainOrbit_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &sub->items[j]->position);
                            Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                            n->scale = sub->items[j]->scale;
                            n->hitBy = sub->items[i]->hitBy;
                        }
                    }
                    ItemTracker_ReleaseLock(sub->items[j]);
                    sub->items[j]->hitState = ITEMHIT_OFF;
                    sub->items[j]->sprite.animated = 0;
                }
            }
            sub->driver->itemBus->OrMask(ITEMFX_BANANA_TRAIN_DONE);
            self->state = ITEM_STATE_DONE;
            return;
        }

        Item_EaseScale(sub->items[i], 2.5f);
        sub->items[i]->velocity.x *= 0.95f;
        sub->items[i]->velocity.z *= 0.95f;
        sub->items[i]->velocity.y += -0.1f;
        if (Item_AdvanceFallingDrop(sub->items[i], 0.0f, &landed, 0) && landed) {
            sub->items[i]->velocity.y = 0.0f;
        }
        Vec3_Add_DestFirst(&sub->items[i]->position, &sub->items[i]->position, &sub->items[i]->velocity);

        if (i != 0 && sub->items[i - 1] != 0) {
            Vec3_Copy(&tgt, &sub->items[i - 1]->position);
        } else {
            Mtx_TransposeToMtx44(m, sub->driver->GetKartRootMtx());
            Vec3_Set(&tgt, 0.0f, 0.0f, -3.0f);
            { Mtx44_TransformVec3(&tgt, m, tgt); }
        }

        Vec3_Subtract_DestFirst(&diff, &sub->items[i]->position, &tgt);
        dist = Vec3_Magnitude(&diff);
        if (25.0f < dist) {
            Vec3_Copy(&save, &sub->items[i]->position);

            BananaTrain_SetLength(&sub->items[i]->position, &diff, dist, 25.0f);
            Vec3_Add_DestFirst(&sub->items[i]->position, &sub->items[i]->position, &tgt);
            if (26.0f < dist) {
                sub->items[i]->rotation.y = Vec3_HorizontalYawTo(&save, &sub->items[i]->position);
            }
            sub->items[i]->velocity.y *= 0.8f;
        }

        {
            sub->items[i]->sprite.SetTransform(sub->items[i]->position, sub->items[i]->rotation,
                                               sub->items[i]->scale);
        }
    }

    if (sub->timers[1] == 0 && !sub->driver->itemBus->HasFlag(ITEMFX_BANANA_TRAIN)) {
        sub->timers[0] = 0;
    }

    if (sub->timers[0] == 0) {
        for (int j = 0; j < TRIPLE_ITEMS; j++) {
            if (sub->items[j] != 0) {
                if (!Kart_IsFirstPersonViewer(sub->driver)) {
                    n = ItemObject_AllocFromPool(Item_BananaTrainScatter_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &sub->items[j]->position);
                        Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                        n->scale = sub->items[j]->scale;
                        n->common.target = sub->driver;
                    }
                }
                ItemTracker_ReleaseLock(sub->items[j]);
                sub->items[j]->hitState = ITEMHIT_OFF;
                sub->items[j]->sprite.animated = 0;
            }
        }
        self->state = ITEM_STATE_DONE;
    }
}
