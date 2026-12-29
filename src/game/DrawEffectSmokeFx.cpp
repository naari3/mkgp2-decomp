/* DrawEffect callbacks, 0x800C27D4..0x800C4C30: hearts, the surprise ball,
 * star rings, Wario's gas, smoke clouds, sparkles (eff_kira2.dat), the oil
 * pool, the rakugaki pen's ink, the kakukaku smoke and Peach's feathers. */
#include "game/GameIds.h"
#include "game/DegToRad.h"
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/MathLib.h"
#include "game/SoundIds.h"
#include "game/types/SmokeVec.h"
#include "game/types/RingVec.h"
#include "game/types/ChildOffsets.h"
#include "game/types/DustCurve.h"
#include "game/types/VfxSlot.h"
#include "game/ItemObjectManager.h"

#include "game/SoundMgr_SE.h"

#include "game/DrawEffectPool.h"

#include "game/types/math_fns.h"

#include "game/DrawEffectSmokeFx.h"

#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/FloatStep.h"

#define CH (d->children[i])

/* The offset and child-size products are separate: each rounds to float. */
static float ChildLineScale(float inverseLength, float offset, float childScale, float factor) {
    offset *= inverseLength;
    offset = childScale * offset;
    return factor * offset;
}

/* per child: three times, three scales, three alphas (as
 * Effect_BazookaBlast_Update's) */
DustCurve g_dustBurstCurves[4] = {
    { { 0.0f, 2.0f, 5.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f } },
    { { 2.0f, 7.0f, 11.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 0.0f } },
    { { 5.0f, 7.0f, 11.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f } },
    { { 2.0f, 7.0f, 11.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.6f, 0.0f } }
};

static void ApplyDustStage(DrawEffect **slot, const float *row, float phase) {
    if (row[0] <= phase && phase < row[1]) {
        float ratio = phase - row[0];
        ratio *= 1.0f / (row[1] - row[0]);
        (*slot)->scale = ratio * (row[4] - row[3]) + row[3];
        (*slot)->slot.alpha = ratio * (row[7] - row[6]) + row[6];
        (*slot)->scale *= 12.0f;
    }
}

/* Child i of a dust group: inside its curve's time range its size and
 * alpha follow the curve's two segments, outside it is hidden; child 3
 * also sits 1 unit from the parent towards globalPosition. */
inline void DrawEffect::UpdateChild(DrawEffectWork *group, Vec *delta, int i,
                               const DustCurve *curve, const Vec *globalPosition) {
    if (group->children[i]) {
        if (curve->values[0] <= group->clock.time && group->clock.time < curve->values[2]) {
            for (int stage = 0; stage < 2; ++stage) {
                ApplyDustStage(&group->children[i], curve->values + stage, group->clock.time);
            }
        } else {
            group->children[i]->scale = 0.0f;
            group->children[i]->slot.alpha = 0.0f;
        }
        if (i == 3) {
            Vec3_Subtract_DestFirst(delta, globalPosition, &pos);
            float magnitude = Vec3_Magnitude(delta);
            if (magnitude) {
                Vec3_Scale(1.0f / magnitude, delta, delta);
                Vec3_Add_DestFirst(&group->children[i]->pos, &pos, delta);
            }
        }
        group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
        group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
    }
}

void Effect_HeartChild_Update(DrawEffect *self);

/* The surprise ball's burst (Item_Explosion.cpp): two flashes, a circle
 * and a sphere (FXMODEL_SURPRISEBALL_*) growing and fading on their own
 * timings. */
void Effect_SurpriseBall_Update(DrawEffect *self) {
    Vec delta;
    int i;
    DrawEffectWork *group = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        for (i = 0; i < 4; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[i]) {
                switch (i) {
                case 0:
                    group->children[i]->slot.BindResourceEx(FXMODEL_SURPRISEBALL_FLASH1, 0);
                    break;
                case 1:
                    group->children[i]->slot.BindResourceEx(FXMODEL_SURPRISEBALL_CIRCLE, 0);
                    break;
                case 2:
                    group->children[i]->slot.BindResourceEx(FXMODEL_SURPRISEBALL_FLASH2, 0);
                    break;
                case 3:
                    group->children[i]->slot.BindResourceEx(FXMODEL_SURPRISEBALL_SPHERE, 0);
                    break;
                }
                Vec3_Copy(&group->children[i]->pos, &self->pos);
            }
        }
        group->clock.time = 0.0f;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    group->clock.time += 0.5f;
    if (11.0f <= group->clock.time) {
        i = 0;
        for (; i < 4; ++i) {
            group->children[i]->Free();
            group->children[i] = 0;
        }
        self->Free();
        return;
    }
    for (i = 0; i < 4; ++i) {
        self->UpdateChild(group, &delta, i, &g_dustBurstCurves[i], &g_drawEffectCamera.eye);
    }
}

