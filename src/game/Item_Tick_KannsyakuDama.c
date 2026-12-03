#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern unsigned char *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_KannsyakuDama_PieceTick(void);
extern unsigned char *ItemObject_AllocFromPool(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern void SpriteSlot_Container_Free(void *self);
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

void Item_Tick_KannsyakuDama(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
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
        w->child = ItemObject_AllocGabyou();
        if (w->child) {
            *(int *)(w->child + 0x10) = 1;
        }
        self->state = 1;
        self->step = 0;
    case 1:
        Item_RenderFlyingFromKart(self, w->child, 1, lbl_806D6740, lbl_806D6718, lbl_806D672C);
        if (w->child) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, *(float *)(w->child + 0x20));
        }
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (w->launch) {
            self->sprite.animated = 1;
            if (w->launch == 1) {
                for (i = 0; i < 5; i++) {
                    o = ItemObject_AllocFromPool(Item_KannsyakuDama_PieceTick);
                    if (o) {
                        *(int *)(o + 0x10) = (signed char)i;
                        o[0x1DC] = w->aliased;
                        *(int *)(o + 0x1E0) = w->aliasKind;
                        *(int *)(o + 0x180) = (int)w->owner;
                        *(int *)(o + 0x184) = (int)w->driver;
                        Vec3_Copy(o + 0x190, &w->dir);
                    }
                }
            }
            SpriteSlot_Container_Free(w->child);
            w->child = 0;
            w->launch = 0;
            self->sprite.animated = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}
