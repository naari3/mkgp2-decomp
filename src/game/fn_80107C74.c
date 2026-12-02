#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(void);
extern void Vec3_Copy(void *dst, void *src);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void Vec3_Scale(void *dst, void *src, float k);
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
extern void fn_801B1D5C(void *kart, void *target, int alias, int flag);
extern void fn_801B1660(void *kart, void *target);
extern void fn_801B158C(void *kart, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void SpriteSlot_Container_Free(ItemObject *self);


static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

#define EFFECT (*(unsigned char **)(self->work + 0x4C))

void fn_80107C74(ItemObject *self)
{
    Vec t;
    Vec d;
    Vec se;
    Vec g;
    float gy;
    int hit;

    switch (self->state) {
    case 0:
        self->sprite.cls = 0x9B;
        self->work[0x90] = 1;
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
        *(unsigned int *)(self->work + 0x4) = 900;
        ItemHitRegistry_AddEntry(self);
        Vec3_Scale(&self->velocity, &self->velocity, 0.2f);
        if (self->kind == 0x67 && *(void **)(self->work + 0x98)) {
            *(float *)(self->work + 0x14) = 0.0f;
            Mtx44_GetTranslation_RowMajor(self->work + 0x34, KartDriver_GetKartRootMtx(*(void **)(self->work + 0x98)));
        }
        se = self->position;
        SoundMgr_PlaySE_Positional(0xBC, &se, 0);
        self->state = 1;
        self->step = 0;
    case 1:
        if (self->kind == 0x67 && *(void **)(self->work + 0x98)) {
            *(float *)(self->work + 0x14) += 0.02f;
            if (1.0f < *(float *)(self->work + 0x14)) {
                *(float *)(self->work + 0x14) = 1.0f;
            }
            if (*(float *)(self->work + 0x14) < 1.0f) {
                Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(*(void **)(self->work + 0x98)));
                Vec3_Subtract_DestFirst(&d, &t, self->work + 0x34);
                Vec3_Scale(&d, &d, 1.0f - (float)sin(1.570796f * *(float *)(self->work + 0x14)));
                Vec3_Add_DestFirst(&self->position, &self->position, &d);
                Vec3_Copy(self->work + 0x34, &t);
            }
        }
        Vec3_Scale(&self->velocity, &self->velocity, 0.8f);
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
            fn_801B1D5C(*(void **)(self->work + 0x98), ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                fn_801B1660(*(void **)(self->work + 0x98), ItemTracker_GetTargetKart(self));
            }
        case 3:
            if (hit == 3) {
                fn_801B158C(*(void **)(self->work + 0x98), ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            *(void **)(self->work + 0x9C) = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            Vec3_Scale(&self->velocity, &self->velocity, 0.2f);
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
                Vec3_Scale(&self->velocity, &self->velocity, 0.2f);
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
        if (ItemHitRegistry_RemoveEntry(self, *(int *)(self->work + 0x4), 0)) {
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
                *(void **)(EFFECT + 0x11C) = *(void **)(self->work + 0x9C);
                EFFECT[0xC9] = 1;
                EFFECT = 0;
                break;
            case 3:
                *(void **)(EFFECT + 0x11C) = *(void **)(self->work + 0x9C);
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
    ItemObject_TickTimer((unsigned int *)(self->work + 0x4));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x8));
    ItemObject_TickTimer((unsigned int *)(self->work + 0xC));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x10));
}
