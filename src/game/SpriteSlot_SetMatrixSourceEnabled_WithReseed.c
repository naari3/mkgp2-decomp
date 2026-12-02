/* Reseed through the same animation setter used by SpriteSlot_TickAnim. */
#include "game/SpriteSlotAnim.h"

extern void Object_BindMatrixSource(void *, void *, int);
extern void Object_ClearAnimBinding(void *);
#pragma exceptions on
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(SpriteSlot *slot, signed char enabled)
{
    if (enabled) Object_BindMatrixSource(slot->object, slot->matrix, 0);
    else Object_ClearAnimBinding(slot->object);
    SpriteSlot_SetAnimFrame(slot, slot->anim, slot->frame);
}
#pragma exceptions reset
