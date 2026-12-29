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
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/DegToRad.h"
#include "game/DrawEffectPool.h"
#include "game/types/VfxSlot.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemHitFlash.h"
#include "game/Lerp.h"

/* The first index of the tables below: the flash's colour. */
enum HitFlashBank { HITFLASH_GREEN, HITFLASH_RED, HITFLASH_BIO, HITFLASH_BANKS };

/* The second: what the parts are. */
enum HitFlashRole { HITFLASH_BURST, HITFLASH_RING, HITFLASH_SPARK, HITFLASH_ROLES };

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
const unsigned char g_itemHitFlashResources[HITFLASH_BANKS][HITFLASH_ROLES][3] = {
    { { FXMODEL_GREEN_HIT, FXMODEL_GRAY_HIT, 0 }, { FXMODEL_BELT_HIT, 0, 0 }, { 0, 0, 0 } },
    { { FXMODEL_RED_HIT, FXMODEL_GRAY_HIT, 0 }, { FXMODEL_BELT_HIT, FXMODEL_BELT_HIT, 0 }, { FXMODEL_SPARK_WHITE, 0, 0 } },
    { { FXMODEL_BIO_HIT, FXMODEL_GRAY_HIT, 0 },
      { FXMODEL_BELT_HIT, FXMODEL_BELT_HIT, FXMODEL_BELT_HIT },
      { FXMODEL_SPARK_WHITE, FXMODEL_SPARK_WHITE, 0 } }
};
static const unsigned char hitFlashKeyIdx[HITFLASH_BANKS][HITFLASH_ROLES][3] = {
    {{0, 0, 0}, {2, 0, 0}, {0, 0, 0}},
    {{1, 1, 0}, {2, 2, 0}, {3, 0, 0}},
    {{1, 1, 0}, {2, 2, 2}, {4, 4, 0}},
};
static const float hitFlashRingRoll[3] = {0.0f, 20.0f, 100.0f};
static const float hitFlashDelay[HITFLASH_BANKS][3] = {{0.0f, 0.0f, 0.0f}, {0.0f, 3.0f, 5.0f}, {0.0f, 4.0f, 0.0f}};

/* Defined below. */
void Effect_ItemHitFlashPart_Update(DrawEffect *self);

/* Splits a hit flash (green, red or bio bank by type) into its parts, one
 * effect per resource of the bank's three roles, and frees itself. */
void Effect_ItemHitFlash_Spawn(DrawEffect *self) {
    int bank;
    switch (self->type) {
    case DRAWFX_HIT_FLASH_GREEN:
        bank = HITFLASH_GREEN;
        break;
    case DRAWFX_HIT_FLASH_RED:
        bank = HITFLASH_RED;
        break;
    case DRAWFX_HIT_FLASH_BIO:
        bank = HITFLASH_BIO;
        break;
    }
    for (int role = 0; role < HITFLASH_ROLES; role++) {
        for (int slot = 0; slot < 3; slot++) {
            if (g_itemHitFlashResources[bank][role][slot]) {
                DrawEffect *child = DrawEffect_SpawnDirect(Effect_ItemHitFlashPart_Update);
                if (child) {
                    Vec3_Copy(&child->pos, &self->pos);
                    child->work.flashPart.bank = bank;
                    child->work.flashPart.role = role;
                    child->work.flashPart.slot = slot;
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
    float t0, t1, s0, s1, s2, a0, a1, a2, blend;
    if (self->work.driver) {
        Mtx44_GetTranslation_RowMajor(&parent, self->work.driver->GetKartRootMtx());
    }
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.resource = g_itemHitFlashResources[self->work.flashPart.bank][self->work.flashPart.role][self->work.flashPart.slot];
        self->slot.BindResourceEx((unsigned char)self->slot.resource);
        if (self->work.flashPart.role == HITFLASH_RING) {
            self->rot.z = DEG_TO_RAD(hitFlashRingRoll[self->work.flashPart.slot]);
        }
        self->work.hitFlash.time = 0.0f;
        self->work.hitFlash.keyOffset = hitFlashDelay[self->work.flashPart.bank][self->work.flashPart.slot];
        if (self->work.driver) {
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &parent);
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->work.hitFlash.time += 2.0f / 3.0f;
    float phase = self->work.hitFlash.time;
    if (20.0f < phase) {
        self->Free();
        return;
    }
    int k = hitFlashKeyIdx[self->work.flashPart.bank][self->work.flashPart.role][self->work.flashPart.slot];
    t0 = self->work.hitFlash.keyOffset + hitFlashKeys[k].time[0];
    t1 = self->work.hitFlash.keyOffset + hitFlashKeys[k].time[1];
    float t2 = self->work.hitFlash.keyOffset + hitFlashKeys[k].time[2];
    s0 = hitFlashKeys[k].scale[0];
    s1 = hitFlashKeys[k].scale[1];
    s2 = hitFlashKeys[k].scale[2];
    a0 = hitFlashKeys[k].alpha[0];
    a1 = hitFlashKeys[k].alpha[1];
    a2 = hitFlashKeys[k].alpha[2];
    if (phase < t0) {
        self->scale = 0.0f;
        self->slot.alpha = 0.0f;
    } else if (phase < t1) {
        blend = (1.0f / (t1 - t0)) * (phase - t0);
        self->scale = Lerp(s0, s1, blend);
        self->slot.alpha = Lerp(a0, a1, blend);
    } else if (phase < t2) {
        blend = (1.0f / (t2 - t1)) * (phase - t1);
        self->scale = Lerp(s1, s2, blend);
        self->slot.alpha = Lerp(a1, a2, blend);
    } else {
        self->scale = s2;
        self->slot.alpha = a2;
    }
    switch (self->work.flashPart.role) {
    case HITFLASH_BURST:
        self->scale *= 1.2f;
        break;
    case HITFLASH_RING:
        self->scale *= 0.6f;
        break;
    case HITFLASH_SPARK:
        self->scale *= 0.3f;
        self->slot.alpha *= 0.5f;
        break;
    }
    self->scale *= 1.5f;
    if (self->work.driver) {
        Vec3_Add_DestFirst(&self->pos, &parent, &self->work.offset);
    }
    Vec *camera = &g_drawEffectCamera.eye;
    phase = Vec3_Distance(&self->pos, camera);
    if (100.0f < phase) {
        self->scale *= 0.002f * (phase - 100.0f) + 1.0f;
    }
    Vec pos = self->pos;
    self->slot.SetPositionFromVec(pos);
    self->UpdateSlotRotScale();
    if ((unsigned char)self->slot.resource == FXMODEL_GRAY_HIT) {
        Vec3_Subtract_DestFirst(&delta, &self->pos, camera);
        float inv = 1.0f / Vec3_Magnitude(&delta);
        Vec3_Scale(0.1f * inv, &delta, &delta);
        Vec3_Add_DestFirst(&delta, &self->pos, &delta);
        self->slot.SetPositionFromVec(delta);
    }
}
