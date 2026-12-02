/* DrawEffect_Cb_KartItem_Bind6E_3Phase (0x800B7864): puff (resource 0x6E)
 * thrown off one rear wheel (self->variant picks the side), drifting in the
 * kart's local frame. Phase 1 fades it in, phase 2 fades it out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);

void DrawEffect_Cb_KartItem_Bind6E_3Phase(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    float m[4][4];
    Vec trans;
    Vec local;
    Vec cur;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6E, 0);
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 3));
        }
        self->param[0] = 1.0f;
        self->param[1] = 0.2f * Rand_RangeFloat(0.5f, 1.5f);
        self->param[2] = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[3] = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 0.2f * Rand_RangeFloat(0.5f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-90.0f, 0.0f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(90.0f, 180.0f));
        if (self->variant != 0) {
            self->vel.x *= -1.0f;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->offset, inv, &local);
        self->offset.z = self->offset.z - 3.0f;
        self->state++;
        break;
    case 1:
        self->param[0] += 0.3f;
        if (1.0f <= self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->param[2] += 0.3f;
        if (1.0f <= self->param[2]) {
            self->param[2] = 1.0f;
        }
        if (1.0f <= self->param[0] && 1.0f <= self->param[2]) {
            self->state++;
        }
        break;
    case 2:
        self->param[0] += 0.005f;
        self->param[2] -= 0.05f;
        if (self->param[2] < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    Vec3_Scale(&self->vel, &self->vel, 0.95f);
    self->vel.y += 0.003f;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
    cur = self->offset;
    Mtx44_TransformVec3(&self->pos, m, &cur);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[3]);
    self->scale = 3.0f * (self->param[0] * self->param[1]);
    self->slot.alpha = self->param[2];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(&self->slot, self->rot.z);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
