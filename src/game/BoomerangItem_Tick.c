/* --- owned .rodata 0x80330398..0x80330794 (tools/own_data.py) --- */
#pragma force_active on
/* was a byte array; cut into strings, floats and small integers by value and at the offsets this unit uses
 * (tools/autodata_bytes.py). x_ members are bytes that fit
 * none of these and are still in the console's byte order if they are wider than a byte. */
typedef struct BoomerangItem_Tick_rodata_80330398_Pool {
    float f_000[255];
} BoomerangItem_Tick_rodata_80330398_Pool;
const BoomerangItem_Tick_rodata_80330398_Pool BoomerangItem_Tick_rodata_80330398 = {
    { 1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f }
};
#pragma force_active reset
/* BoomerangItem_Tick (0x800FFBB8): per-frame tick of the boomerang item.
 * On spawn it allocates its partner object (kind 0x57) and splits the two
 * blade joints between them. State 1 is held/flying, state 2 fades it out
 * or tethers it back to the kart. Each frame the partner follows the
 * item's "boomerang" joint, scaled by the spin pace. */
#include "game/types/ItemObject.h"
#include "game/types/BoomerangWork.h"
#include "game/types/Vec.h"

#include "game/types/BoomerangWork.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void fn_800D748C(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void Boomerang_LaunchAndTickStateMachine(ItemObject *self, BoomerangWork *w);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyRotX(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float a);
extern void Matrix4_PreMultiplyRotZ(float dst[4][4], float src[4][4], float a);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(void *out, void *slot, const char *name);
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

void BoomerangItem_Tick(ItemObject *self)
{
    const char *base = (const char *)&BoomerangItem_Tick_rodata_80330398;
    BoomerangWork *w = (BoomerangWork *)(self->work);
    float m[4][4];

    switch (self->state) {
    case 0:
        w->spawned = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x55);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, base + 0x41C, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, base + 0x42C, 0x10, 1);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->thrown = 1;
        self->sprite.flags = 4;
        self->hitPriority = 4;
        self->hitState = 0;
        w->sub = ItemObject_AllocFromPool(fn_800D748C);
        if (w->sub != 0) {
            w->sub->work[0xF0] = w->shellColor;
            w->sub->work[0x90] = 1;
            w->sub->kind = 0x57;
            w->sub->parent = self;
            SpriteSlot_InitNonLoop(&w->sub->sprite, 0x56);
            SpriteSlot_SetJointVisibilityByName(&w->sub->sprite, base + 0x41C, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&w->sub->sprite, base + 0x42C, 0x10, 0);
            *(void **)(w->sub->work + 0x94) = w->owner;
            *(void **)(w->sub->work + 0x98) = w->driver;
            w->sub->hitPriority = 4;
            w->sub->hitState = 0;
        }
        w->pace = 1.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        Boomerang_LaunchAndTickStateMachine(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 4:
            switch (self->step) {
            case 0:
                if (self->mode != 5) {
                    w->timers[0] = 10;
                } else {
                    w->timers[0] = 0;
                }
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
                self->step++;
            case 1:
                break;
            }
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 4.5f);
            break;
        case 9:
            switch (self->step) {
            case 0:
                if (self->mode != 5) {
                    w->timers[0] = 10;
                } else {
                    w->timers[0] = 0;
                }
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
                self->step++;
            case 1:
                break;
            }
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 4.5f);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->tether = 0.0f;
                w->tetherScale = self->scale;
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &w->tether, w->tetherScale, 0.0f, 0.0f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            switch (self->step) {
            case 0:
                if (self->mode != 5) {
                    w->timers[0] = 10;
                } else {
                    w->timers[0] = 0;
                }
                if (w->sub != 0) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&w->sub->sprite, 0, 0.0f);
                }
                w->pace = 1.0f;
                self->step++;
            case 1:
                break;
            }
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                }
            }
            if (self->mode != 5) {
                self->velocity.y += -0.1f;
            }
            Item_DecayVelocityScalar(self, 4.5f);
            break;
        }
        break;
    case 3:
        SpriteSlot_Container_Free(w->sub);
        w->sub = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->thrown != 0) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(m, m, self->scale);
        Matrix4_PreMultiplyRotZ(m, m, self->rotation.z);
        Matrix4_PreMultiplyRotX(m, m, self->rotation.x);
        Matrix4_PreMultiplyRotY(m, m, self->rotation.y);
        Mtx44_Translate(m, m, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    SpriteSlot_TickAnim(&self->sprite);
    if (w->sub != 0) {
        JointByName_GetWorldPosition(&w->sub->position, &self->sprite, base + 0x440);
        w->sub->scale = self->scale * w->pace;
        w->sub->sprite.alpha = self->sprite.alpha;
        w->sub->sprite.animated = self->sprite.animated;
        SpriteSlot_SetTransform(&w->sub->sprite, w->sub->position, w->sub->rotation, w->sub->scale);
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
