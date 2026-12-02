/* --- owned .rodata 0x80331BD8..0x80332038 (tools/own_data.py) --- */
#pragma force_active on
/* was a byte array; cut into strings, floats and small integers by value and at the offsets this unit uses
 * (tools/autodata_bytes.py). x_ members are bytes that fit
 * none of these and are still in the console's byte order if they are wider than a byte. */
typedef struct lbl_80331BD8_Pool {
    float f_000[255];
    char s_3FC[20];
    char s_410[28];
    char s_42C[28];
    char s_448[24];
} lbl_80331BD8_Pool;
const lbl_80331BD8_Pool lbl_80331BD8 = {
    { 1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    "item_center_joint",
    "item_left_reg_chn2_joint",
    "item_light_reg_chn3_joint",
    "item_tail_chn1_joint"
};
#pragma force_active reset
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void fn_8010F40C(ItemObject *self, ItemWorkCommon *sub);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *kart);
extern void Effect_FourSpark_Res65_68_Update(void *e);
extern unsigned char *DrawEffect_SpawnDirect(void (*cb)(void *));
extern void JointByName_GetWorldPosition(void *out, void *slot, const char *name);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, void *a, float b, float c, float d);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_SetJointScaleByName(void *slot, const char *name, float x, float y, float z);


static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_GrowScale(ItemObject *self, ItemWorkCommon *sub, float *k)
{
    sub->u14.f += 0.3f;
    if (5.0f < sub->u14.f) {
        sub->u14.f = 5.0f;
    }
    *k = 0.9f * *k + 0.1f;
    self->scale = *k * sub->u14.f;
}

static inline void Item_CheckOpenAnim(ItemObject *self)
{
    if (self->sprite.state == 1) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
    }
}

static inline void Item_TickFallFade(ItemObject *self, ItemWorkCommon *sub, Vec *g1, Vec *g2)
{
    float gy;

    switch (self->step) {
    case 0:
        *g1 = self->position;
        ItemObject_GetGroundTypeAt(g1, &sub->u18.f, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        sub->u1C.scaleRatio = self->scale / sub->u14.f;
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
    if (sub->u00.directHit != 0) {
        *g2 = self->position;
        if (ItemObject_GetGroundTypeAt(g2, &gy, 0)) {
            self->position.y = self->position.y + (gy - sub->u18.f);
            sub->u18.f = gy;
        }
    }
    Item_GrowScale(self, sub, &sub->u1C.scaleRatio);
}

void fn_8010FA60(ItemObject *self)
{
    const char *str = (const char *)&lbl_80331BD8;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    Vec c;
    Vec t;
    Vec f9b;
    Vec f9a;
    Vec f5b;
    Vec f5a;
    float s;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x71);
        self->hitPriority = 2;
        self->hitState = 0;
        sub->u14.f = 1.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        fn_8010F40C(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
                sub->u18.f = self->scale / sub->u14.f;
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                }
                {
    unsigned char *e;
    Vec snd;

    e = DrawEffect_SpawnDirect(Effect_FourSpark_Res65_68_Update);
    if (e != 0) {
        JointByName_GetWorldPosition(e + 0x8C, &self->sprite, str + 0x3FC);
        *(float *)(e + 0xB0) = self->scale;
        *(void **)(e + 0x11C) = sub->target;
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0xBB, &snd, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}
                break;
            }
            Item_CheckOpenAnim(self);
            c = sub->anchor;
            Vec3_AddNormalizedXZ(self, &sub->vel, &c);
            Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
            Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
            Item_GrowScale(self, sub, &sub->u18.f);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u18.f = 0.0f;
                sub->u1C.scaleRatio = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &sub->u18.f, sub->u1C.scaleRatio, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            Item_CheckOpenAnim(self);
            break;
        case 4:
            {
    unsigned char *e;
    Vec snd;

    e = DrawEffect_SpawnDirect(Effect_FourSpark_Res65_68_Update);
    if (e != 0) {
        JointByName_GetWorldPosition(e + 0x8C, &self->sprite, str + 0x3FC);
        *(float *)(e + 0xB0) = self->scale;
        *(void **)(e + 0x11C) = sub->target;
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0xBB, &snd, 0);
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
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                sub->u18.f = self->scale / sub->u14.f;
                self->step++;
            case 1:
                break;
            }
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            Item_GrowScale(self, sub, &sub->u18.f);
            Item_CheckOpenAnim(self);
            break;
        case 7:
            {
    unsigned char *e;
    Vec snd;

    e = DrawEffect_SpawnDirect(Effect_FourSpark_Res65_68_Update);
    if (e != 0) {
        JointByName_GetWorldPosition(e + 0x8C, &self->sprite, str + 0x3FC);
        *(float *)(e + 0xB0) = self->scale;
        *(void **)(e + 0x11C) = sub->target;
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0xBB, &snd, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}
            break;
        case 9:
            Item_TickFallFade(self, sub, &f9a, &f9b);
            break;
        case 5:
            Item_TickFallFade(self, sub, &f5a, &f5b);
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
    s = 1.0f / sub->u14.f;
    SpriteSlot_SetJointScaleByName(&self->sprite, str + 0x410, s, s, s);
    SpriteSlot_SetJointScaleByName(&self->sprite, str + 0x42C, s, s, s);
    SpriteSlot_SetJointScaleByName(&self->sprite, str + 0x448, s, s, s);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