/* A ring of stars (FXMODEL_STAR1) turning round the harisenbon's victim
 * (ItemObject_Harisenbon.cpp) until finished. */
void Effect_StarRing_Update(DrawEffect *self) {
    DrawEffectWork *group = &self->work;
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[i]) {
                group->children[i]->slot.BindResourceEx(FXMODEL_STAR1, 0);
                group->children[i]->scale = 0.3f;
                group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
            }
        }
        group->turn.yaw = 0.0f;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        for (i = 0; i < 3; ++i) {
            DrawEffect_FreeAndClear(&group->children[i]);
        }
        self->Free();
        return;
    }
    group->turn.yaw = Angle_Wrap(DEG_TO_RAD(8.0f) + group->turn.yaw);
    for (i = 0; i < 3; ++i) {
        DrawEffect *child = group->children[i];
        if (child) {
            SmokeVec angles = { { 0.0f, DEG_TO_RAD(120.0f), DEG_TO_RAD(240.0f) } };
            SmokeVec tilts = { { DEG_TO_RAD(-20.0f), 0.0f, DEG_TO_RAD(20.0f) } };
            Vec3_Set(&child->pos, 0.0f, 0.0f, 5.0f);
            Vec2_RotateY(&group->children[i]->pos, &group->children[i]->pos, group->turn.yaw + angles.v[i]);
            Vec2_RotateX(&group->children[i]->pos, &group->children[i]->pos, tilts.v[i]);
            Vec3_Add_DestFirst(&group->children[i]->pos, &self->pos, &group->children[i]->pos);
            group->children[i]->pos.y += 8.0f;
            group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
        }
    }
}

/* Wario's gas (FXMODEL_WARIO_GAS) behind and above the kart, once through
 * its animation at half speed. */
void Effect_WarioGas_Update(DrawEffect *self) {
    float matrix[4][4];
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->work.driver == 0) {
            self->Free();
            return;
        }
        self->slot.BindResourceEx(FXMODEL_WARIO_GAS, 0);
        self->slot.SetAnimSpeed(0.5f);
        self->scale = 1.0f;
        self->slot.SetScaleUniform(self->scale);
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if ((signed char)self->slot.state == SPRITE_ANIM_DONE) {
        self->Free();
        return;
    }
    Mtx_TransposeToMtx44(matrix, self->work.driver->GetKartRootMtx());
    {
        Vec offset = { 0.0f, 10.0f, -10.0f };
        Mtx44_TransformVec3(&self->pos, matrix, offset);
    }
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}

/* The heart item's hearts (HeartCompoundItem.cpp): spawns the hearts and
 * lets them go to the driver when finished. */
void Effect_HeartCompound_Update(DrawEffect *self) {
    DrawEffectWork *group = &self->work;
    int i;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 6; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_HeartChild_Update);
            if (group->children[i]) {
                Vec3_Copy(&group->children[i]->pos, &self->pos);
            }
        }
        group->flags[0] = 0;
        group->turn.yaw = 0.0f;
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        switch (self->finished) {
        case 1:
            for (i = 0; i < 6; ++i) {
                if (group->children[i]) {
                    group->children[i]->work.driver = group->driver;
                    group->children[i]->finished = 1;
                    group->children[i] = 0;
                }
            }
            self->Free();
            break;
        case 2:
            for (i = 0; i < 6; ++i) {
                DrawEffect_FreeAndClear(&group->children[i]);
            }
            self->Free();
            break;
        }
        break;
    }
}

/* One heart (FXMODEL_HEART): waits until finished, then drifts up, grows
 * and fades, moving with the kart. */
