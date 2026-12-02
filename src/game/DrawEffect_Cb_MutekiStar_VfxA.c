/* DrawEffect_Cb_MutekiStar_VfxA (0x800B5E68): star-power sparkle (resource
 * 3) bound to one of three random joints. It rises from a lagging anchor
 * that chases the kart, spinning, and scales in and out over its life. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const char *DrawEffect_Cb_MutekiStar_data_8041A334[3];
extern int Rand_RangeIntMax(int max);
extern void VfxSlot_ResolveJoint(void *slot, const char *name);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

void DrawEffect_Cb_MutekiStar_VfxA(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec follow;
    Vec diff;
    Vec pos;
    float t;
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 3, 0);
        VfxSlot_ResolveJoint(&self->slot, DrawEffect_Cb_MutekiStar_data_8041A334[Rand_RangeIntMax(0xF) % 3]);
        self->param[0] = 0.0f;
        GetSpawnPosition(&self->offset, 0.0f, Rand_RangeFloat(0.0f, 5.0f), Rand_RangeFloat(8.0f, 10.0f));
        Vec2_RotateY(&self->offset, &self->offset, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[1] = Rand_RangeFloat(0.5f, 1.2f);
        GetSpawnPosition(&self->origin, 0.0f, 0.0f, 0.0f);
        self->param[2] = 0.0f;
        self->state++;
    case 1:
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    self->offset.y += 1.0f;
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (0.0f == self->param[2]) {
        Vec3_Copy(&follow, &trans);
    } else {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->origin, &trans);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (self->param[2] < len) {
            Vec3_Scale(&diff, &diff, 1.0f / len * self->param[2]);
            Vec3_Add_DestFirst(&follow, &trans, &diff);
        } else {
            Vec3_Copy(&follow, &self->origin);
        }
    }
    Vec3_Copy(&self->origin, &follow);
    self->param[2] += 2.0f;
    Vec3_Add_DestFirst(&self->pos, &follow, &self->offset);
    self->rot.z = BuildOrientationFromYaw(0.034906577f + self->rot.z);
    t = self->param[0];
    if (t < 0.2f) {
        s = 0.8f * (t / 0.2f);
    } else if (t < 0.8f) {
        s = 0.8f;
    } else {
        s = 0.8f * ((1.0f - t) / 0.2f);
    }
    self->scale = 0.8f * (0.8f * (self->param[1] * s));
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(&self->slot, self->rot.z);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
