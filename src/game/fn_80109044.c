#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern unsigned char *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void fn_80108B04(void);
extern unsigned char *ItemObject_AllocFromPool(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern char lbl_80331628[];
extern const float lbl_806D6718;
extern const float lbl_806D6740;
extern const float lbl_806D672C;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void fn_80109044(ItemObject *self)
{
    Vec pos;
    Vec rot;
    int i;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x62);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331628, 0x10, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D6718;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, lbl_806D6718);
        SpriteSlot_SetScale(&self->sprite, lbl_806D6718);
        *(unsigned char **)(self->work + 0x5C) = ItemObject_AllocGabyou();
        if (*(unsigned char **)(self->work + 0x5C)) {
            *(int *)(*(unsigned char **)(self->work + 0x5C) + 0x10) = 1;
        }
        self->state = 1;
        self->step = 0;
    case 1:
        Item_RenderFlyingFromKart(self, *(void **)(self->work + 0x5C), 1, lbl_806D6740, lbl_806D6718, lbl_806D672C);
        if (*(unsigned char **)(self->work + 0x5C)) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, *(float *)(*(unsigned char **)(self->work + 0x5C) + 0x20));
        }
        if (FinalLapCoinJump_CheckActiveForObject(*(void **)(self->work + 0x98))) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (*(signed char *)(self->work + 0xA0)) {
            self->sprite.animated = 1;
            if (*(char *)(self->work + 0xA0) == 1) {
                for (i = 0; i < 5; i++) {
                    o = ItemObject_AllocFromPool(fn_80108B04);
                    if (o) {
                        *(int *)(o + 0x10) = (signed char)i;
                        o[0x1DC] = self->work[0xF0];
                        *(int *)(o + 0x1E0) = *(int *)(self->work + 0xF4);
                        *(int *)(o + 0x180) = *(int *)(self->work + 0x94);
                        *(int *)(o + 0x184) = *(int *)(self->work + 0x98);
                        Vec3_Copy(o + 0x190, self->work + 0xA4);
                    }
                }
            }
            SpriteSlot_Container_Free(*(void **)(self->work + 0x5C));
            *(void **)(self->work + 0x5C) = 0;
            self->work[0xA0] = 0;
            self->sprite.animated = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(self->work + 0x4));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x8));
    ItemObject_TickTimer((unsigned int *)(self->work + 0xC));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x10));
}