void Effect_HeartChild_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_HEART, 0);
        self->slot.visible = 0;
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        if (self->finished) {
            Vec3_Subtract_DestFirst(&self->vel, &self->work.origin, &self->work.offset);
            if (self->work.driver) {
                Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
            }
            ++self->state;
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        if (DrawEffect_FadeStep(self, 0.02f)) {
            self->Free();
            break;
        }
        Vec3_Scale(0.9f, &self->vel, &self->vel);
        self->vel.y = 0.1f;
        self->scale += 0.01f;
        if (self->work.driver) {
            Vec translation;
            Vec delta;
            Mtx44_GetTranslation_RowMajor(&translation, self->work.driver->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&delta, &translation, &self->work.offset);
            Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
            Vec3_Copy(&self->work.offset, &translation);
        }
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        { self->slot.SetPositionFromVec(self->pos); }
        self->slot.SetScaleUniform(self->scale);
        break;
    }
}

/* The heart item's six small hearts, two trails of three (each smaller and
 * further behind than the last) on either side, 4 x scale out from the
 * effect at the source matrix's position. Mode 0 turns them round it 5
 * degrees a frame; mode 1 holds them at the sides. Each bobs by 10 degrees
 * as it goes and remembers where it was. */
void DrawEffect::HeartCompound_PlaceChildren(float (*source)[4], float angle, float scale, float opacity) {
    Vec translation;
    Vec childPos;
    float orientation;
    float tilt;
    DrawEffect *child;

    Mtx44_GetTranslation_RowMajor(&translation, source);
    {
        RingVec scales = { { 0.8f, 0.6f, 0.4f } };
        RingVec offsets = { { 0.0f, DEG_TO_RAD(30.0f), DEG_TO_RAD(50.0f) } };
        float signs[2] = { -1.0f, 1.0f };
        DrawEffectWork *ring = &work;
        Vec3_Copy(&pos, &translation);
        rot.y = angle;
        this->scale = scale;
        slot.alpha = opacity;
        ring->turn.yaw = Angle_Wrap(DEG_TO_RAD(5.0f) + ring->turn.yaw);
        for (int i = 0; i < 6; ++i) {
            if (ring->children[i]) {
                switch (ring->flags[0]) {
                case 0:
                    orientation = Angle_Wrap(
                        (ring->turn.yaw - offsets.value[i % 3]) * (tilt = signs[i / 3]) + rot.y);
                    tilt *= DEG_TO_RAD(10.0f) * sinf(2.0f * orientation);
                    break;
                case 1:
                    orientation = Angle_Wrap(
                        (DEG_TO_RAD(90.0f) * (tilt = signs[i / 3]) + rot.y) - 1.5f * offsets.value[i % 3]);
                    tilt *= DEG_TO_RAD(10.0f) * sinf(2.0f * orientation);
                    break;
                }
                child = ring->children[i];
                Vec3_Set(&childPos, 0.0f, 0.0f, 4.0f);
                Vec3_Scale(this->scale, &childPos, &childPos);
                Vec2_RotateX(&childPos, &childPos, tilt);
                Vec2_RotateY(&childPos, &childPos, orientation);
                childPos.y += -1.5f * this->scale;
                Vec3_Copy(&child->work.offset, &child->work.origin);
                Vec3_Copy(&child->work.origin, &childPos);
                Vec3_Add_DestFirst(&childPos, &pos, &childPos);
                Vec3_Copy(&ring->children[i]->pos, &childPos);
                ring->children[i]->scale = 1.1f * (this->scale * scales.value[i % 3]);
                ring->children[i]->slot.alpha = slot.alpha;
                ring->children[i]->slot.SetPositionFromVec(ring->children[i]->pos);
                ring->children[i]->slot.SetScaleUniform(ring->children[i]->scale);
                ring->children[i]->slot.visible = 1;
            }
        }
    }
}

/* A heart (FXMODEL_HEART) orbiting the kart at radius 8. It fades in while
 * its timer runs and fades out after. */

