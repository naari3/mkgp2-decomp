#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void Effect_KartAttach_Res59_Update(void);
extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern unsigned char lbl_806CF3E0[4];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_KannsyakuDama_PieceTick(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    Vec se0;
    Vec se4;
    unsigned char *e;
    int cb;

    switch (self->state) {
    case 0:
        self->kind = 0x69;
        SpriteSlot_InitNonLoop(&self->sprite, lbl_806CF3E0[self->variant]);
        sub->active = 1;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_KannsyakuDama_PieceFlight(self, sub);
        break;
    case 2:
        switch (cb = (signed char)self->mode) {
        case 0:
            se0 = self->position;
            SoundMgr_PlaySE_Positional(0x94, &se0, 0);
            e = DrawEffect_SpawnDirect(Effect_KartAttach_Res59_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                *(int *)(e + 0x11C) = (int)sub->target;
                if (self->mode == 0) {
                    *(int *)(e + 0x10) = 1;
                }
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u14.tether = 0.0f;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.0f, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            se4 = self->position;
            SoundMgr_PlaySE_Positional(0x94, &se4, 0);
            e = DrawEffect_SpawnDirect(Effect_KartAttach_Res59_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                *(int *)(e + 0x11C) = (int)sub->target;
                if (self->mode == 0) {
                    *(int *)(e + 0x10) = 1;
                }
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
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.0f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            switch (self->step) {
            case 0:
                if (cb != 5) {
                    sub->timers[0] = 10;
                } else {
                    sub->timers[0] = 0;
                }
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                self->sprite.alpha = self->sprite.alpha - 0.05f;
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
            Item_DecayVelocityScalar(self, 2.0f);
            break;
        case 5:
            switch (self->step) {
            case 0:
                if (cb != 5) {
                    sub->timers[0] = 10;
                } else {
                    sub->timers[0] = 0;
                }
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                self->sprite.alpha = self->sprite.alpha - 0.05f;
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
            Item_DecayVelocityScalar(self, 2.0f);
            break;
        }
        break;
    case 3:
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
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
