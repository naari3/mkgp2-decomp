/* --- owned .data 0x804220C8..0x80422188 (tools/own_data.py) --- */
char g_bananaTrainJointNames[3][64] = { 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 51, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 50, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 49, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
#include "game/voice/RaceVoice.h"
#include "game/ItemSpriteInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/ItemEffectBus.h"
#include "game/ItemTracker.h"
#include "game/SpriteSlot.h"
#include "game/types/MtxTypes.h"

#include "game/MathLib.h"
struct ItemObject;
#include "game/Item.h"
struct KartDriver;
#include "game/ItemAlias.h"
struct Vec;
#include "game/ItemObjectManager.h"
#include "game/ItemStateInline.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/ItemTicks.h"

static inline void BananaTrain_SetLength(Vec *out, const Vec *v, float d, float len) {
    Vec3_Scale((1.0f / d) * len, out, v);
}

void Item_BananaTrain_Thrown(ItemObject *self, GabyouTripleWork *sub) {
    int landed;
    Vec tgt;
    Vec diff;
    Vec save;
    Mtx44 m;
    float dist;
    int i;
    int j;
    int hit;
    ItemObject *n;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        for (i = 0; i < 3; i++) {
            if (sub->items[i] != 0) {
                ItemTracker_AcquireLock(sub->items[i]);
                ItemTracker_SetTrackPhase(sub->items[i], 1);
                sub->items[i]->hitState = ITEMHIT_ACTIVE;
                sub->items[i]->sprite.castShadow = 1;
                ((ItemWorkCommon *)sub->items[i]->work)->timers[0] = 0;
            }
        }
        sub->timers[0] = 600;
        sub->timers[1] = 60;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }

    Item_HideDuringCoinJump(self, sub->driver);

    for (i = 0; i < 3; i++) {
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
            for (j = 0; j < 3; j++) {
                if (sub->items[j] != 0) {
                    n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &sub->items[j]->position);
                        Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                        n->scale = sub->items[j]->scale;
                        ((ItemWorkCommon *)n->work)->target = sub->hitKart;
                    }
                    ItemTracker_ReleaseLock(sub->items[j]);
                    sub->items[j]->hitState = ITEMHIT_OFF;
                    sub->items[j]->sprite.animated = 0;
                }
            }
            ItemEffectBus_OrMask(sub->driver->itemBus, 0x0400000000000000ULL);
            self->state = ITEM_STATE_DONE;
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            ItemTracker_SetTrackPhase(sub->items[i], 0);
            ((ItemWorkCommon *)sub->items[i]->work)->timers[0] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(sub->items[i], 1);
            break;
        }

        if (((ItemWorkCommon *)sub->items[i]->work)->timers[0] == 0) {
            ItemTracker_SetTrackPhase(sub->items[i], 1);
        }
        if (((ItemWorkCommon *)sub->items[i]->work)->timers[0] != 0) {
            ((ItemWorkCommon *)sub->items[i]->work)->timers[0]--;
        }

        if (sub->items[i]->hitState == ITEMHIT_HIT) {
            for (j = 0; j < 3; j++) {
                if (sub->items[j] != 0) {
                    if ((signed char)sub->items[i]->hitSource == ITEMHIT_SRC_ITEM) {
                        n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &sub->items[j]->position);
                            Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                            n->scale = sub->items[j]->scale;
                        }
                    } else {
                        n = ItemObject_AllocFromPool(CourseInteractMover_Update);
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
            ItemEffectBus_OrMask(sub->driver->itemBus, 0x0400000000000000ULL);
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
        dist = Vec3_Magnitude_Wrapper(&diff);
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
            SpriteSlot_SetTransform(&sub->items[i]->sprite, sub->items[i]->position, sub->items[i]->rotation,
                                    sub->items[i]->scale);
        }
    }

    if (sub->timers[1] == 0 && (sub->driver->itemBus->mask & 0x0000200000000000ULL) == 0) {
        sub->timers[0] = 0;
    }

    if (sub->timers[0] == 0) {
        for (j = 0; j < 3; j++) {
            if (sub->items[j] != 0) {
                if (!FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &sub->items[j]->position);
                        Vec3_Copy(&n->rotation, &sub->items[j]->rotation);
                        n->scale = sub->items[j]->scale;
                        ((ItemWorkCommon *)n->work)->target = sub->driver;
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

void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *sub) {
    Mtx44 m;
    int i;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.alpha = 0.0f;
        for (i = 0; i < 3; i++) {
            if (sub->items[i] != 0) {
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->items[i]->sprite, 1);
                if (i != 0) {
                    SpriteSlot_SetJointVisibilityByName(&sub->items[i]->sprite, "item_banana_head_joint",
                                                        JOBJ_HIDDEN, 1);
                }
            }
        }
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(0.0f, 2.9670591f, 1.0f, self, 1);
        self->sprite.animated = 1;
        SpriteSlot_TickAnim(&self->sprite);
        self->sprite.animated = 0;
        Item_HideDuringCoinJump(self, sub->driver);
        for (i = 0; i < 3; i++) {
            if (sub->items[i] != 0) {
                JointByName_GetLocalMatrix4x3(sub->items[i]->sprite.matrix, &self->sprite,
                                              g_bananaTrainJointNames[i]);
                Mtx44_GetTranslation_RowMajor(&sub->items[i]->position, sub->items[i]->sprite.matrix);
                sub->items[i]->sprite.alpha = self->sprite.alpha;
                sub->items[i]->sprite.animated = self->sprite.animated;
            }
        }
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            self->rotation.y = Vec3_ToYaw(&sub->launchDir);
            for (i = 0; i < 3; i++) {
                if (sub->items[i] != 0) {
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->items[i]->sprite, 0);
                    SpriteSlot_SetJointVisibilityByName(&sub->items[i]->sprite, "item_banana_head_joint",
                                                        JOBJ_HIDDEN, 0);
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
        case 2:
            sub->launch = 0;
            Item_SetState(self, ITEM_STATE_DONE);
            break;
        }
        break;
    }
}

void Item_Tick_BananaTrain(ItemObject *self) {
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x95);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        self->sprite.flags = 4;
        self->sprite.animated = 0;
        for (i = 0; i < 3; i++) {
            sub->items[i] = ItemObject_SpawnWithAlias(0x9C, 0xFF);
            if (sub->items[i] != 0) {
                ((ItemWorkCommon *)sub->items[i]->work)->owner = sub->owner;
                ((ItemWorkCommon *)sub->items[i]->work)->driver = sub->driver;
                sub->items[i]->parent = self;
                SpriteSlot_InitNonLoop(&sub->items[i]->sprite, 0x96);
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
            Item_BananaTrain_Thrown(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        for (i = 0; i < 3; i++) {
            if (sub->items[i] != 0) {
                ItemObject_FreeToPool(sub->items[i]);
            }
            sub->items[i] = 0;
        }
        ItemObject_FreeToPool(self);
        return;
    }

    for (i = 0; i < 3; i++) {
        if (sub->items[i] != 0) {
            SpriteSlot_TickAnim(&sub->items[i]->sprite);
        }
    }
    if (sub->timers[0] != 0) {
        sub->timers[0]--;
    }
    if (sub->timers[1] != 0) {
        sub->timers[1]--;
    }
    if (sub->timers[2] != 0) {
        sub->timers[2]--;
    }
    if (sub->timers[3] != 0) {
        sub->timers[3]--;
    }
}
