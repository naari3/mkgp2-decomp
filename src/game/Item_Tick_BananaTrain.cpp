#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemSpriteInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/GabyouTripleWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include <dolphin/mtx.h>
#include "game/MathLib.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/ItemObjectManager.h"
#include "game/ItemStateInline.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
char g_bananaTrainJointNames[3][64] = { "item_banana_yura3_joint", "item_banana_yura2_joint",
    "item_banana_yura1_joint" };

/* The banana train (ITEM_BANANA_TRAIN, it_k_03_triple_banana.dat): three
 * bananas (ITEM_BANANA_TRAIN_CAR) on strings, held in the hand
 * (Item_BananaTrain_Held), then dragged behind the kart for up to 600 frames,
 * each kept within 25 units of the one in front (Item_BananaTrain_Trail). When
 * one hits or is hit, all three come loose (Item_BananaTrainScatter_Update, or
 * Item_BananaTrainWhirl_Update round the tornado that caught them) and the kart
 * gets ITEMFX_BANANA_TRAIN_DONE; at the end of the time, or once the kart loses
 * ITEMFX_BANANA_TRAIN, they just scatter. */

/* Defined below. */
void Item_BananaTrain_Trail(ItemObject *self, GabyouTripleWork *work);
void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *work);

/* The banana train's tick: spawns its three cars (ITEM_BANANA_TRAIN_CAR,
 * linked to it as parent), held, then trailing; frees the cars at the end. */
void Item_Tick_BananaTrain(ItemObject *self) {
    GabyouTripleWork *work = (GabyouTripleWork *)self->work;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_K_03_TRIPLE_BANANA_95);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.SetAnim(3);
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->sprite.animated = 0;
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            work->items[i] = ItemObject_SpawnWithAlias(ITEM_BANANA_TRAIN_CAR);
            if (work->items[i] != 0) {
                work->items[i]->common.ownerSlot = work->ownerSlot;
                work->items[i]->common.driver = work->driver;
                work->items[i]->parent = self;
                work->items[i]->sprite.Init(ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96);
                work->items[i]->sprite.flags = SPRITE_OWN_ANIM;
                work->items[i]->hitPriority = ITEMPRI_MEDIUM;
                work->items[i]->hitState = ITEMHIT_OFF;
            }
        }
        self->SetState(ITEM_STATE_ACTIVE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_BananaTrain_Held(self, work);
            break;
        case ITEM_STEP_RUN:
            Item_BananaTrain_Trail(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (work->items[i] != 0) {
                work->items[i]->FreeToPool();
            }
            work->items[i] = 0;
        }
        self->FreeToPool();
        return;
    }

    for (i = 0; i < TRIPLE_ITEMS; i++) {
        if (work->items[i] != 0) {
            work->items[i]->sprite.TickAnim();
        }
    }
    Timers_Tick(work->timers);
}

/* In the hand: each car rides its sway joint of the train model (only the
 * first shows the head); on release the cars go free. */
void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *work) {
    Mtx44 m;
    int i;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.alpha = 0.0f;
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (work->items[i] != 0) {
                work->items[i]->sprite.SetMatrixSourceEnabled(1);
                if (i != 0) {
                    work->items[i]->sprite.HideJoint("item_banana_head_joint");
                }
            }
        }
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(170.0f), 1.0f, self, ITEMHOLD_FADE_IN);
        self->sprite.animated = 1;
        self->sprite.TickAnim();
        self->sprite.animated = 0;
        self->HideInFirstPerson(work->driver);
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (work->items[i] != 0) {
                JointByName_GetMatrix(work->items[i]->sprite.matrix, &self->sprite,
                                              g_bananaTrainJointNames[i]);
                Mtx44_GetTranslation_RowMajor(&work->items[i]->position, work->items[i]->sprite.matrix);
                work->items[i]->sprite.alpha = self->sprite.alpha;
                work->items[i]->sprite.animated = self->sprite.animated;
            }
        }
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            work->launch = 0;
            self->rotation.y = Vec3_ToYaw(&work->launchDir);
            for (i = 0; i < TRIPLE_ITEMS; i++) {
                if (work->items[i] != 0) {
                    work->items[i]->sprite.SetMatrixSourceEnabled(0);
                    work->items[i]->sprite.ShowJoint("item_banana_head_joint");
                    work->items[i]->sprite.alpha = 1.0f;
                    work->items[i]->GetMatrix44(m);
                    work->items[i]->rotation.y = Mtx44_GetYawOfPosZ(m);
                    work->items[i]->scale = Mtx44_GetZAxisScale(m);
                    Item_BendVelocityByGroundProbe(&work->items[i]->velocity, work->items[i]->position,
                                                   self->rotation.y, 5.0f, DEG_TO_RAD(-30.0f));
                }
            }
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            self->SetState(ITEM_STATE_DONE);
            break;
        }
        break;
    }
}

static void BananaTrain_SetLength(Vec *out, const Vec *v, float d, float len) {
    Vec3_Scale((1.0f / d) * len, out, v);
}

/* Puts item where the banana of the train is. */
static inline void PlaceAt(ItemObject *&item, ItemObject *&banana) {
    Vec3_Copy(&item->position, &banana->position);
    Vec3_Copy(&item->rotation, &banana->rotation);
    item->scale = banana->scale;
}

/* The banana leaves the train. */
static inline void DropBanana(ItemObject *&banana) {
    ItemTracker_ReleaseLock(banana);
    banana->hitState = ITEMHIT_OFF;
    banana->sprite.animated = 0;
}

