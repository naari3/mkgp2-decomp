/* 0x800B4C28..0x800B510C: the flash where an item hits a kart. DrawEffect
 * types 2, 3 and 4 (the item's g_itemClassTable effect column; Item.cpp
 * spawns them at the hit point) are the green, red and bio flashes.
 * Effect_ItemHitFlash_Spawn starts one part per non-zero
 * g_itemHitFlashResources[bank][role][slot] entry: role 0 is the coloured hit
 * burst (FXMODEL_GREEN_HIT, FXMODEL_RED_HIT, FXMODEL_BIO_HIT) with a
 * FXMODEL_GRAY_HIT puff, role 1 the FXMODEL_BELT_HIT rings, role 2 the
 * FXMODEL_SPARK_WHITE sparks. Each part scales and fades along its
 * hitFlashKeys row: three keys of time, scale and alpha, delayed by
 * hitFlashDelay. */
#include "game/types/DrawEffect.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/Vec.h"

#include "game/speed_curves.h"
#include "game/types/CameraView.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/DrawEffectPool.h"
#include "game/types/VfxSlot.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemHitFlash.h"

/* The three keys of a flash part: when each is reached (after keyOffset),
 * and the scale and alpha there. */
struct HitFlashKeys {
    float time[3];
    float scale[3];
    float alpha[3];
};
static const HitFlashKeys hitFlashKeys[5] = {
    {1.0f, 5.0f, 7.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 5.0f, 8.0f, 0.5f, 1.2f, 1.2f, 1.0f, 1.0f, 0.0f},
    {1.0f, 6.0f, 10.0f, 0.3f, 0.96f, 1.5f, 1.0f, 1.0f, 0.0f},
    {1.0f, 6.0f, 10.0f, 0.1f, 0.6f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 8.0f, 11.0f, 0.1f, 0.87f, 1.2f, 1.0f, 1.0f, 0.0f}
};
const unsigned char g_itemHitFlashResources[3][3][3] = {
    { { FXMODEL_GREEN_HIT, FXMODEL_GRAY_HIT, 0 }, { FXMODEL_BELT_HIT, 0, 0 }, { 0, 0, 0 } },
    { { FXMODEL_RED_HIT, FXMODEL_GRAY_HIT, 0 }, { FXMODEL_BELT_HIT, FXMODEL_BELT_HIT, 0 }, { FXMODEL_SPARK_WHITE, 0, 0 } },
    { { FXMODEL_BIO_HIT, FXMODEL_GRAY_HIT, 0 },
      { FXMODEL_BELT_HIT, FXMODEL_BELT_HIT, FXMODEL_BELT_HIT },
      { FXMODEL_SPARK_WHITE, FXMODEL_SPARK_WHITE, 0 } }
};
static const unsigned char hitFlashKeyIdx[3][3][3] = {{{0x00, 0x00, 0x00}, {0x02, 0x00, 0x00}, {0x00, 0x00, 0x00}}, {{0x01, 0x01, 0x00}, {0x02, 0x02, 0x00}, {0x03, 0x00, 0x00}}, {{0x01, 0x01, 0x00}, {0x02, 0x02, 0x02}, {0x04, 0x04, 0x00}}};
static const float hitFlashRingRoll[3] = {0.0f, 20.0f, 100.0f};
static const float hitFlashDelay[3][3] = {{0.0f, 0.0f, 0.0f}, {0.0f, 3.0f, 5.0f}, {0.0f, 4.0f, 0.0f}};
struct DrawEffect;
#define BANK (self->work.flags[0])  /* 0 green, 1 red, 2 bio */
#define ROLE (self->work.flags[1])
#define SLOT (self->work.flags[2])

/* Defined below. */
void Effect_ItemHitFlashPart_Update(DrawEffect *self);

/* Splits a hit flash (green, red or bio bank by type) into its parts, one
 * effect per resource of the bank's three roles, and frees itself. */
