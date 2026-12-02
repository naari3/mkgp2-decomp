/* EffectVfx6D_KartSmokeSpark_Tick (0x800C0004): smoke spark (resource 0x6D)
 * spawned at a jittered point behind the kart; it fades in, follows the
 * kart with growing slack, then grows and fades out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const Vec EffectVfx6D_KartSmokeSpark_Tick_rodata_8032A3F4; /* {0, 0, -10} */
extern const float lbl_806D51C0; /* 0.0 */
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);

void EffectVfx6D_KartSmokeSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec kartPos;
    Vec diff;
    Vec off;
    Vec pos;

    if (self->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        off = EffectVfx6D_KartSmokeSpark_Tick_rodata_8032A3F4;
        Mtx44_TransformVec3(&kartPos, root, &off);
    }

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        switch (self->flags[0]) {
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
        self->param[0] = 1.0f;
        self->param[1] = 3.0f * Rand_RangeFloat(0.5f, 1.5f);
        self->param[2] = 0.0f;
        if (self->driver != 0) {
            Vec3_Copy(&self->pos, &kartPos);
        }
        self->pos.x += Rand_RangeFloat(-2.0f, 2.0f);
        self->pos.y += Rand_RangeFloat(-2.0f, 2.0f);
        self->pos.z += Rand_RangeFloat(-2.0f, 2.0f);
        if (self->driver != 0) {
            Vec3_Copy(&self->offset, &kartPos);
            Vec3_Subtract_DestFirst(&self->origin, &self->pos, &kartPos);
            self->param[3] = 0.0f;
        }
        self->state++;
    case 1:
        self->param[2] += 0.25f;
        if (1.0f <= self->param[2]) {
            self->param[2] = 1.0f;
            self->state++;
        }
        break;
    case 2:
        self->param[0] += 0.015f;
        self->param[2] -= 0.05f;
        if (self->param[2] <= 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (self->driver != 0) {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->offset, &kartPos);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (len != lbl_806D51C0 && self->param[3] < len) {
            Vec3_Scale(&diff, &diff, 1.0f / len * self->param[3]);
            Vec3_Add_DestFirst(&self->offset, &kartPos, &diff);
        }
        Vec3_Add_DestFirst(&self->pos, &self->offset, &self->origin);
        self->param[3] += 1.0f;
    }

    self->scale = self->param[0] * self->param[1];
    if ((int)(unsigned char)self->flags[0] != 3) {
        self->slot.alpha = 0.5f * self->param[2];
    } else if (self->driver == 0) {
        self->slot.alpha = 0.8f * self->param[2];
    } else {
        self->slot.alpha = 0.8f * self->param[2];
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
}
