/* Advance a sprite slot through its model animation and apply the frame. */
#include "game/SpriteSlotAnim.h"

extern void Object_SetField8_10_14(void *m, float a, float b, float c);
extern void clNormal3D_Exec(void *m);
extern void Object_DriveAnimMatrix(void *m);

static inline void SpriteSlot_UpdateAnim(SpriteSlot *slot)
{
    SpriteAnimEntry *e;
    float len;

    if (slot->object == 0) {
        return;
    }
    e = SpriteSlot_GetAnim(slot);
    switch (slot->state) {
    case 0:
        slot->frame += slot->speed;
        len = e->end - e->start;
        if (slot->frame < 0.0f) {
            if (e->loop == 0) {
                slot->frame += len;
            } else {
                slot->frame = 0.0f;
            }
        }
        if (len <= slot->frame) {
            slot->frame = len;
            if (e->loop == 0) {
                slot->state = 2;
            } else {
                slot->state = 1;
            }
        }
        break;
    case 2:
        SpriteSlot_SetAnimFrame(slot, slot->anim, 0.0f);
        break;
    }
    if (slot->animated) {
        Object_SetField8_10_14(slot->object, e->start + slot->frame, 0.0f,
                               e->start + slot->frame);
        clNormal3D_Exec(slot->object);
    }
}

void SpriteSlot_TickAnim(SpriteSlot *slot)
{
    if (slot->object == 0) {
        return;
    }
    SpriteSlot_UpdateAnim(slot);
    if (slot->animated) {
        Object_DriveAnimMatrix(slot->object);
    }
}
