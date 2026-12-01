/*
 * PowItem @ 0x800F5B7C..0x800F6F54 (unit-claim #63).
 *
 * POW-family item unit: PowItem_TickHitResolve / PowItem_TickActive /
 * PowItem_Update. The item header is shared with the other item handlers.
 * The POW-specific work area starts at +0xEC.
 */

#include "game/objview/item_state_private.h"
#include "game/types/HitEffect.h"
#include "game/types/SpriteSlot.h"

/* --- extern decls: callees referenced from C bodies --- */
extern signed char ItemObject_GetGroundTypeAt(float *pos, float *outGroundY, int flag);
extern float *KartDriver_GetKartRootMtx(void *kart);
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
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
#ifdef __MWERKS__
extern int Item_AdvanceTetherToJoint13(float anchor, float k2, float k3, void *self, float *state);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceTetherToJoint13(void *, float *, float, float, float);
static inline int Item_AdvanceTetherToJoint13_Reordered(float anchor, float k2, float k3, void *self, float *state) { return Item_AdvanceTetherToJoint13(self, state, anchor, k2, k3); }
#define Item_AdvanceTetherToJoint13 Item_AdvanceTetherToJoint13_Reordered
#endif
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
#ifdef __MWERKS__
extern void Mtx44_Scale_Uniform(float scale, float *mtx, float *dst);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Mtx44_Scale_Uniform(float *, float *, float);
static inline void Mtx44_Scale_Uniform_Reordered(float scale, float *mtx, float *dst) { Mtx44_Scale_Uniform(mtx, dst, scale); }
#define Mtx44_Scale_Uniform Mtx44_Scale_Uniform_Reordered
#endif
#ifdef __MWERKS__
extern void Matrix4_PreMultiplyRotZ(float angle, float *mtx, float *dst);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Matrix4_PreMultiplyRotZ(float *, float *, float);
static inline void Matrix4_PreMultiplyRotZ_Reordered(float angle, float *mtx, float *dst) { Matrix4_PreMultiplyRotZ(mtx, dst, angle); }
#define Matrix4_PreMultiplyRotZ Matrix4_PreMultiplyRotZ_Reordered
#endif
#ifdef __MWERKS__
extern void Matrix4_PreMultiplyRotX(float angle, float *mtx, float *dst);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Matrix4_PreMultiplyRotX(float *, float *, float);
static inline void Matrix4_PreMultiplyRotX_Reordered(float angle, float *mtx, float *dst) { Matrix4_PreMultiplyRotX(mtx, dst, angle); }
#define Matrix4_PreMultiplyRotX Matrix4_PreMultiplyRotX_Reordered
#endif
#ifdef __MWERKS__
extern void Matrix4_PreMultiplyRotY(float angle, float *mtx, float *dst);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Matrix4_PreMultiplyRotY(float *, float *, float);
static inline void Matrix4_PreMultiplyRotY_Reordered(float angle, float *mtx, float *dst) { Matrix4_PreMultiplyRotY(mtx, dst, angle); }
#define Matrix4_PreMultiplyRotY Matrix4_PreMultiplyRotY_Reordered
#endif
extern void Mtx44_Translate(float *mtx, float *dst, float *pos);
extern void DbgScene_CopyMatrix3x4Transpose(float *dst, float *src);

