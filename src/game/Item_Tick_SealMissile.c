#include "game/types/ItemObject.h"
#include "game/types/SealMissileWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *w);
extern void Item_SealMissile_ClampOn59(ItemObject *self, SealMissileWork *w);
extern void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *w);
extern void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *w);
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


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_SealMissile(ItemObject *self)
{
    SealMissileWork *w = (SealMissileWork *)self->work;

    switch (self->state) {
    case 0:
        if (self->kind == 0x59) {
            SpriteSlot_InitNonLoop(&self->sprite, 0x58);
        } else {
            SpriteSlot_InitNonLoop(&self->sprite, 0x59);
        }
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_SealMissile_Flight(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            if (self->kind == 0x59) {
                Item_SealMissile_ClampOn59(self, w);
            } else {
                Item_SealMissile_ClampOn(self, w);
            }
            break;
        case 1:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u14.tether = 0.0f;
                w->u18.tetherScale = self->scale;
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
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            if (self->kind == 0x59) {
                Item_DecayVelocityScalar(self, 2.0f);
            } else {
                Item_DecayVelocityScalar(self, 1.5f);
            }
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 9:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 5:
            Item_SealMissile_BounceSettle(self, w);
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
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
