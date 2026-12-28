/* 0x80107040..0x80107B00: the Rally-X item (ITEM_RARRY_X,
 * it_s_03_rarry_x.dat). */
#include "game/voice/RaceVoice.h"
#include "game/GameIds.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"

#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemHitRegistry.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemTicks.h"
struct SpriteSlot;

/* Rally-X (ITEM_RARRY_X, it_s_03_rarry_x.dat): held until used, then
 * the kart lets out a smoke screen three times, 30 frames apart
 * (ITEM_RARRY_X_HIT, Item_Tick_RarryXSmoke), and the item goes. */
static const Vec sHeldOffset = { 0.0f, 1.0f, 0.0f };
static const Vec sHeldRotation = { 0.26179934f, 2.530727f, 0.0f };

void Item_Tick_RarryXSmoke(ItemObject *self);

void Item_Tick_RarryX(ItemObject *self) {
    int i;
    ItemWorkCommon *w = &self->common;
    Vec j10;
    Vec j11;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_S_03_RARRY_X);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.0f;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP: {
            Item_RenderHandheldByCharacter(self, sHeldOffset, sHeldRotation, 2, 0.8f);
        }
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                self->sprite.animated = 0;
                Item_SetStep(self, 1);
                break;
            case 2:
                Item_Discard(self, &w->launch);
                break;
            }
            break;
        case ITEM_STEP_RUN:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                w->timers[0] = 30;
                w->u00.directHit = 0;
                self->subStep++;
            case ITEM_STEP_RUN:
                if (w->timers[0] == 0) {
                    o = ItemObject_AllocFromPool(Item_Tick_RarryXSmoke);
                    if (o) {
                        *(unsigned char *)&o->common.aliased =
                            w->aliased; /* stored as a plain byte: the target reloads after it */
                        o->common.aliasKind = w->aliasKind;
                        Mtx44_GetTranslation_RowMajor(&j10, KartDriver_GetJointByIdx(w->driver, 10));
                        Mtx44_GetTranslation_RowMajor(&j11, KartDriver_GetJointByIdx(w->driver, 11));
                        Vec3_Lerp(&o->position, j10, j11, 0.5f);
                        o->position.y += 4.0f;
                        o->rotation.y = Mtx44_GetYawOfPosZ_Padded(w->driver->GetKartRootMtx());
                        o->common.owner = w->owner;
                        o->common.driver = w->driver;
                    }
                    w->u00.directHit++;
                    if (w->u00.directHit >= 3) {
                        Item_SetState(self, ITEM_STATE_DONE);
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
        Item_Dispose(self);
        return;
    }
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&w->timers[i]);
    }
}

static inline void Item_RarryX_Smoke(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_RallyXSmokeSpawner_4Wheel);
        if (e != 0) {
            e->variant = 0;
            Vec3_Copy(&e->pos, &self->position);
            e->scale = self->scale;
            e->work.driver = w->target;
        }
        SoundMgr_PlaySE_Positional(0x87, self->position, 0);
        self->step++;
    case ITEM_STEP_RUN:
        self->scale -= 0.4f;
        if (self->scale < 0.0f) {
            Item_Finish(self);
        }
        break;
    }
}

/* ITEM_RARRY_X_HIT (no row tick): the smoke Item_Tick_RarryX drops three times, 30
 * frames apart, between the kart's joints 10 and 11; it stays 900 frames as a
 * hit area (compare DrawEffect_Cb_RallyXSmoke_Tick, the driver's Rally-X smoke). */
void Item_Tick_RarryXSmoke(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_RARRY_X_HIT;
        self->sprite.InitBillboard(ITEMMODEL_SMOKE_POLY);
        w->active = 1;
        Item_StartActiveWithPriority(self, 1);
        ItemHitRegistry_AddEntry(self);
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_HitOn(self);
            self->scale = 0.0f;
            w->timers[0] = 900;
            self->sprite.castShadow = 1;
            SoundMgr_PlaySE_Positional(0xC1, self->position, 0);
            self->step++;
        case ITEM_STEP_RUN:
            break;
        }
        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            Item_HitOffKeepTarget(self, &w->target);
            Item_React(self, ITEM_REACT_HIT_KART);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_React(self, ITEM_REACT_ITEM_HIT);
            } else {
                Item_React(self, ITEM_REACT_PUSHED);
            }
        } else if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            Item_HitOff(self);
            SoundMgr_PlaySE_Positional(0x87, self->position, 0);
            ItemObject_FreeToPool(self);
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_RarryX_Smoke(self);
            break;
        case ITEM_REACT_TETHER:
            switch (self->step) {
            case ITEM_STEP_SETUP:
                Item_BeginReturnToOwner(self, &w->u14.tether, &w->u18.tetherScale);
                self->step++;
            case ITEM_STEP_RUN:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.0f, 0.0f, self, &w->u14.tether)) {
                Item_Finish(self);
            }
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_RarryX_Smoke(self);
            break;
        case ITEM_REACT_PUSHED:
            switch (self->step) {
            case ITEM_STEP_SETUP:
                Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
                self->step++;
            case ITEM_STEP_RUN:
                break;
            }
            Item_EaseScale(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.0f, 0.0f)) {
                Item_Finish(self);
            }
            break;
        case ITEM_REACT_TIMEOUT:
            Item_RarryX_Smoke(self);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_FreeToPool(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
}
