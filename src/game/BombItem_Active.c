#include "game/voice/RaceVoice.h"
#include "game/types/ItemObject.h"
#include "game/types/BombWork.h"
#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"

/* BombItem_TickActive (0x800F6F54): held and flying states of the bomb
 * item. Sub-state 1 holds it in the character's hand until it is thrown,
 * sub-state 2 flies it forward with homing, bounces it off walls and
 * leaves the flying state on a kart hit, a landing or a timeout. */

static const Vec sHeldOffset = { 0.0f, -1.0f, -2.5f };
static const Vec sHeldRotation = { -0.5235987f, 2.8797927f, 0.0f };
static const char sEffectJoint[] = "item_effect_joint";
#include "game/DrawEffectItemFx.h"
struct SpriteSlot;
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int anim, float frame);
extern struct DrawEffect *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec ofs, Vec rot, int c, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec ofs, Vec rot, int c, float scale) { Item_RenderHandheldByCharacter(self, &ofs, &rot, c, scale); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
struct KartDriver;
extern unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *driver);
struct Vec;
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, struct Vec *pos);
#include "game/ItemHitRegistry.h"
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
#include "game/ItemAlias.h"
extern void ItemHit_Dispatch(ItemObject *self, int a, struct Vec *pos, int b);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(struct Vec *vel, struct KartDriver *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(struct Vec *, struct KartDriver *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float x, float y, ItemObject *self, Vec n, int a, int b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float x, float y, ItemObject *self, Vec n, int a, int b) { Item_BounceOffWall(x, y, self, &n, a, b); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *landed, int *hit);
#ifdef __MWERKS__
#include "game/DrawEffectCallbacks.h"
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

extern void BombItem_TickActive(ItemObject *, BombWork *);
extern ItemObject *ItemObject_SpawnWithAlias(int, int);
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
#ifdef __MWERKS__
extern Vec JointByName_GetWorldPosition(void *, const char *);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void JointByName_GetWorldPosition(Vec *, struct SpriteSlot *, const char *);
static inline Vec JointByName_GetWorldPosition_ByValue(void *holder, const char *name) { Vec port_ret; JointByName_GetWorldPosition(&port_ret, holder, name); return port_ret; }
#define JointByName_GetWorldPosition JointByName_GetWorldPosition_ByValue
#endif
extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
extern void SpriteSlot_TickAnim(struct SpriteSlot *);

/* Plain static helpers of BombItem_Update, inlined there: defined here, their
 * constants open the unit's pool. */
static void BombItem_OrbitBack(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&work->anchor, &item->position, &item->hitBy->position);
        work->timers[0] = 30;
        item->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(item, 2.0f);
    if (Item_OrbitAnchorKart(item, &work->anchor, work->timers[0], 0.26179934f, 0.26179934f)) {
        item->sprite.animated = 0;
        item->state = ITEM_STATE_DONE;
        item->step = ITEM_STEP_SETUP;
    }
}

static void BombItem_TetherToKart(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        work->u14.tether = 0.0f;
        work->u18.tetherScale = item->scale;
        item->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, item, &work->u14.tether)) {
        item->sprite.animated = 0;
        item->state = ITEM_STATE_DONE;
        item->step = ITEM_STEP_SETUP;
    }
}

static void BombItem_UpdateFade(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (item->mode != 5) work->timers[0] = 10;
        else work->timers[0] = 0;
        item->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            return;
        }
    }
    Item_DecayVelocityScalar(item, 2.0f);
    if (item->mode == 9) {
        item->velocity.y += -0.1f;
        item->rotation.x = BuildOrientationFromYaw(0.087266445f + item->rotation.x);
    }
}

void BombItem_TickActive(ItemObject *self, BombWork *w)
{
    int hit;
    int landed;
    int bounced;
    Vec n;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->step++;
        self->subStep = 0;
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            Item_RenderHandheldByCharacter(self, sHeldOffset, sHeldRotation, 1, 1.0f);
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = ITEM_STEP_SETUP;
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
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            w->fx[0] = DrawEffect_SpawnDirect(Effect_TwoChild_Res8F_Update);
            w->timers[0] = 900;
            w->timers[1] = 0;
            self->subStep++;
            ItemHitRegistry_AddEntry(self);
        case 1:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
        case 3:
            if (hit == 3) {
                RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 3 && self->subStep == 1) {
                w->approach = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                w->timers[1] = 5;
                break;
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = 0;
            return;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                self->state = ITEM_STATE_REACT;
                self->step = ITEM_STEP_SETUP;
                self->mode = 4;
                return;
            }
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = 6;
            return;
        }
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0xCB, 2);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (Item_AdvanceFallingDrop(self, 0.0f, &landed, &bounced)) {
                if (landed != 0) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                    if (self->subStep == 1) {
                        self->subStep = 2;
                    }
                }
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = ITEM_STATE_REACT;
                self->step = ITEM_STEP_SETUP;
                self->mode = 9;
                return;
            }
        }
        if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (w->fx[0] != 0) {
                w->fx[0]->finished = 1;
            }
            w->fx[0] = 0;
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}

void BombItem_Update(ItemObject *item)
{
    ItemWorkCommon *work = &item->common;
    ItemObject *spawn;
    Vec joint;
    Vec position;
    Vec rotation;
    Vec effectPosition;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        SpriteSlot_InitNonLoop(&item->sprite, 0x4D);
        item->sprite.flags = 4;
        item->hitPriority = 3;
        item->hitState = 0;
        item->state = ITEM_STATE_ACTIVE;
        item->step = ITEM_STEP_SETUP;
        /* fall through */
    case ITEM_STATE_ACTIVE:
        BombItem_TickActive(item, (BombWork *)work);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case 0:
            spawn = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (spawn) {
                spawn->common.aliased = work->aliased;
                spawn->common.aliasKind = work->aliasKind;
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = work->owner;
                spawn->common.driver = work->driver;
            }
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            break;
        case 3:
            BombItem_TetherToKart(item, work);
            break;
        case 4:
            spawn = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (spawn) {
                spawn->common.aliased = work->aliased;
                spawn->common.aliasKind = work->aliasKind;
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = work->owner;
                spawn->common.driver = work->driver;
            }
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            break;
        case 6:
            BombItem_OrbitBack(item, work);
            break;
        case 9:
            BombItem_UpdateFade(item, work);
            break;
        case 5:
            BombItem_UpdateFade(item, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (work->fx) ((ItemObject *)work->fx)->step = 1;
        work->fx = 0;
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    rotation = item->rotation;
    position = item->position;
    SpriteSlot_SetTransform(&item->sprite, &position, &rotation, item->scale);
    SpriteSlot_TickAnim(&item->sprite);
    joint = JointByName_GetWorldPosition(&item->sprite, (char *)sEffectJoint);
    effectPosition = joint;
    VfxEffect_UpdateTwoChildSpinAndSound_Helper(work->fx, &effectPosition, item->scale, item->sprite.alpha);
    if (work->timers[0]) work->timers[0]--;
    if (work->timers[1]) work->timers[1]--;
    if (work->timers[2]) work->timers[2]--;
    if (work->timers[3]) work->timers[3]--;
}

