#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"


extern float Mtx44_GetPitchOfPosZ_Padded(void *mtx);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern void DrawEffect_Cb_KartImpactRing_Tick(unsigned char *self);

void DrawEffect_KartImpactRing_SpawnFromVfx(DrawEffect *self, void *mtx)
{
    Vec pos;
    unsigned char *e;

    if (self != 0) {
        Mtx44_GetTranslation_RowMajor(&self->pos, mtx);
        self->rot.x = Mtx44_GetPitchOfPosZ_Padded(mtx);
        self->rot.y = Mtx44_GetYawOfPosZ_Padded(mtx);
        self->param[0] += 0.05f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->scale = self->param[0];
        self->slot.alpha = 0.2f * self->param[0];
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetRotationXYZ(&self->slot, BuildOrientationFromYaw(3.141592f + self->rot.x), self->rot.y, 0.0f);
        VfxSlot_SetScaleUniform(&self->slot, self->scale);
        self->slot.visible = 1;
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartImpactRing_Tick);
        if (e != 0) {
            *(void **)(e + 0x11C) = self->driver;
            Vec3_Copy((Vec *)(e + 0x8C), &self->pos);
            GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f,
                             0.8f * Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4),
                         BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.x));
            Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4),
                         BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.y));
        }
    }
}
