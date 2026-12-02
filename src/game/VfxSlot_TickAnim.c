#include "game/ItemModelTables.h"
#include "game/types/VfxSlot.h"

extern void cLNormal3DWrap_Slot_AdvanceAnimFrame(void *);
extern void cLNormal3DWrap_Slot_SetAnimFrame(void *, float);
extern void cLNormal3DWrap_Slot_SetAnimSpeed(void *, float);

/* Same guarded operation as VfxSlot_SetAnimFrame. */
static inline void SetAnimFrame(VfxSlot *self, float frame)
{
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = frame;
    }
}

#pragma exceptions on
void VfxSlot_TickAnim(VfxSlot *self, int update)
{
    if (self->slot != 0) {
        switch (lbl_8041BC00[(unsigned char)self->resource].mode) {
        case 0:
            if (update && self->visible)
                cLNormal3DWrap_Slot_AdvanceAnimFrame(self->slot);
            break;
        case 1:
            switch ((signed char)self->animDone) {
            case 0:
                self->animFrame += self->scale;
                if (lbl_8041BC00[(unsigned char)self->resource].lastFrame <= self->animFrame) {
                    self->animFrame = lbl_8041BC00[(unsigned char)self->resource].lastFrame;
                    if (lbl_8041BC00[(unsigned char)self->resource].loop)
                        self->animDone = 2;
                    else
                        self->animDone = 1;
                }
                break;
            case 2:
                SetAnimFrame(self, 0.0f);
                break;
            case 1:
            default:
                break;
            }
            if (update && self->visible) {
                void *effect = self->slot;
                cLNormal3DWrap_Slot_SetAnimFrame(effect, self->animFrame);
                cLNormal3DWrap_Slot_SetAnimSpeed(effect, 0.0f);
                cLNormal3DWrap_Slot_AdvanceAnimFrame(effect);
            }
            break;
        }
    }
}
#pragma exceptions reset
