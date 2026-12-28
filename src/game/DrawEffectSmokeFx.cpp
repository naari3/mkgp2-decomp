/* DrawEffect callbacks, 0x800C27D4..0x800C4C30: hearts, the surprise ball,
 * star rings, Wario's gas, smoke clouds, sparkles (eff_kira2.dat), the oil
 * pool, the rakugaki pen's ink, the kakukaku smoke and Peach's feathers. */
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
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


#include "game/DrawEffectPool.h"

#include "game/Item.h"
#include "game/types/SpriteSlot.h"

/* rear-wheel joint table {2, 3} */

#define CH (d->children[i])

/* Keep the offset and child-size products separate: each rounds to float. */
static inline float ChildLineScale(float inverseLength, float offset, float childScale, float factor) {
    offset *= inverseLength;
    offset = childScale * offset;
    return factor * offset;
}

/* per child: three times, three scales, three alphas (as Effect_BazookaBlast_Update's) */
DustCurve g_dustBurstCurves[4] = {
    { { 0.0f, 2.0f, 5.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f } },
    { { 2.0f, 7.0f, 11.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 0.0f } },
    { { 5.0f, 7.0f, 11.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f } },
    { { 2.0f, 7.0f, 11.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.6f, 0.0f } }
};

static inline void ApplyDustStage(DrawEffect **slot, const float *row, float phase) {
    if (row[0] <= phase && phase < row[1]) {
        float ratio = phase - row[0];
        ratio *= 1.0f / (row[1] - row[0]);
        (*slot)->scale = ratio * (row[4] - row[3]) + row[3];
        (*slot)->slot.alpha = ratio * (row[7] - row[6]) + row[6];
        (*slot)->scale *= 12.0f;
    }
}

inline void DrawEffect::UpdateChild(DrawEffectWork *group, Vec *delta, int i,
                               const DustCurve *curve, const Vec *globalPosition) {
    if (group->children[i]) {
        if (curve->values[0] <= group->clock.time && group->clock.time < curve->values[2]) {
            int stage;
            for (stage = 0; stage < 2; ++stage) {
                ApplyDustStage(&group->children[i], curve->values + stage, group->clock.time);
            }
        } else {
            group->children[i]->scale = 0.0f;
            group->children[i]->slot.alpha = 0.0f;
        }
        if (i == 3) {
            float magnitude;
            Vec3_Subtract_DestFirst(delta, globalPosition, &pos);
            magnitude = Vec3_Magnitude(delta);
            if (magnitude) {
                Vec3_Scale(1.0f / magnitude, delta, delta);
                Vec3_Add_DestFirst(&group->children[i]->pos, &pos, delta);
            }
        }
        group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
        group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
    }
}

/* joints of the shock ring (Effect_ExplosionDrops_Update), in order */

void Effect_HeartChild_Update(DrawEffect *effect);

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
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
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
void Effect_StarRing_Update(DrawEffect *effect) {
    DrawEffectWork *group = &effect->work;
    int i;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                group->children[i]->slot.BindResourceEx(FXMODEL_STAR1, 0);
                group->children[i]->scale = 0.3f;
                group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
            }
        }
        group->turn.yaw = 0.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        for (i = 0; i < 3; ++i) {
            DrawEffect_FreeAndClear(&group->children[i]);
        }
        effect->Free();
        return;
    }
    group->turn.yaw = Angle_Wrap(0.13962631f + group->turn.yaw);
    for (i = 0; i < 3; ++i) {
        DrawEffect *child = group->children[i];
        if (child) {
            SmokeVec angles = { { 0.0f, 2.0943947f, 4.1887894f } };
            SmokeVec tilts = { { -0.34906578f, 0.0f, 0.34906578f } };
            Vec3_Set(&child->pos, 0.0f, 0.0f, 5.0f);
            Vec2_RotateY(&group->children[i]->pos, &group->children[i]->pos, group->turn.yaw + angles.v[i]);
            Vec2_RotateX(&group->children[i]->pos, &group->children[i]->pos, tilts.v[i]);
            Vec3_Add_DestFirst(&group->children[i]->pos, &effect->pos, &group->children[i]->pos);
            group->children[i]->pos.y += 8.0f;
            group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
        }
    }
}

