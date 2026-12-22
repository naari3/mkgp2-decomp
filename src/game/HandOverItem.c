/* ---- HandOverItem_HandToHandTick.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/HandOverWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int anim, float frame);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, void *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
#ifdef __MWERKS__
extern void *FindNearestDriverWithinConeAndRadius(Vec pos, void *kart, int flag, float yaw, float cone, float radius);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void * FindNearestDriverWithinConeAndRadius(Vec *, void *, int, float, float, float);
static inline void * FindNearestDriverWithinConeAndRadius_ByValue(Vec pos, void *kart, int flag, float yaw, float cone, float radius) { return FindNearestDriverWithinConeAndRadius(&pos, kart, flag, yaw, cone, radius); }
#define FindNearestDriverWithinConeAndRadius FindNearestDriverWithinConeAndRadius_ByValue
#endif
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double);
extern void Vec2_RotateY(Vec *dst, Vec *src, float a);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern float KartFxParam_GetConst1p5(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern float KartCharacterParam_GetVfxBindHeightOffset(void *kart);
extern int KartDriver_CancelItem(void *kart);
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int ch);
extern void Vec3_Copy(void *dst, Vec *src);
extern float Vec3_HorizontalYawTo(Vec *a, Vec *b);
extern void KartDriver_GrantItemIfBounded(void *kart, int item, unsigned char force);

extern ItemObject g_itemObjectManager[];
const Vec HandOverItem_HandToHandTick_rodata_8032FF50 = { 0.0f, 7.0f, 10.0f };

static inline float LerpF(float a, float b, float t)
{
    return a * (1.0f - t) + b * t;
}


void HandOverItem_HandToHandTick(ItemObject *self, HandOverWork *sub)
{
    float m[4][4];
    float inv[4][4];
    Vec pos;
    Vec dir;
    Vec pa;
    Vec pb;
    ItemObject *it;
    int i;
    float s;
    float y;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(1.0f, -0.26179934f, 1.5f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (sub->launch) {
            case 1:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                sub->launch = 0;
                self->sprite.alpha = 1.0f;
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
        Mtx44_GetTranslation_ColMajor(&pos, m);
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&sub->offset, inv, self->position);
            if (sub->longLife) {
                sub->timers[0] = 780;
            } else {
                sub->timers[0] = 600;
            }
            sub->u14.angle = -1.570796f;
            sub->blend = 0.0f;
            for (i = 0; i < 0x100; i++) {
                it = &g_itemObjectManager[i];
                if (it->inUse && it->released == 0 && it != self && it->kind == 0x54) {
                    HandOverWork *isub = (HandOverWork *)it->work;
                    if (sub->driver == isub->driver && it->state == 1 && it->step == 2 && it->subStep == 1) {
                        isub->timers[0] = 0;
                    }
                }
            }
            self->subStep++;
        case 1:
            sub->target = FindNearestDriverWithinConeAndRadius(pos, sub->driver, 1, Mtx44_GetYawOfPosZ(m), 0.785398f, 70.0f);
            if (sub->target != 0) {
                self->step++;
                self->subStep = 0;
            } else if (sub->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case 2:
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
            break;
        }
        if ((char)self->sprite.state == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
        }
        sub->blend += 0.06666667f;
        if (1.0f < sub->blend) {
            sub->blend = 1.0f;
        }
        sub->u14.angle = BuildOrientationFromYaw(0.034906577f + sub->u14.angle);
        dir = HandOverItem_HandToHandTick_rodata_8032FF50;
        Vec2_RotateY(&dir, &dir, 0.785398f * (float)sin(sub->u14.angle));
        Vec3_Lerp(&sub->offset, dir, sub->offset, sub->blend);
        Mtx44_TransformVec3(&self->position, m, sub->offset);
        s = (float)sin(sub->u14.angle);
        y = BuildOrientationFromYaw(3.141592f + (0.785398f * s + Mtx44_GetYawOfPosZ(m)));
        self->rotation.y = BuildOrientationFromYaw(self->rotation.y * (1.0f - sub->blend) + y * sub->blend);
        self->scale = 1.5f * KartFxParam_GetConst1p5(sub->driver);
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        break;
    case 3:
        Mtx44_GetTranslation_RowMajor(&pa, KartDriver_GetJointByIdx(sub->target, 0xC));
        pa.y = pa.y + KartCharacterParam_GetVfxBindHeightOffset(sub->target);
        pa.y += 3.0f;
        Mtx44_GetTranslation_RowMajor(&pb, KartDriver_GetJointByIdx(sub->driver, 0xC));
        pb.y = pb.y + KartCharacterParam_GetVfxBindHeightOffset(sub->driver);
        pb.y += 3.0f;
        switch (self->subStep) {
        case 0:
            self->sprite.animated = 1;
            sub->blend = 0.0f;
            self->subStep++;
            self->mode = 0;
        case 1:
            switch (self->mode) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                sub->u14.angle = 0.0f;
                self->mode++;
            case 1:
                Vec3_Lerp(&self->position, pa, self->position, sub->u14.angle);
                sub->u14.angle += 0.05f;
                if (1.0f < sub->u14.angle) {
                    sub->u14.angle = 1.0f;
                    sub->takerState = KartDriver_CancelItem(sub->target);
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                    SoundMgr_PlaySE_Positional(0xB1, self->position, 0);
                    self->subStep++;
                    self->mode = 0;
                }
                break;
            }
            break;
        case 2:
            switch (self->mode) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->mode++;
            case 1:
                Vec3_Copy(&self->position, &pa);
                if ((char)self->sprite.state == 1) {
                    self->subStep++;
                    self->mode = 0;
                }
                break;
            }
            break;
        case 3:
            switch (self->mode) {
            case 0:
                sub->u14.angle = 0.0f;
                self->mode++;
            case 1:
                Vec3_Lerp(&self->position, pb, self->position, sub->u14.angle);
                sub->u14.angle += 0.05f;
                if (1.0f < sub->u14.angle) {
                    KartDriver_GrantItemIfBounded(sub->driver, sub->takerState, 0);
                    sub->u14.angle = 1.0f;
                    self->subStep++;
                    self->mode = 0;
                }
                break;
            }
            break;
        case 4:
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            Vec3_Copy(&self->position, &pb);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
            break;
        }
        if ((char)self->subStep != 4) {
            sub->blend += 0.1f;
            if (1.0f < sub->blend) {
                sub->blend = 1.0f;
            }
            y = Vec3_HorizontalYawTo(&pa, &pb);
            self->rotation.y = BuildOrientationFromYaw(self->rotation.y * (1.0f - sub->blend) + y * sub->blend);
        }
        self->scale = 1.5f * KartFxParam_GetConst1p5(sub->driver);
        break;
    }
}

/* ---- HandOverItem_Tick.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/HandOverWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void HandOverItem_HandToHandTick(ItemObject *self, HandOverWork *sub);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void HandOverItem_Tick(ItemObject *self)
{
    HandOverWork *sub = (HandOverWork *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x53);
        self->state = 1;
        self->step = 0;
    case 1:
        HandOverItem_HandToHandTick(self, sub);
        break;
    case 2:
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        sub->driver->noItems = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
