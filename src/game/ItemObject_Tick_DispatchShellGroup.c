/* ItemObject_Tick_DispatchShellGroup (0x800E33C4): shell-type items held
 * on the kart (kinds 1..0xB, 0x89, 0x8F). The item is attached to the
 * kart's joint 12, grows in with a sine pulse after being fired, hits the
 * kart that touches it and fades out on the hold flag 0x18C. Kind 8 also
 * drives a trail effect with a looping SE, kind 0xB animates its chain. */
#include "game/types/ItemObject.h"
#include "game/types/ShellHoldWork.h"
#include "game/types/Vec.h"

#include "game/types/ShellPose.h"

extern const char lbl_8032E618[];
extern ShellPose ItemObject_Tick_DispatchShellGroup_data_80420808[];
extern Vec ItemObject_Tick_DispatchShellGroup_data_80420BB0[2];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetJointScaleByName(void *slot, const char *name, float x, float y, float z);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void DrawEffect_Cb_KartShadow_TwoSlot(unsigned char *self);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void ItemHit_Dispatch(ItemObject *self, int a, Vec *pos, int b);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void SoundMgr_PlaySE_WithChannel(int se, Vec *pos, int ch);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern int SoundMgr_CountActiveSEInstances(int se);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern float KartCharacterParam_GetKinopioBoostBonus(void *driver);
extern float KartFxParam_GetConst1p5(void *driver);
extern double sin(double x);
#ifdef __MWERKS__
extern void Vec3_Lerp(Vec *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(Vec *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(Vec *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
#ifdef __MWERKS__
extern void KartDriver_BuildJoint12EulerTransform(void *slot, void *driver, Vec ofs, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_BuildJoint12EulerTransform(void *, void *, Vec *, Vec *, float);
static inline void KartDriver_BuildJoint12EulerTransform_ByValue(void *slot, void *driver, Vec ofs, Vec rot, float scale) { KartDriver_BuildJoint12EulerTransform(slot, driver, &ofs, &rot, scale); }
#define KartDriver_BuildJoint12EulerTransform KartDriver_BuildJoint12EulerTransform_ByValue
#endif
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern void DrawEffect_KartItemTrail_ExplodeAndPropagate(unsigned char *e, void *mtx, float alpha);


static inline float sinf(float x)
{
    return sin(x);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Shell_TrailSE(ItemObject *self)
{
    ShellHoldWork *w = (ShellHoldWork *)self->work;
    Vec se5;
    Vec se4;

    if (w->driver->forceDraw != 0) {
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0x91);
            if (w->seCh >= 0) {
                se4 = self->position;
                SoundMgr_PlaySE_Positional(0x91, &se4, w->seCh);
            }
        } else {
            se5 = self->position;
            SoundMgr_PlaySE_WithChannel(0x91, &se5, w->seCh);
        }
    }
}

void ItemObject_Tick_DispatchShellGroup(ItemObject *self)
{
    ShellHoldWork *w = (ShellHoldWork *)self->work;
    Vec lp;
    Vec rot;
    Vec se;
    Vec se2;
    Vec se3;
    int done = 0;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 1:
            self->variant = 0;
            break;
        case 2:
            self->variant = 1;
            break;
        case 3:
            self->variant = 2;
            break;
        case 4:
            self->variant = 3;
            break;
        case 5:
            self->variant = 4;
            break;
        case 6:
            self->variant = 5;
            break;
        case 7:
            self->variant = 6;
            break;
        case 9:
            self->variant = 7;
            break;
        case 0xA:
            self->variant = 8;
            break;
        case 8:
            self->variant = 9;
            break;
        case 0xB:
            self->variant = 10;
            break;
        case 0x89:
            self->variant = 11;
            break;
        case 0x8F:
            self->variant = 12;
            break;
        }
        SpriteSlot_InitNonLoop(&self->sprite, ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].anim & 0xFF);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        w->grow = 1.0f;
        if (self->kind == 0xB) {
            SpriteSlot_SetJointScaleByName(&self->sprite, lbl_8032E618, 1.5f, 1.6f, 1.0f);
        }
        if (self->kind == 8) {
            w->trail = DrawEffect_SpawnDirect(DrawEffect_Cb_KartShadow_TwoSlot);
            w->seCh = -1;
        }
        w->timers[0] = 0;
        self->state = 1;
    case 1:
        break;
    }

    if (ItemCollision_Check(self) == 1) {
        RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
        if (w->driver != ItemTracker_GetTargetKart(self)) {
            ItemHit_Dispatch(self, 0, 0, 0);
            se = self->position;
            SoundMgr_PlaySE_Positional(ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].se, &se, 0);
        }
    }
    if (w->grow < 1.0f) {
        ItemTracker_SetTrackPhase(self, 1);
    } else {
        ItemTracker_SetTrackPhase(self, 0);
    }
    switch (w->release) {
    case 0:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        break;
    case 1:
        self->sprite.alpha -= 0.02f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            done = 1;
        }
        break;
    case 2:
        done = 1;
        break;
    }
    if (done) {
        if (self->kind == 8) {
            if (w->trail != 0) {
                *(signed char *)(w->trail + 0xC9) = 1;
            }
            w->trail = 0;
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(0x91, w->seCh);
                w->seCh = -1;
            }
        }
        ItemTracker_ReleaseLock(self);
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (w->fired != 0) {
        w->grow = 0.0f;
        if (self->kind == 0xB) {
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0xB6, &se2, 0);
            w->timers[0] = 0;
        } else if (self->kind != 4 && self->kind != 5) {
            se3 = self->position;
            SoundMgr_PlaySE_Positional(0x67, &se3, 0);
        }
        w->fired = 0;
    }
    if (self->kind == 0xB) {
        if (w->timers[0] == 0) {
            w->grow += 0.05f;
        }
    } else {
        w->grow += 0.045454547f;
    }
    if (1.0f < w->grow) {
        w->grow = 1.0f;
    }
    if (w->grow < 1.0f) {
        self->sprite.animated = 1;
    } else if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    self->scale = ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].scale * KartFxParam_GetConst1p5(w->driver) * KartCharacterParam_GetKinopioBoostBonus(w->driver);
    if (w->grow < 1.0f) {
        self->scale = self->scale * (1.0f + sinf(3.141592f * w->grow));
    }
    Vec3_Lerp(&lp, ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].far, ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].near, sinf(3.141592f * w->grow));
    if (w->driver->chara == 0xC && self->kind == 8) {
        Vec3_Lerp(&lp, ItemObject_Tick_DispatchShellGroup_data_80420BB0[1], ItemObject_Tick_DispatchShellGroup_data_80420BB0[0], sinf(3.141592f * w->grow));
    }
    rot.x = 0.017453289f * ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].rot.x;
    rot.y = 0.017453289f * ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].rot.y;
    rot.z = 0.017453289f * ItemObject_Tick_DispatchShellGroup_data_80420808[self->variant].rot.z;
    KartDriver_BuildJoint12EulerTransform(&self->sprite, w->driver, lp, rot, self->scale);
    Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
    if (self->kind == 0xB) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 20.0f * w->grow);
        SpriteSlot_SetScale(&self->sprite, 0.0f);
    }
    if (self->kind == 8) {
        if (self->sprite.animated) {
            DrawEffect_KartItemTrail_ExplodeAndPropagate(w->trail, self->sprite.matrix, self->sprite.alpha);
        } else {
            DrawEffect_KartItemTrail_ExplodeAndPropagate(w->trail, self->sprite.matrix, 0.0f);
        }
        Shell_TrailSE(self);
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}
