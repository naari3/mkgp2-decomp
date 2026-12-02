/* EffectVfx9_DriftSpark_Tick (0x800BDD74): drift spark flare (resource 9)
 * at a rear wheel joint on the outer side of the slide. It pulses with a
 * sine over its short life and is aimed outward from the kart. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"

extern int g_kartVariant;
extern int g_gameMode;
extern int g_cupId;
extern const float lbl_806D5348; /* pi */
extern const float lbl_806D5354; /* 30 degrees in radians */
extern const Vec EffectVfx9_DriftSpark_Tick_rodata_8032A348;
extern unsigned char *PcbSlot_GetByIndex(int pcbIdx);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float KartCharacterParam_GetBoostFxSizeFactor(void *driver);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern float Vec3_ToPitch(const Vec *v);
extern float Vec3_ToYaw(const Vec *v);
extern double sin(double x);

static inline int DriftSpark_GetCharacter(KartDriver *driver)
{
    int slot;
    int character;

    if (driver == 0) {
        return -1;
    }
    slot = driver->slot;
    if (slot < 0 || slot > 3) {
        return -1;
    }
    if (g_gameMode == 2) {
        if (((unsigned int)PcbSlot_GetByIndex(slot)[6] >> 1 & 3) < 2) {
            return -1;
        }
    } else {
        if (g_kartVariant < 2) {
            return -1;
        }
        if (g_cupId >= 9) {
            return -1;
        }
    }
    character = driver->chara;
    if (character < 0 || character >= 15) {
        return -1;
    }
    return character;
}

void EffectVfx9_DriftSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec slide;
    Vec trans;
    Vec joint;
    Vec pos;
    Vec dir;
    Vec rot;
    Vec c1;
    Vec c2;
    Vec c3;
    Vec c4;
    float sx;
    float yaw;
    float size;

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 9);
        Vec2_RotateY(&slide, &self->vel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->flags[0] = 1;
        } else {
            self->flags[0] = 0;
        }
        if (DriftSpark_GetCharacter(self->driver) >= 0) {
            self->slot.color.x = EffectVfx9_DriftSpark_Tick_rodata_8032A348.x;
            self->slot.color.y = EffectVfx9_DriftSpark_Tick_rodata_8032A348.y;
            self->slot.color.z = EffectVfx9_DriftSpark_Tick_rodata_8032A348.z;
        }
        self->param[0] = 0.0f;
        self->param[1] = 0.5f * self->scale + 0.5f;
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->param[0] += 0.1f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }

    self->scale = 0.4f * KartCharacterParam_GetBoostFxSizeFactor(self->driver);
    sx = self->scale;
    {
        float s = sin(lbl_806D5348 * self->param[0]);
        float sy = self->param[1] * (4.0f * (self->scale * ((1.0f + s) / 2.0f)));
        if (self->variant != 0) {
            sy *= 0.5f;
        }
        VfxSlot_SetScaleVec3(&self->slot, sx, sy, self->scale);
    }
    yaw = 0.017453289f * (45.0f * self->param[0] + 135.0f);
    if (self->flags[0]) {
        yaw *= -1.0f;
    }
    size = 2.2f * KartCharacterParam_GetBoostFxSizeFactor(self->driver);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (!self->flags[0]) {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 6));
    } else {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 7));
    }
    GetSpawnPosition(&pos, 0.0f, 0.0f, 1.5f * size);
    Vec2_RotateY(&pos, &pos, yaw);
    c1 = pos;
    Mtx44_TransformVec3(&pos, root, &c1);
    Vec3_Subtract_DestFirst(&pos, &pos, &trans);
    Vec3_Add_DestFirst(&pos, &pos, &joint);
    GetSpawnPosition(&dir, 0.0f, 0.0f, 1.0f);
    Vec2_RotateX(&dir, &dir, lbl_806D5354);
    Vec2_RotateY(&dir, &dir, yaw);
    c2 = dir;
    Mtx44_TransformVec3(&dir, root, &c2);
    Vec3_Subtract_DestFirst(&dir, &dir, &trans);
    rot.x = Vec3_ToPitch(&dir);
    rot.y = Vec3_ToYaw(&dir);
    rot.z = 0.0f;
    Vec3_Copy(&self->pos, &pos);
    Vec3_Copy(&self->rot, &rot);
    c3 = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &c3);
    c4 = self->rot;
    VfxSlot_SetRotationXYZFromVec(&self->slot, &c4);
    self->slot.alpha = 1.0f;
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
