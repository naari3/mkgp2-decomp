/* 0x80107B00..0x80108484: the items that are only an effect and a hit area:
 * explosions, smoke clouds (the _HIT forms) and the surprise ball's burst. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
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
#include "game/SoundMgr_SE.h"
#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"

#include "game/DrawEffectSmokeFx.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/ItemHitVoice.h"
#include "game/DrawEffectFreeInline.h"

/* The items that are only an effect and a hit area: the explosions
 * (ITEM_BOMB_EXPLOSION, which hits every kart in its radius for one frame,
 * and ITEM_SMALL_EXPLOSION, a third of its size, which hits nothing), the
 * smoke clouds (Item_Tick_SmokeCloud) and the surprise ball's burst
 * (ITEM_BIKUURI_BALL_HIT, 10 frames). */

/* An explosion (SE_EXPLOSION and its effect): the bomb's (ITEM_BOMB_EXPLOSION,
 * radius 65) hits every kart in reach for one frame; the smaller one (19.5)
 * only shows the effect. */
void Item_Tick_Explosion(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.modelIndex = ITEMMODEL_NONE_9B;
        if (self->kind == ITEM_BOMB_EXPLOSION) {
            self->scale = 65.0f;
        } else {
            self->scale = 19.5f;
        }
        if (self->kind == ITEM_BOMB_EXPLOSION) {
            work->timers[0] = 1;
        } else {
            work->timers[0] = 0;
        }
        work->fx = DrawEffect_SpawnDirect(Effect_ExplosionCompound_Update);
        if (work->fx) {
            Vec3_Copy(&work->fx->pos, &self->position);
            if (self->kind == ITEM_BOMB_EXPLOSION) {
                work->fx->scale = 1.0f;
            } else {
                work->fx->scale = 0.3f;
            }
            if (self->kind == ITEM_BOMB_EXPLOSION) {
                work->fx->work.explosion.small = 0;
            } else {
                work->fx->work.explosion.small = 1;
            }
        }
        SoundMgr_PlaySE_Positional(SE_EXPLOSION, self->position);
        self->SetState(ITEM_STATE_ACTIVE);
    }
    case ITEM_STATE_ACTIVE:
        if (self->kind == ITEM_BOMB_EXPLOSION && work->timers[0] != 0) {
            self->PropagateHitToDriversInRadius(0);
        }
        if (work->timers[0] == 0) {
            DrawEffect_FinishAndClear(&work->fx);
            self->FreeToPool();
            return;
        }
        break;
    }
    Timers_Tick(work->timers);
}

/* The smoke goes on without the item: it blows away, is drawn to the kart
 * that holds it off, or follows the item that pushed it. */
static inline void PassOnSmoke(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
    case ITEM_REACT_ITEM_HIT:
    case ITEM_REACT_TIMEOUT:
        Vec3_Copy(&work->fx->vel, &self->velocity);
        work->fx->work.driver = work->target;
        work->fx->finished = ITEMSMOKE_END_FREE;
        work->fx = 0;
        break;
    case ITEM_REACT_TETHER:
        work->fx->work.driver = work->target;
        work->fx->finished = ITEMSMOKE_END_TO_KART;
        work->fx = 0;
        self->sprite.alpha = 0.0f;
        break;
    case ITEM_REACT_PUSHED:
        work->fx->work.item = self->hitBy;
        work->fx->finished = ITEMSMOKE_END_WITH_ITEM;
        work->fx = 0;
        self->sprite.alpha = 0.0f;
        break;
    }
}

/* Ten above the ground. */
static inline void Hover(ItemObject *self) {
    float groundY;
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        if (self->position.y - groundY < 10.0f) {
            self->velocity.y += 0.05f;
        } else {
            self->velocity.y -= 0.05f;
        }
    }
}

/* ITEM_ENRAKU_HIT, ITEM_KINOKO_NO_KONA_HIT and ITEM_ONARA_HIT, which
 * ITEM_ENRAKU, ITEM_KINOKO_NO_KONA and ITEM_ONARA turn into
 * (g_itemAliasTable): the smoke cloud; it spawns the item smoke effect
 * (Effect_ItemSmokeSwarm_Update), hovers about 10 units over the ground
 * until the item-hit registry drops it, and is a hit area; ITEM_ONARA_HIT
 * also drifts with the driver's kart. */
