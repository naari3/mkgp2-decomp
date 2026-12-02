#include "game/types/ItemObject.h"
#include "game/types/CloudItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void fn_8010CC40(ItemObject *self, CloudItemWork *sub);
extern void fn_8010C110(ItemObject *self, CloudItemWork *sub);
extern void fn_8010BF20(ItemObject *self, CloudItemWork *sub);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, void *a, float b, float c, float d);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void VfxEffect_UpdateChildPosScaleAlpha_Helper(void *e, Vec *pos, float scale, float alpha);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void VfxEffect_UpdateChildPosScaleAlpha_Helper(void *, float, float, Vec *);
static inline void VfxEffect_UpdateChildPosScaleAlpha_Helper_Reordered(void *e, Vec *pos, float scale, float alpha) { VfxEffect_UpdateChildPosScaleAlpha_Helper(e, scale, alpha, pos); }
#define VfxEffect_UpdateChildPosScaleAlpha_Helper VfxEffect_UpdateChildPosScaleAlpha_Helper_Reordered
#endif
extern void VfxEffect_UpdateChildVisScale_Helper(void *e, Vec *pos, float scale, float alpha);

extern const char lbl_80331698[];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_TickFallFade(ItemObject *self, CloudItemWork *sub)
{
    Vec g1;
    Vec g2;
    float gy;

    switch (self->step) {
    case 0:
        g1 = self->position;
        ItemObject_GetGroundTypeAt(&g1, &sub->u14.grow, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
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
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    g2 = self->position;
    if (ItemObject_GetGroundTypeAt(&g2, &gy, 0)) {
        self->position.y = self->position.y + (gy - sub->u14.grow);
        sub->u14.grow = gy;
    }
    Item_DecayVelocityScalar(self, 3.0f);
}

void fn_8010D270(ItemObject *self)
{
    const char *str = lbl_80331698;
    CloudItemWork *sub = (CloudItemWork *)self->work;
    Vec jp;
    Vec pos;
    Vec rot;
    Vec c1;
    Vec c2;
    Vec c3;
    Vec c4;
    Vec c5;
    Vec c6;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x71:
            SpriteSlot_InitNonLoop(&self->sprite, 0x6C);
            break;
        case 0x72:
            SpriteSlot_InitNonLoop(&self->sprite, 0x6D);
            break;
        case 0x73:
            SpriteSlot_InitNonLoop(&self->sprite, 0x6E);
            break;
        }
        self->sprite.flags = 4;
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        fn_8010CC40(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            fn_8010C110(self, sub);
            break;
        case 1:
            fn_8010BF20(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            switch (self->step) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u14.grow = 0.0f;
                sub->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &sub->u14.grow, sub->tetherScale, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            fn_8010BF20(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 6:
            switch (self->step) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->offset, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 3.0f);
            if (Item_OrbitAnchorKart(self, &sub->offset, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            fn_8010BF20(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            Item_TickFallFade(self, sub);
            break;
        case 5:
            Item_TickFallFade(self, sub);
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
    SpriteSlot_TickAnim(&self->sprite);
    if (sub->fx) {
        switch (self->kind) {
        case 0x71:
            JointByName_GetWorldPosition(&jp, &self->sprite, str + 0x484);
            jp.y -= 2.0f;
            if (self->sprite.animated != 0) {
                c1 = jp;
                VfxEffect_UpdateChildPosScaleAlpha_Helper(sub->fx, &c1, self->scale,
                                                          self->sprite.alpha);
            } else {
                c2 = jp;
                VfxEffect_UpdateChildPosScaleAlpha_Helper(sub->fx, &c2, self->scale,
                                                          0.0f);
            }
            break;
        case 0x72:
            JointByName_GetWorldPosition(&jp, &self->sprite, str + 0x4A0);
            jp.y -= 6.0f;
            if (self->sprite.animated != 0) {
                c3 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c3, self->scale,
                                                     self->sprite.alpha);
            } else {
                c4 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c4, self->scale,
                                                     0.0f);
            }
            break;
        case 0x73:
            JointByName_GetWorldPosition(&jp, &self->sprite, str + 0x4BC);
            jp.y -= 5.0f;
            if (self->sprite.animated != 0) {
                c5 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c5, self->scale,
                                                     self->sprite.alpha);
            } else {
                c6 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c6, self->scale,
                                                     0.0f);
            }
            break;
        }
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
