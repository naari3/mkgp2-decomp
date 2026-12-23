#include "game/voice/RaceVoice.h"
#include "game/objview/item_state_private.h"
#include "game/types/HitEffect.h"

/* Per-character lift of the block above the kart (by identity index). */
const float kMameBlockCharacterLift[12] = {
    2.5f, 3.0f, 1.5f, 2.0f, 0.5f, 2.0f, 1.0f, 2.0f,
    3.0f, 3.0f, 1.0f, 0.0f
};
Vec g_mameBlockHeldPos = {0.0f, 1.5f, 0.0f};
Vec g_mameBlockHeldRot = {0.34906578f, 2.6179934f, 0.0f};
extern void *KartDriver_GetKartRootMtx(void *);
extern void Mtx44_GetTranslation_RowMajor(Vec *, void *);
extern void GetSpawnPosition(Vec *, float, float, float);
extern void *KartDriver_GetJointByIdx(void *, int);
extern int KartCharacterParam_GetIdentityIndex(void *);
#ifdef __MWERKS__
extern void Vec3_Lerp(Vec *, Vec, Vec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(Vec *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(Vec *a0, Vec a1, Vec a2, float a3) { Vec3_Lerp(a0, &a1, &a2, a3); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern int KartItem_QueryEffectStateFromIse(void *);
extern void KartItem_ApplyEffectToTarget(ItemObject *, void *, int);
extern short ItemAlias_HitRemapLookup(int);
extern void *ItemTracker_GetTargetKart(ItemObject *);
extern void ItemHit_Dispatch(ItemObject *, int, Vec *, void *);
extern void SoundMgr_PlaySE_Positional(int, Vec, int);
extern void Effect_KartJoint15_Res7B_Update(HitEffect *);
extern HitEffect *DrawEffect_SpawnDirect(void (*)(HitEffect *));
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_Subtract_DestFirst(Vec *, Vec *, Vec *);
extern void Vec3_Add_DestFirst(Vec *, Vec *, Vec *);
extern void Item_DecayVelocityScalar(ItemObject *, float);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *);

extern int Item_AdvanceProjectileSimple(float, float, ItemObject *, float *);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *height, void *normal);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *height, void *normal) { return ItemObject_GetGroundTypeAt(&pos, height, normal); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif

/* Phases 5, 6 and the fade of phases 1, 4 and 7 are static functions that
 * Item_Tick_MameBlock expands. Their stand-alone copies come first in the
 * object and are dropped by the linker; they are why the float pool starts
 * with 2, 7, 1, 0.1, 0 (Drop), 0.2618 (Orbit) and 0.785, -0.1 (Fade) ahead
 * of HitKart's 11. The split into these three functions is ASSUMED. */
static void Drop(ItemObject *self, State *state) {
    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &state->height, 0);
        state->height = self->position.y - state->height;
        self->step++;
    case 1:
        Item_DecayVelocityScalar(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &state->height);
        {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
        }
        break;
    }
}

