#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"

typedef struct F3 { float v[3]; } F3;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern int SoundMgr_CountActiveSEInstances(int se);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void SoundMgr_PlaySE_WithChannel(int se, Vec *pos, int ch);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float BuildOrientationFromYaw(float yaw);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern F3 lbl_80332518;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void ApplyTransform(ItemObject *self)
{
    Vec rot;
    Vec pos;
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
}

void Item_Tick_UniboAttached(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec v;
    F3 tbl;
    Vec sePos;
    Vec sePos2;
    float m[4][4];

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x84);
        self->sprite.castShadow = 1;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        w->u14.f = 0.0f;
        tbl = lbl_80332518;
        w->u18.f = tbl.v[self->variant];
        w->timers[0] = 600;
        w->timers[1] = 0;
        w->timers[2] = 0;
        w->timers[3] = 60;
        w->seCh = -1;
        self->state++;
    case 1:
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (self->variant == 0) {
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0xCC);
            if (w->seCh >= 0) {
                sePos = self->position;
                SoundMgr_PlaySE_Positional(0xCC, &sePos, w->seCh);
            }
        } else {
            sePos2 = self->position;
            SoundMgr_PlaySE_WithChannel(0xCC, &sePos2, w->seCh);
        }
    }
    if (ItemCollision_Check(self) == 1 && w->driver != ItemTracker_GetTargetKart(self)) {
        ItemHit_Dispatch(self, 0, 0, 0);
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (w->timers[3] == 0) {
        if ((w->driver->itemBus->mask & 0x1000000000000ULL) == 0) {
            w->timers[0] = 0;
        }
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(0xCC, w->seCh);
                w->seCh = -1;
            }
            ItemTracker_ReleaseLock(self);
            SpriteSlot_Container_Free(self);
            return;
        }
    }
    w->u14.f += 0.05f;
    if (1.0f < w->u14.f) {
        w->u14.f = 1.0f;
    }
    w->u18.f = BuildOrientationFromYaw(-0.087266445f + w->u18.f);
    GetSpawnPosition(&self->position, 0.0f, 5.0f, 1e+01f * w->u14.f);
    Vec2_RotateY(&self->position, &self->position, w->u18.f);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(w->driver));
    v = self->position;
    Mtx44_TransformVec3(&self->position, m, v);
    self->rotation.y = BuildOrientationFromYaw(-0.17453289f + self->rotation.y);
    self->scale = 0.8f * w->u14.f;
    ApplyTransform(self);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern float lbl_806D6D28;
extern float lbl_806D6D3C;
extern float lbl_806D6D4C;

void Item_Tick_Unibo(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int i;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x84);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = lbl_806D6D28;
        self->state = 1;
    case 1:
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (w->launch) {
        if (w->launch == 1) {
            for (i = 0; i < 3; i++) {
                o = ItemObject_SpawnWithAlias(0x8D, 0xFF);
                if (o) {
                    *(int *)(o + 0x10) = i;
                    *(int *)(o + 0x180) = (int)w->owner;
                    *(int *)(o + 0x184) = (int)w->driver;
                }
            }
        }
        SpriteSlot_Container_Free(self);
    } else {
        GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6D3C, lbl_806D6D28, lbl_806D6D4C, self, 1);
    }
}

