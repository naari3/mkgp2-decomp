/* DrawEffect_Cb_KartVfx_Bind1_Damage (0x800B6534): kart-attached damage
 * billboard (resource 1) floated 5 units above the kart root and pulled
 * 2.5*scale towards the camera. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D5214; /* 4.0 */
extern const float lbl_806D5234; /* -2.5 */
extern unsigned char lbl_805DF3D0[];
extern float KartFxParam_GetConst1p5(void *driver);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], const Vec *in);

void DrawEffect_Cb_KartVfx_Bind1_Damage(DrawEffect *self)
{
    float m[4][4];
    Vec off;
    Vec world;
    Vec tmp;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 1, 0);
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D51C4;
        self->state++;
    case 1:
        break;
    }

    if ((int)self->slot.animDone == 1) {
        self->slot.visible = 0;
        DrawEffect_Free(self);
        return;
    }

    self->scale = lbl_806D5214 * KartFxParam_GetConst1p5(self->driver);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
    GetSpawnPosition(&off, lbl_806D51C0, lbl_806D51CC, lbl_806D51C0);
    tmp = off;
    Mtx44_TransformVec3(&world, m, &tmp);
    Vec3_Subtract_DestFirst(&off, &world, (Vec *)(lbl_805DF3D0 + 0x80));
    Vec3_Scale(&off, &off, self->scale * (lbl_806D5234 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&off))));
    Vec3_Add_DestFirst(&self->pos, &world, &off);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