void Item_Tick_SmokeCloud(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    Vec t;
    Vec toTarget;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->sprite.modelIndex = ITEMMODEL_NONE_9B;
        work->active = 1;
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->sprite.castShadow = 1;
        self->BeginTracking();
        self->hitPriority = ITEMPRI_FRAGILE;
        self->hitState = ITEMHIT_ACTIVE;
        self->scale = 40.0f;
        work->fx = DrawEffect_SpawnDirect(Effect_ItemSmokeSwarm_Update);
        if (work->fx) {
            work->fx->variant = self->kind;
            Vec3_Copy(&work->fx->pos, &self->position);
        }
        work->timers[0] = 900;
        self->AddHitEntry();
        Vec3_Scale(0.2f, &self->velocity, &self->velocity);
        if (self->kind == ITEM_ONARA_HIT && work->driver) {
            work->t = 0.0f;
            work->driver->GetRootPosition(&work->anchor);
        }
        SoundMgr_PlaySE_Positional(SE_ONARA_HIT, self->position);
        self->SetState(ITEM_STATE_ACTIVE);
    }
    case ITEM_STATE_ACTIVE:
        if (self->kind == ITEM_ONARA_HIT && work->driver) {
            Float_StepUp(&work->t, 0.02f, 1.0f);
            if (work->t < 1.0f) {
                work->driver->GetRootPosition(&t);
                Vec3_Subtract_DestFirst(&toTarget, &t, &work->anchor);
                Vec3_Scale(1.0f - sinf(DEG_TO_RAD(90.0f) * work->t), &toTarget, &toTarget);
                Vec3_Add_DestFirst(&self->position, &self->position, &toTarget);
                Vec3_Copy(&work->anchor, &t);
            }
        }
        Vec3_Scale(0.8f, &self->velocity, &self->velocity);
        Hover(self);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                self->SayBlocked(work->driver);
            }
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                self->SayDeflected(work->driver);
            }
        case ITEMCOLL_HELD:
            self->StrikeAndEnd(hit, &work->target);
            self->ApplyHitImpulse();
            Vec3_Scale(0.2f, &self->velocity, &self->velocity);
            self->ReactToKart(hit);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->ApplyHitImpulse();
                Vec3_Scale(0.2f, &self->velocity, &self->velocity);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->RemoveHitEntry(work->timers[0])) {
            self->HitOff();
            work->fx->finished = ITEMSMOKE_END_FREE;
            work->fx = 0;
            self->FreeToPool();
            return;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            PassOnSmoke(self, work);
            self->step++;
        case ITEM_STEP_RUN:
            if (self->FadeStep(0.1f)) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                return;
            }
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->FreeToPool();
        return;
    }
    self->Move();
    if (work->fx) {
        Vec3_Copy(&work->fx->pos, &self->position);
    }
    Timers_Tick(work->timers);
}

/* The surprise ball's burst (radius 40, SE_BIKKURI_BALL_BURST): for 10 frames
 * it hits the karts it touches. */
void Item_Tick_BikuuriBallBurst(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN: {
        self->scale = 40.0f;
        work->timers[0] = 10;
        self->BeginTracking();
        DrawEffect *burst = DrawEffect_SpawnDirect(Effect_SurpriseBall_Update);
        if (burst) {
            Vec3_Copy(&burst->pos, &self->position);
        }
        SoundMgr_PlaySE_Positional(SE_BIKKURI_BALL_BURST, self->position);
        self->SetState(ITEM_STATE_ACTIVE);
    }
    case ITEM_STATE_ACTIVE:
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_NONE:
            break;
        case ITEMCOLL_HIT:
        case ITEMCOLL_BLOCKED:
        case ITEMCOLL_DEFLECTED:
        case ITEMCOLL_HELD:
        case ITEMCOLL_NO_HIT:
            if (hit == ITEMCOLL_HIT) {
                self->DispatchHit(0, &self->position, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (work->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->FreeToPool();
            return;
        }
        break;
    }
    Timers_Tick(work->timers);
}
