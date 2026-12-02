#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern void Matrix4_PreMultiplyRotZ(float dst[4][4], float src[4][4], float angle);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float scale);
extern void Mtx44_GetTranslation_ColMajor(Vec *dst, float src[4][4]);
extern double sin(double angle);

void VfxEffect_UpdateChildSpinMatrix_Helper(DrawEffect *self, const void *matrix)
{
    float world[4][4];
    float spin[4][4];
    float pulse;

    if (self != 0) {
        self->rot.z = BuildOrientationFromYaw(0.17453289031982422f + self->rot.z);
        self->param[0] = BuildOrientationFromYaw(0.5235986709594727f + self->param[0]);
        pulse = (float)sin(self->param[0]);
        Mtx_TransposeToMtx44(world, matrix);
        Matrix4_Identity(spin);
        Matrix4_PreMultiplyTranslation(spin, spin, 0.0f, 0.0f, -3.2f);
        Matrix4_PreMultiplyRotZ(spin, spin, self->rot.z);
        Mtx44_Scale_Uniform(spin, spin, 0.05f * pulse + 1.0f);
        Matrix4_Multiply(world, spin, world);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, world);
        Mtx44_GetTranslation_ColMajor(&self->pos, world);
        self->slot.visible = 1;
    }
}
