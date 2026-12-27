/*
 * NebanebaOilItem @ 0x800F5B7C..0x800F6F54 (unit-claim #63; was PowItem.c).
 *
 * The nebaneba oil (ITEM_NEBANEBA_OIL 0x4A, it_c_07_neba_oil.dat):
 * NebanebaOilItem_TickHitResolve / NebanebaOilItem_TickActive /
 * NebanebaOilItem_Update. The item header is shared with the other item
 * handlers. The oil's own work area starts at +0xEC.
 */

#define ITEM_VECS_BY_VALUE
#include "game/voice/RaceVoice.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemTracker.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/DrawEffect.h"
#include "game/types/SpriteSlot.h"
#include "game/SpriteSlot.h"

#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/Item.h"
struct KartDriver;
#include "game/DbgScene_CopyMatrix3x4Transpose.h"

struct DrawEffect;
#include "game/DrawEffectPool.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
extern void ItemHitRegistry_AddEntry(void *self, int phase); /* the call passes a second argument that the definition, int ItemHitRegistry_AddEntry(HitItem *), does not read */
extern unsigned char ItemHitRegistry_RemoveEntry(void *self, int entryId, int mode);
#include "game/SoundMgr_SE.h"

#include "game/DrawEffectSmokeFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/byvalue/DrawEffect_ItemHitOriented_Spawn.h"
#include "game/byvalue/ItemObject_GetGroundTypeAt.h"
#include "game/byvalue/Item_BounceOffWall.h"
#include "game/byvalue/Mtx44_Translate.h"
#ifdef __MWERKS__
/* By value without the inline copy helper: with it NebanebaOilItem_TickActive gets
 * other registers. */
extern void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart, Vec position, Vec direction);
extern float Item_ProbeForwardGroundPitch(Vec origin, float yaw, float distance, float heightAdjustment);
#else
/* The definitions take the vectors by address; see docs/notes/port_abi.md. */
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"
#include "game/byvalue/Item_ProbeForwardGroundPitch.h"
#endif

/* The hit, launch and orbit phases reuse the same countdown (timers[0]) and
 * ground height (u14.groundY). */

static inline void NebanebaOilItem_Fall(float *v, float g)
{
    *v = *v + g;
}

static void NebanebaOilItem_SpawnHitFlash(Vec pos, void *driver)
{
    int i;
    DrawEffect *fx;

    for (i = 0; i < 8; i++) {
        fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->pos, &pos);
            GetSpawnPosition(&fx->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
            Vec2_RotateX(&fx->vel, &fx->vel, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
            Vec2_RotateY(&fx->vel, &fx->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            fx->variant = 0;
            fx->driver = driver;
            fx->target = 0;
        }
    }
}

/* The same burst, bound to a kart when there is one; only a burst without a
 * kart flies apart. */
static void NebanebaOilItem_SpawnTargetFlash(Vec pos, void *target)
{
    int i;
    DrawEffect *fx;

    for (i = 0; i < 8; i++) {
        fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->pos, &pos);
            if (target == 0) {
                GetSpawnPosition(&fx->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
                Vec2_RotateX(&fx->vel, &fx->vel, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                Vec2_RotateY(&fx->vel, &fx->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            }
            fx->variant = 0;
            fx->driver = 0;
            fx->target = target;
        }
    }
}

static void NebanebaOilItem_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    int code;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position,
                                &self->hitBy->position);
        sub->timers[0] = 0x1e;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 3.0f);
    code = Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f);
    if (code != 0) {
        Item_Finish(self);
    }
}

static void NebanebaOilItem_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    int code;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        sub->u14.groundY = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    code = Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.groundY);
    if (code != 0) {
        Item_Finish(self);
    }
}

void NebanebaOilItem_TickHitResolve(ItemObject *self, ItemWorkCommon *sub)
{
    float groundY;
    Vec kartTrans;
    Vec anchorTrans;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (sub->target != 0) {
            Mtx44_GetTranslation_RowMajor(&kartTrans,
                                          KartDriver_GetKartRootMtx(sub->target));
            Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &kartTrans);
            Vec3_Copy(&sub->vel, &self->velocity);
            Item_Stop(self);
        }
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            Item_Finish(self);
            return;
        }
    }
    Item_DecayVelocityScalar(self, 3.0f);
    switch (self->mode) {
    case 5:
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.087266445f);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
        break;
    case 0:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.087266445f);
        break;
    }
    if (sub->target == 0) {
        if (self->mode != 5) {
            NebanebaOilItem_Fall(&self->velocity.y, -0.1f);
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0) != 0) {
            self->position.y = self->position.y + (groundY - sub->u14.groundY);
            sub->u14.groundY = groundY;
        }
    } else {
        NebanebaOilItem_Fall(&sub->vel.y, -0.1f);
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&anchorTrans,
                                      KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->position, &anchorTrans, &sub->anchor);
    }
    Item_HideDuringCoinJump(self, sub->target);
}

