#include "game/types/ItemObject.h"
#include "game/types/OrbitItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Item_NezumiBakudan_CircleOnGround(ItemObject *self, OrbitItemWork *w);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(void *e, Vec pos, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(void *, Vec *, float, float);
static inline void VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue(void *e, Vec pos, float a, float b) { VfxEffect_UpdateTwoChildSpinAndSound_Helper(e, &pos, a, b); }
#define VfxEffect_UpdateTwoChildSpinAndSound_Helper VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue
#endif
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void Effect_Burst_Res8F_Update(void *e);
extern char lbl_803324C0[];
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

void Item_Tick_NezumiBakudan(ItemObject *self)
{
    OrbitItemWork *sub = (OrbitItemWork *)self->work;
    unsigned char *o;
    Vec wp;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x8F);
        self->sprite.flags = 4;
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(0.5f, 2.0943947f, 1.0f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    sub->launch = 0;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub->launch = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    break;
                }
                break;
            }
            break;
        case 1:
            Item_NezumiBakudan_CircleOnGround(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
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
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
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
            Item_DecayVelocityScalar(self, 3.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    case 3:
        if (sub->fx) {
            (sub->fx)[0xC9] = 1;
        }
        sub->fx = 0;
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
        JointByName_GetWorldPosition(&wp, &self->sprite, lbl_803324C0);
        VfxEffect_UpdateTwoChildSpinAndSound_Helper(sub->fx, wp, self->scale, self->sprite.alpha);
        o = DrawEffect_SpawnDirect(Effect_Burst_Res8F_Update);
        Vec3_Copy(o + 0x8C, &wp);
        Effect_Burst_Res8F_Update(o);
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
