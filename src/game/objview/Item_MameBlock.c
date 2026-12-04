#include "game/objview/item_state_private.h"
#include "game/types/HitEffect.h"

extern const float lbl_8037DD48[];
extern void *KartDriver_GetKartRootMtx(void *);
extern void Mtx44_GetTranslation_RowMajor(Vec3 *, void *);
extern void GetSpawnPosition(Vec3 *, float, float, float);
extern void *KartDriver_GetJointByIdx(void *, int);
extern int KartCharacterParam_GetIdentityIndex(void *);
#ifdef __MWERKS__
extern void Vec3_Lerp(Vec3 *, Vec3, Vec3, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(Vec3 *, Vec3 *, Vec3 *, float);
static inline void Vec3_Lerp_ByValue(Vec3 *a0, Vec3 a1, Vec3 a2, float a3) { Vec3_Lerp(a0, &a1, &a2, a3); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern int KartItem_QueryEffectStateFromIse(void *);
extern void KartItem_ApplyEffectToTarget(Item *, void *, int);
extern short ItemAlias_HitRemapLookup(int);
extern void *ItemTracker_GetTargetKart(Item *);
extern void RaceVoice_OnItemHitKart(void *, void *, int, int);
extern void ItemHit_Dispatch(Item *, int, Vec3 *, void *);
extern void SoundMgr_PlaySE_Positional(int, Vec3, int);
extern void Effect_KartJoint15_Res7B_Update(HitEffect *);
extern HitEffect *DrawEffect_SpawnDirect(void (*)(HitEffect *));
extern void Vec3_Copy(Vec3 *, Vec3 *);
extern void RaceVoice_OnItemBlocked(void *, void *);
extern void RaceVoice_OnItemResult3(void *, void *);
extern void Vec3_Subtract_DestFirst(Vec3 *, Vec3 *, Vec3 *);
extern void Vec3_Add_DestFirst(Vec3 *, Vec3 *, Vec3 *);
extern void Item_DecayVelocityScalar(Item *, float);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *);

void Item_MameBlock_HitKart(Item *self, State *state) {
    Vec3 root;
    Vec3 joint;
    int result;
    HitEffect *effect;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->target));
    switch (self->subphase) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        state->count = 3;
        self->subphase++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 2:
            break;
        case 0:
            state->height = 0.0f;
            state->lift = 11.0f;
            state->timer = 20;
            state->gravity = 0.0f;
            self->step++;
        case 1:
            if (state->timer == 0) self->step++;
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
        joint.y += self->param + (state->lift + lbl_8037DD48[KartCharacterParam_GetIdentityIndex(state->target)]);
        Vec3_Lerp(&self->pos, joint, self->pos, state->height);
        if (state->lift <= 0.0f) {
            result = KartItem_QueryEffectStateFromIse(state->target);
            KartItem_ApplyEffectToTarget(self, state->target, result);
            switch (result) {
            case 1:
                result = ItemAlias_HitRemapLookup(self->id);
                RaceVoice_OnItemHitKart(state->owner, ItemTracker_GetTargetKart(self), result, 0);
                ItemHit_Dispatch(self, 0, &self->pos, state->target);
                SoundMgr_PlaySE_Positional(0xCB, self->pos, 0);
                effect = DrawEffect_SpawnDirect(Effect_KartJoint15_Res7B_Update);
                if (effect != 0) {
                    Vec3_Copy(&effect->position, &self->pos);
                    effect->scale = self->param;
                    effect->target = state->target;
                }
                break;
            case 2:
                RaceVoice_OnItemBlocked(state->owner, ItemTracker_GetTargetKart(self));
            case 3:
                if (result == 3) RaceVoice_OnItemResult3(state->owner, ItemTracker_GetTargetKart(self));
                SoundMgr_PlaySE_Positional(0xCB, self->pos, 0);
                break;
            case 5:
                self->subphase = 2;
                self->step = 0;
                state->count = 1;
                state->height = state->gravity;
                Vec3_Subtract_DestFirst(&state->delta, &self->pos, &root);
                return;
            }
            if (state->count != 0) state->count--;
            if (state->count != 0) {
                self->step = 0;
            } else {
                self->subphase = 2;
                self->step = 0;
                state->count = 0;
                Vec3_Subtract_DestFirst(&state->delta, &self->pos, &root);
                return;
            }
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            if (state->count == 0) state->height = 2.0f;
            state->timer = 10;
            self->step++;
            break;
        case 1:
            break;
        }
        if (state->timer == 0) {
            self->scale -= 0.05f;
            if (self->scale < 0.0f) {
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
                return;
            }
        }
        state->height += -0.1f;
        state->delta.y += state->height;
        Vec3_Add_DestFirst(&self->pos, &root, &state->delta);
        break;
    }
    Item_DecayVelocityScalar(self, 5.0f);
    if (FinalLapCoinJump_CheckActiveForObject(state->target)) {
        self->visible = 0;
    } else {
        self->visible = 1;
    }
}

