/* EffectVfx83_ItemWingBurst_Tick (0x800C1BAC): feather burst (resource
 * 0x83) from a kart hand joint. Normal feathers fly out in a random cone
 * and fall; the 0x190 variant flies toward the camera. The sprite is
 * rotated to face its screen-space velocity. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"

#include "game/types/CameraView.h"

extern CameraView lbl_805DF3D0;
extern const float lbl_806D51BC; /* 2.0 */
extern int Rand_RangeInt(int lo, int hi);
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern float Vec3_PitchTo(const Vec *from, const Vec *to);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], void *src);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
extern void EffectVfx_KartChildAttached_RenderHook(unsigned char *self);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern double atan2(double, double);

void EffectVfx83_ItemWingBurst_Tick(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    Vec trans;
    Vec a;
    Vec b;
    Vec local;
    Vec c1;
    Vec c2;
    Vec pos;

    if (self->variant == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x83, 0);
        self->slot.draw = (void (*)(VfxSlot *))EffectVfx_KartChildAttached_RenderHook;
        GetSpawnPosition(&self->slot.color, 1.0f, 0.5f, 0.0f);
        self->slot.alpha = 1.0f;
        Vec3_Copy(&self->pos, &trans);
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->scale = 0.7f * Rand_RangeFloat(0.5f, 1.5f);
        if (!self->flags[0]) {
            GetSpawnPosition(&self->vel, 0.0f, Rand_RangeFloat(0.6f, 1.0f), 1.3f);
            Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-25.0f, 15.0f));
            Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * (180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
            Vec3_Scale(&self->vel, &self->vel, Rand_RangeFloat(1.8f, 3.0f));
            local = self->vel;
            Mtx44_TransformVec3(&self->vel, root, &local);
            Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        } else {
            Vec *eye = &lbl_805DF3D0.eye;
            float yaw = Vec3_HorizontalYawTo(&self->pos, eye);
            float pitch = Vec3_PitchTo(&self->pos, eye);
            yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw);
            pitch = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + pitch);
            GetSpawnPosition(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 3.0f));
            Vec2_RotateX(&self->vel, &self->vel, pitch);
            Vec2_RotateY(&self->vel, &self->vel, yaw);
        }
        self->timers[0] = (signed char)Rand_RangeInt(5, 15);
        Vec3_Scale(&self->vel, &self->vel, 0.2f);
        if (!self->flags[0]) {
            self->param[0] = 3.0f;
        } else {
            self->param[0] = 1.0f;
        }
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            Vec3_Scale(&self->vel, &self->vel, 5.0f);
            if (!self->flags[0]) {
                self->timers[0] = 0;
            } else {
                self->timers[0] = (signed char)Rand_RangeInt(15, 30);
            }
            self->state++;
        }
        break;
    case 2:
        self->param[0] -= 0.5f;
        if (self->param[0] < 1.0f) {
            self->param[0] = 1.0f;
        }
        if (!self->flags[0]) {
            self->vel.y -= 0.07f;
        }
        if (self->timers[0] == 0) {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    self->vel.y -= 0.015f;
    Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
    Mtx44_Inverse_GaussJordan(inv, &lbl_805DF3D0);
    c1 = self->pos;
    Mtx44_TransformVec3(&a, inv, &c1);
    Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
    c2 = b;
    Mtx44_TransformVec3(&b, inv, &c2);
    Vec3_Subtract_DestFirst(&a, &b, &a);
    self->rot.z = atan2(a.x, a.y);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(&self->slot, lbl_806D51BC * self->rot.z);
    VfxSlot_SetScaleVec3(&self->slot, self->scale, self->scale, self->scale);
    if (self->flags[0]) {
        if (self->driver->visible_238 == 0) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
