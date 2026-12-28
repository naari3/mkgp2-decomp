#include "game/types/DrawEffect.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/Vec.h"

#include "game/speed_curves.h"
static const float footKeys[5][9] = {
    {1.0f, 5.0f, 7.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 5.0f, 8.0f, 0.5f, 1.2f, 1.2f, 1.0f, 1.0f, 0.0f},
    {1.0f, 6.0f, 10.0f, 0.3f, 0.96f, 1.5f, 1.0f, 1.0f, 0.0f},
    {1.0f, 6.0f, 10.0f, 0.1f, 0.6f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 8.0f, 11.0f, 0.1f, 0.87f, 1.2f, 1.0f, 1.0f, 0.0f}
};
const unsigned char g_kartFootResources[3][3][3] = {{{0x1F, 0x22, 0x00}, {0x23, 0x00, 0x00}, {0x00, 0x00, 0x00}}, {{0x20, 0x22, 0x00}, {0x23, 0x23, 0x00}, {0x24, 0x00, 0x00}}, {{0x21, 0x22, 0x00}, {0x23, 0x23, 0x23}, {0x24, 0x24, 0x00}}};
static const unsigned char footKeyIdx[3][3][3] = {{{0x00, 0x00, 0x00}, {0x02, 0x00, 0x00}, {0x00, 0x00, 0x00}}, {{0x01, 0x01, 0x00}, {0x02, 0x02, 0x00}, {0x03, 0x00, 0x00}}, {{0x01, 0x01, 0x00}, {0x02, 0x02, 0x02}, {0x04, 0x04, 0x00}}};
static const float footRoleScale[3] = {0.0f, 20.0f, 100.0f};
static const float footBase[3][3] = {{0.0f, 0.0f, 0.0f}, {0.0f, 3.0f, 5.0f}, {0.0f, 4.0f, 0.0f}};
#include "game/types/CameraView.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/DrawEffectPool.h"
#include "game/VfxSlot.h"
struct DrawEffect;
#include "game/DrawEffectPool.h"
#define BANK (self->work.flags[0])
#define ROLE (self->work.flags[1])
#define SLOT (self->work.flags[2])
void KartFootEffect_Tick(DrawEffect *self) {
    Vec parent, delta;
    float t0, t1, t2, s0, s1, s2, a0, a1, a2, phase, blend;
    Vec *camera;
    if (self->work.driver) {
        Mtx44_GetTranslation_RowMajor(&parent, self->work.driver->GetKartRootMtx());
    }
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.resource = g_kartFootResources[BANK][ROLE][SLOT];
        VfxSlot_BindResourceEx(&self->slot, (unsigned char)self->slot.resource, 0);
        if (ROLE == 1) {
            self->rot.z = 0.017453289f * footRoleScale[SLOT];
        }
        self->work.foot.time = 0.0f;
        self->work.foot.keyOffset = footBase[BANK][SLOT];
        if (self->work.driver) {
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &parent);
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->work.foot.time += 0.6666667f;
    phase = self->work.foot.time;
    if (20.0f < phase) {
        DrawEffect_Free(self);
        return;
    }
    {
        int k = footKeyIdx[BANK][ROLE][SLOT];
        t0 = self->work.foot.keyOffset + footKeys[k][0];
        t1 = self->work.foot.keyOffset + footKeys[k][1];
        t2 = self->work.foot.keyOffset + footKeys[k][2];
        s0 = footKeys[k][3];
        s1 = footKeys[k][4];
        s2 = footKeys[k][5];
        a0 = footKeys[k][6];
        a1 = footKeys[k][7];
        a2 = footKeys[k][8];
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
    camera = &g_drawEffectCamera.eye;
    phase = Vec3_DistanceSqrt(&self->pos, camera);
    if (100.0f < phase) {
        self->scale *= 0.002f * (phase - 100.0f) + 1.0f;
    }
    Vec pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, pos);
    DrawEffect_UpdateSlotRotScale(self);
    if ((unsigned char)self->slot.resource == 0x22) {
        Vec3_Subtract_DestFirst(&delta, &self->pos, camera);
        {
            float inv = 1.0f / Vec3_Magnitude_Wrapper(&delta);
            Vec3_Scale(0.1f * inv, &delta, &delta);
            Vec3_Add_DestFirst(&delta, &self->pos, &delta);
        }
        Vec attractor = delta;
        VfxSlot_SetPositionFromVec(&self->slot, attractor);
    }
}

#include "game/DrawEffectSpawn.h"
#include "game/KartFootEffect.h"

void KartFootEffect_Spawn(DrawEffect *self) {
    int bank, role, slot;
    DrawEffect *child;
    switch (self->type) {
    case 2:
        bank = 0;
        break;
    case 3:
        bank = 1;
        break;
    case 4:
        bank = 2;
        break;
    }
    for (role = 0; role < 3; role++) {
        for (slot = 0; slot < 3; slot++) {
            if (g_kartFootResources[bank][role][slot]) {
                child = DrawEffect_SpawnDirect(KartFootEffect_Tick);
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
    DrawEffect_Free(self);
}
