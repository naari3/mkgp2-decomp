/* DrawEffect callbacks, 0x800C64A8..0x800C9BE8, the items' own effects: item
 * smoke, Koopa fire, the dossun press, the onchi speaker's sound wave, klaxon
 * notes, flame tips, the dengeki stick glow, the Rally-X smoke, bomb rings,
 * explosions, bazooka blasts, rain and snow and the thunder. */
#include "game/DrawEffectAccess.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectSlotInline.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/CameraView.h"
#include "game/types/PeriodTable.h"

#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"

#include "game/types/math_fns.h"

#include "game/DrawEffectHitFx.h"

#include "game/DrawEffectPool.h"

#include "game/ItemObjectManager.h"

#include "game/types/VfxSlot.h"
#include "game/ItemObjectManager.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectItemFx.h"
#include "game/types/SpriteSlot.h"

/* ---- Effect_BombRing_Update (0x800C64A8): a column (resource
 * 0x7B) standing on the kart at the height of joint 15; it stretches
 * upwards and fades. ---- */

/* ---- Effect_Kansyakudama_Update (0x800C66BC): a sprite (resource
 * 0x59) that keeps its offset from the kart until its animation ends;
 * variant 1 appears four frames late. ---- */

extern void Effect_ExplosionRedOrWhite_Update(DrawEffect *effect);

extern void Effect_ExplosionRing_Update(DrawEffect *effect);

extern void Effect_ExplosionDrops_Update(DrawEffect *effect);

extern void Effect_TipFire_Update(DrawEffect *effect);

/* per child: three times, three scales, three alphas */
float g_kartJointStageParams[3][9] = { 0.0f, 2.0f, 4.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 4.0f, 5.5f, 7.0f, 1.0f, 1.5f, 2.0f, 1.0f, 0.5f, 0.0f };

static inline float stageFraction(float start, float end, float age) {
    return (age - start) * (1.0f / (end - start));
}

static inline float stageValue(float start, float end, float fraction) {
    return start + fraction * (end - start);
}

static inline void interpolate(DrawEffect **child, float *row, float age) {
    if (row[0] <= age && age < row[1]) {
        float t = stageFraction(row[0], row[1], age);
        (*child)->scale = stageValue(row[3], row[4], t);
        (*child)->slot.alpha = stageValue(row[6], row[7], t);
    }
}

static inline void updateChild(float *row, DrawEffectWork *group, DrawEffect *effect, int i) {
    if (group->children[i]) {
        Vec3_Copy(&group->children[i]->pos, &effect->pos);
        if (row[0] <= group->clock.time && group->clock.time < row[2]) {
            {
                int stage;
                for (stage = 0; stage < 2; ++stage) {
                    interpolate(&group->children[i], row + stage, group->clock.time);
                }
            }
        } else {
            group->children[i]->scale = 0.0f;
            group->children[i]->slot.alpha = 0.0f;
        }
        group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
        group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
    }
}

struct JointTable { const char *name[4]; };

static inline int Flash_AnimDone(DrawEffect *self) {
    return self->slot.state;
}

void DrawEffect_Cb_RallyXSmoke_Tick(DrawEffect *self);
void DrawEffect_Cb_ItemSmoke_4Phase(DrawEffect *self);
void DrawEffect_Cb_KoopaFire_Tick(DrawEffect *self);
void DrawEffect_Cb_DossunPressPuff_Tick(DrawEffect *self);
void DrawEffect_Cb_DossunPress_Tick(DrawEffect *self);

void DrawEffect_Cb_OnchiSoundWave_Tick(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(0x3E, 0); /* ef_it_j_02_onchi_sound.dat */
        self->slot.SetUVScroll(0.0f, 0.033333335f);
        self->slot.visible = 0;
        self->work.fade.level = 0.0f;
        self->work.timers[0] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    ItemObject_TickTimers(self->work.timers);
}

/* Called by the Onchi Speaker (ItemObject_OnchiSpeaker.cpp) each frame for
 * its DrawEffect_Cb_OnchiSoundWave_Tick effect: places it between the item and
 * the camera, scales it and fades it in. */
