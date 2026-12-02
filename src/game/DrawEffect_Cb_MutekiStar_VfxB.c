#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const char *DrawEffect_Cb_MutekiStar_data_8041A334[3];
extern int Rand_RangeIntMax(int max);
extern void VfxSlot_ResolveJoint(void *slot, const char *name);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Vec3_ScaleXZ(Vec *out, Vec *in, float s);
extern double sin(double x);

/* DrawEffect_Cb_MutekiStar_VfxB (0x800B61D4): companion sparkle that orbits
 * the kart in a random direction while rising, breathing in and out. */
void DrawEffect_Cb_MutekiStar_VfxB(DrawEffect *self)
{
    float root[4][4];
    Vec r;
    Vec local;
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
        self->flags[0] = Rand_RangeIntMax(0xF) % 2;
        self->state++;
    case 1:
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    if (self->flags[0]) {
        Vec2_RotateY(&r, &self->offset, 0.017453289f * (180.0f * self->param[0]));
    } else {
        Vec2_RotateY(&r, &self->offset, 0.017453289f * (-1.0f * (180.0f * self->param[0])));
    }
    s = sin(0.017453289f * (180.0f * self->param[0]));
    Vec3_ScaleXZ(&r, &r, 0.5f * s + 0.5f);
    r.y = 10.0f * self->param[0] + r.y;
    local = r;
    Mtx44_TransformVec3(&self->pos, root, &local);
    self->rot.z = BuildOrientationFromYaw(0.034906577f + self->rot.z);
    t = self->param[0];
    if (t < 0.2f) {
        s = t / 0.2f;
    } else if (t < 0.8f) {
        s = 1.0f;
    } else {
        s = (1.0f - t) / 0.2f;
    }
    self->scale = 0.8f * (self->param[1] * s);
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
