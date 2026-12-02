/* EffectVfx13_14_84_85_BoostSpark_Tick (0x800BE8E4): boost spark (resources
 * 0x13/0x14, or 0x84/0x85 for the type-4 variant) thrown from a wheel
 * joint. Sparks burst out, slow down, drop and fade. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern int Rand_RangeIntMax(int max);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float Vec3_ToYaw(const Vec *v);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

void EffectVfx13_14_84_85_BoostSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec joint;
    Vec trans;
    Vec dir;
    Vec local;
    Vec pos;

    if (!self->flags[1]) {
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 6));
        } else {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 7));
        }
    } else {
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 3));
        }
    }

    switch (self->state) {
    case 0: {
        float yaw;

        if ((int)(unsigned char)self->flags[0] == 4) {
            if (Rand_RangeIntMax(0x10) % 2 != 0) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else {
            if (Rand_RangeIntMax(0x10) % 2 != 0) {
                VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
            }
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.8f;
        }
        self->param[0] = Rand_RangeFloat(0.6f, 1.4f);
        self->param[1] = 1.0f;
        switch ((int)(unsigned char)self->slot.resource) {
        case 0x84:
            self->param[0] *= 0.4f;
            break;
        case 0x85:
            self->param[0] *= 0.4f;
            break;
        case 0x14:
            self->param[0] *= 0.4f;
            break;
        case 0x13:
            self->param[0] *= 0.1f;
            break;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        yaw = Mtx44_GetYawOfPosZ(root);
        if ((int)(unsigned char)self->flags[0] == 4) {
            if (!self->flags[1]) {
                GetSpawnPosition(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
                Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-60.0f, -45.0f));
                Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
            } else {
                GetSpawnPosition(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
                Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-45.0f, -20.0f));
                Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
            }
        } else {
            float rel = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) - yaw);
            GetSpawnPosition(&dir, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-50.0f, -45.0f));
            Vec2_RotateY(&dir, &dir, rel);
            Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
        }
        local = dir;
        Mtx44_TransformVec3(&dir, root, &local);
        Vec3_Subtract_DestFirst(&self->vel, &dir, &trans);
        self->offset.x = Rand_RangeFloat(-2.0f, 2.0f);
        self->offset.y = Rand_RangeFloat(-2.0f, 2.0f);
        self->offset.z = Rand_RangeFloat(-2.0f, 2.0f);
        self->timers[0] = 0;
        Vec3_Scale(&self->vel, &self->vel, 0.2f);
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[2] = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    }
    case 1:
        if (self->timers[0] == 0) {
            Vec3_Scale(&self->vel, &self->vel, 5.0f);
            self->timers[0] = 5;
            self->state++;
        }
        break;
    case 2:
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->vel.y -= 0.07f;
        } else {
            self->vel.y -= 0.11f;
        }
        if (self->timers[0] == 0) {
            self->param[1] -= 0.34f;
            if (self->param[1] < 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &joint, &self->offset);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[2]);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(&self->slot, self->rot.z);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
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