void DrawEffect_OnchiSoundWave_FollowItem(DrawEffect *self, Vec origin, float speed, float alpha) {
    Vec delta;
    Vec pos;

    if (self != 0) {
        Vec3_Subtract_DestFirst(&delta, &origin, &g_drawEffectCamera.eye);
        Vec3_Scale(speed * (2.0f * (1.0f / Vec3_Magnitude(&delta))), &delta, &delta);
        Vec3_Add_DestFirst(&self->pos, &origin, &delta);
        self->scale = 1.5f * speed;
        self->work.fade.level += 0.02f;
        if (1.0f < self->work.fade.level) {
            self->work.fade.level = 1.0f;
        }
        self->slot.alpha = alpha * self->work.fade.level;
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetScaleUniform(self->scale);
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_KlaxonNote_Tick (0x800C968C): a music note (one
 * of resources 0x37..0x39 [klaxon_note1..3.dat]) thrown in the kart's local frame toward joint
 * 0xF, with +-15 degree jitter. It grows and fades over 20 frames. */

void DrawEffect_Cb_KlaxonNote_Tick(DrawEffect *self) {
    float inv[4][4];
    float inv2[4][4];
    float root[4][4];
    Vec joint;
    Vec pos;
    float pitch;
    float yaw;

    switch (self->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        switch (Rand_RangeIntMax(0xF) % 3) {
        case 0:
            self->slot.BindResourceEx(0x37, 0); /* klaxon_note1.dat */
            break;
        case 1:
            self->slot.BindResourceEx(0x38, 0); /* klaxon_note2.dat */
            break;
        case 2:
            self->slot.BindResourceEx(0x39, 0); /* klaxon_note3.dat */
            break;
        }
        Mtx_TransposeToMtx44(inv, self->work.driver->GetKartRootMtx());
        Mtx44_Inverse_GaussJordan(inv, inv);
        Mtx44_TransformVec3(&self->work.offset, inv, self->pos);
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 0xF));
        Mtx_TransposeToMtx44(inv2, self->work.driver->GetKartRootMtx());
        Mtx44_Inverse_GaussJordan(inv2, inv2);
        Mtx44_TransformVec3(&joint, inv2, joint);
        Vec3_Subtract_DestFirst(&self->vel, &joint, &self->work.offset);
        pitch =
            BuildOrientationFromYaw(Vec3_ToPitch(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        yaw = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.5f * Rand_RangeFloat(0.7f, 1.3f));
        Vec2_RotateX(&self->vel, &self->vel, pitch);
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        self->work.flash.t = 0.0f;
        self->work.flash.size = Rand_RangeFloat(0.8f, 1.2f);
        self->state++;
        break;
    }

    self->work.flash.t += 0.05f;
    if (1.0f < self->work.flash.t) {
        self->Free();
        return;
    }
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    Mtx44_TransformVec3(&self->pos, root, self->work.offset);
    self->scale = self->work.flash.t * self->work.flash.size;
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    self->slot.alpha = 2.0f * (1.0f - self->work.flash.t);
    if (1.0f < self->slot.alpha) {
        self->slot.alpha = 1.0f;
    }
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* Dossun landing on a kart: one press flash (resource 0x8D, eff_press1.dat)
 * and eight puffs (0x8E, eff_press2.dat) that fly out in a ring. */
void DrawEffect_Cb_DossunPressSpawner(DrawEffect *self) {
    DrawEffect *e;
    float yaw;
    float step;
    int i;

    e = DrawEffect_SpawnDirect(DrawEffect_Cb_DossunPress_Tick);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    yaw = 0.0f;
    step = 0.785398f;
    for (i = 0; i < 8; i++) {
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_DossunPressPuff_Tick);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->pos);
            e->rot.y = yaw;
        }
        yaw = BuildOrientationFromYaw(step + yaw);
    }
    self->Free();
}

void DrawEffect_Cb_DossunPress_Tick(DrawEffect *self) {
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(0x8D); /* eff_press1.dat */
        self->slot.SetAnimSpeed(1.0f);
        self->scale = 2.0f;
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetScaleUniform(self->scale);
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (Flash_AnimDone(self) == 1) {
        self->Free();
    }
}

void DrawEffect_Cb_DossunPressPuff_Tick(DrawEffect *self) {
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(0x8E); /* eff_press2.dat */
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.5f);
        Vec2_RotateY(&self->vel, &self->vel, self->rot.y);
        self->rot.y = BuildOrientationFromYaw(self->rot.y - 1.570796f);
        self->slot.SetRotationXYZFromVec(self->rot);
        self->scale = 2.0f;
        self->slot.SetScaleUniform(self->scale);
        self->work.timers[0] = 5;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->work.timers[0] == 0) {
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
    }
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_TickTimers(self->work.timers);
}

/* The fire breath flame's effect (HonooNoMotoFlame_Update in
 * HonooNoMotoFlame.cpp): binds
 * resource 0x4B [_flame_tip.dat] hidden; the item drives it each frame with
 * DrawEffect_FlameTip_FollowItem, which grows it in and spawns a
 * DrawEffect_Cb_KoopaFire_Tick flame. */
void DrawEffect_Cb_FlameTip_Init(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(0x4B); /* _flame_tip.dat */
        self->slot.visible = 0;
        self->work.ramp.t = 0.0f;
        self->state = DRAWEFFECT_STATE_RUN;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}

void DrawEffect_FlameTip_FollowItem(DrawEffect *self, float (*mtx)[4]) {
    Vec pos;
    DrawEffect *e;

    if (self != 0) {
        Mtx44_GetTranslation_RowMajor(&self->pos, mtx);
        self->rot.x = Mtx44_GetPitchOfPosZ_Padded(mtx);
        self->rot.y = Mtx44_GetYawOfPosZ_Padded(mtx);
        self->work.ramp.t += 0.05f;
        if (1.0f < self->work.ramp.t) {
            self->work.ramp.t = 1.0f;
        }
        self->scale = self->work.ramp.t;
        self->slot.alpha = 0.2f * self->work.ramp.t;
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetRotationXYZ(BuildOrientationFromYaw(3.141592f + self->rot.x), self->rot.y, 0.0f);
        self->slot.SetScaleUniform(self->scale);
        self->slot.visible = 1;
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_KoopaFire_Tick);
        if (e != 0) {
            e->work.driver = self->work.driver;
            Vec3_Copy(&e->pos, &self->pos);
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.8f * Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX(
                &e->vel, &e->vel,
                BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.x));
            Vec2_RotateY(
                &e->vel, &e->vel,
                BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.y));
        }
    }
}

/* DrawEffect_Cb_KoopaFire_Tick (0x800C8F3C): a flame (resource
 * 0x4A [_koopa_fire2.dat]) that follows the kart at a fixed offset, spins, grows and fades out
 * once its 20-frame timer runs down. */

void DrawEffect_Cb_KoopaFire_Tick(DrawEffect *self) {
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, self->work.driver->GetKartRootMtx());
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(0x4A, 0); /* _koopa_fire2.dat */
        Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &kartPos);
        self->work.impactRing.grow = 0.2f;
        self->work.impactRing.size = 0.8f * Rand_RangeFloat(0.7f, 1.3f);
        self->work.impactRing.fade = 1.0f;
        self->work.impactRing.peakAlpha = 0.6f * Rand_RangeFloat(0.6f, 1.0f);
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.impactRing.spin = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->work.timers[0] = 20;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->work.impactRing.fade -= 0.1f;
        if (self->work.impactRing.fade < 0.0f) {
            self->Free();
            return;
        }
    }
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &kartPos, &self->work.offset);
    self->work.impactRing.grow += 0.05f;
    self->scale = self->work.impactRing.grow * self->work.impactRing.size;
    self->slot.alpha = self->work.impactRing.fade * self->work.impactRing.peakAlpha;
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.impactRing.spin);
    { self->slot.SetPositionFromVec(self->pos); }
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}

