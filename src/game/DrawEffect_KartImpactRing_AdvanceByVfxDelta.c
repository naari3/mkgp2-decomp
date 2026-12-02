#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern unsigned char lbl_805DF3D0[];

void DrawEffect_KartImpactRing_AdvanceByVfxDelta(DrawEffect *self, const Vec *origin, float speed, float alpha)
{
    Vec delta;
    Vec pos;

    if (self != 0) {
        Vec3_Subtract_DestFirst(&delta, origin, (Vec *)(lbl_805DF3D0 + 0x80));
        Vec3_Scale(&delta, &delta, speed * (2.0f * (1.0f / Vec3_Magnitude_Wrapper(&delta))));
        Vec3_Add_DestFirst(&self->pos, origin, &delta);
        self->scale = 1.5f * speed;
        self->param[0] += 0.02f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->slot.alpha = alpha * self->param[0];
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(&self->slot, self->scale);
        self->slot.visible = 1;
    }
}
