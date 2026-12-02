#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

void KartFadeInEffect_Update(DrawEffect *self)
{
    Vec root;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x92, 0);
        self->param[0] = 0.0f;
        Mtx44_GetTranslation_RowMajor(&self->offset, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&self->offset, &self->pos, &self->offset);
        self->state++;
        break;
    case 1:
        break;
    }
    self->param[0] += 0.14285715f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    self->scale = 3.0f * self->param[0];
    self->slot.alpha = 1.0f - self->param[0];
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(self->driver));
    Vec3_Add_DestFirst(&self->pos, &root, &self->offset);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
}
