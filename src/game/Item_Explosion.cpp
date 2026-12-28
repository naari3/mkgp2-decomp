/* 0x80107B00..0x80108484: the items that are only an effect and a hit area:
 * explosions, smoke clouds (the _HIT forms) and the surprise ball's burst. */
#include "game/ItemFinish.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemHitRegistry.h"
#include "game/SoundMgr_SE.h"
#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"

#include "game/DrawEffectSmokeFx.h"
#include "game/ItemTicks.h"

/* The items that are only an effect and a hit area: the explosions
 * (ITEM_BOMB_EXPLOSION, which hits every kart in its radius for one frame,
 * and ITEM_SMALL_EXPLOSION, a third of its size, which hits nothing), the
 * smoke clouds (Item_Tick_SmokeCloud) and the surprise ball's burst
 * (ITEM_BIKUURI_BALL_HIT, 10 frames). */
#define EFFECT (w->fx)

/* An explosion (sound 0x60 and its effect): the bomb's (ITEM_BOMB_EXPLOSION,
 * radius 65) hits every kart in reach for one frame; the smaller one (19.5)
 * only shows the effect. */
void Item_Tick_Explosion(ItemObject *self) {
    ItemWorkCommon *w = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.modelIndex = 0x9B; /* no_model */
        if (self->kind == ITEM_BOMB_EXPLOSION) {
            self->scale = 65.0f;
        } else {
            self->scale = 19.5f;
        }
        if (self->kind == ITEM_BOMB_EXPLOSION) {
            w->timers[0] = 1;
        } else {
            w->timers[0] = 0;
        }
        w->fx = DrawEffect_SpawnDirect(Effect_Explosion_Compound_Update);
        if (w->fx) {
            Vec3_Copy(&w->fx->pos, &self->position);
            if (self->kind == ITEM_BOMB_EXPLOSION) {
                w->fx->scale = 1.0f;
            } else {
                w->fx->scale = 0.3f;
            }
            if (self->kind == ITEM_BOMB_EXPLOSION) {
                w->fx->work.flags[0] = 0;
            } else {
                w->fx->work.flags[0] = 1;
            }
        }
        Vec pos = self->position;
        SoundMgr_PlaySE_Positional(0x60, pos, 0);
        Item_SetState(self, ITEM_STATE_ACTIVE);
    }
    case ITEM_STATE_ACTIVE:
        if (self->kind == ITEM_BOMB_EXPLOSION && w->timers[0] != 0) {
            Item_PropagateHitToDriversInRadius(self, 0);
        }
        if (w->timers[0] == 0) {
            if (w->fx) {
                w->fx->finished = 1;
            }
            w->fx = 0;
            ItemObject_FreeToPool(self);
            return;
        }
        break;
    }
    ItemObject_TickTimers(w->timers);
}

/* ITEM_ENRAKU_HIT, ITEM_KINOKO_NO_KONA_HIT and ITEM_ONARA_HIT, which
 * ITEM_ENRAKU, ITEM_KINOKO_NO_KONA and ITEM_ONARA turn into
 * (g_itemAliasTable): the smoke cloud; it spawns the item smoke effect
 * (DrawEffect_Cb_ItemSmoke_Swarm), hovers about 10 units over the ground
 * for 900 frames and registers as a hit area; ITEM_ONARA_HIT also drifts
 * with the driver's kart. */
