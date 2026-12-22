#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern unsigned char * DrawEffect_SpawnDirect(void *);
extern void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(void);
extern void Vec3_Copy(void *dst, void *src);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void Vec3_Scale(float k, void *dst, void *src);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern double sin(double);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void SpriteSlot_Container_Free(ItemObject *self);

extern void Effect_DustBurst4_Update(unsigned char *self);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_BikuuriBallBurst(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    unsigned char *e;
    Vec se;
    int hit;

    switch (self->state) {
    case 0:
        self->scale = 40.0f;
        w->timers[0] = 10;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        e = DrawEffect_SpawnDirect(Effect_DustBurst4_Update);
        if (e) {
            Vec3_Copy(e + 0x8C, &self->position);
        }
        se = self->position;
        SoundMgr_PlaySE_Positional(0xC4, &se, 0);
        self->state = 1;
        self->step = 0;
    case 1:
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
    Vec g;
    float gy;
    int hit;

    switch (self->state) {
    case 0:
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
            *(int *)(EFFECT + 0x10) = self->kind;
            Vec3_Copy(EFFECT + 0x8C, &self->position);
        }
        w->timers[0] = 900;
        ItemHitRegistry_AddEntry(self);
        Vec3_Scale(0.2f, &self->velocity, &self->velocity);
        if (self->kind == 0x67 && w->driver) {
            w->u14.f = 0.0f;
            Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetKartRootMtx(w->driver));
        }
        se = self->position;
        SoundMgr_PlaySE_Positional(0xBC, &se, 0);
        self->state = 1;
        self->step = 0;
    case 1:
        if (self->kind == 0x67 && w->driver) {
            w->u14.f += 0.02f;
            if (1.0f < w->u14.f) {
                w->u14.f = 1.0f;
            }
            if (w->u14.f < 1.0f) {
                Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(w->driver));
                Vec3_Subtract_DestFirst(&d, &t, &w->anchor);
                Vec3_Scale(1.0f - (float)sin(1.570796f * w->u14.f), &d, &d);
                Vec3_Add_DestFirst(&self->position, &self->position, &d);
                Vec3_Copy(&w->anchor, &t);
            }
        }
        Vec3_Scale(0.8f, &self->velocity, &self->velocity);
        g = self->position;
        if (ItemObject_GetGroundTypeAt(&g, &gy, 0)) {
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
                self->state = 2;
                self->step = 0;
                self->mode = 0;
            } else {
                self->state = 2;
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
        if (ItemHitRegistry_RemoveEntry(self, (int)w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            EFFECT[0xC9] = 1;
            EFFECT = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            switch (self->mode) {
            case 0:
            case 4:
            case 5:
                Vec3_Copy(EFFECT + 0xA4, &self->velocity);
                *(void **)(EFFECT + 0x11C) = w->target;
                EFFECT[0xC9] = 1;
                EFFECT = 0;
                break;
            case 3:
                *(void **)(EFFECT + 0x11C) = w->target;
                EFFECT[0xC9] = 2;
                EFFECT = 0;
                self->sprite.alpha = 0.0f;
                break;
            case 6:
                *(void **)(EFFECT + 0xCC) = self->hitBy;
                EFFECT[0xC9] = 3;
                EFFECT = 0;
                self->sprite.alpha = 0.0f;
                break;
            }
            self->step++;
        case 1:
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                return;
            }
            break;
        }
        break;
    case 3:
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (EFFECT) {
        Vec3_Copy(EFFECT + 0x8C, &self->position);
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

extern void Effect_Explosion_Compound_Update(void);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern void Item_PropagateHitToDriversInRadius(ItemObject *self, int a);

void Item_Tick_Explosion(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;

    switch (self->state) {
    case 0:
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
            Vec3_Copy(w->fx + 0x8C, &self->position);
            if (self->kind == 0x63) {
                *(float *)(w->fx + 0xB0) = 1.0f;
            } else {
                *(float *)(w->fx + 0xB0) = 0.3f;
            }
            if (self->kind == 0x63) {
                (w->fx)[0x190] = 0;
            } else {
                (w->fx)[0x190] = 1;
            }
        }
        pos = self->position;
        SoundMgr_PlaySE_Positional(0x60, &pos, 0);
        self->state = 1;
        self->step = 0;
    case 1:
        if (self->kind == 0x63 && w->timers[0] != 0) {
            Item_PropagateHitToDriversInRadius(self, 0);
        }
        if (w->timers[0] == 0) {
            if (w->fx) {
                (w->fx)[0xC9] = 1;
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