/* Wario's gas (FXMODEL_WARIO_GAS) behind and above the kart, once through
 * its animation at half speed. */
void Effect_WarioGas_Update(DrawEffect *effect) {
    float matrix[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (effect->work.driver == 0) {
            effect->Free();
            return;
        }
        effect->slot.BindResourceEx(FXMODEL_WARIO_GAS, 0);
        effect->slot.SetAnimSpeed(0.5f);
        effect->scale = 1.0f;
        effect->slot.SetScaleUniform(effect->scale);
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if ((signed char)effect->slot.state == SPRITE_ANIM_DONE) {
        effect->Free();
        return;
    }
    Mtx_TransposeToMtx44(matrix, effect->work.driver->GetKartRootMtx());
    {
        Vec offset = { 0.0f, 10.0f, -10.0f };
        Mtx44_TransformVec3(&effect->pos, matrix, offset);
    }
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}

/* The heart item's hearts (HeartCompoundItem.cpp): spawns the hearts and
 * lets them go to the driver when finished. */
void Effect_HeartCompound_Update(DrawEffect *effect) {
    DrawEffectWork *group = &effect->work;
    int i;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 6; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_HeartChild_Update);
            if (group->children[i]) {
                Vec3_Copy(&group->children[i]->pos, &effect->pos);
            }
        }
        group->flags[0] = 0;
        group->turn.yaw = 0.0f;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
        switch (effect->finished) {
        case 1:
            for (i = 0; i < 6; ++i) {
                if (group->children[i]) {
                    group->children[i]->work.driver = group->driver;
                    group->children[i]->finished = 1;
                    group->children[i] = 0;
                }
            }
            effect->Free();
            break;
        case 2:
            for (i = 0; i < 6; ++i) {
                DrawEffect_FreeAndClear(&group->children[i]);
            }
            effect->Free();
            break;
        }
        break;
    }
}

/* One heart (FXMODEL_HEART): waits until finished, then drifts up, grows
 * and fades, moving with the kart. */
void Effect_HeartChild_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_HEART, 0);
        effect->slot.visible = 0;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
        if (effect->finished) {
            Vec3_Subtract_DestFirst(&effect->vel, &effect->work.origin, &effect->work.offset);
            if (effect->work.driver) {
                Mtx44_GetTranslation_RowMajor(&effect->work.offset, effect->work.driver->GetKartRootMtx());
            }
            ++effect->state;
        }
        break;
    case 2:
        effect->slot.alpha -= 0.02f;
        if (effect->slot.alpha < 0.0f) {
            effect->Free();
            break;
        }
        Vec3_Scale(0.9f, &effect->vel, &effect->vel);
        effect->vel.y = 0.1f;
        effect->scale += 0.01f;
        if (effect->work.driver) {
            Vec translation;
            Vec delta;
            Mtx44_GetTranslation_RowMajor(&translation, effect->work.driver->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&delta, &translation, &effect->work.offset);
            Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
            Vec3_Copy(&effect->work.offset, &translation);
        }
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
        { effect->slot.SetPositionFromVec(effect->pos); }
        effect->slot.SetScaleUniform(effect->scale);
        break;
    }
}

