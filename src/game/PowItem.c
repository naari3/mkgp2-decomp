/*
 * PowItem @ 0x800F5B7C..0x800F6F54 (unit-claim #63).
 *
 * POW-family item unit: PowItem_TickHitResolve / PowItem_TickActive /
 * PowItem_Update. The item header is shared with the other item handlers.
 * The POW-specific work area starts at +0xEC.
 */

#include "game/voice/RaceVoice.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/DrawEffect.h"
#include "game/types/SpriteSlot.h"
#include "game/SpriteSlot.h"

/* --- extern decls: callees referenced from C bodies --- */
extern signed char ItemObject_GetGroundTypeAt(float *pos, float *outGroundY, int flag);
#include "game/KartItem.h"
extern void Mtx44_GetTranslation_RowMajor(float *out, float *mtx);
extern void Vec3_Subtract_DestFirst(float *dst, float *a, float *b);
extern void Vec3_Add_DestFirst(float *dst, float *a, float *b);
extern void Vec3_Copy(float *dst, float *src);
#ifdef __MWERKS__
extern void GetSpawnPosition(float x, float y, float z, float *out);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void GetSpawnPosition(float *, float, float, float);
static inline void GetSpawnPosition_Reordered(float x, float y, float z, float *out) { GetSpawnPosition(out, x, y, z); }
#define GetSpawnPosition GetSpawnPosition_Reordered
#endif
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(void *item, float scalar);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern int Item_AdvanceTetherToJoint13(float anchor, float k2, float k3, void *self, float *state);
#ifdef __MWERKS__
extern int Item_OrbitAnchorKart(float k1, float k2, void *self, float *offset, int timer);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_OrbitAnchorKart(void *, float *, int, float, float);
static inline int Item_OrbitAnchorKart_Reordered(float k1, float k2, void *self, float *offset, int timer) { return Item_OrbitAnchorKart(self, offset, timer, k1, k2); }
#define Item_OrbitAnchorKart Item_OrbitAnchorKart_Reordered
#endif
extern void ItemObject_DecrementCategoryBudget(void *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Matrix4_Identity(float *mtx);
extern void Mtx44_Scale_Uniform(float scale, float *mtx, float *dst);
extern void Matrix4_PreMultiplyRotZ(float angle, float *mtx, float *dst);
extern void Matrix4_PreMultiplyRotX(float angle, float *mtx, float *dst);
extern void Matrix4_PreMultiplyRotY(float angle, float *mtx, float *dst);
extern void Mtx44_Translate(float *mtx, float *dst, float *pos);
extern void DbgScene_CopyMatrix3x4Transpose(float *dst, float *src);

/* --- extern decls: callees used only by TickActive --- */
extern float AngleStepForward_OrSnap(float current, float target, float step);
extern void DrawEffect_Free(void *effect);
#include "game/DrawEffectCallbacks.h"
extern DrawEffect *DrawEffect_SpawnDirect(void *factory);
extern float FAbs_FloatAsDouble(float x);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, void *self, int mode);
#include "game/ItemAlias.h"
extern int ItemCollision_Check(void *self);
extern void ItemHitRegistry_AddEntry(void *self, int phase);
extern unsigned char ItemHitRegistry_RemoveEntry(void *self, int entryId, int mode);
extern void ItemHit_Dispatch(void *self, int a, void *pos, int b);
extern void ItemTracker_AcquireLock(void *self);
extern char *ItemTracker_GetTargetKart(void *self);
extern void ItemTracker_ReleaseLock(void *self);
extern void ItemTracker_SetTrackPhase(void *self, int phase);
extern void Item_BounceOffWall(float f1, float f2, void *self, Vec *normal, int a, int b);
extern int Item_CheckWallCollision(void *self, Vec *outNormal, int mode);
extern void Item_ComputeYawRelativeApproach(float *vel, void *kart, Vec *pos, Vec *prevVel);
extern void Item_HomingScanAndSteer(void *self, float *yaw, int mode);
extern void Item_InitLaunchFromKart(float a, float b, void *self, int mode);
extern float Item_ProbeForwardGroundPitch(Vec *pos, float yaw, float a, float b);
extern float Rand_RangeFloat(float lo, float hi);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int flag);
extern void Vec2_RotateX(float *dst, float *src, float angle);
extern void Vec2_RotateY(float *dst, float *src, float angle);
extern float Vec3_Magnitude_Wrapper(float *v);
extern void Vec3_Scale(float s, float *dst, float *src);
extern void Vec3_ScaleXZ(float *dst, float *src, float s);
extern float Vec3_ToYaw(float *v);

