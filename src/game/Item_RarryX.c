/* ---- Item_RarryX.c ---- */
#include "game/voice/RaceVoice.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"

extern void SpriteSlot_InitLoop(struct SpriteSlot *slot, int id);
#include "game/ItemHitRegistry.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
extern void SpriteSlot_Container_Free(ItemObject *self);
#include "game/DrawEffectSpawn.h"
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *item, Vec ofs, Vec rot, int flag, float scale) { Item_RenderHandheldByCharacter(item, &ofs, &rot, flag, scale); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
extern void DrawEffect_Cb_RalySmokeSpawner_4Wheel(struct DrawEffect *);
#ifdef __MWERKS__
struct SpriteSlot;
extern void SpriteSlot_SetTransform(struct SpriteSlot *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void Item80107040_Smoke(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    DrawEffect *e;

    switch (self->step) {
    case 0:
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_RalySmokeSpawner_4Wheel);
        if (e != 0) {
            e->variant = 0;
            Vec3_Copy(&e->pos, &self->position);
            e->scale = self->scale;
            e->driver = w->target;
        }
        SoundMgr_PlaySE_Positional(0x87, self->position, 0);
        self->step++;
    case 1:
        self->scale -= 0.4f;
        if (self->scale < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
        }
        break;
    }
}

/* Class 98 (no row tick): the smoke Item_Tick_RarryX drops three times, 30
 * frames apart, between the kart's joints 10 and 11; it stays 900 frames as a
 * hit area (compare RalySmokeVariant_Tick, the driver's Rally-X smoke). */
void Item_Tick_RarryXSmoke(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = 0x62;
        SpriteSlot_InitLoop(&self->sprite, 0x61);
        w->active = 1;
        self->hitPriority = 1;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        ItemHitRegistry_AddEntry(self);
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->scale = 0.0f;
            w->timers[0] = 900;
            self->sprite.castShadow = 1;
            SoundMgr_PlaySE_Positional(0xC1, self->position, 0);
            self->step++;
        case ITEM_STEP_RUN:
            break;
        }
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
        case 3:
            if (hit == 3) {
                RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 4;
            } else {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 6;
            }
        } else if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            SoundMgr_PlaySE_Positional(0x87, self->position, 0);
            SpriteSlot_Container_Free(self);
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            Item80107040_Smoke(self);
            break;
        case 3:
            switch (self->step) {
            case ITEM_STEP_SETUP:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u14.tether = 0.0f;
                w->u18.tetherScale = self->scale;
                self->step++;
            case ITEM_STEP_RUN:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.0f, 0.0f, self, &w->u14.tether)) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
            }
            break;
        case 4:
            Item80107040_Smoke(self);
            break;
        case 6:
            switch (self->step) {
            case ITEM_STEP_SETUP:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case ITEM_STEP_RUN:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.0f, 0.0f)) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
            }
            break;
        case 5:
            Item80107040_Smoke(self);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

extern void SpriteSlot_InitNonLoop(struct SpriteSlot *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, int en);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(void));
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
extern Vec g_rarryXHeldOffset;
extern Vec g_rarryXHeldRotation;

static inline void RenderHeld(ItemObject *self)
{
    Item_RenderHandheldByCharacter(self, g_rarryXHeldOffset, g_rarryXHeldRotation, 2, 0.8f);
}

void Item_Tick_RarryX(ItemObject *self)
{
    int i;
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec j10;
    Vec j11;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x60);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.0f;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case 0:
            {
                Item_RenderHandheldByCharacter(self, g_rarryXHeldOffset, g_rarryXHeldRotation, 2, 0.8f);
            }
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                self->sprite.animated = 0;
                self->step = 1;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            }
            break;
        case 1:
            switch (self->subStep) {
            case 0:
                w->timers[0] = 30;
                w->u00.directHit = 0;
                self->subStep++;
            case 1:
                if (w->timers[0] == 0) {
                    o = ItemObject_AllocFromPool((void (*)())Item_Tick_RarryXSmoke);
                    if (o) {
                        *(unsigned char *)&o->common.aliased = w->aliased; /* stored as a plain byte: the target reloads after it */
                        o->common.aliasKind = w->aliasKind;
                        Mtx44_GetTranslation_RowMajor(&j10, KartDriver_GetJointByIdx(w->driver, 10));
                        Mtx44_GetTranslation_RowMajor(&j11, KartDriver_GetJointByIdx(w->driver, 11));
                        Vec3_Lerp(&o->position, j10, j11, 0.5f);
                        o->position.y += 4.0f;
                        o->rotation.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(w->driver));
                        o->common.owner = w->owner;
                        o->common.driver = w->driver;
                    }
                    w->u00.directHit++;
                    if (w->u00.directHit >= 3) {
                        self->state = ITEM_STATE_DONE;
                        self->step = 0;
                    } else {
                        w->timers[0] = 30;
                    }
                }
                break;
            }
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer((unsigned int *)(&w->timers[i]));
    }
}
