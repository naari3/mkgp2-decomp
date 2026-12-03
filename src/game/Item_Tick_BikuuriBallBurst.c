#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Effect_DustBurst4_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, int b);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float lbl_806D66E0;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_BikuuriBallBurst(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    unsigned char *e;
    Vec pos;
    int hit;

    switch (self->state) {
    case 0:
        self->scale = lbl_806D66E0;
        w->timers[0] = 10;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        e = DrawEffect_SpawnDirect(Effect_DustBurst4_Update);
        if (e) {
            Vec3_Copy(e + 0x8C, &self->position);
        }
        pos = self->position;
        SoundMgr_PlaySE_Positional(0xC4, &pos, 0);
        self->state = 1;
        self->step = 0;
    case 1:
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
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