static inline void NebanebaOilItem_DropChildren(ItemWorkCommon *sub)
{
    DrawEffect *fx = sub->effect;
    if (fx != 0) {
        fx->finished = 1;
    }
    sub->effect = 0;
    ItemTracker_ReleaseLock(sub->child);
    Item_FreeAndClear(&sub->child);
}

void NebanebaOilItem_TickActive(ItemObject *self, ItemWorkCommon *sub)
{
    int hit;
    int hit2;
    DrawEffect *fx;
    ItemObject *child;
    float groundY;
    float pitch;
    float excess;
    Vec wallNormal;
    Vec sum;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
        /* fall through */
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            sub->u00.matrixEnabled = 0;
            Item_BeginFadeIn(self);
            self->subStep++;
            /* fall through */
        case ITEM_STEP_RUN:
            GabyouItem_BuildLocalTransformFromHandJoint(1.2f, -0.26179934f, 2.0f, self, 1);
            Item_HideDuringCoinJump(self, sub->driver);
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                sub->u00.matrixEnabled = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                Item_NextStep(self);
                break;
            case 2:
                Item_Discard(self, &sub->launch);
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            sub->timers[0] = 0x384;
            sub->timers[1] = 0;
            sub->timers[2] = 0;
            ItemHitRegistry_AddEntry(self, (unsigned char)self->subStep++);
            /* fall through */
        case ITEM_STEP_RUN:
            NebanebaOilItem_Fall(&self->velocity.y, -0.1f);
            self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }
        Item_DecayVelocityScalar(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
            /* fall through */
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            /* fall through */
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (self->subStep != 4 && hit == ITEMCOLL_DEFLECTED) {
                sub->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
                Item_FlyFreeFor(self, &sub->timers[2], 5);
                break;
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            Item_HitOffKeepTarget(self, &sub->target);
            Item_PopUp(self, 0.5f);
            SoundMgr_PlaySE_Positional(0x8e, self->position, 0);
            NebanebaOilItem_SpawnHitFlash(self->position, sub->target);
            NebanebaOilItem_DropChildren(sub);
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            NebanebaOilItem_DropChildren(sub);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (sub->child != 0) {
            hit2 = ItemCollision_Check(sub->child);
            switch (hit2) {
            case ITEMCOLL_HIT:
                RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 1);
                /* fall through */
            case ITEMCOLL_BLOCKED:
                if (hit2 == ITEMCOLL_BLOCKED) {
                    RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case ITEMCOLL_DEFLECTED:
                if (hit2 == ITEMCOLL_DEFLECTED) {
                    RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case ITEMCOLL_HELD:
                if (hit2 == ITEMCOLL_HELD) {
                    RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case ITEMCOLL_NO_HIT:
                if (hit2 == ITEMCOLL_HIT) {
                    ItemHit_Dispatch(sub->child, 0, &self->position, 0);
                }
                ItemTracker_SetTrackPhase(sub->child, 0);
                ((ItemWorkCommon *)sub->child->work)->timers[0] = 5;
                break;
            }
            if (((ItemWorkCommon *)sub->child->work)->timers[0] == 0) {
                ItemTracker_SetTrackPhase(sub->child, 1);
            }
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            fx = sub->effect;
            if (fx != 0) {
                fx->finished = 1;
            }
            sub->effect = 0;
            ItemTracker_ReleaseLock(sub->child);
            SpriteSlot_Container_Free(sub->child);
            sub->child = 0;
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                SoundMgr_PlaySE_Positional(0x8e, self->position, 0);
                NebanebaOilItem_SpawnTargetFlash(self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            NebanebaOilItem_SpawnTargetFlash(self->position, self->hitBy);
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->subStep != 4 && Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            Item_BounceOffWall(0.2f, 0.0f, self, wallNormal, 0x8e, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
        }
        Vec3_Add_DestFirst(&sum, &self->position, &self->velocity);
        if (ItemObject_GetGroundTypeAt(sum, &groundY, 0) != 0) {
        switch (self->subStep) {
        case 1:
            if (sum.y < 1.2f * self->scale + groundY) {
                SoundMgr_PlaySE_Positional(0x8e, self->position, 0);
                self->position.y = 1.2f * self->scale + groundY;
                Vec3_ScaleXZ(&self->velocity, &self->velocity, 0.5f);
                self->velocity.y = 0.0f;
                sub->effect = DrawEffect_SpawnDirect(EffectVfx4E_TextSplash_Tick);
                if (sub->effect != 0) {
                    Vec3_Copy(&sub->effect->pos, &self->position);
                }
                if (sub->child != 0) {
                    ((ItemWorkCommon *)sub->child->work)->aliased = sub->aliased;
                    sub->child->kind = 0x4b;
                    sub->child->sprite.cls = 0x9b;
                    ((ItemWorkCommon *)sub->child->work)->active = 1;
                    ((ItemWorkCommon *)sub->child->work)->owner = sub->owner;
                    ((ItemWorkCommon *)sub->child->work)->driver = sub->driver;
                    ItemTracker_AcquireLock(sub->child);
                    ItemTracker_SetTrackPhase(sub->child, 1);
                    sub->child->scale = 25.0f;
                }
                self->subStep = 2;
            }
            break;
        case 2:
            if (sub->timers[1] == 0) {
                DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 2);
                sub->timers[1] = 3;
            }
            self->position.y = 1.2f * self->scale + groundY;
            if (sub->effect != 0) {
                Vec3_Copy(&sub->effect->pos, &self->position);
            }
            pitch = BuildOrientationFromYaw(1.570796f + Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 2.0f, 1.2f * self->scale));
            self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, pitch, 0.34906578f);
            if (FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x - pitch)) < 0.017453289f) {
                self->subStep = 3;
            }
            break;
        case 3:
            if (sub->timers[1] == 0) {
                DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 2);
                sub->timers[1] = 3;
            }
            self->position.y = 1.2f * self->scale + groundY;
            self->rotation.x = BuildOrientationFromYaw(1.570796f + Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 2.0f, 1.2f * self->scale));
            if (sub->effect != 0) {
                Vec3_Copy(&sub->effect->pos, &self->position);
            }
            excess = Vec3_Magnitude_Wrapper(&self->velocity) - 0.3f;
            if (0.0f < excess) {
                Vec3_Scale(excess * (1.0f / Vec3_Magnitude_Wrapper(&self->velocity)), &self->velocity, &self->velocity);
            } else {
                Item_Stop(self);
                self->subStep = 4;
            }
            break;
        }
        } else {
            Item_HitOff(self);
            NebanebaOilItem_DropChildren(sub);
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (ItemHitRegistry_RemoveEntry(self, sub->timers[0], 0) != 0) {
            Item_HitOff(self);
            if (sub->effect != 0) {
                DrawEffect_Free(sub->effect);
            }
            sub->effect = 0;
            ItemTracker_ReleaseLock(sub->child);
            Item_FreeAndClear(&sub->child);
            Item_Dispose(self);
            return;
        }
        child = sub->child;
        if (child != 0) {
            if (((ItemWorkCommon *)child->work)->timers[0] != 0) {
                ((ItemWorkCommon *)child->work)->timers[0] = ((ItemWorkCommon *)child->work)->timers[0] - 1;
            }
            Vec3_Copy(&sub->child->position, &self->position);
            sub->child->position.y = sub->child->position.y - 1.2f * self->scale;
        }
        break;
    }
}

