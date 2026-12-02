/* ItemObject_Tick_DispatchcTo15 (0x800E2CF0): handheld item kinds
 * 0x0C..0x15. Each kind is held either by the character's hand or by the
 * kart's joint 12 with a per-kind offset/rotation, scaled by the driver's
 * boost bonus, and drives a child effect until the release flag is set
 * (kinds 0x14/0x15 play an SE when dropped). */
#include "game/types/ItemObject.h"
#include "game/types/HeldPropWork.h"
#include "game/types/Vec.h"

#include "game/types/HandheldPose.h"

#include "game/types/EffectAnchor.h"

extern const char ItemObject_Tick_DispatchcTo15_rodata_8032E5EC[];
extern HandheldPose ItemObject_Tick_DispatchcTo15_data_80420BC8[];
extern EffectAnchor ItemObject_Tick_DispatchcTo15_data_80420D08[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_InitLoop(void *slot, int id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_SparkSprayCompound_Init(unsigned char *self);
extern void Effect_BindRes25_Init(unsigned char *self);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern float KartCharacterParam_GetKinopioBoostBonus(void *driver);
extern float KartFxParam_GetConst1p5(void *driver);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern void Vec3_Copy(Vec *dst, const Vec *src);
#ifdef __MWERKS__
extern void KartDriver_BuildJoint12EulerTransform(void *slot, void *driver, Vec ofs, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_BuildJoint12EulerTransform(void *, void *, Vec *, Vec *, float);
static inline void KartDriver_BuildJoint12EulerTransform_ByValue(void *slot, void *driver, Vec ofs, Vec rot, float scale) { KartDriver_BuildJoint12EulerTransform(slot, driver, &ofs, &rot, scale); }
#define KartDriver_BuildJoint12EulerTransform KartDriver_BuildJoint12EulerTransform_ByValue
#endif
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec ofs, Vec rot, int c, float d);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec ofs, Vec rot, int c, float d) { Item_RenderHandheldByCharacter(self, &ofs, &rot, c, d); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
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


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_DispatchcTo15(ItemObject *self)
{
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    Vec ofs;
    Vec rot;
    Vec rot2;
    Vec v;
    Vec se1;
    Vec se2;
    float k;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0xC:
            self->variant = 0;
            break;
        case 0xD:
            self->variant = 1;
            break;
        case 0xE:
            self->variant = 2;
            break;
        case 0xF:
            self->variant = 3;
            break;
        case 0x10:
            self->variant = 4;
            break;
        case 0x11:
            self->variant = 5;
            break;
        case 0x12:
            self->variant = 6;
            break;
        case 0x13:
            self->variant = 7;
            break;
        case 0x14:
            self->variant = 8;
            break;
        case 0x15:
            self->variant = 9;
            break;
        }
        switch (self->kind) {
        case 0xC:
            SpriteSlot_InitNonLoop(&self->sprite, 0xC);
            break;
        case 0xD:
            SpriteSlot_InitNonLoop(&self->sprite, 0xD);
            break;
        case 0xE:
            SpriteSlot_InitLoop(&self->sprite, 0xE);
            break;
        case 0xF:
            SpriteSlot_InitLoop(&self->sprite, 0xF);
            break;
        case 0x10:
            SpriteSlot_InitNonLoop(&self->sprite, 0x10);
            break;
        case 0x11:
            SpriteSlot_InitNonLoop(&self->sprite, 0x11);
            break;
        case 0x12:
            SpriteSlot_InitLoop(&self->sprite, 0x12);
            break;
        case 0x13:
            SpriteSlot_InitNonLoop(&self->sprite, 0x13);
            break;
        case 0x14:
            SpriteSlot_InitNonLoop(&self->sprite, 0x14);
            break;
        case 0x15:
            SpriteSlot_InitNonLoop(&self->sprite, 0x15);
            break;
        }
        self->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        switch (self->kind) {
        case 0xE:
        case 0x10:
        case 0x15:
            w->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0xC:
        case 0xD:
        case 0xF:
        case 0x11:
        case 0x13:
        case 0x14:
            w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        }
        self->state = 1;
    case 1:
        break;
    }

    if (w->release) {
        switch (self->kind) {
        case 0x13:
            break;
        case 0x14:
            se1 = self->position;
            SoundMgr_PlaySE_Positional(0xB4, &se1, 0);
            break;
        case 0x15:
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0xB0, &se2, 0);
            break;
        }
        if (w->fx != 0) {
            *(signed char *)(w->fx + 0xC9) = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    self->sprite.alpha += 0.1f;
    if (1.0f < self->sprite.alpha) {
        self->sprite.alpha = 1.0f;
    }
    self->scale = ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].scale * KartFxParam_GetConst1p5(w->driver) * KartCharacterParam_GetKinopioBoostBonus(w->driver);
    if (ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].onKart) {
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, 12));
        Vec3_Copy(&ofs, &ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].ofs);
        rot.x = 0.017453289f * ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].rot.x;
        rot.y = 0.017453289f * ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].rot.y;
        rot.z = 0.017453289f * ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].rot.z;
        KartDriver_BuildJoint12EulerTransform(&self->sprite, w->driver, ofs, rot, self->scale);
    } else {
        rot2.x = 0.017453289f * ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].rot.x;
        rot2.y = 0.017453289f * ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].rot.y;
        rot2.z = 0.017453289f * ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].rot.z;
        Item_RenderHandheldByCharacter(self, ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].ofs, rot2, 0, ItemObject_Tick_DispatchcTo15_data_80420BC8[self->variant].scale);
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_TickAnim(&self->sprite);
    switch (self->kind) {
    case 0x13:
        JointByName_GetWorldPosition(&v, &self->sprite, ItemObject_Tick_DispatchcTo15_rodata_8032E5EC);
        break;
    case 0x10:
        JointByName_GetWorldPosition(&v, &self->sprite, ItemObject_Tick_DispatchcTo15_rodata_8032E5EC);
        break;
    case 0xC:
        JointByName_GetWorldPosition(&v, &self->sprite, ItemObject_Tick_DispatchcTo15_rodata_8032E5EC);
        break;
    default:
        GetSpawnPosition(&v, 0.0f, ItemObject_Tick_DispatchcTo15_data_80420D08[self->variant].y, 0.0f);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&v, m, v);
        break;
    }
    k = self->scale * ItemObject_Tick_DispatchcTo15_data_80420D08[self->variant].scale;
    switch (self->kind) {
    case 0xE:
    case 0x10:
    case 0x15:
        if (self->sprite.animated) {
            Effect_TwoChildPlace_AndForward_E4(w->fx, v, k, self->sprite.alpha);
        } else {
            Effect_TwoChildPlace_AndForward_E4(w->fx, v, k, 0.0f);
        }
        break;
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x11:
    case 0x13:
    case 0x14:
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, v, k, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, v, k, 0.0f);
        }
        break;
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}
