/* ItemObject_Tick_Dispatch1eTo23 (0x800E1E70): handheld item kinds
 * 0x1E..0x23. The item stays in the character's hand with a per-kind
 * offset/rotation (kind 0x21 spins) until the release flag is set, and a
 * child effect follows it each frame. */
#include "game/types/ItemObject.h"
#include "game/types/HeldPropWork.h"
#include "game/types/Vec.h"

#include "game/types/HandheldPose.h"

extern HandheldPose ItemObject_Tick_Dispatch1eTo23_data_80420D58[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_InitLoop(void *slot, int id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_SparkSprayCompound_Init(unsigned char *self);
extern void Effect_BindRes31or34_Init(unsigned char *self);
extern float BuildOrientationFromYaw(float yaw);
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec ofs, Vec rot, int c, float d);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec ofs, Vec rot, int c, float d) { Item_RenderHandheldByCharacter(self, &ofs, &rot, c, d); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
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
extern void Effect_ApplyUvScrollAlong_E4(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_ApplyUvScrollAlong_E4(unsigned char *, Vec *, float, float);
static inline void Effect_ApplyUvScrollAlong_E4_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_ApplyUvScrollAlong_E4(e, &pos, scale, alpha); }
#define Effect_ApplyUvScrollAlong_E4 Effect_ApplyUvScrollAlong_E4_ByValue
#endif


void ItemObject_Tick_Dispatch1eTo23(ItemObject *self)
{
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    Vec rot;
    Vec v;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x1E:
            self->variant = 0;
            break;
        case 0x1F:
            self->variant = 1;
            break;
        case 0x20:
            self->variant = 2;
            break;
        case 0x21:
            self->variant = 3;
            break;
        case 0x22:
            self->variant = 4;
            break;
        case 0x23:
            self->variant = 5;
            break;
        }
        switch (self->kind) {
        case 0x1E:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1E);
            break;
        case 0x1F:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1F);
            break;
        case 0x20:
            SpriteSlot_InitNonLoop(&self->sprite, 0x20);
            break;
        case 0x21:
            SpriteSlot_InitNonLoop(&self->sprite, 0x21);
            break;
        case 0x22:
            SpriteSlot_InitLoop(&self->sprite, 0x22);
            break;
        case 0x23:
            SpriteSlot_InitLoop(&self->sprite, 0x23);
            break;
        }
        self->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->u14.spin = 0.0f;
        switch (self->kind) {
        case 0x1E:
        case 0x1F:
        case 0x20:
            w->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x21:
            break;
        case 0x22:
        case 0x23:
            w->fx = DrawEffect_SpawnDirect(Effect_BindRes31or34_Init);
            if (w->fx != 0 && self->kind == 0x23) {
                *(int *)(w->fx + 0x10) = 1;
            }
            break;
        }
        self->state = 1;
    case 1:
        break;
    }

    if (w->release) {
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
    rot.x = 0.017453289f * ItemObject_Tick_Dispatch1eTo23_data_80420D58[self->variant].rot.x;
    rot.y = 0.017453289f * ItemObject_Tick_Dispatch1eTo23_data_80420D58[self->variant].rot.y;
    rot.z = 0.017453289f * ItemObject_Tick_Dispatch1eTo23_data_80420D58[self->variant].rot.z;
    if (self->kind == 0x21) {
        w->u14.spin = BuildOrientationFromYaw(0.087266445f + w->u14.spin);
        rot.y = BuildOrientationFromYaw(rot.y + w->u14.spin);
    }
    Item_RenderHandheldByCharacter(self, ItemObject_Tick_Dispatch1eTo23_data_80420D58[self->variant].ofs, rot, 0, ItemObject_Tick_Dispatch1eTo23_data_80420D58[self->variant].scale);
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_TickAnim(&self->sprite);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    if (w->fx != 0) {
        switch (self->kind) {
        case 0x1E:
            GetSpawnPosition(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, 0.0f);
            }
            break;
        case 0x1F:
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, self->position, 2.6f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, self->position, 2.6f * self->scale, 0.0f);
            }
            break;
        case 0x20:
            GetSpawnPosition(&v, 0.0f, 4.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 1.1f * (4.0f * self->scale), self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 1.1f * (4.0f * self->scale), 0.0f);
            }
            break;
        case 0x22:
        case 0x23:
            if (self->sprite.animated) {
                Effect_ApplyUvScrollAlong_E4(w->fx, self->position, 1.3 * self->scale, self->sprite.alpha);
            } else {
                Effect_ApplyUvScrollAlong_E4(w->fx, self->position, 1.3 * self->scale, 0.0f);
            }
            break;
        }
    }
}
