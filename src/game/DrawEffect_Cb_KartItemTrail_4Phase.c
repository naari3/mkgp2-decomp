/* DrawEffect_Cb_KartItemTrail_4Phase (0x800C8490): item trail sparkle
 * (resource 0x6D) with a colour per item type (self->variant = 0x65..0x67).
 * Phase 1 pulses outward, 2 scatters and fades, 3 is pulled into the
 * kart's joint 13 and 4 homes onto the tracked item at self->target. self->finished
 * picks the next phase. With self->flags[1] set, it also fades by distance from
 * the camera. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

#include "game/types/PeriodTable.h"

extern PeriodTable DrawEffect_Cb_KartItemTrail_4Phase_rodata_8032A7D0;
extern unsigned char lbl_805DF3D0[];
extern void KartDriver_GetJoint13_WorldPos(Vec *out, void *driver);
extern int Item_AdvanceTrackedHomingState(void *item, Vec *offset, float k);
extern float Vec3_DistanceSqrt(const Vec *a, const Vec *b);

void DrawEffect_Cb_KartItemTrail_4Phase(DrawEffect *self)
{
    PeriodTable periods;
    Vec joint;
    Vec pos;
    float d;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->slot.active = 1;
        switch (self->variant) {
        case 0x66:
            GetSpawnPosition(&self->slot.color, 0.7f, 0.3f, 1.0f);
            break;
        case 0x65:
            GetSpawnPosition(&self->slot.color, 1.0f, 0.3f, 0.5f);
            break;
        case 0x67:
            GetSpawnPosition(&self->slot.color, 1.0f, 0.8f, 0.0f);
            break;
        }
        self->param[0] = 0.0f;
        self->flags[1] = 1;
        self->flags[2] = 0;
        self->state++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            GetSpawnPosition(&self->origin, Rand_RangeFloat(-1.0f, 1.0f), Rand_RangeFloat(-1.0f, 1.0f),
                             Rand_RangeFloat(-1.0f, 1.0f));
            Vec3_Scale(&self->origin, &self->origin, 16.0f);
            self->param[0] = 0.0f;
            self->param[1] = 8.0f * Rand_RangeFloat(0.7f, 1.3f);
            self->param[2] = 0.3f;
            periods = DrawEffect_Cb_KartItemTrail_4Phase_rodata_8032A7D0;
            if (self->flags[2] == 0) {
                self->param[3] = 1.0f / (periods.v[self->flags[0]] + Rand_RangeFloat(-10.0f, 10.0f));
            } else {
                self->param[3] = 1.0f / Rand_RangeFloat(70.0f, 80.0f);
            }
            self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
            self->timers[0] = 90;
            self->flags[2] = 1;
            self->step++;
        case 1:
            break;
        }
        switch (self->finished) {
        case 1:
            DrawEffect_Free(self);
            return;
        case 2:
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            self->state = 4;
            self->step = 0;
            break;
        }
        Vec3_Add_DestFirst(&self->pos, &self->offset, &self->origin);
        self->param[2] = self->param[2] + self->param[3];
        self->scale = self->param[1] * self->param[2];
        if (self->param[2] < 1.0f) {
            self->param[0] += 0.05f;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
        } else {
            self->param[0] = self->param[0] - 2.0f * self->param[3];
            if (self->param[0] < 0.0f) {
                self->param[0] = 0.0f;
                self->step = 0;
            }
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->step++;
        case 1:
            break;
        }
        self->param[0] -= 0.05f;
        if (self->param[0] < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        Vec3_Scale(&self->vel, &self->vel, 0.9f);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->param[2] = 3.0f * self->param[3] + self->param[2];
        self->scale = self->param[1] * self->param[2];
        break;
    case 3:
        switch (self->step) {
        case 0:
            GetSpawnPosition(&self->vel, 0.0f, 0.0f, 0.0f);
            self->param[1] = 0.0f;
            self->param[2] = self->scale;
            self->param[3] = 0.017453289f * Rand_RangeFloat(-5.0f, 5.0f);
            if (self->flags[0] == 0) {
                self->flags[1] = 0;
            }
            self->step++;
        case 1:
            break;
        }
        self->param[1] += 0.04f;
        if (1.0f < self->param[1]) {
            DrawEffect_Free(self);
            return;
        }
        KartDriver_GetJoint13_WorldPos(&joint, self->driver);
        Vec3_Subtract_DestFirst(&self->vel, &joint, &self->pos);
        Vec3_Scale(&self->vel, &self->vel, self->param[1]);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[3]);
        self->scale = self->param[2] * (1.0f - self->param[1]);
        self->param[0] += 0.03f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        break;
    case 4:
        switch (self->step) {
        case 0:
            Vec3_Subtract_DestFirst(&self->offset, &self->pos, V_(self->target, 0xA0));
            self->timers[0] = 30;
            self->step++;
        case 1:
            break;
        }
        if (Item_AdvanceTrackedHomingState(self->target, &self->offset, 1.0f) == 1 || self->timers[0] == 0) {
            self->param[0] -= 0.05f;
            if (self->param[0] < 0.0f) {
                self->slot.visible = 0;
                DrawEffect_Free(self);
                return;
            }
        }
        Vec3_Add_DestFirst(&self->pos, V_(self->target, 0xA0), &self->offset);
        break;
    }

    if (self->flags[1]) {
        d = (Vec3_DistanceSqrt(&self->pos, (Vec *)(lbl_805DF3D0 + 0x80)) - 40.0f) / 20.0f;
        if (1.0f < d) {
            d = 1.0f;
        }
        if (d < 0.0f) {
            d = 0.0f;
        }
        self->slot.alpha = self->param[0] * d;
    } else {
        self->slot.alpha = self->param[0];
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