/* --- extern decls: sdata2 float tuning bank --- */

/* --- extern decls: large-data refs (@ha/@l pairs, asm_fn body only) --- */
extern void EffectVfx4E_TextSplash_Tick(void);
#include "game/DrawEffectHitFx.h"

/* The hit, launch and orbit phases reuse the same countdown and ground height. */
typedef struct PowWork {
    unsigned char matrixEnabled;
    unsigned char pad01[3];
    unsigned int timer, effectTimer, trackingTimer, timer10;
    float groundY, tetherScale;
    unsigned char pad1C[0x34 - 0x1C];
    Vec anchorOffset, anchorVelocity;
    DrawEffect *effect;
    unsigned char pad50[0x5C - 0x50];
    ItemObject *child;
    unsigned char pad60[0x7C - 0x60];
    int homing;
    unsigned char pad80[0x90 - 0x80];
    unsigned char active;
    unsigned char pad91[3];
    void *owner, *driver, *target;
    signed char command;
    unsigned char padA1[0xF0 - 0xA1];
    unsigned char alias;
} PowWork;

static inline void PowItem_Fall(float *v, float g)
{
    *v = *v + g;
}

static void PowItem_SpawnHitFlash(Vec *pos, void *owner)
{
    int i;
    DrawEffect *fx;

    for (i = 0; i < 8; i++) {
        fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->pos.x, (float *)pos);
            GetSpawnPosition(0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f), &fx->vel.x);
            Vec2_RotateX(&fx->vel.x, &fx->vel.x, 0.017453289f * Rand_RangeFloat((-90.0f), (-30.0f)));
            Vec2_RotateY(&fx->vel.x, &fx->vel.x, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
            fx->variant = 0;
            fx->driver = owner;
            fx->target = 0;
        }
    }
}