void Effect_HeartCompound_PlaceChildren(DrawEffect *effect, float (*source)[4], float angle, float scale,
                                       float opacity) {
    Vec translation;
    Vec childPos;
    float orientation;
    float tilt;
    DrawEffectWork *ring;
    int i;
    DrawEffect *child;

    Mtx44_GetTranslation_RowMajor(&translation, source);
    {
        RingVec scales = { { 0.8f, 0.6f, 0.4f } };
        RingVec offsets = { { 0.0f, 0.5235987f, 0.87266445f } };
        float signs[2] = { -1.0f, 1.0f };
        ring = &effect->work;
        Vec3_Copy(&effect->pos, &translation);
        effect->rot.y = angle;
        effect->scale = scale;
        effect->slot.alpha = opacity;
        ring->turn.yaw = Angle_Wrap(0.087266445f + ring->turn.yaw);
        for (i = 0; i < 6; ++i) {
            if (ring->children[i]) {
                switch (ring->flags[0]) {
                case 0:
                    orientation = Angle_Wrap(
                        (ring->turn.yaw - offsets.value[i % 3]) * (tilt = signs[i / 3]) + effect->rot.y);
                    tilt *= 0.17453289f * sinf(2.0f * orientation);
                    break;
                case 1:
                    orientation = Angle_Wrap(
                        (1.570796f * (tilt = signs[i / 3]) + effect->rot.y) - 1.5f * offsets.value[i % 3]);
                    tilt *= 0.17453289f * sinf(2.0f * orientation);
                    break;
                }
                child = ring->children[i];
                Vec3_Set(&childPos, 0.0f, 0.0f, 4.0f);
                Vec3_Scale(effect->scale, &childPos, &childPos);
                Vec2_RotateX(&childPos, &childPos, tilt);
                Vec2_RotateY(&childPos, &childPos, orientation);
                childPos.y += -1.5f * effect->scale;
                Vec3_Copy(&child->work.offset, &child->work.origin);
                Vec3_Copy(&child->work.origin, &childPos);
                Vec3_Add_DestFirst(&childPos, &effect->pos, &childPos);
                Vec3_Copy(&ring->children[i]->pos, &childPos);
                ring->children[i]->scale = 1.1f * (effect->scale * scales.value[i % 3]);
                ring->children[i]->slot.alpha = effect->slot.alpha;
                ring->children[i]->slot.SetPositionFromVec(ring->children[i]->pos);
                ring->children[i]->slot.SetScaleUniform(ring->children[i]->scale);
                ring->children[i]->slot.visible = 1;
            }
        }
    }
}

/* Effect_Heart_Update (0x800C3CC8): a heart (FXMODEL_HEART) orbiting the
 * kart at radius 8. It fades in while its timer runs and fades out after. */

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

    self->work.turn.yaw = Angle_Wrap(0.10471973f + self->work.turn.yaw);
    if (self->work.timers[0] != 0) {
        self->slot.alpha += 0.2f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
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
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
    DrawEffect_TickTimers(self->work.timers);
}

/* Frees finished sub-puffs, spawns a new one every ten frames, and ticks
 * the timers. */
