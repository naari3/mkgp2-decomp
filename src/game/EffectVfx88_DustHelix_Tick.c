/* EffectVfx88_DustHelix_Tick (0x800C27D4): tumbling dust chunk (resource
 * 0x88) thrown out in a random direction; its horizontal speed decays,
 * it falls with a tumble-dependent rate and follows the kart's motion.
 * It fades after 10 frames, or 120 when spawned without a kart. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D53E8; /* 0.8 */
extern const float lbl_806D53EC; /* deg->rad */
extern const float lbl_806D53F0; /* -180.0 */
extern const float lbl_806D53F4; /* 180.0 */
extern const float lbl_806D53F8; /* -10.0 */
extern const float lbl_806D53FC; /* 10.0 */
extern const float lbl_806D5400; /* 0.0 */
extern const float lbl_806D5404; /* 4.0 */
extern const float lbl_806D5408; /* 1.2 */
extern const float lbl_806D540C; /* 0.5 */
extern const float lbl_806D5410; /* 1.5 */
extern const float lbl_806D5414; /* 0.05 */
extern const float lbl_806D5418; /* -0.05 */
extern const float lbl_806D541C; /* -0.2 */
extern void VfxSlot_BindResource(void *slot, int res);
extern float FAbs_FloatAsDouble(float x);
extern double cos(double x);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void EffectVfx88_DustHelix_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x88);
        self->scale = lbl_806D53E8;
        if (self->driver == 0) {
            self->timers[0] = 120;
        } else {
            self->timers[0] = 10;
        }
        self->rot.x = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
        self->rot.y = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
        self->param[0] = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F8, lbl_806D53FC);
        self->param[1] = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F8, lbl_806D53FC);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, lbl_806D5404 * Rand_RangeFloat(lbl_806D53E8, lbl_806D5408));
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4));
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->offset, KartDriver_GetKartRootMtx(self->driver));
        }
        self->param[2] = Rand_RangeFloat(lbl_806D540C, lbl_806D5410);
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D5414;
            if (self->slot.alpha <= lbl_806D5400) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->rot.x = BuildOrientationFromYaw(self->rot.x + self->param[0]);
    self->rot.y = BuildOrientationFromYaw(self->rot.y + self->param[1]);
    self->vel.y = self->param[2] * (lbl_806D541C * FAbs_FloatAsDouble((float)cos(self->rot.x)) + lbl_806D5418);
    Vec3_ScaleXZ(&self->vel, &self->vel, lbl_806D53E8);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->driver != 0) {
        Vec kartPos;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &kartPos, &self->offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->offset, &kartPos);
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    if (self->timers[0] != 0) {
        self->timers[0]--;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