extern int g_ccClass;
extern const float lbl_806D9690, lbl_806D9694, lbl_806D9698;
extern const float lbl_806D96A8, lbl_806D96B4, lbl_806D96C0, lbl_806D96C4, lbl_806D96C8;
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec3 pos, float *height, void *normal);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec3 *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec3 pos, float *height, void *normal) { return ItemObject_GetGroundTypeAt(&pos, height, normal); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Item_AccelClampVelocity(Item *, float, float);
extern float Vec3_ToYaw(Vec3 *);
#ifdef __MWERKS__
extern void *FindNearestDriverWithinConeAndRadius(Vec3, void *, int, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void * FindNearestDriverWithinConeAndRadius(Vec3 *, void *, int, float, float, float);
static inline void * FindNearestDriverWithinConeAndRadius_ByValue(Vec3 a0, void *a1, int a2, float a3, float a4, float a5) { return FindNearestDriverWithinConeAndRadius(&a0, a1, a2, a3, a4, a5); }
#define FindNearestDriverWithinConeAndRadius FindNearestDriverWithinConeAndRadius_ByValue
#endif
extern void ItemTracker_ReleaseLock(Item *);
extern int Item_CheckWallCollision(Item *, Vec3 *, int);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float, float, Item *, Vec3, int, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, Item *, Vec3 *, int, int);
static inline void Item_BounceOffWall_ByValue(float a4, float a5, Item *a0, Vec3 a1, int a2, int a3) { Item_BounceOffWall(a4, a5, a0, &a1, a2, a3); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceProjectileSimple(float, float, Item *, float *);

void Item_MameBlock_Seek(Item *self, State *state) {
    Vec3 wall;
    float maxv;
    float accel;
    switch (self->step) {
    case 0:
        self->tracking = 1;
        self->x3c = 1;
        ItemObject_GetGroundTypeAt(self->pos, &state->height, 0);
        state->height = self->pos.y - state->height;
        state->timer = 300;
        state->x8 = 0;
        self->step++;
        break;
    case 1:
        break;
    }
    maxv = g_ccClass == 0 ? lbl_806D9698 : lbl_806D9690;
    accel = g_ccClass == 0 ? lbl_806D96C0 : lbl_806D96C4;
    Item_AccelClampVelocity(self, accel, maxv);
    Item_DecayVelocityScalar(self, lbl_806D9690);
    state->target = FindNearestDriverWithinConeAndRadius(self->pos, state->owner, 0, Vec3_ToYaw(&self->velocity), lbl_806D96A8, lbl_806D96C8);
    if (state->target != 0) {
        self->tracking = 0;
        ItemTracker_ReleaseLock(self);
        self->phase = 2;
        self->subphase = 0;
        self->reason = 0;
        return;
    }
    if (self->tracking == 2) {
        ItemTracker_ReleaseLock(self);
        self->tracking = 0;
        if (self->hit == 1) {
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->impulse);
            self->velocity.x *= lbl_806D96B4;
            self->velocity.z *= lbl_806D96B4;
            self->velocity.y = lbl_806D9690;
            SoundMgr_PlaySE_Positional(0xCB, self->pos, 0);
            self->phase = 2;
            self->subphase = 0;
            self->reason = 4;
            return;
        }
        self->phase = 2;
        self->subphase = 0;
        self->reason = 6;
        return;
    }
    if (Item_CheckWallCollision(self, &wall, 0)) {
        ItemTracker_ReleaseLock(self);
        self->tracking = 0;
        Item_BounceOffWall(lbl_806D96B4, lbl_806D9690, self, wall, 0, 0);
        SoundMgr_PlaySE_Positional(0xCB, self->pos, 0);
        self->phase = 2;
        self->subphase = 0;
        self->reason = 7;
        return;
    }
    if (!Item_AdvanceProjectileSimple(lbl_806D9694, lbl_806D9698, self, &state->height)) {
        ItemTracker_ReleaseLock(self);
        self->tracking = 0;
        self->visible = 0;
        self->phase = 3;
        self->subphase = 0;
        return;
    }
    if (state->timer == 0) {
        ItemTracker_ReleaseLock(self);
        self->tracking = 0;
        self->phase = 2;
        self->subphase = 0;
        self->reason = 5;
    }
}

extern float g_mameBlockHeldScale;
extern Vec3 g_mameBlockHeldPos, g_mameBlockHeldRot;
extern const float lbl_806D9690, lbl_806D9694, lbl_806D9698, lbl_806D969C;
extern const float lbl_806D96A0, lbl_806D96A4, lbl_806D96A8, lbl_806D96AC, lbl_806D96BC;
extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
extern void Item_RenderHandheldByCharacter(Item *, const Vec3 *, const Vec3 *, int, float);
extern void Item_InitLaunchFromKart(float, float, Item *, Vec3 *);
extern void Item_MameBlock_Seek(Item *, State *);
extern void Item_MameBlock_HitKart(Item *, State *);
extern int Item_OrbitAnchorKart(Item *, Vec3 *, unsigned int, float, float);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec3, float *, void *);
#endif
extern void ItemObject_DecrementCategoryBudget(Item *);
extern void SpriteSlot_Container_Free(Item *);
extern void SpriteSlot_SetTransform(void *, const Vec3 *, const Vec3 *, float);
static inline void Fade(Item *self, State *state) {
    switch (self->subphase) {
    case 0:
        self->rotation.z = lbl_806D96A8;
        state->timer = 10;
        self->subphase++;
    case 1:
        self->velocity.y += lbl_806D96AC;
        Item_DecayVelocityScalar(self, lbl_806D9690);
        if (state->timer == 0) {
            self->scale -= lbl_806D969C;
            if (self->scale < lbl_806D96A0) {
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
            }
        }
        break;
    }
}
void Item_Tick_MameBlock(Item *self) {
    /* Preserve the by-value vector copies used by these pointer ABIs. */
    Vec3 transformPos;
    Vec3 transformRot;
    Vec3 heldRot;
    Vec3 heldPos;
    State *state = (State *)((unsigned char *)self + 0xEC);
    switch (self->phase) {
    case 0:
        SpriteSlot_InitNonLoop(self->sprite, 0x85);
        self->flags8c = 3;
        self->tracking = 0;
        self->phase = 1;
        self->subphase = 0;
        self->step = 0;
    case 1:
        switch (self->subphase) {
        case 0:
            switch (self->step) {
            case 0:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(self->sprite, 1);
                self->visible = 1;
                self->scale = lbl_806D96A0;
                self->step++;
                break;
            case 1:
                break;
            }
            heldRot = g_mameBlockHeldRot;
            heldPos = g_mameBlockHeldPos;
            Item_RenderHandheldByCharacter(self, &heldPos, &heldRot, 1, g_mameBlockHeldScale);
            if (FinalLapCoinJump_CheckActiveForObject(state->owner)) self->visible = 0;
            else self->visible = 1;
            switch (state->action) {
            case 1:
                self->visible = 1;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(self->sprite, 0);
                self->scale = lbl_806D9698;
                state->action = 0;
                Item_InitLaunchFromKart(lbl_806D96BC, lbl_806D96A0, self, &state->delta);
                self->subphase++;
                self->step = 0;
                break;
            case 2:
                state->action = 0;
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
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
        switch (self->reason) {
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
            switch (self->subphase) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D96A0, lbl_806D96A0, lbl_806D96A0);
                self->x3c = 0;
                Vec3_Subtract_DestFirst(&state->delta, &self->pos, &self->anchor->pos);
                state->timer = 30;
                self->subphase++;
                break;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D9690);
            if (Item_OrbitAnchorKart(self, &state->delta, state->timer, lbl_806D96A4, lbl_806D96A4)) {
                self->visible = 0;
                self->phase = 3;
                self->subphase = 0;
            }
            break;
        case 7:
            Fade(self, state);
            break;
        case 5:
            switch (self->subphase) {
            case 0:
                ItemObject_GetGroundTypeAt(self->pos, &state->height, 0);
                state->height = self->pos.y - state->height;
                self->subphase++;
            case 1:
                Item_DecayVelocityScalar(self, lbl_806D9690);
                Item_AdvanceProjectileSimple(lbl_806D9694, lbl_806D9698, self, &state->height);
                {
                    self->scale -= lbl_806D969C;
                    if (self->scale < lbl_806D96A0) {
                        self->visible = 0;
                        self->phase = 3;
                        self->subphase = 0;
                    }
                }
                break;
            }
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->velocity);
    transformRot = self->rotation;
    transformPos = self->pos;
    SpriteSlot_SetTransform(self->sprite, &transformPos, &transformRot, self->param);
    if (state->timer != 0) state->timer--;
    if (state->x8 != 0) state->x8--;
    if (state->xc != 0) state->xc--;
    if (state->x10 != 0) state->x10--;
}

