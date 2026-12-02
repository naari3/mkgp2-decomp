#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void Effect_Explosion_Compound_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern void Item_PropagateHitToDriversInRadius(ItemObject *self, int a);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float lbl_806D6708;
extern float lbl_806D670C;
extern float lbl_806D66E4;
extern float lbl_806D6710;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void fn_8010829C(ItemObject *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        self->sprite.cls = 0x9B;
        if (self->kind == 0x63) {
            self->scale = lbl_806D6708;
        } else {
            self->scale = lbl_806D670C;
        }
        if (self->kind == 0x63) {
            *(unsigned int *)(self->work + 0x4) = 1;
        } else {
            *(unsigned int *)(self->work + 0x4) = 0;
        }
        *(unsigned char **)(self->work + 0x4C) = DrawEffect_SpawnDirect(Effect_Explosion_Compound_Update);
        if (*(unsigned char **)(self->work + 0x4C)) {
            Vec3_Copy(*(unsigned char **)(self->work + 0x4C) + 0x8C, &self->position);
            if (self->kind == 0x63) {
                *(float *)(*(unsigned char **)(self->work + 0x4C) + 0xB0) = lbl_806D66E4;
            } else {
                *(float *)(*(unsigned char **)(self->work + 0x4C) + 0xB0) = lbl_806D6710;
            }
            if (self->kind == 0x63) {
                (*(unsigned char **)(self->work + 0x4C))[0x190] = 0;
            } else {
                (*(unsigned char **)(self->work + 0x4C))[0x190] = 1;
            }
        }
        pos = self->position;
        SoundMgr_PlaySE_Positional(0x60, &pos, 0);
        self->state = 1;
        self->step = 0;
    case 1:
        if (self->kind == 0x63 && *(unsigned int *)(self->work + 0x4) != 0) {
            Item_PropagateHitToDriversInRadius(self, 0);
        }
        if (*(unsigned int *)(self->work + 0x4) == 0) {
            if (*(unsigned char **)(self->work + 0x4C)) {
                (*(unsigned char **)(self->work + 0x4C))[0xC9] = 1;
            }
            *(unsigned char **)(self->work + 0x4C) = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    ItemObject_TickTimer((unsigned int *)(self->work + 0x4));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x8));
    ItemObject_TickTimer((unsigned int *)(self->work + 0xC));
    ItemObject_TickTimer((unsigned int *)(self->work + 0x10));
}
