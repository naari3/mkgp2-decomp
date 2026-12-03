#include "game/types/RainScreen.h"

extern void HSD_DObjClearFlags(void *, unsigned int);
extern void HSD_DObjSetFlags(void *, unsigned int);
extern void Object_SetJObjPositionXYZ(void *, float, float, float);
extern void Object_SetJObjScaleXYZ(void *, float, float, float);
extern void Object_RenderJObjTree(void *, int);

static inline void SetHidden(void *dobj, int hidden) {
    if (dobj != 0) {
        if (hidden == 0) HSD_DObjClearFlags(dobj, 1);
        else HSD_DObjSetFlags(dobj, 1);
    }
}

#pragma opt_propagation off
/* RainScreen_Draw: draws the visible rain overlay at its place and size. */
void RainScreen_Draw(RainScreen *self) {
    if (self->model != 0 && self->visible != 0) {
        struct HSD_DObj *dobj = self->dobjs[0];
        int hidden = 0;
        if (dobj == 0) return;
        {
            int z = 0;
            if (z == hidden) HSD_DObjClearFlags(dobj, 1);
            else HSD_DObjSetFlags(dobj, 1);
        }
        Object_SetJObjPositionXYZ(self->model, self->pos.x, self->pos.y, self->pos.z);
        Object_SetJObjScaleXYZ(self->model, self->scale, self->scale, self->scale);
        Object_RenderJObjTree(self->model, 7);
    }
}