void Item_Tick_SmokeCloud(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    Vec t;
    Vec d;
    float gy;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.modelIndex = 0x9B; /* no_model */
        w->active = 1;
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->sprite.castShadow = 1;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitPriority = 1;
        self->hitState = ITEMHIT_ACTIVE;
        self->scale = 40.0f;
        EFFECT = DrawEffect_SpawnDirect(DrawEffect_Cb_ItemSmoke_Swarm);
        if (EFFECT) {
            EFFECT->variant = self->kind;
            Vec3_Copy(&EFFECT->pos, &self->position);
        }
        w->timers[0] = 900;
        ItemHitRegistry_AddEntry(self);
        Vec3_Scale(0.2f, &self->velocity, &self->velocity);
        if (self->kind == ITEM_ONARA_HIT && w->driver) {
            w->u14.t = 0.0f;
            Mtx44_GetTranslation_RowMajor(&w->anchor, w->driver->GetKartRootMtx());
        }
        Vec se = self->position;
        SoundMgr_PlaySE_Positional(0xBC, se, 0);
        Item_SetState(self, ITEM_STATE_ACTIVE);
    }
    case ITEM_STATE_ACTIVE:
        if (self->kind == ITEM_ONARA_HIT && w->driver) {
            w->u14.t += 0.02f;
            if (1.0f < w->u14.t) {
                w->u14.t = 1.0f;
            }
            if (w->u14.t < 1.0f) {
                Mtx44_GetTranslation_RowMajor(&t, w->driver->GetKartRootMtx());
                Vec3_Subtract_DestFirst(&d, &t, &w->anchor);
                Vec3_Scale(1.0f - sinf(1.570796f * w->u14.t), &d, &d);
                Vec3_Add_DestFirst(&self->position, &self->position, &d);
                Vec3_Copy(&w->anchor, &t);
            }
        }
        Vec3_Scale(0.8f, &self->velocity, &self->velocity);
        if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
            if (self->position.y - gy < 10.0f) {
                self->velocity.y += 0.05f;
            } else {
                self->velocity.y -= 0.05f;
            }
        }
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
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            Item_HitOffKeepTarget(self, &w->target);
            Item_ApplyHitImpulse(self);
            Vec3_Scale(0.2f, &self->velocity, &self->velocity);
            Item_ReactToKart(self, hit);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_ApplyHitImpulse(self);
                Vec3_Scale(0.2f, &self->velocity, &self->velocity);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (ItemHitRegistry_RemoveEntry(self, (int)w->timers[0], 0)) {
            Item_HitOff(self);
            EFFECT->finished = 1;
            EFFECT = 0;
            ItemObject_FreeToPool(self);
            return;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->mode) {
            case ITEM_REACT_HIT_KART:
            case ITEM_REACT_ITEM_HIT:
            case ITEM_REACT_TIMEOUT:
                Vec3_Copy(&EFFECT->vel, &self->velocity);
                EFFECT->work.driver = w->target;
                EFFECT->finished = 1;
                EFFECT = 0;
                break;
            case ITEM_REACT_TETHER:
                EFFECT->work.driver = w->target;
                EFFECT->finished = 2;
                EFFECT = 0;
                self->sprite.alpha = 0.0f;
                break;
            case ITEM_REACT_PUSHED:
                EFFECT->work.target = self->hitBy;
                EFFECT->finished = 3;
                EFFECT = 0;
                self->sprite.alpha = 0.0f;
                break;
            }
            self->step++;
        case ITEM_STEP_RUN:
            if (Item_FadeStep(self, 0.1f)) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                return;
            }
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_FreeToPool(self);
        return;
    }
    Item_Move(self);
    if (EFFECT) {
        Vec3_Copy(&EFFECT->pos, &self->position);
    }
    ItemObject_TickTimers(w->timers);
}

/* The surprise ball's burst (radius 40, sound 0xC4): for 10 frames it hits
 * the karts it touches. */
void Item_Tick_BikuuriBallBurst(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    DrawEffect *e;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->scale = 40.0f;
        w->timers[0] = 10;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        e = DrawEffect_SpawnDirect(Effect_SurpriseBall_Update);
        if (e) {
            Vec3_Copy(&e->pos, &self->position);
        }
        Vec se = self->position;
        SoundMgr_PlaySE_Positional(0xC4, se, 0);
        Item_SetState(self, ITEM_STATE_ACTIVE);
    }
    case ITEM_STATE_ACTIVE:
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_NONE:
            break;
        case ITEMCOLL_HIT:
        case ITEMCOLL_BLOCKED:
        case ITEMCOLL_DEFLECTED:
        case ITEMCOLL_HELD:
        case ITEMCOLL_NO_HIT:
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            ItemObject_FreeToPool(self);
            return;
        }
        break;
    }
    ItemObject_TickTimers(w->timers);
}
