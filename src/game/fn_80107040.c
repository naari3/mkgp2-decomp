#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitLoop(void *slot, int id);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, unsigned int timer, int flag);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int kind, void *pos, void *kart);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void DrawEffect_Cb_RalySmokeSpawner_4Wheel(unsigned char *e);
extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item80107040_Smoke(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    unsigned char *e;

    switch (self->step) {
    case 0:
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_RalySmokeSpawner_4Wheel);
        if (e != 0) {
            *(int *)(e + 0x10) = 0;
            Vec3_Copy(e + 0x8C, &self->position);
            *(float *)(e + 0xB0) = self->scale;
            *(void **)(e + 0x11C) = w->target;
        }
        SoundMgr_PlaySE_Positional(0x87, self->position, 0);
        self->step++;
    case 1:
        self->scale -= 0.4f;
        if (self->scale < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
        }
        break;
    }
}

void fn_80107040(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int hit;

    switch (self->state) {
    case 0:
        self->kind = 0x62;
        SpriteSlot_InitLoop(&self->sprite, 0x61);
        w->active = 1;
        self->hitPriority = 1;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        ItemHitRegistry_AddEntry(self);
    case 1:
        switch (self->step) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->scale = 0.0f;
            w->timers[0] = 900;
            self->sprite.castShadow = 1;
            SoundMgr_PlaySE_Positional(0xC1, self->position, 0);
            self->step++;
        case 1:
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
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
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
                self->state = 2;
                self->step = 0;
                self->mode = 4;
            } else {
                self->state = 2;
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
    case 2:
        switch (self->mode) {
        case 0:
            Item80107040_Smoke(self);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u14.tether = 0.0f;
                w->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.0f, 0.0f, self, &w->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item80107040_Smoke(self);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.0f, 0.0f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            Item80107040_Smoke(self);
            break;
        }
        break;
    case 3:
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}