static inline void EndTrain(ItemObject *self, GabyouTripleWork *work) {
    work->driver->itemBus->OrMask(ITEMFX_BANANA_TRAIN_DONE);
    self->state = ITEM_STATE_DONE;
}

/* Released: the cars trail behind the kart on the ground, the first kept
 * within 25 of a point 3 behind it and each other within 25 of the car
 * ahead, for up to 600 frames or until the kart loses ITEMFX_BANANA_TRAIN;
 * then they scatter. When a car hits or is hit they scatter too, and the kart
 * gets ITEMFX_BANANA_TRAIN_DONE. The announcer is asked with the train's own
 * target, which it has none of (docs/notes/original_bugs.md). */
void Item_BananaTrain_Trail(ItemObject *self, GabyouTripleWork *work) {
    ItemObject *n;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        for (int i = 0; i < TRIPLE_ITEMS; i++) {
            if (work->items[i] != 0) {
                ItemTracker_AcquireLock(work->items[i]);
                ItemTracker_SetTrackPhase(work->items[i], 1);
                work->items[i]->hitState = ITEMHIT_ACTIVE;
                work->items[i]->sprite.castShadow = 1;
                work->items[i]->common.timers[0] = 0;
            }
        }
        work->timers[0] = 600;
        work->timers[1] = 60;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }

    self->HideInFirstPerson(work->driver);

    for (int i = 0; i < TRIPLE_ITEMS; i++) {
        int landed;
        Vec target;
        Vec diff;
        if (work->items[i] == 0) {
            continue;
        }
        work->items[i]->sprite.animated = self->sprite.animated;
        int hit = work->items[i]->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
            work->hitKart = ItemTracker_GetTargetKart(work->items[i]);
            work->items[i]->DispatchHit(0, 0, 0);
            for (int j = 0; j < TRIPLE_ITEMS; j++) {
                if (work->items[j] != 0) {
                    n = ItemObject_AllocFromPool(Item_BananaTrainScatter_Update);
                    if (n != 0) {
                        PlaceAt(n, work->items[j]);
                        n->common.target = work->hitKart;
                    }
                    DropBanana(work->items[j]);
                }
            }
            EndTrain(self, work);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            ItemTracker_SetTrackPhase(work->items[i], 0);
            work->items[i]->common.timers[0] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(work->items[i], 1);
            break;
        }

        work->items[i]->BackOnTrackAfter(work->items[i]->common.timers[0]);
        Timer_Tick(&work->items[i]->common.timers[0]);

        if (work->items[i]->hitState == ITEMHIT_HIT) {
            for (int j = 0; j < TRIPLE_ITEMS; j++) {
                if (work->items[j] != 0) {
                    if (work->items[i]->hitSource == ITEMHIT_SRC_ITEM) {
                        n = ItemObject_AllocFromPool(Item_BananaTrainScatter_Update);
                        if (n != 0) {
                            PlaceAt(n, work->items[j]);
                        }
                    } else {
                        n = ItemObject_AllocFromPool(Item_BananaTrainWhirl_Update);
                        if (n != 0) {
                            PlaceAt(n, work->items[j]);
                            n->hitBy = work->items[i]->hitBy;
                        }
                    }
                    DropBanana(work->items[j]);
                }
            }
            EndTrain(self, work);
            return;
        }

        work->items[i]->EaseScale(2.5f);
        work->items[i]->velocity.x *= 0.95f;
        work->items[i]->velocity.z *= 0.95f;
        work->items[i]->velocity.y += -0.1f;
        if (work->items[i]->AdvanceFallingDrop(0.0f, &landed, 0) && landed) {
            work->items[i]->velocity.y = 0.0f;
        }
        Vec3_Add_DestFirst(&work->items[i]->position, &work->items[i]->position, &work->items[i]->velocity);

        if (i != 0 && work->items[i - 1] != 0) {
            Vec3_Copy(&target, &work->items[i - 1]->position);
        } else {
            Mtx44 m;
            work->driver->GetRootMatrix44(m);
            Vec3_Set(&target, 0.0f, 0.0f, -3.0f);
            Mtx44_TransformVec3(&target, m, target);
        }

        Vec3_Subtract_DestFirst(&diff, &work->items[i]->position, &target);
        float dist = Vec3_Magnitude(&diff);
        if (25.0f < dist) {
            Vec save;
            Vec3_Copy(&save, &work->items[i]->position);

            BananaTrain_SetLength(&work->items[i]->position, &diff, dist, 25.0f);
            Vec3_Add_DestFirst(&work->items[i]->position, &work->items[i]->position, &target);
            if (26.0f < dist) {
                work->items[i]->rotation.y = Vec3_HorizontalYawTo(&save, &work->items[i]->position);
            }
            work->items[i]->velocity.y *= 0.8f;
        }

        work->items[i]->sprite.SetTransform(work->items[i]->position, work->items[i]->rotation,
                                            work->items[i]->scale);
    }

    if (work->timers[1] == 0 && !work->driver->itemBus->HasFlag(ITEMFX_BANANA_TRAIN)) {
        work->timers[0] = 0;
    }

    if (work->timers[0] == 0) {
        for (int j = 0; j < TRIPLE_ITEMS; j++) {
            if (work->items[j] != 0) {
                if (!work->driver->IsFirstPersonViewer()) {
                    n = ItemObject_AllocFromPool(Item_BananaTrainScatter_Update);
                    if (n != 0) {
                        PlaceAt(n, work->items[j]);
                        n->common.target = work->driver;
                    }
                }
                DropBanana(work->items[j]);
            }
        }
        self->state = ITEM_STATE_DONE;
    }
}
