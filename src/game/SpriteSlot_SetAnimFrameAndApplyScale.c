/* SpriteSlot_SetAnimFrameAndApplyScale (0x800D657C): select an animation of
 * a sprite slot, clamp the requested frame to the animation's end, and push
 * the resulting frame to the model. The same body is inlined into
 * SpriteSlot_TickAnim (see SpriteSlot_TickAnim.c). */

#include "game/SpriteSlotAnim.h"

void SpriteSlot_SetAnimFrameAndApplyScale(SpriteSlot *slot, signed char anim, float frame)
{
    SpriteSlot_SetAnimFrame(slot, anim, frame);
}