/* The electric stick's effect (ItemObject_Tick_Hammer): two
 * hidden matrix-driven children (resources 0x29 and 0x28) that
 * DrawEffect_DengekiStickGlow_FollowItem turns toward the camera on the
 * item's matrix each frame. */
void DrawEffect_Cb_DengekiStickGlow_Init(DrawEffect *self) {
    DrawEffectWork *links = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; i++) {
            links->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (links->children[i] != 0) {
                if (i == 0) {
                    links->children[i]->slot.BindResource(0x29); /* stick_light.dat */
                } else {
                    links->children[i]->slot.BindResource(0x28); /* stick_thunder.dat */
                }
                links->children[i]->slot.SetMatrixSourceEnabled(1);
                links->children[i]->scale = 1.0f;
                links->children[i]->slot.visible = 0;
            }
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        links->children[0]->Free();
        links->children[1]->Free();
        links->children[0] = 0;
        links->children[1] = 0;
        self->Free();
    }
}

void DrawEffect_DengekiStickGlow_FollowItem(DrawEffect *self, float (*mtx)[4], float alpha) {
    float m[4][4];
    float inv[4][4];
    Vec local;
    DrawEffectWork *links;
    int i;

    if (self != 0) {
        Mtx_TransposeToMtx44(m, mtx);
        Mtx44_Inverse_GaussJordan(inv, m);
        Mtx44_TransformVec3(&local, inv, g_drawEffectCamera.eye);
        Matrix4_Identity(inv);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 0.0001f, inv, inv);
        Matrix4_PreMultiplyRotY(BuildOrientationFromYaw(atan2(local.x, local.z)), inv, inv);
        Matrix4_Multiply(m, inv, m);
        Mtx_TransposeFromMtx44(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
        self->slot.alpha = alpha;
        links = &self->work;
        for (i = 0; i < 2; i++) {
            if (links->children[i] != 0) {
                Mtx_Copy(links->children[i]->slot.mtx, self->slot.mtx);
                Vec3_Copy(&links->children[i]->pos, &self->pos);
                links->children[i]->slot.alpha = self->slot.alpha;
                links->children[i]->slot.visible = 1;
            }
        }
    }
}

void DrawEffect_Cb_ItemSmoke_Swarm(DrawEffect *self) {
    DrawEffectWork *links = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 12; i++) {
            links->children[i] = DrawEffect_SpawnDirect(DrawEffect_Cb_ItemSmoke_4Phase);
            if (links->children[i] != 0) {
                links->children[i]->variant = self->variant;
                Vec3_Copy(&links->children[i]->work.offset, &self->pos);
                links->children[i]->work.flags[0] = i % 4;
            }
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    for (i = 0; i < 16; i++) {
        if (links->children[i] != 0) {
            Vec3_Copy(&links->children[i]->work.offset, &self->pos);
        }
    }
    if (self->finished) {
        for (i = 0; i < 16; i++) {
            if (links->children[i] != 0) {
                links->children[i]->work.driver = links->driver;
                links->children[i]->work.target = links->target;
                Vec3_Copy(&links->children[i]->vel, &self->vel);
                links->children[i]->finished = (unsigned char)self->finished;
                links->children[i] = 0;
            }
        }
        self->Free();
    }
}

/* DrawEffect_Cb_ItemSmoke_4Phase (0x800C8490): item smoke puff
 * (resource 0x6D [eff_smoke_normal_w.dat]) with a colour per item type (self->variant = 0x65..0x67).
 * Phase 1 pulses outward, 2 scatters and fades, 3 is pulled into the
 * kart's joint 13 and 4 homes onto the tracked item at self->target. self->finished
 * picks the next phase. With self->flags[1] set, it also fades by distance from
 * the camera. */

