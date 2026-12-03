#include "game/types/ItemObject.h"
#include "game/types/StickyItemWork.h"
#include "game/types/Vec.h"

typedef struct WaraiBukuroScaleKeys {
    float t[9];
    float v[9];
} WaraiBukuroScaleKeys;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_WaraiBukuro_HeldThrown(ItemObject *self, StickyItemWork *w);
extern void Item_WaraiBukuro_ClingToKart(ItemObject *self, StickyItemWork *w);
extern void Item_WaraiBukuro_SettleOnGround(ItemObject *self, StickyItemWork *w);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

extern void SpriteSlot_SetJointScaleByName(void *slot, const unsigned char *name, float x, float y, float z);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const unsigned char *name);
#ifdef __MWERKS__
extern void VfxLaugh_Tick(void *e, Vec pos, unsigned char visible, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxLaugh_Tick(void *, Vec *, unsigned char, float, float);
static inline void VfxLaugh_Tick_ByValue(void *e, Vec pos, unsigned char visible, float scale, float alpha) { VfxLaugh_Tick(e, &pos, visible, scale, alpha); }
#define VfxLaugh_Tick VfxLaugh_Tick_ByValue
#endif

extern unsigned char lbl_803311D0[];
extern WaraiBukuroScaleKeys g_waraiBukuroScaleKeys[2];


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_WaraiBukuro(ItemObject *self)
{
    unsigned char *base = lbl_803311D0;
    StickyItemWork *w = (StickyItemWork *)self->work;
    Vec scale;
    Vec jp;
    WaraiBukuroScaleKeys *key;
    float *out;
    float x;
    float t0, v0, t1, v1;
    unsigned char vis;
    int i;
    int j;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x5D);
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_WaraiBukuro_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_WaraiBukuro_ClingToKart(self, w);
            break;
        case 1:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u14.tether = 0.0f;
                w->u18.tetherScale = self->scale;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.087266445f, 0.087266445f, self, &w->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->offset, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.0f);
            if (Item_OrbitAnchorKart(self, &w->offset, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 9:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 5:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    scale = *(Vec *)(base + 0x3FC);
    if (self->sprite.anim == 1) {
        x = 680.0f + self->sprite.frame;
        for (i = 0; i < 2; i++) {
            key = &g_waraiBukuroScaleKeys[i];
            out = &(&scale.x)[i];
            for (j = 0; j < 8; j++) {
                t0 = key->t[j];
                v0 = key->v[j];
                t1 = key->t[j + 1];
                v1 = key->v[j + 1];
                if (t0 <= x && x <= t1) {
                    *out = (x - t0) * ((v1 - v0) / (t1 - t0)) + v0;
                }
            }
        }
    }
    SpriteSlot_SetJointScaleByName(&self->sprite, base + 0x414, scale.x, scale.y, scale.z);
    SpriteSlot_TickAnim(&self->sprite);
    if (w->fx != 0) {
        JointByName_GetWorldPosition(&jp, &self->sprite, base + 0x424);
        if (self->sprite.anim == 2 || self->sprite.anim == 3) {
            vis = self->sprite.animated;
        } else {
            vis = 0;
        }
        VfxLaugh_Tick(w->fx, jp, vis, self->scale, self->sprite.alpha);
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
