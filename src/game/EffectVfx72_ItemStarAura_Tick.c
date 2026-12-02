/* EffectVfx72_ItemStarAura_Tick (0x800C2124): star aura (resource 0x72) at
 * a kart hand joint; its size comes from a per-character table and it
 * fades out once its timer runs out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"

extern int g_kartVariant;
extern int g_gameMode;
extern int g_cupId;
extern const float lbl_806D5348; /* pi */
extern const float lbl_806D53D4; /* -35.0 */
extern const float EffectVfx72_ItemStarAura_Tick_rodata_8032A21C[];
extern unsigned char *PcbSlot_GetByIndex(int pcbIdx);
extern void EffectVfx_KartChildAttached_RenderHook(unsigned char *self);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

static inline float ItemStarAura_GetPitch(KartDriver *driver)
{
    float pitch;

    if (driver == 0) {
        return 0.0f;
    }
    if (g_kartVariant < 2) {
        return 1.0f;
    }
    pitch = 0.0f;
    if (driver->chara == 11) {
        pitch = lbl_806D53D4;
    }
    return pitch;
}

static inline int ItemStarAura_GetCharacter(KartDriver *driver)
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

void EffectVfx72_ItemStarAura_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec local;
    Vec pos;

    if (self->variant == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0: {
        float pitch;
        int character;

        VfxSlot_BindResourceEx(&self->slot, 0x72, 0);
        self->slot.draw = (void (*)(VfxSlot *))EffectVfx_KartChildAttached_RenderHook;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D5348);
        pitch = ItemStarAura_GetPitch(self->driver);
        if (0.0f != pitch) {
            Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * pitch);
        }
        if (self->flags[0]) {
            Vec3_Scale(&self->vel, &self->vel, 1.5f);
        }
        local = self->vel;
        Mtx44_TransformVec3(&self->vel, root, &local);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->param[0] = Rand_RangeFloat(0.8f, 1.2f);
        character = ItemStarAura_GetCharacter(self->driver);
        self->param[1] = character < 0 ? 1.0f : EffectVfx72_ItemStarAura_Tick_rodata_8032A21C[character];
        self->scale = self->param[0] * self->param[1];
        if (self->flags[0]) {
            self->param[0] *= 1.5f;
        }
        self->slot.alpha = 1.0f;
        self->timers[0] = 3;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[1] -= 0.15f;
        if (self->param[1] <= 0.0f) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    if (!self->flags[0]) {
        self->slot.alpha = 0.5f * self->scale;
    } else {
        self->slot.alpha = self->scale;
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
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
