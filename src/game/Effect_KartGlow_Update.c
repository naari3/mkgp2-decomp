/* Effect_KartGlow_Update (0x800C3CC8): glow (resource 0x49) orbiting the
 * kart at radius 8. It fades in while its timer runs and fades out after. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5400; /* 0.0 */
extern const float lbl_806D5410; /* 1.5 */
extern const float lbl_806D5414; /* 0.05 */
extern const float lbl_806D5424; /* 1.0 */
extern const float lbl_806D5448; /* 0.2 */
extern const float lbl_806D547C; /* 6 deg */
extern const float lbl_806D5480; /* 8.0 */
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], const Vec *in);

/* Only referenced through a hard-coded address in HeartCompoundItem.c, so
 * keep the linker from dead-stripping it. */
#pragma force_active on
void Effect_KartGlow_Update(DrawEffect *self)
{
    float m[4][4];
    Vec tmp;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x49, 0);
        self->slot.alpha = lbl_806D5400;
        self->scale = lbl_806D5410;
        self->state++;
    case 1:
        break;
    }

    self->param[0] = BuildOrientationFromYaw(lbl_806D547C + self->param[0]);
    if (self->timers[0] != 0) {
        self->slot.alpha += lbl_806D5448;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= lbl_806D5414;
        if (self->slot.alpha < lbl_806D5400) {
            DrawEffect_Free(self);
            return;
        }
    }

    if (self->driver != 0) {
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
        GetSpawnPosition(&self->pos, lbl_806D5400, lbl_806D5480, lbl_806D5480);
        Vec2_RotateY(&self->pos, &self->pos, self->param[0]);
        tmp = self->pos;
        Mtx44_TransformVec3(&self->pos, m, &tmp);
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
#pragma force_active reset
