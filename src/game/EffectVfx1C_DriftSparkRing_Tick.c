/* EffectVfx1C_DriftSparkRing_Tick (0x800C0F80): drift spark (resource
 * 0x1C) thrown out from the kart at a jittered yaw. The sprite faces its
 * screen-space velocity and spins while it flies and fades. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

typedef struct CameraView {
    unsigned char pad0[0x40];
    float view[4][4];
} CameraView;

extern CameraView lbl_805DF3D0;
extern const float lbl_806D52B8; /* pi / 2 */
extern int Rand_RangeInt(int lo, int hi);
extern float LUT_Cosine(float angle);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern double atan2(double, double);

void EffectVfx1C_DriftSparkRing_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec dir;
    Vec a;
    Vec b;
    Vec d;
    Vec side;
    Vec c1;
    Vec c2;
    Vec c3;
    Vec c4;
    Vec pos;

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0: {
        float yaw;
        float (*view)[4];

        VfxSlot_BindResourceEx(&self->slot, 0x1C, 0);
        switch (self->variant) {
        case 1:
            GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case 2:
            GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case 3:
            GetSpawnPosition(&self->slot.color, 0.7f, 0.6f, 0.3f);
            break;
        }
        yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-5.0f, 5.0f) + self->param[0]);
        GetSpawnPosition(&dir, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&dir, &dir, yaw);
        c1 = dir;
        Mtx44_TransformVec3(&dir, root, &c1);
        Vec3_Subtract_DestFirst(&dir, &dir, &trans);
        Vec3_Scale(&self->offset, &dir, !self->flags[0] ? Rand_RangeFloat(4.0f, 5.5f) : Rand_RangeFloat(5.5f, 7.5f));
        Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
        Vec3_Scale(&self->vel, &dir, Rand_RangeFloat(0.9f, 1.1f));
        view = lbl_805DF3D0.view;
        c2 = self->pos;
        Mtx44_TransformVec3(&a, view, &c2);
        Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
        c3 = b;
        Mtx44_TransformVec3(&b, view, &c3);
        Vec3_Subtract_DestFirst(&d, &b, &a);
        self->rot.z = BuildOrientationFromYaw(atan2(d.x, d.y));
        if (0.0f < self->rot.z) {
            self->rot.z = BuildOrientationFromYaw(self->rot.z - lbl_806D52B8);
        } else {
            self->rot.z = BuildOrientationFromYaw(lbl_806D52B8 + self->rot.z);
        }
        self->scale = (float)(unsigned char)!self->flags[0] * (self->param[2] * Rand_RangeFloat(0.7f, 0.9f))
                      ? 0.4f
                      : 0.45f;
        self->slot.alpha = 3.0f * self->param[1];
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        self->param[3] = Rand_RangeFloat(0.05f, 0.07f);
        GetSpawnPosition(&side, 0.0f, 0.0f, 1.0f);
        c4 = side;
        Mtx44_TransformVec3(&side, root, &c4);
        Vec3_Subtract_DestFirst(&side, &side, &trans);
        self->param[4] = side.x * self->vel.z - side.z * self->vel.x > 0.0f ? 0.02f : -0.02f;
        self->param[5] = __fabs(LUT_Cosine(self->param[4]));
        self->timers[1] = Rand_RangeInt(0, 5);
        self->timers[0] = self->timers[1] + 4;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[1] == 0) {
        self->slot.alpha -= self->param[3];
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        if (self->timers[0] == 1) {
            self->vel.x *= 0.35f;
            self->vel.z *= 0.35f;
            self->vel.y *= 2.0f;
        }
        self->scale += 0.1f;
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[4]);
        self->vel.x *= 0.9f * (1.0f + self->param[5]);
        self->vel.z *= 0.9f * (1.0f + self->param[5]);
        self->vel.y *= 0.9f * (1.0f - self->param[5]);
        Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetRotationZ(&self->slot, self->rot.z);
        VfxSlot_SetScaleVec3(&self->slot, self->scale, self->scale, self->scale);
        if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