void Effect_SmokeCloud_Update(DrawEffect *e) {
    DrawEffectWork *set = &e->work;
    DrawEffect *puff;
    int i;

    switch (e->state) {
    case DRAWEFFECT_STATE_SETUP:
        set->timers[0] = 0;
        e->state++;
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
                set->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
                puff = set->children[i];
                if (puff != 0) {
                    puff->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
                    Vec3_Copy(&puff->pos, &e->pos);
                    puff->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
                    puff->slot.SetRotationZ(puff->rot.z);
                    puff->scale = Rand_RangeFloat(0.6f, 0.8f);
                    Vec3_Scale(0.15f, &puff->vel, &e->vel);
                    puff->vel.x = 0.045f * Rand_RangeFloat(-1.0f, 1.0f) + puff->vel.x;
                    puff->vel.y = 0.045f * Rand_RangeFloat(-1.0f, 1.0f) + puff->vel.y;
                    puff->vel.z = 0.045f * Rand_RangeFloat(-1.0f, 1.0f) + puff->vel.z;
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
    if (e->finished) {
        for (i = 0; i < 8; i++) {
            DrawEffect_FreeAndClear(&set->children[i]);
        }
        e->Free();
    } else {
        DrawEffect_TickTimers(set->timers);
    }
}

/* Moves the enraku smoke cloud (ItemObject_Enraku.cpp) to pos facing dir
 * and shows its live puffs at alpha. */
void Effect_SmokeCloud_DriveSubslots(DrawEffect *e, Vec pos, Vec dir, float alpha) {
    Vec anchor;
    Vec offset;
    DrawEffect *puff;
    DrawEffectWork *set;
    int i;

    if (e == 0) {
        return;
    }
    Vec3_Copy(&e->pos, &pos);
    Vec3_Copy(&e->vel, &dir);
    set = &e->work;
    for (i = 0; i < 8; i++) {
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
        puff->slot.SetPositionFromVec(puff->pos);
        puff->slot.SetScaleUniform(puff->scale);
        DrawEffect_TickTimers(puff->work.timers);
    }
}

/* Effect_Kira2_Tick (0x800C34F8): pulsing sparkle (FXMODEL_KIRA2
 * [eff_kira2.dat]). It waits a random 0..119 frames hidden, then plays one 36-frame
 * pulse (scale 1 + sin over a full turn) while spinning in a random
 * direction, and goes back to waiting. */

void Effect_Kira2_Tick(DrawEffect *self) {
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
    case 2:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->slot.visible = 1;
            self->work.pulseFan.t = 0.0f;
            self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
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
            Angle_Wrap(0.017453289f * (2.0f * self->work.pulseFan.spinDir) + self->rot.z);
        self->slot.SetRotationZ(self->rot.z);
        if (self->work.pulseFan.t < 0.5f) {
            pulse = 1.0f + sinf(0.017453289f * (90.0f * (2.0f * self->work.pulseFan.t) + 270.0f));
        } else {
            pulse = 1.0f + sinf(0.017453289f * (90.0f * (2.0f * (self->work.pulseFan.t - 0.5f)) + 180.0f));
        }
        self->slot.SetScaleUniform(pulse * (self->scale * self->work.pulseFan.size));
        self->work.pulseFan.t += 0.027777778f;
        if (1.0f < self->work.pulseFan.t) {
            self->state = DRAWEFFECT_STATE_RUN;
            self->step = 0;
        }
        break;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* Effect_OilPool_Tick (0x800C3124): a ground-aligned oil pool
 * (FXMODEL_OIL_BASE). It pops in with a sine overshoot, re-aligns to the
 * ground slope whenever it moves, and shrinks or fades on finish. */

void Effect_OilPool_Tick(DrawEffect *self) {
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
        SoundMgr_PlaySE_Positional(0x8F, self->pos, 0);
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
            self->work.splash.t += 0.01f;
            if (1.0f < self->work.splash.t) {
                self->work.splash.t = 1.0f;
            }
            {
                float grow = sinf(0.017453289f * (90.0f * self->work.splash.t));
                self->scale = 4.5f * grow;
            }
            dirty = 1;
        }
        switch (self->finished) {
        case 1:
            self->state = 2;
            self->step = 0;
            break;
        case 2:
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    case 2:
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
            float shrink = sinf(1.570796f * self->work.splash.t);
            self->scale = self->work.splash.startScale * (1.0f - shrink);
        }
        dirty = 1;
        break;
    case 3:
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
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

/* Effect_RakugakiInk_Tick (0x800C2F48): FXMODEL_IT_J_00_RAKUGAKI_PEN_INK puff left
 * where a field item drops. Grows to 2x while drifting down, holds for 120
 * frames, then fades out. */

void Effect_RakugakiInk_Tick(DrawEffect *self) {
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
    case 2:
        if (self->work.timers[0] == 0) {
            self->state++;
        }
        break;
    case 3:
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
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
void DrawEffect_Kakukaku_SpawnChildren(DrawEffect *self) {
    DrawEffectWork *links = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; i++) {
            links->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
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

/* DrawEffect_Kakukaku_Update (0x800C2AAC): drives one kakukaku tyre
 * effect (kakukaku_glow/_smoke.dat) and its three sub-children. The parent
 * trails `pos` on a 0.1 leash, and each child sits on the parent-to-camera line, scaled per
 * resource type (self->variant = 0x5B..0x5D). Children 1 and 2 also cycle a
 * flicker phase. */

void DrawEffect_Kakukaku_Update(DrawEffect *self, Vec pos, float scale, float alpha) {
    Vec diff;
    Vec dir;
    DrawEffectWork *d;
    float len;
    float childScaleA;
    float childScaleB;
    float riseHeight;
    float lineFactor;
    float phase;
    float wave;
    int i;

    if (self != 0) {
        d = &self->work;
        Vec3_Subtract_DestFirst(&diff, &self->pos, &pos);
        len = Vec3_Magnitude(&diff);
        if (0.1f < len) {
            Vec3_Scale(0.1f * (1.0f / len), &diff, &diff);
            Vec3_Add_DestFirst(&self->pos, &pos, &diff);
        }
        childScaleA = 0.5f * scale;
        self->scale = scale;
        childScaleB = 0.6f * scale;
        riseHeight = 3.0f * scale;
        self->slot.alpha = alpha;
        for (i = 0; i < 3; i++) {
            if (CH != 0) {
                CH->slot.alpha = alpha;
                switch (self->variant) {
                case 0:
                    CH->scale = scale;
                    break;
                case 0x5B:
                    CH->scale = childScaleA;
                    break;
                case 0x5C:
                    CH->scale = childScaleB;
                    break;
                case 0x5D:
                    CH->scale = childScaleB;
                    break;
                }
                switch (self->variant) {
                case 0x5B:
                    lineFactor = 3.0f;
                    break;
                case 0x5C:
                    lineFactor = 10.0f;
                    break;
                case 0x5D:
                    lineFactor = 10.0f;
                    break;
                }
                {
                    ChildOffsets offs = { { -1.0f, -1.0f, -1.0f } };
                    Vec3_Subtract_DestFirst(&dir, &self->pos, &g_drawEffectCamera.eye);
                    len = Vec3_Magnitude(&dir);
                    len = 1.0f / len;
                    Vec3_Scale(ChildLineScale(len, offs.v[i], CH->scale, lineFactor), &dir, &dir);
                    Vec3_Add_DestFirst(&CH->pos, &self->pos, &dir);
                    if (i != 0) {
                        phase = CH->work.ramp.t;
                        phase += 0.008333334f;
                        if (1.0f < phase) {
                            phase = 0.0f;
                            CH->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
                        }
                        CH->work.ramp.t = phase;
                        CH->pos.y += riseHeight * phase + -1.0f;
                        CH->rot.z = Angle_Wrap(0.006544983f + CH->rot.z);
                        wave = sinf(0.017453289f * (360.0f * phase + 270.0f));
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

/* Effect_PeachFeather_Tick (0x800C27D4): tumbling feather (resource
 * 0x88) thrown out in a random direction; its horizontal speed decays,
 * it falls with a tumble-dependent rate and follows the kart's motion.
 * It fades after 10 frames, or 120 when spawned without a kart. */

void Effect_PeachFeather_Tick(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_PEACH_FEATHER);
        self->scale = 0.8f;
        if (self->work.driver == 0) {
            self->work.timers[0] = 120;
        } else {
            self->work.timers[0] = 10;
        }
        self->rot.x = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->rot.y = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.tumble.spinX = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->work.tumble.spinY = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 4.0f * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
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
    self->vel.y = self->work.tumble.fall * (-0.2f * FAbs_FloatAsDouble(cosf(self->rot.x)) + (-0.05f));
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