/* Spawned by HeartCompoundItem.cpp. */
void Effect_Heart_Update(DrawEffect *self) {
    float m[4][4];
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_HEART, 0);
        self->slot.alpha = 0.0f;
        self->scale = 1.5f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->work.turn.yaw = Angle_Wrap(DEG_TO_RAD(6.0f) + self->work.turn.yaw);
    if (self->work.timers[0] != 0) {
        DrawEffect_FadeIn(self, 0.2f);
    } else {
        if (DrawEffect_FadeStep(self, 0.05f)) {
            self->Free();
            return;
        }
    }

    if (self->work.driver != 0) {
        Mtx_TransposeToMtx44(m, self->work.driver->GetKartRootMtx());
        Vec3_Set(&self->pos, 0.0f, 8.0f, 8.0f);
        Vec2_RotateY(&self->pos, &self->pos, self->work.turn.yaw);
        Mtx44_TransformVec3(&self->pos, m, self->pos);
    }
    DrawEffect_PlaceSlotUnturned(self);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
    DrawEffect_TickTimers(self->work.timers);
}

/* Frees finished sub-puffs, spawns a new one every ten frames, and ticks
 * the timers. */
void Effect_SmokeCloud_Update(DrawEffect *self) {
    DrawEffectWork *set = &self->work;
    DrawEffect *puff;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        set->timers[0] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    for (i = 0; i < 8; i++) {
        puff = set->children[i];
        if (puff != 0 && puff->finished) {
            puff->Free();
            set->children[i] = 0;
        }
    }
    if (set->timers[0] == 0) {
        for (i = 0; i < 8; i++) {
            if (set->children[i] == 0) {
                set->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
                puff = set->children[i];
                if (puff != 0) {
                    puff->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
                    Vec3_Copy(&puff->pos, &self->pos);
                    puff->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
                    puff->slot.SetRotationZ(puff->rot.z);
                    puff->scale = Rand_RangeFloat(0.6f, 0.8f);
                    Vec3_Scale(0.15f, &puff->vel, &self->vel);
                    puff->vel.x += 0.045f * Rand_RangeFloat(-1.0f, 1.0f);
                    puff->vel.y += 0.045f * Rand_RangeFloat(-1.0f, 1.0f);
                    puff->vel.z += 0.045f * Rand_RangeFloat(-1.0f, 1.0f);
                    puff->slot.visible = 0;
                    puff->slot.alpha = 1.0f;
                    Vec3_Set(&puff->slot.color, 1.0f, 0.3f, 0.5f);
                    puff->work.offset.x = 0.5f * Rand_RangeFloat(-1.0f, 1.0f);
                    puff->work.offset.y = 0.5f * Rand_RangeFloat(-1.0f, 1.0f);
                    puff->work.offset.z = 0.5f * Rand_RangeFloat(-1.0f, 1.0f);
                    puff->work.puff.reach = 0.01f;
                    puff->work.timers[0] = 10;
                    puff->work.flags[0] = 1;
                    puff->work.puff.fade = 1.0f;
                }
                set->timers[0] = 10;
                break;
            }
        }
    }
    if (self->finished) {
        for (i = 0; i < 8; i++) {
            DrawEffect_FreeAndClear(&set->children[i]);
        }
        self->Free();
    } else {
        DrawEffect_TickTimers(set->timers);
    }
}

/* Moves the enraku smoke cloud (ItemObject_Enraku.cpp) to pos facing dir
 * and shows its live puffs at alpha. */
void DrawEffect::SmokeCloud_DriveSubslots(Vec pos, Vec dir, float alpha) {
    Vec anchor;
    Vec offset;
    DrawEffect *puff;

    if (this == 0) {
        return;
    }
    Vec3_Copy(&this->pos, &pos);
    Vec3_Copy(&vel, &dir);
    DrawEffectWork *set = &work;
    for (int i = 0; i < 8; i++) {
        puff = set->children[i];
        if (puff == 0 || !puff->work.flags[0]) {
            continue;
        }
        puff->slot.visible = 1;
        puff->vel.x *= 0.9f;
        puff->vel.z *= 0.9f;
        puff->vel.y += 0.01f;
        Vec3_Add_DestFirst(&puff->pos, &puff->pos, &puff->vel);
        puff->work.puff.reach += 0.5f;
        Vec3_Add_DestFirst(&anchor, &pos, &puff->work.offset);
        Vec3_Subtract_DestFirst(&offset, &puff->pos, &anchor);
        {
            float mag = Vec3_Magnitude(&offset);
            if (puff->work.puff.reach < mag) {
                Vec3_Scale(1.0f / mag * puff->work.puff.reach, &offset, &offset);
                Vec3_Add_DestFirst(&puff->pos, &anchor, &offset);
            }
        }
        puff->scale += 0.05f;
        if (puff->work.timers[0] == 0) {
            puff->work.puff.fade -= 0.1f;
            if (puff->work.puff.fade < 0.0f) {
                puff->slot.visible = 0;
                puff->work.flags[0] = 0;
                puff->finished = 1;
            }
        }
        puff->slot.alpha = puff->work.puff.fade * alpha;
        DrawEffect_PlaceSlotUnturned(puff);
        DrawEffect_TickTimers(puff->work.timers);
    }
}

