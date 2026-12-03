#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *w);
extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_Scale(float s, void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern float BuildOrientationFromYaw(float yaw);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif


static inline void Item80100828_SpawnAndFade(ItemObject *self, ItemWorkCommon *w)
{
    unsigned char *p;

    switch (self->step) {
    case 0:
        p = ItemObject_SpawnWithAlias(0x66, 0xFF);
        if (p != 0) {
            p[0x1DC] = w->aliased;
            *(unsigned int *)(p + 0x1E0) = (unsigned int)w->aliasKind;
            Vec3_Copy(p + 0xA0, &self->position);
            Vec3_Copy(p + 0xB8, &self->velocity);
            *(unsigned int *)(p + 0x180) = (unsigned int)w->owner;
            *(unsigned int *)(p + 0x184) = (unsigned int)w->driver;
        }
        self->step++;
    case 1:
        break;
    }
    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
    self->sprite.alpha -= 0.1f;
    if (self->sprite.alpha < 0.0f) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_KinokoNoKona(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x57);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 8, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_KinokoNoKona_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item80100828_SpawnAndFade(self, w);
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
            Item80100828_SpawnAndFade(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item80100828_SpawnAndFade(self, w);
            break;
        case 8:
            Item80100828_SpawnAndFade(self, w);
            break;
        case 9:
            switch (self->step) {
            case 0:
                w->timers[0] = 10;
                self->step++;
            case 1:
                break;
            }
            self->velocity.y += -0.1f;
            self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
            Item_DecayVelocityScalar(self, 2.0f);
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
            }
            break;
        case 5:
            Item80100828_SpawnAndFade(self, w);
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