void DrawEffect_Cb_ItemSmoke_4Phase(DrawEffect *self) {
    float d;

    switch (self->state) {
    case 0:
        self->slot.BindResourceEx(0x6D, 0); /* eff_smoke_normal_w.dat */
        self->slot.flags = 1;
        switch (self->variant) {
        case ITEM_KINOKO_NO_KONA_HIT:
            Vec3_Set(&self->slot.color, 0.7f, 0.3f, 1.0f);
            break;
        case ITEM_ENRAKU_HIT:
            Vec3_Set(&self->slot.color, 1.0f, 0.3f, 0.5f);
            break;
        case ITEM_ONARA_HIT:
            Vec3_Set(&self->slot.color, 1.0f, 0.8f, 0.0f);
            break;
        }
        self->work.orb.alpha = 0.0f;
        self->work.flags[1] = 1;
        self->work.flags[2] = 0;
        self->state++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            Vec3_Set(&self->work.origin, Rand_RangeFloat(-1.0f, 1.0f), Rand_RangeFloat(-1.0f, 1.0f),
                     Rand_RangeFloat(-1.0f, 1.0f));
            Vec3_Scale(16.0f, &self->work.origin, &self->work.origin);
            self->work.orb.alpha = 0.0f;
            self->work.orb.size = 8.0f * Rand_RangeFloat(0.7f, 1.3f);
            self->work.orb.grow = 0.3f;
            {
                PeriodTable periods = { { 30.0f, 45.0f, 60.0f, 75.0f } };
                if (self->work.flags[2] == 0) {
                    self->work.orb.rate =
                        1.0f / (periods.v[self->work.flags[0]] + Rand_RangeFloat(-10.0f, 10.0f));
                } else {
                    self->work.orb.rate = 1.0f / Rand_RangeFloat(70.0f, 80.0f);
                }
            }
            self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
            self->work.timers[0] = 90;
            self->work.flags[2] = 1;
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        switch (self->finished) {
        case 1:
            self->Free();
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
        Vec3_Add_DestFirst(&self->pos, &self->work.offset, &self->work.origin);
        self->work.orb.grow = self->work.orb.grow + self->work.orb.rate;
        self->scale = self->work.orb.size * self->work.orb.grow;
        if (self->work.orb.grow < 1.0f) {
            self->work.orb.alpha += 0.05f;
            if (1.0f < self->work.orb.alpha) {
                self->work.orb.alpha = 1.0f;
            }
        } else {
            self->work.orb.alpha = self->work.orb.alpha - 2.0f * self->work.orb.rate;
            if (self->work.orb.alpha < 0.0f) {
                self->work.orb.alpha = 0.0f;
                self->step = 0;
            }
        }
        break;
    case 2:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        self->work.orb.alpha -= 0.05f;
        if (self->work.orb.alpha < 0.0f) {
            self->Free();
            return;
        }
        Vec3_Scale(0.9f, &self->vel, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->work.orb.grow = 3.0f * self->work.orb.rate + self->work.orb.grow;
        self->scale = self->work.orb.size * self->work.orb.grow;
        break;
    case 3:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            Vec3_Set(&self->vel, 0.0f, 0.0f, 0.0f);
            self->work.orbAbsorb.t = 0.0f;
            self->work.orbAbsorb.startScale = self->scale;
            self->work.orbAbsorb.spin = 0.017453289f * Rand_RangeFloat(-5.0f, 5.0f);
            if (self->work.flags[0] == 0) {
                self->work.flags[1] = 0;
            }
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        self->work.orbAbsorb.t += 0.04f;
        if (1.0f < self->work.orbAbsorb.t) {
            self->Free();
            return;
        }
        {
            Vec joint;
            KartDriver_GetJoint13_WorldPos(&joint, self->work.driver);
            Vec3_Subtract_DestFirst(&self->vel, &joint, &self->pos);
        }
        Vec3_Scale(self->work.orbAbsorb.t, &self->vel, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.orbAbsorb.spin);
        self->scale = self->work.orbAbsorb.startScale * (1.0f - self->work.orbAbsorb.t);
        self->work.orb.alpha += 0.03f;
        if (1.0f < self->work.orb.alpha) {
            self->work.orb.alpha = 1.0f;
        }
        break;
    case 4:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &self->work.item->position);
            self->work.timers[0] = 30;
            self->step++;
        case DRAWEFFECT_STATE_RUN:
            break;
        }
        if (Item_AdvanceTrackedHomingState(self->work.item, &self->work.offset, 1.0f) == 1 ||
            self->work.timers[0] == 0) {
            self->work.orb.alpha -= 0.05f;
            if (self->work.orb.alpha < 0.0f) {
                DrawEffect_HideAndFree(self);
                return;
            }
        }
        Vec3_Add_DestFirst(&self->pos, &self->work.item->position, &self->work.offset);
        break;
    }

    if (self->work.flags[1]) {
        d = (Vec3_DistanceSqrt(&self->pos, &g_drawEffectCamera.eye) - 40.0f) / 20.0f;
        if (1.0f < d) {
            d = 1.0f;
        }
        if (d < 0.0f) {
            d = 0.0f;
        }
        self->slot.alpha = self->work.orb.alpha * d;
    } else {
        self->slot.alpha = self->work.orb.alpha;
    }
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}

void DrawEffect_Cb_RallyXSmokeSpawner_4Wheel(DrawEffect *self) {
    int i;

    for (i = 0; i < 4; i++) {
        DrawEffect *e = DrawEffect_SpawnDirect(DrawEffect_Cb_RallyXSmoke_Tick);
        if (e != 0) {
            e->variant = (signed char)i;
            Vec3_Copy(&e->pos, &self->pos);
            e->scale = self->scale;
            e->work.driver = self->work.driver;
        }
    }
    self->Free();
}

/* DrawEffect_Cb_RallyXSmoke_Tick (0x800C80C0): smoke puff (resource
 * 0x70) on one of four joints (self->variant). It drifts along that joint's
 * direction in camera space, rides along with the kart's motion, and
 * shrinks away once its 10-frame hold runs out. */