/* Effect_Kira2_Update's third state; in the second it waits hidden. */
enum { KIRA2_PULSE = 2 };

/* Pulsing sparkle (FXMODEL_KIRA2). It waits a random 0..119 frames hidden,
 * then plays one 36-frame pulse (scale 1 + sin over a full turn) while
 * spinning in a random direction, and goes back to waiting. */
void Effect_Kira2_Update(DrawEffect *self) {
    float pulse;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        self->state++;
        self->step = 0;
    case DRAWEFFECT_STATE_RUN:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->slot.visible = 0;
            self->work.timers[0] = Rand_RangeIntMax(120);
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        if (self->work.timers[0] == 0) {
            self->state++;
            self->step = 0;
        }
        break;
    case KIRA2_PULSE:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->slot.visible = 1;
            self->work.pulseFan.t = 0.0f;
            self->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
            if (Rand_RangeIntMax(15) % 2) {
                self->work.pulseFan.spinDir = 1.0f;
            } else {
                self->work.pulseFan.spinDir = -1.0f;
            }
            self->work.pulseFan.size = 2.0f * Rand_RangeFloat(0.8f, 1.2f);
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        { self->slot.SetPositionFromVec(self->pos); }
        self->rot.z =
            Angle_Wrap(DEG_TO_RAD(2.0f * self->work.pulseFan.spinDir) + self->rot.z);
        self->slot.SetRotationZ(self->rot.z);
        if (self->work.pulseFan.t < 0.5f) {
            pulse = 1.0f + sinf(DEG_TO_RAD(90.0f * (2.0f * self->work.pulseFan.t) + 270.0f));
        } else {
            pulse = 1.0f + sinf(DEG_TO_RAD(90.0f * (2.0f * (self->work.pulseFan.t - 0.5f)) + 180.0f));
        }
        self->slot.SetScaleUniform(pulse * (self->scale * self->work.pulseFan.size));
        self->work.pulseFan.t += 1.0f / 36.0f;
        if (1.0f < self->work.pulseFan.t) {
            self->state = DRAWEFFECT_STATE_RUN;
            self->step = 0;
        }
        break;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* How Effect_OilPool_Update goes away, by the item's `finished`. */
enum { OILPOOL_SHRINK = 2, OILPOOL_FADE = 3 };

/* A ground-aligned oil pool (FXMODEL_OIL_BASE). It pops in with a sine
 * overshoot, re-aligns to the ground slope whenever it moves, and shrinks or
 * fades on finish. */
void Effect_OilPool_Update(DrawEffect *self) {
    float m[4][4];
    int dirty = 0;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_OIL_BASE);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->scale = 0.0f;
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        self->work.splash.t = 0.0f;
        SoundMgr_PlaySE_Positional(SE_OIL_SPREAD, self->pos, 0);
        self->state++;
        dirty = 1;
    case DRAWEFFECT_STATE_RUN:
        if (self->pos.x != self->work.offset.x || self->pos.y != self->work.offset.y ||
            self->pos.z != self->work.offset.z) {
            ItemObject_GetGroundTypeAt(self->pos, &self->pos.y, 0);
            self->rot.x = Item_ProbeForwardGroundPitch(self->pos, 0.0f, 5.0f, 0.0f);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, 0.0f, 5.0f, 0.0f);
            self->pos.y += 1.0f;
            Vec3_Copy(&self->work.offset, &self->pos);
            dirty = 1;
        }
        if (1.0f != self->work.splash.t) {
            Float_StepUp(&self->work.splash.t, 0.01f, 1.0f);
            {
                float grow = sinf(DEG_TO_RAD(90.0f * self->work.splash.t));
                self->scale = 4.5f * grow;
            }
            dirty = 1;
        }
        switch (self->finished) {
        case 1:
            self->state = OILPOOL_SHRINK;
            self->step = 0;
            break;
        case 2:
            self->state = OILPOOL_FADE;
            self->step = 0;
            break;
        }
        break;
    case OILPOOL_SHRINK:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->work.splash.t = 0.0f;
            self->work.splash.startScale = self->scale;
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        self->work.splash.t += 0.06f;
        if (1.0f < self->work.splash.t) {
            self->Free();
            return;
        }
        {
            float shrink = sinf(DEG_TO_RAD(90.0f) * self->work.splash.t);
            self->scale = self->work.splash.startScale * (1.0f - shrink);
        }
        dirty = 1;
        break;
    case OILPOOL_FADE:
        if (DrawEffect_FadeStep(self, 0.05f)) {
            self->Free();
            return;
        }
        break;
    }

    if (dirty) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rot.z, m, m);
        Matrix4_PreMultiplyRotX(self->rot.x, m, m);
        Mtx44_Translate(m, m, self->pos);
        Mtx_TransposeFromMtx44(self->slot.mtx, m);
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* Effect_RakugakiInk_Update's states once it has grown. */
enum { RAKUGAKIINK_HOLD = 2, RAKUGAKIINK_FADE = 3 };

