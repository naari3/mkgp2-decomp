/* EffectVfx13or14_MushroomDust_Tick (0x800BE5A0): mushroom boost dust puff
 * (resource 0x13 or 0x14) spinning around one of the kart's rear joints. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

/* rear-wheel joint table {2, 3} */
extern const int lbl_806D51AC;
extern const int lbl_806D51B0;
extern int Rand_RangeIntMax(int max);
extern float KartCharacterParam_GetBoostFxSizeFactor(void *driver);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

void EffectVfx13or14_MushroomDust_Tick(DrawEffect *self)
{
    Vec trans;
    Vec joint;
    Vec local;
    Vec pos;
    float root[4][4];

    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(0x10) % 16 != 0) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        self->slot.alpha = 0.0f;
        self->param[0] = Rand_RangeFloat(0.8f, 1.2f);
        self->param[1] = 0.0f;
        self->offset.x = Rand_RangeFloat(-1.0f, 1.0f);
        self->offset.y = 0.0f;
        self->offset.z = 0.0f;
        self->timers[0] = 5;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[2] = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->slot.alpha -= 0.060000002f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
    } else {
        self->slot.alpha += 0.1f;
        if (0.6f < self->slot.alpha) {
            self->slot.alpha = 0.6f;
        }
    }

    self->param[1] = BuildOrientationFromYaw(0.13962631f + self->param[1]);
    GetSpawnPosition(&self->pos, 0.0f, -2.5f, 0.0f);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->offset);
    Vec3_Scale(&self->pos, &self->pos, KartCharacterParam_GetBoostFxSizeFactor(self->driver));
    Vec2_RotateX(&self->pos, &self->pos, self->param[1]);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    local = self->pos;
    Mtx44_TransformVec3(&self->pos, root, &local);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    Vec3_Subtract_DestFirst(&self->pos, &self->pos, &trans);
    {
        int joints[2];
        joints[0] = lbl_806D51AC;
        joints[1] = lbl_806D51B0;
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, joints[self->variant]));
    }
    Vec3_Add_DestFirst(&self->pos, &joint, &self->pos);
    self->pos.y += 0.5f;
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[2]);
    self->scale = 0.4f * self->param[0];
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