/* --- extern decls: callees used only by TickActive --- */
extern float AngleStepForward_OrSnap(float current, float target, float step);
extern void DrawEffect_Free(void *effect);
extern void DrawEffect_ItemHitOriented_Spawn(Vec3 *pos, Vec3 *vel, int mode);
extern HitEffect *DrawEffect_SpawnDirect(void *factory);
extern float FAbs_FloatAsDouble(float x);
extern void GabyouItem_BuildLocalTransformFromHandJoint(void *self, int mode, float a, float b, float c);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern int ItemCollision_Check(void *self);
extern void ItemHitRegistry_AddEntry(void *self, int phase);
extern unsigned char ItemHitRegistry_RemoveEntry(void *self, int entryId, int mode);
extern void ItemHit_Dispatch(void *self, int a, void *pos, int b);
extern void ItemTracker_AcquireLock(void *self);
extern char *ItemTracker_GetTargetKart(void *self);
extern void ItemTracker_ReleaseLock(void *self);
extern void ItemTracker_SetTrackPhase(void *self, int phase);
extern void Item_BounceOffWall(void *self, Vec3 *normal, int a, int b, float f1, float f2);
extern int Item_CheckWallCollision(void *self, Vec3 *outNormal, int mode);
extern void Item_ComputeYawRelativeApproach(float *vel, void *kart, Vec3 *pos, Vec3 *prevVel);
extern void Item_HomingScanAndSteer(void *self, float *yaw, int mode);
extern void Item_InitLaunchFromKart(void *self, int mode, float a, float b);
extern float Item_ProbeForwardGroundPitch(Vec3 *pos, float yaw, float a, float b);
extern float Rand_RangeFloat(float lo, float hi);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec3 *pos, int flag);
extern void Vec2_RotateX(float *dst, float *src, float angle);
extern void Vec2_RotateY(float *dst, float *src, float angle);
extern float Vec3_Magnitude_Wrapper(float *v);
extern void Vec3_Scale(float *dst, float *src, float s);
extern void Vec3_ScaleXZ(float *dst, float *src, float s);
extern float Vec3_ToYaw(float *v);
extern void fn_801B14B8(void *a, void *kart);
extern void fn_801B158C(void *a, void *kart);
extern void fn_801B1660(void *a, void *kart);
extern void fn_801B1D5C(void *a, void *kart, int remapId, int flag);

/* --- extern decls: sdata2 float tuning bank --- */
extern const float lbl_806D6178;
extern const float lbl_806D617C;
extern const float lbl_806D6180;
extern const float lbl_806D6184;
extern const float lbl_806D6188;
extern const float lbl_806D618C;
extern const float lbl_806D6190;
extern const float lbl_806D6194;
extern const float lbl_806D6198;
extern const float lbl_806D619C;
extern const float lbl_806D61A0;
extern const float lbl_806D61A4;
extern const float lbl_806D61A8;
extern const float lbl_806D61AC;
extern const float lbl_806D61B0;
extern const float lbl_806D61B4;
extern const float lbl_806D61B8;
extern const float lbl_806D61BC;
extern const float lbl_806D61C0;
extern const float lbl_806D61C4;
extern const float lbl_806D61C8;
extern const float lbl_806D61CC;

/* --- extern decls: large-data refs (@ha/@l pairs, asm_fn body only) --- */
extern void EffectVfx4E_TextSplash_Tick(void);
extern void Effect_HitFlash_Update(void);

/* The hit, launch and orbit phases reuse the same countdown and ground height. */
typedef struct PowWork {
    unsigned char matrixEnabled;
    unsigned char pad01[3];
    unsigned int timer, effectTimer, trackingTimer, timer10;
    float groundY, tetherScale;
    unsigned char pad1C[0x34 - 0x1C];
    Vec3 anchorOffset, anchorVelocity;
    HitEffect *effect;
    unsigned char pad50[0x5C - 0x50];
    struct PowItem *child;
    unsigned char pad60[0x7C - 0x60];
    int field7C;
    unsigned char pad80[0x90 - 0x80];
    unsigned char active;
    unsigned char pad91[3];
    void *owner, *driver, *target;
    signed char command;
    unsigned char padA1[0xF0 - 0xA1];
    unsigned char alias;
} PowWork;

typedef struct PowItem {
    Item item;
    unsigned char padCC[0xEC - 0xCC];
    PowWork work;
} PowItem;

