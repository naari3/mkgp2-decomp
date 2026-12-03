#include "game/types/ItemObject.h"
#include "game/types/BobItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *sub);
extern void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *sub);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern double sin(double);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_NiseMarioCoin(ItemObject *self)
{
    BobItemWork *sub = (BobItemWork *)self->work;
    Vec pos;
    Vec rot;
    unsigned char *o;
    float s;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x82);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_NiseMarioCoin_Held(self, sub);
            break;
        case 1:
            Item_NiseMarioCoin_FloatSine(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            o = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 0.8f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            Item_DecayVelocityScalar(self, 0.8f);
            s = sin(0.017453289f * (7.2e+02f * sub->phase));
            self->position.y = self->position.y - (5.0f * s + 5.0f);
            sub->phase += 0.004166667f;
            if (1.0f <= sub->phase) {
                sub->phase = 0.0f;
            }
            s = sin(0.017453289f * (7.2e+02f * sub->phase));
            self->position.y = self->position.y + (5.0f * s + 5.0f);
            s = sin(0.017453289f * (3.6e+02f * sub->phase));
            self->rotation.y = 0.2f * s + self->rotation.y;
            if (self->rotation.y < 6.283184f) {
                self->rotation.y += 6.283184f;
            }
            if (6.283184f <= self->rotation.y) {
                self->rotation.y -= 6.283184f;
            }
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
