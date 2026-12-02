/* ItemObject_Tick_Kind40_Enraku (0x800F0EE0): per-frame tick of the
 * Enraku item. State 1 is held/flying, state 2 dispatches on how it left
 * the flying state: most endings drop a shell object (alias 0x65) and fade
 * out, others tether it back to the kart or orbit the hit kart. Its smoke
 * cloud effect follows the item's "enraku_smoke" joint. */
#include "game/types/ItemObject.h"
#include "game/types/EnrakuWork.h"
#include "game/types/Vec.h"

#include "game/types/EnrakuWork.h"

extern const char lbl_8032F530[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Enraku_State1_Held(ItemObject *self, EnrakuWork *w);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_Scale(void *out, void *in, float s);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern float BuildOrientationFromYaw(float yaw);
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
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(void *out, void *slot, const char *name);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Effect_SmokeCloud_DriveSubslots(unsigned char *e, Vec pos, Vec dir, float alpha);


static inline void Enraku_KillSmoke(EnrakuWork *w)
{
    if (w->eff != 0) {
        w->eff[0xC9] = 1;
    }
    w->eff = 0;
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_Kind40_Enraku(ItemObject *self)
{
    EnrakuWork *w = (EnrakuWork *)(self->work);
    unsigned char *o;
    Vec jp;
    Vec d;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x44);
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Enraku_State1_Held(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(&self->velocity, &self->velocity, 0.5f);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->tether = 0.0f;
                w->tetherScale = self->scale;
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &w->tether, w->tetherScale, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(&self->velocity, &self->velocity, 0.5f);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                Enraku_KillSmoke(w);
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
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(&self->velocity, &self->velocity, 0.5f);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 8:
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(&self->velocity, &self->velocity, 0.5f);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            switch (self->step) {
            case 0:
                w->timers[0] = 10;
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            self->velocity.y += -0.1f;
            self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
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
            switch (self->step) {
            case 0:
                o = ItemObject_SpawnWithAlias(0x65, 0xFF);
                if (o != 0) {
                    o[0x1DC] = w->shellColor;
                    *(int *)(o + 0x1E0) = w->shellTimer;
                    Vec3_Copy(o + 0xA0, &self->position);
                    Vec3_Copy(o + 0xB8, &self->velocity);
                    *(void **)(o + 0x180) = w->owner;
                    *(void **)(o + 0x184) = w->driver;
                }
                Enraku_KillSmoke(w);
                self->step++;
            case 1:
                break;
            }
            Vec3_Scale(&self->velocity, &self->velocity, 0.5f);
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        }
        break;
    case 3:
        Enraku_KillSmoke(w);
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    if (w->eff != 0) {
        JointByName_GetWorldPosition(&jp, &self->sprite, lbl_8032F530);
        Vec3_Subtract_DestFirst(&d, &jp, &self->position);
        Vec3_Scale(&d, &d, 1.0f / Vec3_Magnitude_Wrapper(&d));
        if (self->sprite.animated) {
            Effect_SmokeCloud_DriveSubslots(w->eff, jp, d, self->sprite.alpha);
        } else {
            Effect_SmokeCloud_DriveSubslots(w->eff, jp, d, 0.0f);
        }
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