void DrawEffect_Cb_RallyXSmoke_Tick(DrawEffect *self) {
    float inv[4][4];
    /* Local aggregate initializers supply the copied direction and joint tables. */
    Vec dirs[4] = {
        { 0.126f, 0.20099998f, 0.0f },
        { -0.182f, 0.20099998f, 0.0f },
        { -0.168f, -0.20100003f, 0.0f },
        { 0.196f, -0.20100003f, 0.0f },
    };
    Vec v;
    JointTable joints = { {
        "raly_x_smoke__T_T_2_1_joint",
        "raly_x_smoke__T_T_1_1_joint",
        "raly_x_smoke__T_T_4_joint",
        "raly_x_smoke__T_T_3_joint",
    } };
    Vec cur;
    Vec delta;
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(0x70, 0); /* eff_smoke_block.dat */
        self->slot.ResolveJoint(joints.name[self->variant]);
        Vec3_Scale(self->scale, &self->work.offset, &dirs[self->variant]);
        Vec3_Copy(&self->work.origin, &self->pos);
        Vec3_Scale(10.0f, &self->vel, &dirs[self->variant]);
        self->slot.alpha = 1.0f;
        self->work.timers[0] = 10;
        self->work.shrink.step = self->scale / 20.0f;
        if (self->work.driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->work.kartPos, self->work.driver->GetKartRootMtx());
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->scale = self->scale - self->work.shrink.step;
        if (self->scale < 0.0f) {
            self->slot.visible = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Vec3_Scale(0.8f, &self->vel, &self->vel);
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    if (self->work.driver != 0) {
        Mtx44_GetTranslation_RowMajor(&cur, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &cur, &self->work.kartPos);
        Vec3_Add_DestFirst(&self->work.origin, &self->work.origin, &delta);
        Vec3_Copy(&self->work.kartPos, &cur);
    }
    Mtx44_Inverse_GaussJordan(inv, g_drawEffectCamera.world);
    Mtx44_TransformVec3(&v, g_drawEffectCamera.world, self->work.offset);
    Vec3_Subtract_DestFirst(&v, &v, &g_drawEffectCamera.eye);
    Vec3_Add_DestFirst(&self->pos, &self->work.origin, &v);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* ---- Effect_KillerFire_Init (0x800C8038) ---- */
/* Binds resource 0x76 [eff_fire_killer.dat] with its own matrix and hides it; the owner drives it. */

void Effect_KillerFire_Init(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResource(0x76); /* eff_fire_killer.dat */
        effect->slot.SetMatrixSourceEnabled(1);
        effect->rot.z = 0.0f;
        effect->work.wave.phase = 0.0f;
        effect->scale = 1.0f;
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}

/* Called by the missile items (Item_HigeMissile, Item_Tick_Killer2Shot)
 * each frame: hands the item's matrix to its Effect_KillerFire_Init
 * effect. */
void Effect_KillerFire_FollowItem(DrawEffect *self, float (*matrix)[4]) {
    float world[4][4];
    float spin[4][4];
    float pulse;

    if (self != 0) {
        self->rot.z = BuildOrientationFromYaw(0.17453289f + self->rot.z);
        self->work.wave.phase = BuildOrientationFromYaw(0.5235987f + self->work.wave.phase);
        pulse = (float)sin(self->work.wave.phase);
        Mtx_TransposeToMtx44(world, matrix);
        Matrix4_Identity(spin);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, -3.2f, spin, spin);
        Matrix4_PreMultiplyRotZ(self->rot.z, spin, spin);
        Mtx44_Scale_Uniform(0.05f * pulse + 1.0f, spin, spin);
        Matrix4_Multiply(world, spin, world);
        Mtx_TransposeFromMtx44(self->slot.mtx, world);
        Mtx44_GetTranslation_ColMajor(&self->pos, world);
        self->slot.visible = 1;
    }
}

/* ---- Effect_RainOrSnow_Init (0x800C7E8C) ---- */
/* Binds resource 0x7E [rainy.dat] or 0x62 [it_snow.dat] by variant and hides it; the owner drives it. */

void Effect_RainOrSnow_Init(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (effect->variant == 0) {
            effect->slot.BindResourceEx(0x7E, 0); /* rainy.dat */
            effect->slot.SetAnimSpeed(2.5f);
        } else {
            effect->slot.BindResourceEx(0x62, 0); /* it_snow.dat */
            effect->slot.SetAnimSpeed(1.0f);
        }
        effect->slot.visible = 0;
        effect->work.fade.level = 0.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}

/* Called by the cloud item each frame for its Effect_RainOrSnow_Init
 * effect: fade, position, scale and visibility. */
void Effect_RainOrSnow_FollowItem(DrawEffect *self, Vec position, float scale, float alpha) {
    if (self != 0) {
        if (self->work.flags[0] != 0) {
            self->work.fade.level += 0.05f;
            if (1.0f < self->work.fade.level) {
                self->work.fade.level = 1.0f;
            }
        } else {
            self->work.fade.level -= 0.1f;
            if (self->work.fade.level < 0.0f) {
                self->work.fade.level = 0.0f;
            }
        }
        Vec3_Copy(&self->pos, &position);
        self->slot.SetPositionFromVec(self->pos);
        self->scale = scale;
        self->slot.SetScaleVec3(2.0f * self->scale, 2.2f * self->scale, self->scale);
        self->slot.alpha = self->work.fade.level * alpha;
        self->slot.visible = 1;
    }
}

/* ---- Effect_ThunderUp_Init (0x800C7D14) ---- */
/* Binds resource 0x5F [thunder_up.dat] and hides it; the owner drives it. */

void Effect_ThunderUp_Init(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(0x5F, 0); /* thunder_up.dat */
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}

/* Called by the cloud item (Item_Kumo.cpp) each frame: moves its
 * Effect_ThunderUp_Init effect to the item, restarting the animation, and
 * scales and fades it. */
void Effect_ThunderUp_FollowItem(DrawEffect *self, Vec pos, float scale, float alpha) {
    if (self != 0) {
        if (self->work.flags[1] && !self->work.flags[0]) {
            self->slot.SetAnimFrame(0.0f);
            self->slot.visible = 1;
            self->work.flags[1] = 0;
        }
        if ((signed char)self->slot.state == SPRITE_ANIM_DONE) {
            self->slot.visible = 0;
        }
        if (self->work.flags[0]) {
            self->slot.visible = 0;
        }
        Vec3_Copy(&self->pos, &pos);
        self->slot.SetPositionFromVec(self->pos);
        self->scale = 0.7f * scale;
        self->slot.SetScaleUniform(self->scale);
        self->slot.alpha = alpha;
    }
}

/* ---- Effect_BazookaBlast_Update (0x800C7918) ---- */
/* Three sprites (resources 0x5C..0x5E [bazooka_exp_l/_s, bazooka_flash])
 * following a point on the kart; each
 * runs its own two-stage scale and alpha curve over the effect's age. */

void Effect_BazookaBlast_Update(DrawEffect *effect) {
    int i;
    float matrix[4][4];
    DrawEffectWork *group = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                switch (i) {
                case 0:
                    group->children[i]->slot.BindResourceEx(0x5C, 0); /* bazooka_flash.dat */
                    break;
                case 1:
                    group->children[i]->slot.BindResourceEx(0x5D, 0); /* bazooka_exp_s.dat */
                    break;
                case 2:
                    group->children[i]->slot.BindResourceEx(0x5E, 0); /* bazooka_exp_l.dat */
                    break;
                }
            }
        }
        group->clock.time = 0.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    group->clock.time += 0.5f;
    if (7.0f < group->clock.time) {
        group->children[0]->Free();
        group->children[1]->Free();
        group->children[2]->Free();
        group->children[0] = 0;
        group->children[1] = 0;
        group->children[2] = 0;
        effect->Free();
        return;
    }
    Mtx_TransposeToMtx44(matrix, group->driver->GetKartRootMtx());
    Mtx44_TransformVec3(&effect->pos, matrix, group->offset);
    for (i = 0; i < 3; ++i) {
        updateChild(g_kartJointStageParams[i], group, effect, i);
    }
}