void PowItem_TickHitResolve(Item *self, PowWork *sub)
{
    float groundY;
    Vec3 kartTrans;
    Vec3 anchorTrans;
    Vec3 posCopy;
    Vec3 probePos;

    switch (self->subphase) {
    case 0:
        posCopy = self->pos;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->groundY, 0);
        if ((int)(unsigned char)self->reason != 5) {
            sub->timer = 10;
        } else {
            sub->timer = 0;
        }
        if (sub->target != 0) {
            Mtx44_GetTranslation_RowMajor((float *)&kartTrans,
                                          KartDriver_GetKartRootMtx(sub->target));
            Vec3_Subtract_DestFirst(&sub->anchorOffset.x, &self->pos.x, (float *)&kartTrans);
            Vec3_Copy(&sub->anchorVelocity.x, &self->velocity.x);
            GetSpawnPosition(lbl_806D6178, lbl_806D6178, lbl_806D6178, &self->velocity.x);
        }
        self->subphase++;
        break;
    case 1:
        break;
    }
    if (sub->timer == 0) {
        self->scale = self->scale - lbl_806D61A4;
        if (self->scale < lbl_806D6178) {
            self->visible = 0;
            self->phase = 3;
            self->subphase = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(self, lbl_806D6198);
    switch (self->reason) {
    case 5:
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D61A0);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D61A0 + self->rotation.x);
        break;
    case 0:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D61A0);
        break;
    }
    if (sub->target == 0) {
        if ((int)(unsigned char)self->reason != 5) {
            self->velocity.y = self->velocity.y + lbl_806D61A8;
        }
        probePos = self->pos;
        if (ItemObject_GetGroundTypeAt((float *)&probePos, &groundY, 0) != 0) {
            self->pos.y = self->pos.y + (groundY - sub->groundY);
            sub->groundY = groundY;
        }
    } else {
        sub->anchorVelocity.y = sub->anchorVelocity.y + lbl_806D61A8;
        Vec3_Add_DestFirst(&sub->anchorOffset.x, &sub->anchorOffset.x, &sub->anchorVelocity.x);
        Mtx44_GetTranslation_RowMajor((float *)&anchorTrans,
                                      KartDriver_GetKartRootMtx(sub->target));
        Vec3_Add_DestFirst(&self->pos.x, (float *)&anchorTrans, &sub->anchorOffset.x);
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->target) != 0) {
        self->visible = 0;
    } else {
        self->visible = 1;
    }
}

static inline void PowItem_SpawnHitFlash(Vec3 *pos, void *owner)
{
    int i;
    HitEffect *fx;

    for (i = 0; i < 8; i++) {
        fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->position.x, (float *)pos);
            GetSpawnPosition(0.0f, 0.0f, Rand_RangeFloat(lbl_806D617C, lbl_806D6180), (float *)fx->velocity);
            Vec2_RotateX((float *)fx->velocity, (float *)fx->velocity, lbl_806D6184 * Rand_RangeFloat(lbl_806D6188, lbl_806D618C));
            Vec2_RotateY((float *)fx->velocity, (float *)fx->velocity, lbl_806D6184 * Rand_RangeFloat(lbl_806D6190, lbl_806D6194));
            fx->kind = 0;
            fx->target = owner;
            fx->item = 0;
        }
    }
}