static void PowItem_OrbitBack(ItemObject *self, PowWork *sub)
{
    int code;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(0.0f, 0.0f, 0.0f, &self->velocity.x);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchorOffset.x, &self->position.x,
                                &self->hitBy->position.x);
        sub->timer = 0x1e;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 3.0f);
    code = Item_OrbitAnchorKart(0.26179934f, 0.26179934f, self, &sub->anchorOffset.x,
                                sub->timer);
    if (code != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void PowItem_TetherToKart(ItemObject *self, PowWork *sub)
{
    int code;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(0.0f, 0.0f, 0.0f, &self->velocity.x);
        self->sprite.castShadow = 0;
        sub->groundY = 0.0f;
        sub->tetherScale = self->scale;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    code = Item_AdvanceTetherToJoint13(sub->tetherScale, 0.087266445f, 0.087266445f, self, &sub->groundY);
    if (code != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

void PowItem_TickHitResolve(ItemObject *self, PowWork *sub)
{
    float groundY;
    Vec kartTrans;
    Vec anchorTrans;
    Vec posCopy;
    Vec probePos;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->groundY, 0);
        if ((int)(unsigned char)self->mode != 5) {
            sub->timer = 10;
        } else {
            sub->timer = 0;
        }
        if (sub->target != 0) {
            Mtx44_GetTranslation_RowMajor((float *)&kartTrans,
                                          KartDriver_GetKartRootMtx(sub->target));
            Vec3_Subtract_DestFirst(&sub->anchorOffset.x, &self->position.x, (float *)&kartTrans);
            Vec3_Copy(&sub->anchorVelocity.x, &self->velocity.x);
            GetSpawnPosition(0.0f, 0.0f, 0.0f, &self->velocity.x);
        }
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timer == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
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
        if ((int)(unsigned char)self->mode != 5) {
            PowItem_Fall(&self->velocity.y, -0.1f);
        }
        probePos = self->position;
        if (ItemObject_GetGroundTypeAt((float *)&probePos, &groundY, 0) != 0) {
            self->position.y = self->position.y + (groundY - sub->groundY);
            sub->groundY = groundY;
        }
    } else {
        PowItem_Fall(&sub->anchorVelocity.y, -0.1f);
        Vec3_Add_DestFirst(&sub->anchorOffset.x, &sub->anchorOffset.x, &sub->anchorVelocity.x);
        Mtx44_GetTranslation_RowMajor((float *)&anchorTrans,
                                      KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->position.x, (float *)&anchorTrans, &sub->anchorOffset.x);
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->target) != 0) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

static inline void PowItem_DropChildren(PowWork *sub)
{
    DrawEffect *fx = sub->effect;
    if (fx != 0) {
        fx->finished = 1;
    }
    sub->effect = 0;
    ItemTracker_ReleaseLock(sub->child);
    SpriteSlot_Container_Free(sub->child);
    sub->child = 0;
}

#pragma push
#pragma use_lmw_stmw on
void PowItem_TickActive(ItemObject *self, PowWork *sub)
{
    int hit;
    int hit2;
    DrawEffect *fx;
    void *owner;
    int i;
    ItemObject *child;
    int j;
    float groundY;
    float pitch;
    float excess;
    Vec wallNormal;
    Vec sum;
    Vec posA;
    Vec velA;
    Vec posB;
    Vec posC;
    Vec posD;
    Vec posE;
    Vec posF;
    Vec bounce;
    Vec probe;
    Vec posG;
    Vec fxPos;
    Vec fxVel;
    Vec posH;
    Vec fxPos2;
    Vec fxVel2;
    Vec posI;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
        /* fall through */
    case 1:
        switch (self->subStep) {
        case 0:
            sub->matrixEnabled = 0;
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
            /* fall through */
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(1.2f, (-0.26179934f), 2.0f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver) != 0) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (sub->command) {
            case 1:
                self->sprite.animated = 1;
                sub->command = 0;
                sub->matrixEnabled = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->command = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            sub->timer = 0x384;
            sub->effectTimer = 0;
            sub->trackingTimer = 0;
            ItemHitRegistry_AddEntry(self, (unsigned char)self->subStep++);
            /* fall through */
        case 1:
            PowItem_Fall(&self->velocity.y, -0.1f);
            self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }
        Item_DecayVelocityScalar(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
            /* fall through */
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self));
            }
            /* fall through */
        case 3:
            if (hit == 3) {
                RaceVoice_OnItemResult3(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self));
            }
            if (self->subStep != 4 && hit == 3) {
                sub->homing = 0;
                velA = self->velocity;
                posA = self->position;
                Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self), &posA, &velA);
                self->rotation.y = Vec3_ToYaw(&self->velocity.x);
                ItemTracker_SetTrackPhase(self, 0);
                sub->trackingTimer = 5;
                break;
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.5f;
            self->velocity.z *= 0.5f;
            posB = self->position;
            SoundMgr_PlaySE_Positional(0x8e, &posB, 0);
            owner = sub->target;
            posC = self->position;
            PowItem_SpawnHitFlash(&posC, owner);
            PowItem_DropChildren(sub);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            return;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            PowItem_DropChildren(sub);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->trackingTimer == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (sub->child != 0) {
            hit2 = ItemCollision_Check(sub->child);
            switch (hit2) {
            case 1:
                RaceVoice_OnItemHitKart(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 1);
                /* fall through */
            case 2:
                if (hit2 == 2) {
                    RaceVoice_OnItemBlocked(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case 3:
                if (hit2 == 3) {
                    RaceVoice_OnItemResult3(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case 4:
                if (hit2 == 4) {
                    RaceVoice_OnItemResult4(sub->driver, (struct KartDriver *)ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case 5:
                if (hit2 == 1) {
                    ItemHit_Dispatch(sub->child, 0, &self->position, 0);
                }
                ItemTracker_SetTrackPhase(sub->child, 0);
                ((PowWork *)sub->child->work)->timer = 5;
                break;
            }
            if (((PowWork *)sub->child->work)->timer == 0) {
                ItemTracker_SetTrackPhase(sub->child, 1);
            }
        }
        if (self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            fx = sub->effect;
            if (fx != 0) {
                fx->finished = 1;
            }
            sub->effect = 0;
            ItemTracker_ReleaseLock(sub->child);
            SpriteSlot_Container_Free(sub->child);
            /* fakematch: natural code is `sub->child = 0;` with
             * `for (j = 0; ...)` below; the chained store makes the zero
             * share j's register, as in the target. Retried 2026-12-04 under
             * GC/2.6: the natural form still loads the zero into r0. */
            sub->child = (ItemObject *)(long)(j = 0);
            if (self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->hitImpulse.x);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                posD = self->position;
                SoundMgr_PlaySE_Positional(0x8e, &posD, 0);
                posE = self->position;
                for (i = 0; i < 8; i++) {
                    fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
                    if (fx != 0) {
                        Vec3_Copy(&fx->pos.x, (float *)&posE);
                        GetSpawnPosition(0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f), &fx->vel.x);
                        Vec2_RotateX(&fx->vel.x, &fx->vel.x, 0.017453289f * Rand_RangeFloat((-90.0f), (-30.0f)));
                        Vec2_RotateY(&fx->vel.x, &fx->vel.x, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                        fx->variant = 0;
                        fx->driver = 0;
                        fx->target = 0;
                    }
                }
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 4;
                return;
            }
            owner = self->hitBy;
            posF = self->position;
            for (; j < 8; j++) {
                fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
                if (fx != 0) {
                    Vec3_Copy(&fx->pos.x, (float *)&posF);
                    if (owner == 0) {
                        GetSpawnPosition(0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f), &fx->vel.x);
                        Vec2_RotateX(&fx->vel.x, &fx->vel.x, 0.017453289f * Rand_RangeFloat((-90.0f), (-30.0f)));
                        Vec2_RotateY(&fx->vel.x, &fx->vel.x, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                    }
                    fx->variant = 0;
                    fx->driver = 0;
                    fx->target = owner;
                }
            }
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (self->subStep != 4 && Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            bounce = wallNormal;
            Item_BounceOffWall(0.2f, 0.0f, self, &bounce, 0x8e, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        }
        Vec3_Add_DestFirst((float *)&sum, &self->position.x, &self->velocity.x);
        probe = sum;
        if (ItemObject_GetGroundTypeAt((float *)&probe, &groundY, 0) != 0) {
        switch (self->subStep) {
        case 1:
            if (sum.y < 1.2f * self->scale + groundY) {
                posG = self->position;
                SoundMgr_PlaySE_Positional(0x8e, &posG, 0);
                self->position.y = 1.2f * self->scale + groundY;
                Vec3_ScaleXZ(&self->velocity.x, &self->velocity.x, 0.5f);
                self->velocity.y = 0.0f;
                sub->effect = DrawEffect_SpawnDirect(EffectVfx4E_TextSplash_Tick);
                if (sub->effect != 0) {
                    Vec3_Copy(&sub->effect->pos.x, &self->position.x);
                }
                if (sub->child != 0) {
                    ((PowWork *)sub->child->work)->alias = sub->alias;
                    sub->child->kind = 0x4b;
                    sub->child->sprite.cls = 0x9b;
                    ((PowWork *)sub->child->work)->active = 1;
                    ((PowWork *)sub->child->work)->owner = sub->owner;
                    ((PowWork *)sub->child->work)->driver = sub->driver;
                    ItemTracker_AcquireLock(sub->child);
                    ItemTracker_SetTrackPhase(sub->child, 1);
                    sub->child->scale = 25.0f;
                }
                self->subStep = 2;
            }
            break;
        case 2:
            if (sub->effectTimer == 0) {
                fxVel = self->velocity;
                fxPos = self->position;
                DrawEffect_ItemHitOriented_Spawn(&fxPos, &fxVel, 2);
                sub->effectTimer = 3;
            }
            self->position.y = 1.2f * self->scale + groundY;
            if (sub->effect != 0) {
                Vec3_Copy(&sub->effect->pos.x, &self->position.x);
            }
            posH = self->position;
            pitch = BuildOrientationFromYaw(1.570796f + Item_ProbeForwardGroundPitch(&posH, self->rotation.y, 2.0f, 1.2f * self->scale));
            self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, pitch, 0.34906578f);
            if (FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x - pitch)) < 0.017453289f) {
                self->subStep = 3;
            }
            break;
        case 3:
            if (sub->effectTimer == 0) {
                fxVel2 = self->velocity;
                fxPos2 = self->position;
                DrawEffect_ItemHitOriented_Spawn(&fxPos2, &fxVel2, 2);
                sub->effectTimer = 3;
            }
            self->position.y = 1.2f * self->scale + groundY;
            posI = self->position;
            self->rotation.x = BuildOrientationFromYaw(1.570796f + Item_ProbeForwardGroundPitch(&posI, self->rotation.y, 2.0f, 1.2f * self->scale));
            if (sub->effect != 0) {
                Vec3_Copy(&sub->effect->pos.x, &self->position.x);
            }
            excess = Vec3_Magnitude_Wrapper(&self->velocity.x) - 0.3f;
            if (0.0f < excess) {
                Vec3_Scale(excess * (1.0f / Vec3_Magnitude_Wrapper(&self->velocity.x)), &self->velocity.x, &self->velocity.x);
            } else {
                GetSpawnPosition(0.0f, 0.0f, 0.0f, &self->velocity.x);
                self->subStep = 4;
            }
            break;
        }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            PowItem_DropChildren(sub);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (ItemHitRegistry_RemoveEntry(self, sub->timer, 0) != 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (sub->effect != 0) {
                DrawEffect_Free(sub->effect);
            }
            sub->effect = 0;
            ItemTracker_ReleaseLock(sub->child);
            SpriteSlot_Container_Free(sub->child);
            sub->child = 0;
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        child = sub->child;
        if (child != 0) {
            if (((PowWork *)child->work)->timer != 0) {
                ((PowWork *)child->work)->timer = ((PowWork *)child->work)->timer - 1;
            }
            Vec3_Copy(&sub->child->position.x, &self->position.x);
            sub->child->position.y = sub->child->position.y - 1.2f * self->scale;
        }
        break;
    }
}
#pragma pop

void PowItem_Update(ItemObject *self)
{
    Vec posCopy;
    float mtx[16];
    PowWork *sub = (PowWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x4c);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->matrixEnabled = 1;
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        PowItem_TickActive(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            PowItem_TickHitResolve(self, sub);
            break;
        case 3:
            PowItem_TetherToKart(self, sub);
            break;
        case 4:
            PowItem_TickHitResolve(self, sub);
            break;
        case 6:
            PowItem_OrbitBack(self, sub);
            break;
        case 9:
            PowItem_TickHitResolve(self, sub);
            break;
        case 5:
            PowItem_TickHitResolve(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position.x, &self->position.x, &self->velocity.x);
    if (sub->matrixEnabled != 0) {
        Matrix4_Identity(mtx);
        Mtx44_Scale_Uniform(self->scale, mtx, mtx);
        Matrix4_PreMultiplyRotZ(self->rotation.z, mtx, mtx);
        Matrix4_PreMultiplyRotX(self->rotation.x, mtx, mtx);
        Matrix4_PreMultiplyRotY(self->rotation.y, mtx, mtx);
        posCopy = self->position;
        Mtx44_Translate(mtx, mtx, (float *)&posCopy);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mtx);
    }
    if (sub->timer != 0) {
        sub->timer = sub->timer - 1;
    }
    if (sub->effectTimer != 0) {
        sub->effectTimer = sub->effectTimer - 1;
    }
    if (sub->trackingTimer != 0) {
        sub->trackingTimer = sub->trackingTimer - 1;
    }
    if (sub->timer10 != 0) {
        sub->timer10 = sub->timer10 - 1;
    }
}