/* FXMODEL_IT_J_00_RAKUGAKI_PEN_INK puff left where a field item drops. Grows
 * to 2x while drifting down, holds for 120 frames, then fades out. */
void Effect_RakugakiInk_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_IT_J_00_RAKUGAKI_PEN_INK);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->scale = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        self->vel.y += -0.05f;
        self->vel.x *= 0.99f;
        self->vel.z *= 0.99f;
        self->scale += 0.2f;
        if (2.0f < self->scale) {
            self->scale = 2.0f;
            self->work.timers[0] = 0x78;
            self->state++;
        }
        break;
    case RAKUGAKIINK_HOLD:
        if (self->work.timers[0] == 0) {
            self->state++;
        }
        break;
    case RAKUGAKIINK_FADE:
        if (DrawEffect_FadeStep(self, 0.05f)) {
            DrawEffect_HideAndFree(self);
            return;
        }
        break;
    }

    { self->slot.SetPositionFromVec(self->pos); }
    { self->slot.SetRotationXYZFromVec(self->rot); }
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
}

/* The kakukaku tyre's smoke and glow (FXMODEL_KAKUKAKU_SMOKE / _GLOW) at
 * one rear wheel, hidden until the owner places them. */
void Effect_Kakukaku_SpawnChildren(DrawEffect *self) {
    DrawEffectWork *links = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; i++) {
            links->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (links->children[i] != 0) {
                if (i == 0) {
                    links->children[i]->slot.BindResourceEx(FXMODEL_KAKUKAKU_SMOKE, 0);
                } else {
                    links->children[i]->slot.BindResourceEx(FXMODEL_KAKUKAKU_GLOW, 0);
                }
                links->children[i]->slot.visible = 0;
                if (i == 2) {
                    links->children[i]->work.ramp.t = 0.5f;
                }
            }
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->finished) {
            for (i = 0; i < 3; i++) {
                DrawEffect_FreeAndClear(&links->children[i]);
            }
            self->Free();
        }
        break;
    }
}

/* Drives one kakukaku tyre effect (kakukaku_glow/_smoke.dat) and its three
 * sub-children. The parent trails `pos` on a 0.1 leash, and each child sits
 * on the parent-to-camera line, scaled per item (variant, an ItemId: the old
 * handle and the two tyre items; 0 for a wheel). Children 1 and 2 also cycle
 * a flicker phase. */
