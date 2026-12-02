/* DrawEffect_Cb_KartWheelSmokeOrbital_Tick (0x800C968C): smoke puff (one
 * of resources 0x37..0x39) thrown in the kart's local frame toward joint
 * 0xF, with +-15 degree jitter. It grows and fades over 20 frames. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern int Rand_RangeIntMax(int max);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern float Vec3_ToPitch(const Vec *v);
extern float Vec3_ToYaw(const Vec *v);

void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(DrawEffect *self)
{
    float inv[4][4];
    float inv2[4][4];
    float root[4][4];
    Vec joint;
    Vec local;
    Vec local2;
    Vec local3;
    Vec pos;
    float pitch;
    float yaw;

    switch (self->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        switch (Rand_RangeIntMax(0xF) % 3) {
        case 0:
            VfxSlot_BindResourceEx(&self->slot, 0x37, 0);
            break;
        case 1:
            VfxSlot_BindResourceEx(&self->slot, 0x38, 0);
            break;
        case 2:
            VfxSlot_BindResourceEx(&self->slot, 0x39, 0);
            break;
        }
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->offset, inv, &local);
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 0xF));
        Mtx_TransposeToMtx44(inv2, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv2, inv2);
        local2 = joint;
        Mtx44_TransformVec3(&joint, inv2, &local2);
        Vec3_Subtract_DestFirst(&self->vel, &joint, &self->offset);
        pitch = BuildOrientationFromYaw(Vec3_ToPitch(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        yaw = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 1.5f * Rand_RangeFloat(0.7f, 1.3f));
        Vec2_RotateX(&self->vel, &self->vel, pitch);
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        self->param[0] = 0.0f;
        self->param[1] = Rand_RangeFloat(0.8f, 1.2f);
        self->state++;
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    local3 = self->offset;
    Mtx44_TransformVec3(&self->pos, root, &local3);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    self->slot.alpha = 2.0f * (1.0f - self->param[0]);
    if (1.0f < self->slot.alpha) {
        self->slot.alpha = 1.0f;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
