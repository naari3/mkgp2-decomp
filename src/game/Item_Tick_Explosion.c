#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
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

void Item_Tick_Explosion(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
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
            w->timers[0] = 1;
        } else {
            w->timers[0] = 0;
        }
        w->fx = DrawEffect_SpawnDirect(Effect_Explosion_Compound_Update);
        if (w->fx) {
            Vec3_Copy(w->fx + 0x8C, &self->position);
            if (self->kind == 0x63) {
                *(float *)(w->fx + 0xB0) = lbl_806D66E4;
            } else {
                *(float *)(w->fx + 0xB0) = lbl_806D6710;
            }
            if (self->kind == 0x63) {
                (w->fx)[0x190] = 0;
            } else {
                (w->fx)[0x190] = 1;
            }
        }
        pos = self->position;
        SoundMgr_PlaySE_Positional(0x60, &pos, 0);
        self->state = 1;
        self->step = 0;
    case 1:
        if (self->kind == 0x63 && w->timers[0] != 0) {
            Item_PropagateHitToDriversInRadius(self, 0);
        }
        if (w->timers[0] == 0) {
            if (w->fx) {
                (w->fx)[0xC9] = 1;
            }
            w->fx = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}