void DrawEffect::Kakukaku_FollowItem(Vec pos, float scale, float alpha) {
    Vec diff;
    Vec dir;
    float childScaleA;
    float childScaleB;
    float riseHeight;
    float lineFactor;

    if (this != 0) {
        DrawEffectWork *d = &work;
        Vec3_Subtract_DestFirst(&diff, &this->pos, &pos);
        float len = Vec3_Magnitude(&diff);
        if (0.1f < len) {
            Vec3_Scale(0.1f * (1.0f / len), &diff, &diff);
            Vec3_Add_DestFirst(&this->pos, &pos, &diff);
        }
        childScaleA = 0.5f * scale;
        this->scale = scale;
        childScaleB = 0.6f * scale;
        riseHeight = 3.0f * scale;
        slot.alpha = alpha;
        for (int i = 0; i < 3; i++) {
            if (CH != 0) {
                CH->slot.alpha = alpha;
                switch (variant) {
                case 0:
                    CH->scale = scale;
                    break;
                case ITEM_ONBORO_HANDLE:
                    CH->scale = childScaleA;
                    break;
                case ITEM_DEKATIBI_TIYA:
                    CH->scale = childScaleB;
                    break;
                case ITEM_KAKUKAKU_TIYA:
                    CH->scale = childScaleB;
                    break;
                }
                switch (variant) {
                case ITEM_ONBORO_HANDLE:
                    lineFactor = 3.0f;
                    break;
                case ITEM_DEKATIBI_TIYA:
                    lineFactor = 10.0f;
                    break;
                case ITEM_KAKUKAKU_TIYA:
                    lineFactor = 10.0f;
                    break;
                }
                {
                    ChildOffsets offs = { { -1.0f, -1.0f, -1.0f } };
                    Vec3_Subtract_DestFirst(&dir, &this->pos, &g_drawEffectCamera.eye);
                    len = Vec3_Magnitude(&dir);
                    len = 1.0f / len;
                    Vec3_Scale(ChildLineScale(len, offs.v[i], CH->scale, lineFactor), &dir, &dir);
                    Vec3_Add_DestFirst(&CH->pos, &this->pos, &dir);
                    if (i != 0) {
                        float phase = CH->work.ramp.t;
                        phase += 1.0f / 120.0f;
                        if (1.0f < phase) {
                            phase = 0.0f;
                            CH->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
                        }
                        CH->work.ramp.t = phase;
                        CH->pos.y += riseHeight * phase + -1.0f;
                        CH->rot.z = Angle_Wrap(DEG_TO_RAD(0.375f) + CH->rot.z);
                        float wave = sinf(DEG_TO_RAD(360.0f * phase + 270.0f));
                        CH->slot.alpha *= ((1.0f + wave) / 2.0f);
                    }
                    if (i != 0) {
                        CH->slot.alpha = 0.0f;
                    }
                    CH->slot.SetPositionFromVec(CH->pos);
                    CH->slot.SetRotationZ(CH->rot.z);
                    CH->slot.SetScaleUniform(CH->scale);
                    CH->slot.visible = 1;
                }
            }
        }
    }
}

/* Tumbling feather (FXMODEL_PEACH_FEATHER) thrown out in a random direction;
 * its horizontal speed decays, it falls with a tumble-dependent rate and
 * follows the kart's motion. It fades after 10 frames, or 120 when spawned
 * without a kart. */
void Effect_PeachFeather_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_PEACH_FEATHER);
        self->scale = 0.8f;
        if (self->work.driver == 0) {
            self->work.timers[0] = 120;
        } else {
            self->work.timers[0] = 10;
        }
        self->rot.x = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        self->rot.y = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        self->work.tumble.spinX = DEG_TO_RAD(Rand_RangeFloat(-10.0f, 10.0f));
        self->work.tumble.spinY = DEG_TO_RAD(Rand_RangeFloat(-10.0f, 10.0f));
        Vec3_Set(&self->vel, 0.0f, 0.0f, 4.0f * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateY(&self->vel, &self->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
        if (self->work.driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
        }
        self->work.tumble.fall = Rand_RangeFloat(0.5f, 1.5f);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 0.05f;
            if (self->slot.alpha <= 0.0f) {
                self->Free();
                return;
            }
        }
        break;
    }

    self->rot.x = Angle_Wrap(self->rot.x + self->work.tumble.spinX);
    self->rot.y = Angle_Wrap(self->rot.y + self->work.tumble.spinY);
    self->vel.y = self->work.tumble.fall * (-0.2f * Math_FAbs(cosf(self->rot.x)) + (-0.05f));
    Vec3_ScaleXZ(&self->vel, &self->vel, 0.8f);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->work.driver != 0) {
        Vec kartPos;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&kartPos, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &kartPos, &self->work.offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->work.offset, &kartPos);
    }
    { self->slot.SetPositionFromVec(self->pos); }
    { self->slot.SetRotationXYZFromVec(self->rot); }
    self->slot.SetScaleUniform(self->scale);
    if (self->work.timers[0] != 0) {
        self->work.timers[0]--;
    }
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}