void Effect_ItemHitFlash_Spawn(DrawEffect *self) {
    int bank;
    switch (self->type) {
    case DRAWFX_HIT_FLASH_GREEN:
        bank = 0;
        break;
    case DRAWFX_HIT_FLASH_RED:
        bank = 1;
        break;
    case DRAWFX_HIT_FLASH_BIO:
        bank = 2;
        break;
    }
    for (int role = 0; role < 3; role++) {
        for (int slot = 0; slot < 3; slot++) {
            if (g_itemHitFlashResources[bank][role][slot]) {
                DrawEffect *child = DrawEffect_SpawnDirect(Effect_ItemHitFlashPart_Update);
                if (child) {
                    Vec3_Copy(&child->pos, &self->pos);
                    child->work.flags[0] = bank;
                    child->work.flags[1] = role;
                    child->work.flags[2] = slot;
                    child->work.driver = self->work.driver;
                }
            }
        }
    }
    self->Free();
}

/* One part of a hit flash: runs its scale and alpha keys (delayed by its
 * slot) for 30 frames, kept at its offset from the kart it hit. */
void Effect_ItemHitFlashPart_Update(DrawEffect *self) {
    Vec parent, delta;
    float t0, t1, t2, s0, s1, s2, a0, a1, a2, phase, blend;
    if (self->work.driver) {
        Mtx44_GetTranslation_RowMajor(&parent, self->work.driver->GetKartRootMtx());
    }
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.resource = g_itemHitFlashResources[BANK][ROLE][SLOT];
        self->slot.BindResourceEx((unsigned char)self->slot.resource, 0);
        if (ROLE == 1) {
            self->rot.z = 0.017453289f * hitFlashRingRoll[SLOT];
        }
        self->work.hitFlash.time = 0.0f;
        self->work.hitFlash.keyOffset = hitFlashDelay[BANK][SLOT];
        if (self->work.driver) {
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &parent);
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->work.hitFlash.time += 0.6666667f;
    phase = self->work.hitFlash.time;
    if (20.0f < phase) {
        self->Free();
        return;
    }
    {
        int k = hitFlashKeyIdx[BANK][ROLE][SLOT];
        t0 = self->work.hitFlash.keyOffset + hitFlashKeys[k].time[0];
        t1 = self->work.hitFlash.keyOffset + hitFlashKeys[k].time[1];
        t2 = self->work.hitFlash.keyOffset + hitFlashKeys[k].time[2];
        s0 = hitFlashKeys[k].scale[0];
        s1 = hitFlashKeys[k].scale[1];
        s2 = hitFlashKeys[k].scale[2];
        a0 = hitFlashKeys[k].alpha[0];
        a1 = hitFlashKeys[k].alpha[1];
        a2 = hitFlashKeys[k].alpha[2];
    }
    if (phase < t0) {
        self->scale = 0.0f;
        self->slot.alpha = 0.0f;
    } else if (phase < t1) {
        blend = (1.0f / (t1 - t0)) * (phase - t0);
        self->scale = blend * (s1 - s0) + s0;
        self->slot.alpha = blend * (a1 - a0) + a0;
    } else if (phase < t2) {
        blend = (1.0f / (t2 - t1)) * (phase - t1);
        self->scale = blend * (s2 - s1) + s1;
        self->slot.alpha = blend * (a2 - a1) + a1;
    } else {
        self->scale = s2;
        self->slot.alpha = a2;
    }
    switch (ROLE) {
    case 0:
        self->scale *= 1.2f;
        break;
    case 1:
        self->scale *= 0.6f;
        break;
    case 2:
        self->scale *= 0.3f;
        self->slot.alpha *= 0.5f;
        break;
    }
    self->scale *= 1.5f;
    if (self->work.driver) {
        Vec3_Add_DestFirst(&self->pos, &parent, &self->work.offset);
    }
    Vec *camera = &g_drawEffectCamera.eye;
    phase = Vec3_DistanceSqrt(&self->pos, camera);
    if (100.0f < phase) {
        self->scale *= 0.002f * (phase - 100.0f) + 1.0f;
    }
    Vec pos = self->pos;
    self->slot.SetPositionFromVec(pos);
    DrawEffect_UpdateSlotRotScale(self);
    if ((unsigned char)self->slot.resource == 0x22) {
        Vec3_Subtract_DestFirst(&delta, &self->pos, camera);
        {
            float inv = 1.0f / Vec3_Magnitude(&delta);
            Vec3_Scale(0.1f * inv, &delta, &delta);
            Vec3_Add_DestFirst(&delta, &self->pos, &delta);
        }
        Vec attractor = delta;
        self->slot.SetPositionFromVec(attractor);
    }
}
