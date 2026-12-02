/* ItemObject_Tick_Kind2b_Teresa (0x800E4760): Teresa (Boo) item. State 1
 * runs the hold/throw/homing logic (ItemObject_Teresa_GrabAndArc_Sub);
 * state 2 plays the ending picked by the end code in mode: track the
 * robbed kart, burst into pieces, tether back to the owner, orbit the kart
 * or fade away. */
#include "game/types/ItemObject.h"
#include "game/types/TeresaWork.h"
#include "game/types/Vec.h"

extern const char lbl_8032E630[];
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void ItemObject_Teresa_GrabAndArc_Sub(ItemObject *self, TeresaWork *sub);
extern void ItemObject_Teresa_TrackToKart_Sub(ItemObject *self, TeresaWork *sub);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_ExplosionPiece_Update(unsigned char *self);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(Vec *out, const Vec *in, float angle);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void Vec3_Add_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void Vec3_Scale(Vec *out, const Vec *in, float s);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Teresa_Burst(ItemObject *self, TeresaWork *sub)
{
    Vec jpos;
    Vec se;
    unsigned char *e;
    int i;

    JointByName_GetWorldPosition(&jpos, &self->sprite, lbl_8032E630);
    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy((Vec *)(e + 0x8C), &jpos);
            GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 2;
            e[0x192] = 1;
            *(void **)(e + 0x11C) = sub->target;
            GetSpawnPosition((Vec *)(e + 0x120), 1.0f, 1.0f, 1.0f);
            e[0x193] = 1;
        }
    }
    se = self->position;
    SoundMgr_PlaySE_Positional(0x87, &se, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void Teresa_Fade(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timers[0] = 40;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    Vec3_Scale(&self->velocity, &self->velocity, 0.9f);
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
        }
    }
}

void ItemObject_Tick_Kind2b_Teresa(ItemObject *self)
{
    TeresaWork *sub = (TeresaWork *)self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2B);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        ItemObject_Teresa_GrabAndArc_Sub(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            ItemObject_Teresa_TrackToKart_Sub(self, sub);
            break;
        case 1:
            Teresa_Burst(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                sub->u14.groundY = 0.0f;
                sub->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &sub->u14.groundY, sub->tetherScale, 0.087266445f, 0.087266445f) != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Teresa_Burst(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.26179934f) != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Teresa_Burst(self, sub);
            break;
        case 9:
            Teresa_Fade(self, sub);
            break;
        case 5:
            Teresa_Fade(self, sub);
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
    Timer_Tick(&sub->timers[0]);
    Timer_Tick(&sub->timers[1]);
    Timer_Tick(&sub->timers[2]);
    Timer_Tick(&sub->timers[3]);
}
