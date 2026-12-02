#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

typedef struct SparkOffsets {
    Vec hand;
    Vec handRot;
    Vec spark;
} SparkOffsets;

extern void Effect_SparkSprayCompound_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
#ifdef __MWERKS__
extern void Effect_SparkSpray_PlaceChildren(unsigned char *effect, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_SparkSpray_PlaceChildren(unsigned char *, Vec *, float, float);
static inline void Effect_SparkSpray_PlaceChildren_ByValue(unsigned char *effect, Vec pos, float scale, float alpha) { Effect_SparkSpray_PlaceChildren(effect, &pos, scale, alpha); }
#define Effect_SparkSpray_PlaceChildren Effect_SparkSpray_PlaceChildren_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec pos, Vec rot, int flag, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec pos, Vec rot, int flag, float scale) { Item_RenderHandheldByCharacter(self, &pos, &rot, flag, scale); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_Inverse_GaussJordan(float *dst, float *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx_TransposeToMtx44(float *dst, void *src);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_InitNonLoop(void *slot, unsigned char id);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void Vec3_Add_DestFirst(Vec *dst, void *a, void *b);
extern void fn_80112BE4(ItemObject *self, unsigned char *ctx);
extern unsigned int lbl_806CF3E8;
extern float lbl_806CF3EC;
extern float lbl_806CF3F0;
extern const float lbl_806D69A8;
extern const float lbl_806D69BC;
extern SparkOffsets lbl_80421DA0;

static inline void HeldTick(ItemObject *self, unsigned char *ctx, SparkOffsets *offsets)
{
    Item_RenderHandheldByCharacter(self, offsets->hand, offsets->handRot, 1, lbl_806CF3EC);
    switch ((signed char)ctx[0xA0]) {
    case 1:
        ctx[0xA0] = 0;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
        self->sprite.alpha = lbl_806D69BC;
        if (*(void **)(ctx + 0x98)) {
            float m[16];
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(*(void **)(ctx + 0x98)));
            Mtx44_Inverse_GaussJordan(m, m);
            Mtx44_TransformVec3(ctx + 0x34, m, self->position);
        }
        self->state = 2;
        self->step = 0;
        break;
    case 2:
        ctx[0xA0] = 0;
        self->state = 3;
        self->step = 0;
        break;
    }
}

void fn_80112DDC(ItemObject *self)
{
    SparkOffsets *offsets = &lbl_80421DA0;
    unsigned char *ctx = self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, lbl_806CF3E8);
        self->sprite.alpha = lbl_806D69A8;
        *(unsigned char **)(ctx + 0x4C) = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->state = 1;
        self->step = 0;
    case 1:
        HeldTick(self, ctx, offsets);
        break;
    case 2:
        fn_80112BE4(self, ctx);
        break;
    case 3:
        if (*(unsigned char **)(ctx + 0x4C)) {
            (*(unsigned char **)(ctx + 0x4C))[0xC9] = 1;
        }
        *(unsigned char **)(ctx + 0x4C) = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    if (FinalLapCoinJump_CheckActiveForObject(*(void **)(ctx + 0x98))) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    if (*(unsigned char **)(ctx + 0x4C)) {
        Vec pos;
        Vec3_Add_DestFirst(&pos, &self->position, &offsets->spark);
        if (self->sprite.animated) {
            Effect_SparkSpray_PlaceChildren(*(unsigned char **)(ctx + 0x4C), pos, self->scale * lbl_806CF3F0, self->sprite.alpha);
        } else {
            Effect_SparkSpray_PlaceChildren(*(unsigned char **)(ctx + 0x4C), pos, self->scale * lbl_806CF3F0, lbl_806D69A8);
        }
    }
    if (*(unsigned int *)(ctx + 0x4)) (*(unsigned int *)(ctx + 0x4))--;
    if (*(unsigned int *)(ctx + 0x8)) (*(unsigned int *)(ctx + 0x8))--;
    if (*(unsigned int *)(ctx + 0xC)) (*(unsigned int *)(ctx + 0xC))--;
    if (*(unsigned int *)(ctx + 0x10)) (*(unsigned int *)(ctx + 0x10))--;
}