static inline void PowItem_DropChildren(PowWork *sub)
{
    HitEffect *fx = sub->effect;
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
void PowItem_TickActive(Item *self, PowWork *sub)
{
    int hit;
    int hit2;
    HitEffect *fx;
    void *owner;
    int i;
    struct PowItem *child;
    int j;
    float groundY;
    float pitch;
    float excess;
    Vec3 wallNormal;
    Vec3 sum;
    Vec3 posA;
    Vec3 velA;
    Vec3 posB;
    Vec3 posC;
    Vec3 posD;
    Vec3 posE;
    Vec3 posF;
    Vec3 bounce;
    Vec3 probe;
    Vec3 posG;
    Vec3 fxPos;
    Vec3 fxVel;
    Vec3 posH;
    Vec3 fxPos2;
    Vec3 fxVel2;
    Vec3 posI;

    switch (self->subphase) {
    case 0:
        self->subphase++;
        self->step = 0;
        /* fall through */
    case 1:
        switch (self->step) {
        case 0:
            sub->matrixEnabled = 0;
            self->visible = 1;
            self->scale = lbl_806D6178;
            self->step++;
            /* fall through */
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(self, 1, lbl_806D61AC, lbl_806D61B0, lbl_806D61B4);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver) != 0) {
                self->visible = 0;
            } else {
                self->visible = 1;
            }
            switch (sub->command) {
            case 1:
                self->visible = 1;
                sub->command = 0;
                sub->matrixEnabled = 1;
                Item_InitLaunchFromKart(self, 0, lbl_806D617C, lbl_806D6178);
                self->subphase++;
                self->step = 0;
                break;
            case 2:
                sub->command = 0;
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->tracking = 1;
            self->x3c = 1;
            sub->timer = 0x384;
            sub->effectTimer = 0;
            sub->trackingTimer = 0;
            ItemHitRegistry_AddEntry(self, (unsigned char)self->step++);
            /* fall through */
        case 1:
            self->velocity.y = self->velocity.y + lbl_806D61A8;
            self->rotation.x = BuildOrientationFromYaw(lbl_806D61B8 + self->rotation.x);
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }
        Item_DecayVelocityScalar(self, lbl_806D6198);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            fn_801B1D5C(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->id), 0);
            /* fall through */
        case 2:
            if (hit == 2) {
                fn_801B1660(sub->driver, ItemTracker_GetTargetKart(self));
            }
            /* fall through */
        case 3:
            if (hit == 3) {
                fn_801B158C(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (self->step != 4 && hit == 3) {
                sub->field7C = 0;
                velA = self->velocity;
                posA = self->pos;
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
            self->tracking = 0;
            self->velocity.y = lbl_806D61B4;
            self->velocity.x = self->velocity.x * lbl_806D61BC;
            self->velocity.z = self->velocity.z * lbl_806D61BC;
            posB = self->pos;
            SoundMgr_PlaySE_Positional(0x8e, &posB, 0);
            owner = sub->target;
            posC = self->pos;
            PowItem_SpawnHitFlash(&posC, owner);
            PowItem_DropChildren(sub);
            self->phase = 2;
            self->subphase = 0;
            self->reason = 0;
            return;
        case 4:
            fn_801B14B8(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->tracking = 0;
            PowItem_DropChildren(sub);
            self->phase = 2;
            self->subphase = 0;
            self->reason = 3;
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
                fn_801B1D5C(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->id), 1);
                /* fall through */
            case 2:
                if (hit2 == 2) {
                    fn_801B1660(sub->driver, ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case 3:
                if (hit2 == 3) {
                    fn_801B158C(sub->driver, ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case 4:
                if (hit2 == 4) {
                    fn_801B14B8(sub->driver, ItemTracker_GetTargetKart(self));
                }
                /* fall through */
            case 5:
                if (hit2 == 1) {
                    ItemHit_Dispatch(sub->child, 0, &self->pos, 0);
                }
                ItemTracker_SetTrackPhase(sub->child, 0);
                sub->child->work.timer = 5;
                break;
            }
            if (sub->child->work.timer == 0) {
                ItemTracker_SetTrackPhase(sub->child, 1);
            }
        }
        if (self->tracking == 2) {
            ItemTracker_ReleaseLock(self);
            self->tracking = 0;
            fx = sub->effect;
            if (fx != 0) {
                fx->finished = 1;
            }
            sub->effect = 0;
            ItemTracker_ReleaseLock(sub->child);
            SpriteSlot_Container_Free(sub->child);
            /* fakematch: natural code is `sub->child = 0;` with
             * `for (j = 0; ...)` below; the chained store makes the zero
             * share j's register, as in the target. */
            sub->child = (PowItem *)(long)(j = 0);
            if (self->hit == 1) {
                Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->impulse.x);
                self->velocity.y = lbl_806D61B4;
                self->velocity.x = self->velocity.x * lbl_806D61C0;
                self->velocity.z = self->velocity.z * lbl_806D61C0;
                posD = self->pos;
                SoundMgr_PlaySE_Positional(0x8e, &posD, 0);
                posE = self->pos;
                for (i = 0; i < 8; i++) {
                    fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
                    if (fx != 0) {
                        Vec3_Copy(&fx->position.x, (float *)&posE);
                        GetSpawnPosition(0.0f, 0.0f, Rand_RangeFloat(lbl_806D617C, lbl_806D6180), (float *)fx->velocity);
                        Vec2_RotateX((float *)fx->velocity, (float *)fx->velocity, lbl_806D6184 * Rand_RangeFloat(lbl_806D6188, lbl_806D618C));
                        Vec2_RotateY((float *)fx->velocity, (float *)fx->velocity, lbl_806D6184 * Rand_RangeFloat(lbl_806D6190, lbl_806D6194));
                        fx->kind = 0;
                        fx->target = 0;
                        fx->item = 0;
                    }
                }
                self->phase = 2;
                self->subphase = 0;
                self->reason = 4;
                return;
            }
            owner = self->anchor;
            posF = self->pos;
            for (; j < 8; j++) {
                fx = DrawEffect_SpawnDirect(Effect_HitFlash_Update);
                if (fx != 0) {
                    Vec3_Copy(&fx->position.x, (float *)&posF);
                    if (owner == 0) {
                        GetSpawnPosition(0.0f, 0.0f, Rand_RangeFloat(lbl_806D617C, lbl_806D6180), (float *)fx->velocity);
                        Vec2_RotateX((float *)fx->velocity, (float *)fx->velocity, lbl_806D6184 * Rand_RangeFloat(lbl_806D6188, lbl_806D618C));
                        Vec2_RotateY((float *)fx->velocity, (float *)fx->velocity, lbl_806D6184 * Rand_RangeFloat(lbl_806D6190, lbl_806D6194));
                    }
                    fx->kind = 0;
                    fx->target = 0;
                    fx->item = owner;
                }
            }
            self->phase = 2;
            self->subphase = 0;
            self->reason = 6;
            return;
        }
        if (self->step != 4 && Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            bounce = wallNormal;
            Item_BounceOffWall(self, &bounce, 0x8e, 2, lbl_806D61C0, lbl_806D6178);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        }
        Vec3_Add_DestFirst((float *)&sum, &self->pos.x, &self->velocity.x);
        probe = sum;
        if (ItemObject_GetGroundTypeAt((float *)&probe, &groundY, 0) != 0) {
        switch (self->step) {
        case 1:
            if (sum.y < lbl_806D61AC * self->param + groundY) {
                posG = self->pos;
                SoundMgr_PlaySE_Positional(0x8e, &posG, 0);
                self->pos.y = lbl_806D61AC * self->param + groundY;
                Vec3_ScaleXZ(&self->velocity.x, &self->velocity.x, lbl_806D61BC);
                self->velocity.y = lbl_806D6178;
                sub->effect = DrawEffect_SpawnDirect(EffectVfx4E_TextSplash_Tick);
                if (sub->effect != 0) {
                    Vec3_Copy(&sub->effect->position.x, &self->pos.x);
                }
                if (sub->child != 0) {
                    sub->child->work.alias = sub->alias;
                    sub->child->item.id = 0x4b;
                    ((SpriteSlot *)sub->child->item.sprite)->cls = 0x9b;
                    sub->child->work.active = 1;
                    sub->child->work.owner = sub->owner;
                    sub->child->work.driver = sub->driver;
                    ItemTracker_AcquireLock(sub->child);
                    ItemTracker_SetTrackPhase(sub->child, 1);
                    sub->child->item.param = lbl_806D61C4;
                }
                self->step = 2;
            }
            break;
        case 2:
            if (sub->effectTimer == 0) {
                fxVel = self->velocity;
                fxPos = self->pos;
                DrawEffect_ItemHitOriented_Spawn(&fxPos, &fxVel, 2);
                sub->effectTimer = 3;
            }
            self->pos.y = lbl_806D61AC * self->param + groundY;
            if (sub->effect != 0) {
                Vec3_Copy(&sub->effect->position.x, &self->pos.x);
            }
            posH = self->pos;
            pitch = BuildOrientationFromYaw(lbl_806D61C8 + Item_ProbeForwardGroundPitch(&posH, self->rotation.y, lbl_806D61B4, lbl_806D61AC * self->param));
            self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, pitch, lbl_806D61B8);
            if (FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x - pitch)) < lbl_806D6184) {
                self->step = 3;
            }
            break;
        case 3:
            if (sub->effectTimer == 0) {
                fxVel2 = self->velocity;
                fxPos2 = self->pos;
                DrawEffect_ItemHitOriented_Spawn(&fxPos2, &fxVel2, 2);
                sub->effectTimer = 3;
            }
            self->pos.y = lbl_806D61AC * self->param + groundY;
            posI = self->pos;
            self->rotation.x = BuildOrientationFromYaw(lbl_806D61C8 + Item_ProbeForwardGroundPitch(&posI, self->rotation.y, lbl_806D61B4, lbl_806D61AC * self->param));
            if (sub->effect != 0) {
                Vec3_Copy(&sub->effect->position.x, &self->pos.x);
            }
            excess = Vec3_Magnitude_Wrapper(&self->velocity.x) - lbl_806D61CC;
            if (lbl_806D6178 < excess) {
                Vec3_Scale(&self->velocity.x, &self->velocity.x, excess * (lbl_806D617C / Vec3_Magnitude_Wrapper(&self->velocity.x)));
            } else {
                GetSpawnPosition(lbl_806D6178, lbl_806D6178, lbl_806D6178, &self->velocity.x);
                self->step = 4;
            }
            break;
        }
        } else {
            ItemTracker_ReleaseLock(self);
            self->tracking = 0;
            PowItem_DropChildren(sub);
            self->phase = 2;
            self->subphase = 0;
            self->reason = 9;
            return;
        }
        if (ItemHitRegistry_RemoveEntry(self, sub->timer, 0) != 0) {
            ItemTracker_ReleaseLock(self);
            self->tracking = 0;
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
            if (child->work.timer != 0) {
                child->work.timer = child->work.timer - 1;
            }
            Vec3_Copy(&sub->child->item.pos.x, &self->pos.x);
            sub->child->item.pos.y = sub->child->item.pos.y - lbl_806D61AC * self->param;
        }
        break;
    }
}
#pragma pop


