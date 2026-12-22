/* ---- Item_RarryX.c ---- */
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

/* Class 98 (no row tick): the smoke Item_Tick_RarryX drops three times, 30
 * frames apart, between the kart's joints 10 and 11; it stays 900 frames as a
 * hit area (compare RalySmokeVariant_Tick, the driver's Rally-X smoke). */
void Item_Tick_RarryXSmoke(ItemObject *self)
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

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec *a, Vec *b, int c, float f);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern unsigned char *ItemObject_AllocFromPool(void (*fn)(void));
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern void *KartDriver_GetKartRootMtx(void *kart);
extern float Mtx44_GetYawOfPosZ_Padded(void *m);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern Vec g_rarryXHeldOffset;
extern Vec g_rarryXHeldRotation;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void RenderHeld(ItemObject *self)
{
    Vec a;
    Vec b;
    b = g_rarryXHeldRotation;
    a = g_rarryXHeldOffset;
    Item_RenderHandheldByCharacter(self, &a, &b, 2, 0.8f);
}

void Item_Tick_RarryX(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec j10;
    Vec j11;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x60);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            {
                Vec a;
                Vec b;
                b = g_rarryXHeldRotation;
                a = g_rarryXHeldOffset;
                Item_RenderHandheldByCharacter(self, &a, &b, 2, 0.8f);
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
                self->state = 3;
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
                        o[0x1DC] = w->aliased;
                        *(int *)(o + 0x1E0) = w->aliasKind;
                        Mtx44_GetTranslation_RowMajor(&j10, KartDriver_GetJointByIdx(w->driver, 10));
                        Mtx44_GetTranslation_RowMajor(&j11, KartDriver_GetJointByIdx(w->driver, 11));
                        Vec3_Lerp(o + 0xA0, j10, j11, 0.5f);
                        *(float *)(o + 0xA4) += 4.0f;
                        *(float *)(o + 0xB0) = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(w->driver));
                        *(int *)(o + 0x180) = (int)w->owner;
                        *(int *)(o + 0x184) = (int)w->driver;
                    }
                    w->u00.directHit++;
                    if (w->u00.directHit >= 3) {
                        self->state = 3;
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
    case 2:
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

/* ---- Item_Tick_BikuuriBallBurst.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Effect_DustBurst4_Update(unsigned char *self);
extern void Vec3_Copy(void *dst, void *src);
extern int ItemCollision_Check(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float lbl_806D66E0;

void Item_Tick_BikuuriBallBurst(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    unsigned char *e;
    int hit;

    switch (self->state) {
    case 0:
        self->scale = lbl_806D66E0;
        w->timers[0] = 10;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        e = DrawEffect_SpawnDirect(Effect_DustBurst4_Update);
        if (e) {
            Vec3_Copy(e + 0x8C, &self->position);
        }
        SoundMgr_PlaySE_Positional(0xC4, self->position, 0);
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
