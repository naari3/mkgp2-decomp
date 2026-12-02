#include "game/types/ItemObject.h"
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

void fn_8011CC34(ItemObject *self)
{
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
        *(float *)(self->work + 0x14) = 0.0f;
        tbl = lbl_80332518;
        *(float *)(self->work + 0x18) = tbl.v[self->variant];
        *(unsigned int *)(self->work + 0x4) = 600;
        *(unsigned int *)(self->work + 0x8) = 0;
        *(unsigned int *)(self->work + 0xC) = 0;
        *(unsigned int *)(self->work + 0x10) = 60;
        *(int *)(self->work + 0x24) = -1;
        self->state++;
    case 1:
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(*(void **)(self->work + 0x98))) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (self->variant == 0) {
        if (*(int *)(self->work + 0x24) < 0) {
            *(int *)(self->work + 0x24) = SoundMgr_CountActiveSEInstances(0xCC);
            if (*(int *)(self->work + 0x24) >= 0) {
                sePos = self->position;
                SoundMgr_PlaySE_Positional(0xCC, &sePos, *(int *)(self->work + 0x24));
            }
        } else {
            sePos2 = self->position;
            SoundMgr_PlaySE_WithChannel(0xCC, &sePos2, *(int *)(self->work + 0x24));
        }
    }
    if (ItemCollision_Check(self) == 1 && *(void **)(self->work + 0x98) != ItemTracker_GetTargetKart(self)) {
        ItemHit_Dispatch(self, 0, 0, 0);
        ItemTracker_SetTrackPhase(self, 0);
        *(unsigned int *)(self->work + 0x8) = 5;
    }
    if (*(unsigned int *)(self->work + 0x8) == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (*(unsigned int *)(self->work + 0x10) == 0) {
        if ((*(unsigned long long *)(*(unsigned char **)(*(unsigned char **)(self->work + 0x98) + 0x304) + 0x10) & 0x1000000000000ULL) == 0) {
            *(unsigned int *)(self->work + 0x4) = 0;
        }
    }
    if (*(unsigned int *)(self->work + 0x4) == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            if (*(int *)(self->work + 0x24) >= 0) {
                SoundMgr_StopSE_OrSpecial(0xCC, *(int *)(self->work + 0x24));
                *(int *)(self->work + 0x24) = -1;
            }
            ItemTracker_ReleaseLock(self);
            SpriteSlot_Container_Free(self);
            return;
        }
    }
    *(float *)(self->work + 0x14) += 0.05f;
    if (1.0f < *(float *)(self->work + 0x14)) {
        *(float *)(self->work + 0x14) = 1.0f;
    }
    *(float *)(self->work + 0x18) = BuildOrientationFromYaw(-0.087266445f + *(float *)(self->work + 0x18));
    GetSpawnPosition(&self->position, 0.0f, 5.0f, 1e+01f * *(float *)(self->work + 0x14));
    Vec2_RotateY(&self->position, &self->position, *(float *)(self->work + 0x18));
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(*(void **)(self->work + 0x98)));
    v = self->position;
    Mtx44_TransformVec3(&self->position, m, v);
    self->rotation.y = BuildOrientationFromYaw(-0.17453289f + self->rotation.y);
    self->scale = 0.8f * *(float *)(self->work + 0x14);
    ApplyTransform(self);
    ItemObject_TickTimer((unsigned int *)(self->work + 0x4));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x8));
    ItemObject_TickTimer((unsigned int *)(self->work + 0xC));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x10));
}
