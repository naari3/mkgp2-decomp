#include "game/types/ISESlot.h"
/*
 * ISESlot_StopEffect @ 0x80049AFC (size 0x44).
 *
 * Standalone TU because dtk reversed-extab group
 * `auto_ISESlot_StopEffect_text` is a 1-function bundle distinct from
 * `auto_03_80049B40_text` (which holds ISESlot_StartCleanup /
 * ISESlot_IsActive in src/sound/ISESlot.c).
 *
 * The pending handle stored at +0x18 is forwarded to ItemObject_SetByteAt0xEC along
 * with the caller-supplied (idx, value) pair (passed transparently in
 * r4/r5 — target codegen never touches them, so we model the function
 * as a 3-arg pass-through).
 *
 * Layout (opaque ISESlot block):
 *   +0x04 : u8   active flag
 *   +0x18 : void * pending effect handle (consumed by ItemObject_SetByteAt0xEC)
 */

extern void ItemObject_SetByteAt0xEC(void *handle, int idx, unsigned char value);

#pragma exceptions on
int ISESlot_StopEffect(ISESlot *self, int idx, unsigned char value) {
    void *handle;
    if (self->active == 0) {
        return 0;
    }
    handle = self->item;
    if (handle != 0) {
        ItemObject_SetByteAt0xEC(handle, idx, value);
    }
    return 1;
}
#pragma exceptions reset
