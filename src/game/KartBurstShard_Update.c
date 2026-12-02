/* KartBurstShard_Update (0x800B1DB0): one shard of the kart burst (resource
 * 0x81). It spins, drifts by its velocity, starts falling after a random
 * delay and follows the kart's movement for 20 frames. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5054; /* 10.0 */
extern const float lbl_806D5074; /* -0.1 */
extern const float lbl_806D5080; /* deg->rad */
extern const float lbl_806D508C; /* -180.0 */
extern const float lbl_806D5090; /* 180.0 */
extern const float lbl_806D50AC; /* 0.5 */
extern const float lbl_806D50B0; /* 0.7 */
extern const float lbl_806D50B4; /* 1.3 */
extern const float lbl_806D50B8; /* -10.0 */
extern int Rand_RangeInt(int lo, int hi);

void KartBurstShard_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x81, 0);
        self->scale = lbl_806D50AC * Rand_RangeFloat(lbl_806D50B0, lbl_806D50B4);
        self->rot.z = lbl_806D5080 * Rand_RangeFloat(lbl_806D508C, lbl_806D5090);
        self->param[0] = lbl_806D5080 * Rand_RangeFloat(lbl_806D50B8, lbl_806D5054);
        self->timers[0] = 0x14;
        self->timers[1] = Rand_RangeInt(5, 0xF);
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->offset, KartDriver_GetKartRootMtx(self->driver));
        }
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[1] == 0) {
        self->vel.y += lbl_806D5074;
    }
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[0]);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->driver != 0) {
        Vec now;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&now, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &now, &self->offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->offset, &now);
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(&self->slot, self->rot.z);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