/* ---- Effect_Explosion_Compound_Update (0x800C7658) ---- */
/* An explosion: spawns the two fireballs, the scorch, the shock ring and
 * the sparks; when the owner ends it, throws six pieces outwards. */

void Effect_Explosion_Compound_Update(DrawEffect *effect) {
    DrawEffect *child;
    int i;
    float angle;
    DrawEffect *piece;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; ++i) {
            child = DrawEffect_SpawnDirect(Effect_ExplosionRedOrWhite_Update);
            if (child) {
                child->variant = (unsigned char)i;
                Vec3_Copy(&child->pos, &effect->pos);
                child->scale = effect->scale;
                child->work.flags[0] = effect->work.flags[0];
            }
            if (i == 0) {
                effect->work.children[0] = child;
            }
        }
        child = DrawEffect_SpawnDirect(Effect_ExplosionRing_Update);
        if (child) {
            Vec3_Copy(&child->pos, &effect->pos);
            child->scale = effect->scale;
            child->work.flags[0] = effect->work.flags[0];
        }
        child = DrawEffect_SpawnDirect(Effect_ExplosionDrops_Update);
        if (child) {
            Vec3_Copy(&child->pos, &effect->pos);
            child->scale = effect->scale;
            child->work.flags[0] = effect->work.flags[0];
        }
        if (!effect->work.flags[0]) {
            for (i = 0; i < 10; ++i) {
                child = DrawEffect_SpawnDirect(Effect_TipFire_Update);
                if (child) {
                    Vec3_Copy(&child->pos, &effect->pos);
                    child->scale = effect->scale;
                    child->work.flags[0] = effect->work.flags[0];
                }
            }
        }
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
        if (effect->finished) {
            if (effect->work.children[0]) {
                effect->work.children[0]->finished = 1;
            }
            effect->work.children[0] = 0;
            angle = 0.0f;
            for (i = 0; i < 6; ++i) {
                piece = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (piece) {
                    Vec offset;
                    Vec3_Set(&piece->vel, 0.0f, 0.0f, 1.0f);
                    Vec2_RotateY(
                        &piece->vel, &piece->vel,
                        BuildOrientationFromYaw(angle + 0.017453289f * Rand_RangeFloat(-5.0f, 5.0f)));
                    Vec3_Scale(effect->scale * Rand_RangeFloat(15.0f, 30.0f), &offset, &piece->vel);
                    Vec3_Add_DestFirst(&piece->pos, &effect->pos, &offset);
                    Vec3_Scale(effect->scale * Rand_RangeFloat(0.5f, 1.0f), &piece->vel, &piece->vel);
                    if (!effect->work.flags[0]) {
                        piece->work.flags[1] = 4;
                    } else {
                        piece->work.flags[1] = 2;
                    }
                    piece->work.flags[3] = 1;
                    Vec3_Set(&piece->work.offset, 0.1f, 0.1f, 0.1f);
                }
                angle = BuildOrientationFromYaw(1.0471973f + angle);
            }
            effect->Free();
        }
        break;
    }
}

/* ---- Effect_ExplosionRedOrWhite_Update (0x800C746C) ---- */
/* Fireball of an explosion: resource 0x77 (variant 0, waits for its owner)
 * or 0x78 (variant 1, nudged towards the camera). */

void Effect_ExplosionRedOrWhite_Update(DrawEffect *effect) {
    Vec direction;
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) {
            effect->slot.BindResource(0x77); /* exp_red.dat */
        } else {
            effect->slot.BindResource(0x78); /* exp_white.dat */
        }
        effect->slot.SetUVScroll(0.0f, 0.02f);
        effect->work.scaled.base = effect->scale;
        effect->work.scaled.grow = 0.0f;
        effect->slot.alpha = 1.0f;
        if (effect->variant != 0) {
            Vec3_Subtract_DestFirst(&direction, &g_drawEffectCamera.eye, &effect->pos);
            Vec3_Scale(0.1f * (1.0f / Vec3_Magnitude(&direction)), &direction, &direction);
            Vec3_Add_DestFirst(&effect->pos, &effect->pos, &direction);
        }
        ++effect->state;
        /* fall through: the first growth step runs in the same update */
    case 1:
        effect->work.scaled.grow += 0.2f;
        if (1.0f < effect->work.scaled.grow) {
            effect->work.scaled.grow = 1.0f;
            if (effect->finished != 0 || effect->variant != 0) {
                ++effect->state;
            }
        }
        break;
    case 2:
        if (effect->variant == 0) {
            effect->slot.alpha -= 0.025f;
        } else {
            effect->slot.alpha -= 0.1f;
        }
        if (effect->slot.alpha <= 0.0f) {
            effect->Free();
            return;
        }
        break;
    }
    effect->scale = 3.0f * (effect->work.scaled.base * effect->work.scaled.grow);
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetScaleUniform(effect->scale);
}

/* ---- Effect_ExplosionRing_Update (0x800C7230) ---- */
/* Ground scorch of an explosion (resource 0x79 [exp_ring.dat]): grows on the ground and fades. */

