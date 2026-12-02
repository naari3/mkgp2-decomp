/* ItemObject_Tick_Dispatch24To29 (0x800E1298): item kinds 0x24..0x29
 * (handheld fast drop, two spinning drops, timed drop, banana trio spawner
 * and light attachment). Holds the item in the character's hand with a
 * per-kind offset/rotation, launches or drops it on the hold flag, then runs
 * the kind's own tick. A child effect follows the item each frame. */
#include "game/types/ItemObject.h"
#include "game/types/HandheldItemWork.h"
#include "game/types/Vec.h"

#include "game/types/HandheldPose.h"

extern const char ItemObject_Tick_rodata_8032E060[];
extern HandheldPose ItemObject_Tick_Dispatch24To29_data_80420E18[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_SparkSprayCompound_Init(unsigned char *self);
extern void Effect_BindRes25_Init(unsigned char *self);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double x);
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec ofs, Vec rot, int c, float d);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec ofs, Vec rot, int c, float d) { Item_RenderHandheldByCharacter(self, &ofs, &rot, c, d); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void ItemObject_Tick_Kind2426_FastDrop(ItemObject *self, HandheldItemWork *sub);
extern void ItemObject_Tick_Kind27_TimedDrop(ItemObject *self, HandheldItemWork *sub);
extern void ItemObject_Tick_Kind28_BananaTrioSpawner(ItemObject *self, HandheldItemWork *sub);
extern void ItemObject_Tick_Kind29_LightAttachment(ItemObject *self, HandheldItemWork *sub);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
#ifdef __MWERKS__
extern void Effect_TwoChildPlace_AndForward_E4(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildPlace_AndForward_E4(unsigned char *, Vec *, float, float);
static inline void Effect_TwoChildPlace_AndForward_E4_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_TwoChildPlace_AndForward_E4(e, &pos, scale, alpha); }
#define Effect_TwoChildPlace_AndForward_E4 Effect_TwoChildPlace_AndForward_E4_ByValue
#endif
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_BuildYawPitchScaleMtx_48(e, &pos, scale, alpha); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
extern void Effect_ApplyParentToChildPair_DcDe(unsigned char *e, float m[4][4], float alpha);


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

static inline void SpinDrop_Tick(ItemObject *self, HandheldItemWork *sub)
{
    float root[4][4];
    Vec se;

    switch (self->step) {
    case 0:
        sub->u14.angle = 2.0f;
        se = self->position;
        SoundMgr_PlaySE_Positional(0xAB, &se, 0);
        self->step++;
    case 1:
        break;
    }
    sub->u14.angle -= 0.2f;
    if (sub->u14.angle < 0.0f) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    sub->offset.y += sub->u14.angle;
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(sub->driver));
        Mtx44_TransformVec3(&self->position, root, sub->offset);
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

void ItemObject_Tick_Dispatch24To29(ItemObject *self)
{
    float inv[4][4];
    float m[4][4];
    float jm[4][4];
    Vec ofs;
    Vec rot;
    Vec v;
    const char *names = ItemObject_Tick_rodata_8032E060;
    HandheldItemWork *sub = (HandheldItemWork *)self->work;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x24:
            self->variant = 0;
            break;
        case 0x25:
            self->variant = 1;
            break;
        case 0x26:
            self->variant = 2;
            break;
        case 0x27:
            self->variant = 3;
            break;
        case 0x28:
            self->variant = 4;
            break;
        case 0x29:
            self->variant = 5;
            break;
        }
        switch (self->kind) {
        case 0x24:
            SpriteSlot_InitNonLoop(&self->sprite, 0x24);
            break;
        case 0x25:
            SpriteSlot_InitNonLoop(&self->sprite, 0x25);
            break;
        case 0x26:
            SpriteSlot_InitNonLoop(&self->sprite, 0x26);
            break;
        case 0x27:
            SpriteSlot_InitNonLoop(&self->sprite, 0x27);
            break;
        case 0x28:
            SpriteSlot_InitNonLoop(&self->sprite, 0x28);
            break;
        case 0x29:
            SpriteSlot_InitNonLoop(&self->sprite, 0x29);
            break;
        }
        self->sprite.flags = 4;
        self->sprite.alpha = 0.0f;
        sub->applyTransform = 1;
        sub->u14.angle = 0.0f;
        switch (self->kind) {
        case 0x24:
            sub->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x25:
        case 0x26:
            sub->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        case 0x27:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            sub->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        case 0x28:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 1);
            sub->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x29:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            break;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->state = 1;
    case 1:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        Vec3_Copy(&ofs, &ItemObject_Tick_Dispatch24To29_data_80420E18[self->variant].ofs);
        rot.x = 0.017453289f * ItemObject_Tick_Dispatch24To29_data_80420E18[self->variant].rot.x;
        rot.y = 0.017453289f * ItemObject_Tick_Dispatch24To29_data_80420E18[self->variant].rot.y;
        rot.z = 0.017453289f * ItemObject_Tick_Dispatch24To29_data_80420E18[self->variant].rot.z;
        if (self->kind == 0x24 || self->kind == 0x25 || self->kind == 0x26) {
            sub->u14.angle = BuildOrientationFromYaw(0.087266445f + sub->u14.angle);
            rot.y = BuildOrientationFromYaw(rot.y + sub->u14.angle);
            ofs.y = (1.0f + sinf(sub->u14.angle)) / 2.0f + ofs.y;
        }
        Item_RenderHandheldByCharacter(self, ofs, rot, 0, ItemObject_Tick_Dispatch24To29_data_80420E18[self->variant].scale);
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            if (sub->fx != 0) {
                *(signed char *)(sub->fx + 0xC9) = 1;
            }
            sub->fx = 0;
            self->sprite.alpha = 1.0f;
            if (sub->driver != 0) {
                Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(sub->driver));
                Mtx44_Inverse_GaussJordan(inv, inv);
                Mtx44_TransformVec3(&sub->offset, inv, self->position);
            }
            self->state = 2;
            self->step = 0;
            break;
        case 2:
            sub->launch = 0;
            if (sub->fx != 0) {
                *(signed char *)(sub->fx + 0xC9) = 1;
            }
            sub->fx = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    case 2:
        switch (self->kind) {
        case 0x24:
            ItemObject_Tick_Kind2426_FastDrop(self, sub);
            break;
        case 0x25:
            SpinDrop_Tick(self, sub);
            break;
        case 0x26:
            SpinDrop_Tick(self, sub);
            break;
        case 0x27:
            ItemObject_Tick_Kind27_TimedDrop(self, sub);
            break;
        case 0x28:
            ItemObject_Tick_Kind28_BananaTrioSpawner(self, sub);
            break;
        case 0x29:
            ItemObject_Tick_Kind29_LightAttachment(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    if (sub->applyTransform != 0) {
        SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    }
    SpriteSlot_TickAnim(&self->sprite);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    if (sub->fx != 0) {
        switch (self->kind) {
        case 0x24:
            GetSpawnPosition(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, 2.0f * self->scale, 0.0f);
            }
            break;
        case 0x25:
        case 0x26:
            GetSpawnPosition(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 2.5f * self->scale, self->sprite.alpha);
            } else {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 2.5f * self->scale, 0.0f);
            }
            break;
        case 0x27:
            GetSpawnPosition(&v, 0.0f, 1.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 1.3f * self->scale, self->sprite.alpha);
            } else {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 1.3f * self->scale, 0.0f);
            }
            break;
        case 0x28:
            GetSpawnPosition(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, self->scale, 0.0f);
            }
            break;
        case 0x29:
            JointByName_GetMatrix4x4Transposed(jm, &self->sprite, names + 0x530);
            if (self->sprite.animated) {
                Effect_ApplyParentToChildPair_DcDe(sub->fx, jm, self->sprite.alpha);
            } else {
                Effect_ApplyParentToChildPair_DcDe(sub->fx, jm, 0.0f);
            }
            break;
        }
    }
    Timer_Tick(&sub->timers[0]);
    Timer_Tick(&sub->timers[1]);
    Timer_Tick(&sub->timers[2]);
    Timer_Tick(&sub->timers[3]);
}