static void Orbit(ItemObject *self, State *state) {
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&state->delta, &self->position, &self->hitBy->position);
        state->timer = 30;
        self->step++;
        break;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &state->delta, state->timer, 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Fade(ItemObject *self, State *state) {
    switch (self->step) {
    case 0:
        self->rotation.z = 0.785398f;
        state->timer = 10;
        self->step++;
    case 1:
        self->velocity.y += (-0.1f);
        Item_DecayVelocityScalar(self, 2.0f);
        if (state->timer == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
        }
        break;
    }
}
void Item_MameBlock_HitKart(ItemObject *self, State *state) {
    Vec root;
    Vec joint;
    int result;
    HitEffect *effect;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->target));
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        state->count = 3;
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 2:
            break;
        case 0:
            state->height = 0.0f;
            state->lift = 11.0f;
            state->timer = 20;
            state->gravity = 0.0f;
            self->subStep++;
        case 1:
            if (state->timer == 0) self->subStep++;
            break;
        }
        {
            float step, limit, value;
            value = state->height;
            step = 0.2f;
            limit = 1.0f;
            state->height = value + step;
            if (limit < state->height) state->height = limit;
        }
        if (state->timer == 0) state->gravity += -0.1f;
        {
            float zero, gravity, lift;
            lift = state->lift;
            gravity = state->gravity;
            zero = 0.0f;
            state->lift = lift + gravity;
            if (state->lift <= zero) state->lift = zero;
        }
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(state->target, 15));
        joint.y += self->scale + (state->lift + kMameBlockCharacterLift[KartCharacterParam_GetIdentityIndex(state->target)]);
        Vec3_Lerp(&self->position, joint, self->position, state->height);
        if (state->lift <= 0.0f) {
            result = KartItem_QueryEffectStateFromIse(state->target);
            KartItem_ApplyEffectToTarget(self, state->target, result);
            switch (result) {
            case 1:
                result = ItemAlias_HitRemapLookup(self->kind);
                RaceVoice_OnItemHitKart(state->owner, ItemTracker_GetTargetKart(self), result, 0);
                ItemHit_Dispatch(self, 0, &self->position, state->target);
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                effect = DrawEffect_SpawnDirect(Effect_KartJoint15_Res7B_Update);
                if (effect != 0) {
                    Vec3_Copy(&effect->position, &self->position);
                    effect->scale = self->scale;
                    effect->target = state->target;
                }
                break;
            case 2:
                RaceVoice_OnItemBlocked(state->owner, ItemTracker_GetTargetKart(self));
            case 3:
                if (result == 3) RaceVoice_OnItemResult3(state->owner, ItemTracker_GetTargetKart(self));
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                break;
            case 5:
                self->step = 2;
                self->subStep = 0;
                state->count = 1;
                state->height = state->gravity;
                Vec3_Subtract_DestFirst(&state->delta, &self->position, &root);
                return;
            }
            if (state->count != 0) state->count--;
            if (state->count != 0) {
                self->subStep = 0;
            } else {
                self->step = 2;
                self->subStep = 0;
                state->count = 0;
                Vec3_Subtract_DestFirst(&state->delta, &self->position, &root);
                return;
            }
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            if (state->count == 0) state->height = 2.0f;
            state->timer = 10;
            self->subStep++;
            break;
        case 1:
            break;
        }
        if (state->timer == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        state->height += -0.1f;
        state->delta.y += state->height;
        Vec3_Add_DestFirst(&self->position, &root, &state->delta);
        break;
    }
    Item_DecayVelocityScalar(self, 5.0f);
    if (FinalLapCoinJump_CheckActiveForObject(state->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

extern int g_ccClass;
extern void Item_AccelClampVelocity(ItemObject *, float, float);
extern float Vec3_ToYaw(Vec *);
#ifdef __MWERKS__
extern void *FindNearestDriverWithinConeAndRadius(Vec, void *, int, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void * FindNearestDriverWithinConeAndRadius(Vec *, void *, int, float, float, float);
static inline void * FindNearestDriverWithinConeAndRadius_ByValue(Vec a0, void *a1, int a2, float a3, float a4, float a5) { return FindNearestDriverWithinConeAndRadius(&a0, a1, a2, a3, a4, a5); }
#define FindNearestDriverWithinConeAndRadius FindNearestDriverWithinConeAndRadius_ByValue
#endif
extern void ItemTracker_ReleaseLock(ItemObject *);
extern int Item_CheckWallCollision(ItemObject *, Vec *, int);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float, float, ItemObject *, Vec, int, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float a4, float a5, ItemObject *a0, Vec a1, int a2, int a3) { Item_BounceOffWall(a4, a5, a0, &a1, a2, a3); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif

void Item_MameBlock_Seek(ItemObject *self, State *state) {
    Vec wall;
    float maxv;
    float accel;
    switch (self->subStep) {
    case 0:
        self->hitState = 1;
        self->sprite.castShadow = 1;
        ItemObject_GetGroundTypeAt(self->position, &state->height, 0);
        state->height = self->position.y - state->height;
        state->timer = 300;
        state->x8 = 0;
        self->subStep++;
        break;
    case 1:
        break;
    }
    maxv = g_ccClass == 0 ? 1.0f : 2.0f;
    accel = g_ccClass == 0 ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, accel, maxv);
    Item_DecayVelocityScalar(self, 2.0f);
    state->target = FindNearestDriverWithinConeAndRadius(self->position, state->owner, 0, Vec3_ToYaw(&self->velocity), 0.785398f, 30.0f);
    if (state->target != 0) {
        self->hitState = 0;
        ItemTracker_ReleaseLock(self);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    }
    if (self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (self->hitSource == 1) {
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, &wall, 0)) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        Item_BounceOffWall(0.2f, 2.0f, self, wall, 0, 0);
        SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &state->height)) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    if (state->timer == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 5;
    }
}

float g_mameBlockHeldScale = 2.0f;
extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
extern void Item_RenderHandheldByCharacter(ItemObject *, const Vec *, const Vec *, int, float);
extern void Item_InitLaunchFromKart(float, float, ItemObject *, Vec *);
extern void Item_MameBlock_Seek(ItemObject *, State *);
extern void Item_MameBlock_HitKart(ItemObject *, State *);
extern void ItemObject_DecrementCategoryBudget(ItemObject *);
extern void SpriteSlot_Container_Free(ItemObject *);
extern void SpriteSlot_SetTransform(void *, const Vec *, const Vec *, float);
void Item_Tick_MameBlock(ItemObject *self) {
    /* Preserve the by-value vector copies used by these pointer ABIs. */
    Vec transformPos;
    Vec transformRot;
    Vec heldRot;
    Vec heldPos;
    State *state = (State *)((unsigned char *)self + 0xEC);
    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x85);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
                break;
            case 1:
                break;
            }
            heldRot = g_mameBlockHeldRot;
            heldPos = g_mameBlockHeldPos;
            Item_RenderHandheldByCharacter(self, &heldPos, &heldRot, 1, g_mameBlockHeldScale);
            if (FinalLapCoinJump_CheckActiveForObject(state->owner)) self->sprite.animated = 0;
            else self->sprite.animated = 1;
            switch (state->action) {
            case 1:
                self->sprite.animated = 1;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                self->sprite.alpha = 1.0f;
                state->action = 0;
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &state->delta);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                state->action = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->delta, KartDriver_GetJointByIdx(state->owner, 12));
                break;
            }
            break;
        case 1:
            Item_MameBlock_Seek(self, state);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_MameBlock_HitKart(self, state);
            break;
        case 1:
            Fade(self, state);
            break;
        case 4:
            Fade(self, state);
            break;
        case 6:
            Orbit(self, state);
            break;
        case 7:
            Fade(self, state);
            break;
        case 5:
            Drop(self, state);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    transformRot = self->rotation;
    transformPos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &transformPos, &transformRot, self->scale);
    if (state->timer != 0) state->timer--;
    if (state->x8 != 0) state->x8--;
    if (state->xc != 0) state->xc--;
    if (state->x10 != 0) state->x10--;
}

