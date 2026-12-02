#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern const float lbl_806D5078; /* pi/12 */

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Vec3_Subtract_DestFirst(float *dst, const float *a, const float *b);
extern void Vec3_Add_DestFirst(float *dst, const float *a, const float *b);
extern int Item_OrbitAnchorKart(ItemObject *self, float *offset, unsigned int timer, float a, float b);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void CourseInteractMover_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x96);
        Vec3_Subtract_DestFirst(&w->anchor.x, &self->position.x,
                                (float *)(&self->hitBy->position));
        self->state++;
        break;
    case 1:
        break;
    }
    if (Item_OrbitAnchorKart(self, &w->anchor.x, w->timers[0], lbl_806D5078, lbl_806D5078)) {
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position.x, &self->position.x, &self->velocity.x);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}