void Effect_ExplosionRing_Update(DrawEffect *effect) {
    float matrix[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResource(0x79); /* exp_ring.dat */
        effect->slot.SetMatrixSourceEnabled(1);
        ItemObject_GetGroundTypeAt(effect->pos, &effect->pos.y, 0);
        effect->rot.x = Item_ProbeForwardGroundPitch(effect->pos, 0.0f, 10.0f, 0.0f);
        effect->rot.z = Item_ProbeLateralGroundPitch(effect->pos, 0.0f, 10.0f, 0.0f);
        effect->pos.y += 2.0f;
        effect->work.scaled.base = effect->scale;
        effect->work.scaled.grow = 0.0f;
        effect->work.timers[0] = 5;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!effect->work.timers[0]) {
        effect->slot.alpha -= 0.03f;
        if (effect->slot.alpha <= 0.0f) {
            effect->Free();
            return;
        }
    }
    effect->work.scaled.grow += 0.1f;
    effect->scale = 3.0f * (effect->work.scaled.base * effect->work.scaled.grow);
    Matrix4_Identity(matrix);
    Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
    Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
    Mtx44_Translate(matrix, matrix, effect->pos);
    Mtx_TransposeFromMtx44(effect->slot.mtx, matrix);
    ItemObject_TickTimers(effect->work.timers);
}

/* ---- Effect_ExplosionDrops_Update (0x800C6F94) ---- */
/* Ground shock ring of an explosion (resource 0x7A [exp_drop.dat]); it steps through a
 * chain of 15 joints while it grows, then fades. */

/* joints of the shock ring (Effect_ExplosionDrops_Update), in order */
const char *g_driftExplosionJointNames[15] = {
    "ef_explosion_dr1_joint",
    "ef_explosion_dr2_joint",
    "ef_explosion_dr3_joint",
    "ef_explosion_dr4_joint",
    "ef_explosion_dr5_joint",
    "ef_explosion_dr6_joint",
    "ef_explosion_dr7_joint",
    "ef_explosion_dr8_joint",
    "ef_explosion_dr9_joint",
    "ef_explosion_dr10_joint",
    "ef_explosion_dr11_joint",
    "ef_explosion_dr12_joint",
    "ef_explosion_dr13_joint",
    "ef_explosion_dr14_joint",
    "ef_explosion_dr15_joint"
};

void Effect_ExplosionDrops_Update(DrawEffect *effect) {
    float maximum;
    signed char oldJoint;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        float matrix[4][4];
        effect->slot.BindResource(0x7A); /* exp_drop.dat */
        effect->slot.SetMatrixSourceEnabled(1);
        ItemObject_GetGroundTypeAt(effect->pos, &effect->pos.y, 0);
        effect->rot.x = Item_ProbeForwardGroundPitch(effect->pos, 0.0f, 10.0f, 0.0f);
        effect->rot.z = Item_ProbeLateralGroundPitch(effect->pos, 0.0f, 10.0f, 0.0f);
        effect->pos.y += 2.0f;
        effect->scale = 3.0f * effect->scale;
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
        Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
        Mtx44_Translate(matrix, matrix, effect->pos);
        Mtx_TransposeFromMtx44(effect->slot.mtx, matrix);
        effect->work.ramp.t = 0.0f;
        effect->work.flags[0] = -1;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    maximum = 1.0f;
    effect->work.ramp.t += 0.033333335f;
    if (maximum <= effect->work.ramp.t) {
        effect->work.ramp.t = maximum;
        effect->slot.alpha -= 0.1f;
        if (effect->slot.alpha <= 0.0f) {
            effect->Free();
            return;
        }
    }
    oldJoint = effect->work.flags[0];
    effect->work.flags[0] = (signed char)(14.0f * effect->work.ramp.t);
    if ((unsigned int)effect->work.flags[0] >= 15U) {
        effect->work.flags[0] = 14;
    }
    if (oldJoint != effect->work.flags[0]) {
        effect->slot.ResolveJoint(g_driftExplosionJointNames[effect->work.flags[0]]);
    }
    ItemObject_TickTimers(effect->work.timers);
}

/* ---- Effect_TipFire_Update (0x800C6DB4) ---- */
/* A spark (resource 0x72 [eff_tip_fire.dat]) thrown up by an explosion; it falls and fades. */

void Effect_TipFire_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(0x72, 0); /* eff_tip_fire.dat */
        Vec3_Set(&effect->vel, 0.0f, Rand_RangeFloat(3.0f, 5.0f), 0.0f);
        Vec2_RotateX(&effect->vel, &effect->vel, 0.017453289f * Rand_RangeFloat(0.0f, 60.0f));
        Vec2_RotateY(&effect->vel, &effect->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        Vec3_Scale(effect->scale, &effect->vel, &effect->vel);
        effect->scale *= Rand_RangeFloat(3.0f, 6.0f);
        effect->slot.SetScaleUniform(effect->scale);
        effect->work.timers[0] = (signed char)Rand_RangeInt(30, 60);
        effect->slot.alpha = 1.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!effect->work.timers[0]) {
        effect->slot.alpha -= 0.05f;
        if (effect->slot.alpha < 0.0f) {
            effect->Free();
            return;
        }
    }
    effect->vel.y -= 0.15f;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    effect->slot.SetPositionFromVec(effect->pos);
    ItemObject_TickTimers(effect->work.timers);
}

/* ---- Effect_TipSparkPair_Update (0x800C6CB0) ---- */
/* Parent of two sparks (resource 0x8F [eff_tip_spark.dat]) and their looping sound. */

void Effect_TipSparkPair_Update(DrawEffect *effect) {
    DrawEffectWork *group = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        int i;
        for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                group->children[i]->slot.BindResourceEx(0x8F, 0); /* eff_tip_spark.dat */
                group->children[i]->slot.visible = 0;
            }
        }
    }
        group->flags[0] = -1;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->finished) {
        group->children[0]->Free();
        group->children[1]->Free();
        group->children[0] = 0;
        group->children[1] = 0;
        if (group->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0xBA, group->flags[0]);
            group->flags[0] = -1;
        }
        effect->Free();
    }
}