void NebanebaOilItem_Update(ItemObject *self)
{
    float mtx[4][4];
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x4c);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->u00.matrixEnabled = 1;
        Item_StartActiveWithPriority(self, 3);
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        NebanebaOilItem_TickActive(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            NebanebaOilItem_TickHitResolve(self, sub);
            break;
        case ITEM_REACT_TETHER:
            NebanebaOilItem_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            NebanebaOilItem_TickHitResolve(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            NebanebaOilItem_OrbitBack(self, sub);
            break;
        case ITEM_REACT_FELL:
            NebanebaOilItem_TickHitResolve(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            NebanebaOilItem_TickHitResolve(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    if (sub->u00.matrixEnabled != 0) {
        Matrix4_Identity(mtx);
        Mtx44_Scale_Uniform(self->scale, mtx, mtx);
        Matrix4_PreMultiplyRotZ(self->rotation.z, mtx, mtx);
        Matrix4_PreMultiplyRotX(self->rotation.x, mtx, mtx);
        Matrix4_PreMultiplyRotY(self->rotation.y, mtx, mtx);
        Mtx44_Translate(mtx, mtx, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mtx);
    }
    if (sub->timers[0] != 0) {
        sub->timers[0] = sub->timers[0] - 1;
    }
    if (sub->timers[1] != 0) {
        sub->timers[1] = sub->timers[1] - 1;
    }
    if (sub->timers[2] != 0) {
        sub->timers[2] = sub->timers[2] - 1;
    }
    if (sub->timers[3] != 0) {
        sub->timers[3] = sub->timers[3] - 1;
    }
}