void PowItem_Update(PowItem *pow)
{
    Vec3 posCopy;
    float mtx[16];
    Item *self = &pow->item;
    PowWork *sub = &pow->work;
    int code;

    switch (self->phase) {
    case 0:
        sub->active = 1;
        SpriteSlot_InitNonLoop(self->sprite, 0x4c);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(self->sprite, 1);
        sub->matrixEnabled = 1;
        self->flags8c = 3;
        self->tracking = 0;
        self->phase = 1;
        self->subphase = 0;
        /* fallthrough */
    case 1:
        PowItem_TickActive(self, sub);
        break;
    case 2:
        switch (self->reason) {
        case 0:
            PowItem_TickHitResolve(self, sub);
            break;
        case 3:
            switch (self->subphase) {
            case 0:
                GetSpawnPosition(lbl_806D6178, lbl_806D6178, lbl_806D6178, &self->velocity.x);
                self->x3c = 0;
                sub->groundY = lbl_806D6178;
                sub->tetherScale = self->param;
                self->subphase++;
                break;
            case 1:
                break;
            }
            code = Item_AdvanceTetherToJoint13(sub->tetherScale, lbl_806D61A0, lbl_806D61A0,
                                               self, &sub->groundY);
            if (code != 0) {
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
            }
            break;
        case 4:
            PowItem_TickHitResolve(self, sub);
            break;
        case 6:
            switch (self->subphase) {
            case 0:
                GetSpawnPosition(lbl_806D6178, lbl_806D6178, lbl_806D6178, &self->velocity.x);
                self->x3c = 0;
                Vec3_Subtract_DestFirst(&sub->anchorOffset.x, &self->pos.x,
                                        &self->anchor->pos.x);
                sub->timer = 0x1e;
                self->subphase++;
                break;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D6198);
            code = Item_OrbitAnchorKart(lbl_806D619C, lbl_806D619C, self, &sub->anchorOffset.x,
                                        sub->timer);
            if (code != 0) {
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
            }
            break;
        case 9:
            PowItem_TickHitResolve(self, sub);
            break;
        case 5:
            PowItem_TickHitResolve(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->pos.x, &self->pos.x, &self->velocity.x);
    if (sub->matrixEnabled != 0) {
        Matrix4_Identity(mtx);
        Mtx44_Scale_Uniform(self->param, mtx, mtx);
        Matrix4_PreMultiplyRotZ(self->rotation.z, mtx, mtx);
        Matrix4_PreMultiplyRotX(self->rotation.x, mtx, mtx);
        Matrix4_PreMultiplyRotY(self->rotation.y, mtx, mtx);
        posCopy = self->pos;
        Mtx44_Translate(mtx, mtx, (float *)&posCopy);
        DbgScene_CopyMatrix3x4Transpose(self->transform[0], mtx);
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