/* Called by the bomb items (BombItem_Active, Item_NezumiBakudan,
 * JigenBakudanItem) each frame for their Effect_TipSparkPair_Update
 * effect: moves the two orbiting children and keeps their positional
 * sound. */
void Effect_TipSparkPair_FollowItem(DrawEffect *self, Vec position, float scale, float alpha) {
    if (self != 0) {
        DrawEffectWork *group = &self->work;
        int i;
        float childScale;
        Vec3_Copy(&self->pos, &position);
        group->turn.yaw = BuildOrientationFromYaw(0.26179934f + group->turn.yaw);
        childScale = 0.2f * scale;
        for (i = 0; i < 2; i++) {
            if (group->children[i] != 0) {
                Vec3_Copy(&group->children[i]->pos, &position);
                group->children[i]->pos.x += Rand_RangeFloat(-0.5f, 0.5f);
                group->children[i]->pos.y += Rand_RangeFloat(-0.5f, 0.5f);
                group->children[i]->pos.z += Rand_RangeFloat(-0.5f, 0.5f);
                if (i != 0) {
                    group->children[i]->rot.z = group->turn.yaw;
                } else {
                    group->children[i]->rot.z = -group->turn.yaw;
                }
                group->children[i]->scale = childScale;
                if (i != 0) {
                    float pulse = (float)sin(group->turn.yaw);
                    group->children[i]->scale *= 0.2f * pulse + 1.0f;
                } else {
                    float pulse = (float)sin(BuildOrientationFromYaw(1.570796f + group->turn.yaw));
                    group->children[i]->scale *= 0.2f * pulse + 1.0f;
                }
                group->children[i]->slot.alpha = alpha;
                group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                group->children[i]->slot.SetRotationZ(group->children[i]->rot.z);
                group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                group->children[i]->slot.visible = 1;
            }
        }
        if (group->flags[0] < 0) {
            group->flags[0] = SoundMgr_CountActiveSEInstances(0xBA);
            if (group->flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0xBA, self->pos, group->flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0xBA, self->pos, group->flags[0]);
        }
    }
}

/* ---- Effect_TipSparkBurst_Update (0x800C68A8) ---- */
/* A short-lived spark (resource 0x8F [eff_tip_spark.dat]) flying off in a random direction. */

void Effect_TipSparkBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(0x8F, 0); /* eff_tip_spark.dat */
        effect->work.timers[0] = Rand_RangeInt(2, 6);
        Vec3_Set(&effect->vel, 0.0f, 0.0f, 0.5f);
        Vec2_RotateX(&effect->vel, &effect->vel, 0.017453289f * Rand_RangeFloatMax(360.0f));
        Vec2_RotateY(&effect->vel, &effect->vel, 0.017453289f * Rand_RangeFloatMax(360.0f));
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!effect->work.timers[0]) {
        effect->Free();
        return;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    effect->rot.z = 0.017453289f * Rand_RangeFloatMax(360.0f);
    effect->scale = Rand_RangeFloat(0.2f, 0.5f);
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    ItemObject_TickTimers(effect->work.timers);
}

void Effect_Kansyakudama_Update(DrawEffect *effect) {
    Vec position;
    if (effect->work.driver) {
        Mtx44_GetTranslation_RowMajor(&position, effect->work.driver->GetKartRootMtx());
    }
    switch (effect->state) {
    case 0:
        effect->slot.BindResourceEx(0x59, 0); /* kansyakudama.dat */
        effect->slot.SetAnimSpeed(0.25f);
        if (effect->work.driver) {
            Vec3_Subtract_DestFirst(&effect->work.offset, &effect->pos, &position);
        }
        effect->scale = 3.0f;
        if (effect->variant) {
            effect->work.timers[0] = 4;
        } else {
            effect->work.timers[0] = 0;
        }
        effect->slot.visible = 0;
        ++effect->state;
    case 1:
        if (effect->work.timers[0] == 0) {
            effect->slot.visible = 1;
            effect->slot.SetAnimFrame(0.0f);
            ++effect->state;
        }
        break;
    case 2:
        if ((signed char)effect->slot.state == SPRITE_ANIM_DONE) {
            effect->Free();
            break;
        }
        if (effect->work.driver) {
            Vec3_Add_DestFirst(&effect->pos, &position, &effect->work.offset);
        }
        effect->slot.SetPositionFromVec(effect->pos);
        effect->slot.SetScaleUniform(effect->scale);
        break;
    }
    ItemObject_TickTimers(effect->work.timers);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}

void Effect_BombRing_Update(DrawEffect *effect) {
    Vec root;
    Mtx44_GetTranslation_RowMajor(&root, effect->work.driver->GetKartRootMtx());
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        Vec joint;
        effect->slot.BindResource(0x7B); /* eff_bom_ring_anim.dat */
        effect->slot.SetAnimSpeed(4.0f);
        effect->rot.x = 3.141592f;
        effect->scale *= 0.12f;
        effect->work.ramp.t = 0.0f;
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(effect->work.driver, 15));
        effect->pos.y = 4.0f * effect->work.driver->GetItemSizeFactor() + joint.y;
        Vec3_Subtract_DestFirst(&effect->work.offset, &effect->pos, &root);
        effect->work.timers[0] = 5;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (!effect->work.timers[0]) {
        effect->slot.alpha -= 0.2f;
        if (effect->slot.alpha < 0.0f) {
            effect->Free();
            return;
        }
    }
    effect->work.ramp.t += 0.3f;
    Vec3_Add_DestFirst(&effect->pos, &root, &effect->work.offset);
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetRotationXYZFromVec(effect->rot);
    effect->slot.SetScaleVec3(effect->scale, effect->scale * effect->work.ramp.t, effect->scale);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    ItemObject_TickTimers(effect->work.timers);
}
