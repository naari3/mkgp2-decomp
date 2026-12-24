#include "game/voice/RaceVoice.h"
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
extern void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(struct DrawEffect *);
#include "game/ItemHitRegistry.h"
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern double sin(double);
#include "game/ItemAlias.h"
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue

extern void Effect_DustBurst4_Update(struct DrawEffect *);

void Item_Tick_BikuuriBallBurst(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    DrawEffect *e;
    Vec se;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->scale = 40.0f;
        w->timers[0] = 10;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        e = DrawEffect_SpawnDirect(Effect_DustBurst4_Update);
        if (e) {
            Vec3_Copy(&e->pos, &self->position);
        }
        se = self->position;
        SoundMgr_PlaySE_Positional(0xC4, &se, 0);
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

#define EFFECT (w->fx)

/* Item classes 101-103, which classes 64, 88 and 81 turn into
 * (g_itemAliasTable): a cloud that spawns the KartItemTrail swarm effect,
 * hovers about 10 units over the ground for 900 frames and registers as a
 * hit area; class 103 (0x67) also drifts with the driver's kart. */
void Item_Tick_SwarmCloud(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec t;
    Vec d;
    Vec se;
    float gy;
    int hit;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.cls = 0x9B;
        w->active = 1;
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->sprite.castShadow = 1;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitPriority = 1;
        self->hitState = 1;
        self->scale = 40.0f;
        EFFECT = DrawEffect_SpawnDirect(DrawEffect_Cb_KartItemTrail_SpawnerSwarm);
        if (EFFECT) {
            EFFECT->variant = self->kind;
            Vec3_Copy(&EFFECT->pos, &self->position);
        }
        w->timers[0] = 900;
        ItemHitRegistry_AddEntry(self);
        Vec3_Scale(0.2f, &self->velocity, &self->velocity);
        if (self->kind == 0x67 && w->driver) {
            w->u14.t = 0.0f;
            Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetKartRootMtx(w->driver));
        }
        se = self->position;
        SoundMgr_PlaySE_Positional(0xBC, &se, 0);
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        if (self->kind == 0x67 && w->driver) {
            w->u14.t += 0.02f;
            if (1.0f < w->u14.t) {
                w->u14.t = 1.0f;
            }
            if (w->u14.t < 1.0f) {
                Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(w->driver));
                Vec3_Subtract_DestFirst(&d, &t, &w->anchor);
                Vec3_Scale(1.0f - (float)sin(1.570796f * w->u14.t), &d, &d);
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
        case 4:
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            Vec3_Scale(0.2f, &self->velocity, &self->velocity);
            if (hit != 4) {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 0;
            } else {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 3;
            }
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                Vec3_Scale(0.2f, &self->velocity, &self->velocity);
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 4;
                return;
            }
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (ItemHitRegistry_RemoveEntry(self, (int)w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            EFFECT->finished = 1;
            EFFECT = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->step) {
        case 0:
            switch (self->mode) {
            case 0:
            case 4:
            case 5:
                Vec3_Copy(&EFFECT->vel, &self->velocity);
                EFFECT->driver = w->target;
                EFFECT->finished = 1;
                EFFECT = 0;
                break;
            case 3:
                EFFECT->driver = w->target;
                EFFECT->finished = 2;
                EFFECT = 0;
                self->sprite.alpha = 0.0f;
                break;
            case 6:
                EFFECT->target = (unsigned char *)self->hitBy;
                EFFECT->finished = 3;
                EFFECT = 0;
                self->sprite.alpha = 0.0f;
                break;
            }
            self->step++;
        case 1:
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                return;
            }
            break;
        }
        break;
    case ITEM_STATE_DONE:
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (EFFECT) {
        Vec3_Copy(&EFFECT->pos, &self->position);
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

extern void Effect_Explosion_Compound_Update(struct DrawEffect *);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);

void Item_Tick_Explosion(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.cls = 0x9B;
        if (self->kind == 0x63) {
            self->scale = 65.0f;
        } else {
            self->scale = 19.5f;
        }
        if (self->kind == 0x63) {
            w->timers[0] = 1;
        } else {
            w->timers[0] = 0;
        }
        w->fx = DrawEffect_SpawnDirect(Effect_Explosion_Compound_Update);
        if (w->fx) {
            Vec3_Copy(&w->fx->pos, &self->position);
            if (self->kind == 0x63) {
                w->fx->scale = 1.0f;
            } else {
                w->fx->scale = 0.3f;
            }
            if (self->kind == 0x63) {
                w->fx->flags[0] = 0;
            } else {
                w->fx->flags[0] = 1;
            }
        }
        pos = self->position;
        SoundMgr_PlaySE_Positional(0x60, &pos, 0);
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        if (self->kind == 0x63 && w->timers[0] != 0) {
            Item_PropagateHitToDriversInRadius(self, 0);
        }
        if (w->timers[0] == 0) {
            if (w->fx) {
                w->fx->finished = 1;
            }
            w->fx = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

