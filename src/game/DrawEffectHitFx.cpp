/* DrawEffect callbacks, 0x800C4C30..0x800C64A8: sparks, star bursts, glow
 * trails, spark sprays, the sparks circling a kart, smoke pieces and hit
 * splashes. */
#include "game/DrawEffectAccess.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectFreeInline.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"
#include "game/Item.h"
#include "game/types/VfxSlot.h"

struct StarJoints { const char *joints[3]; };

inline void DrawEffect::ReleaseSprayChildren(DrawEffectWork *group) {
    int index;
    for (index = 0; index < 8; ++index) {
        DrawEffect_FreeAndClear(&group->children[index]);
    }
    Free();
}

/* Defined below. */
void Effect_SparkPlain_Update(DrawEffect *effect);
void Effect_StarBurst_Update(DrawEffect *effect);

/* A trail of sixteen glows that follow one another: by variant
 * maruboke_g.dat (0x8A), eff_tip_aura_w.dat (0x89), spark_mario.dat (0x57)
 * or spark_luigi.dat (0x58). */

void Effect_GlowTrail_Update(DrawEffect *self) {
    int i;
    int shift;
    DrawEffectWork *group = &self->work;
    float ordinal;
    int spawn;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (spawn = 0; spawn < 16; ++spawn) {
            group->children[spawn] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[spawn]) {
                switch (self->variant) {
                case 0:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_MARUBOKE_G, 0);
                    break;
                case 1:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_TIP_AURA_W, 0);
                    break;
                case 2:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_SPARK_MARIO, 0);
                    break;
                case 3:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_SPARK_LUIGI, 0);
                    break;
                }
                Vec3_Copy(&group->children[spawn]->slot.color, &self->slot.color);
                Vec3_Copy(&group->children[spawn]->pos, &self->pos);
            }
        }
        group->ramp.t = 0.0f;
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        group->ramp.t += 0.05f;
        if (1.0f < group->ramp.t) {
            group->ramp.t = 1.0f;
        }
        for (shift = 0; shift < 15; ++shift) {
            if (group->children[15 - shift] && group->children[14 - shift]) {
                Vec3_Copy(&group->children[15 - shift]->pos, &group->children[14 - shift]->pos);
            }
        }
        if (group->children[0]) {
            Vec3_Copy(&group->children[0]->pos, &self->pos);
        }
        ordinal = 0.0f;
        for (i = 0; i < 16; ++i, ordinal += 1.0f) {
            if (group->children[i]) {
                Vec delta;
                float magnitude, limit, scale, alpha;
                Vec3_Subtract_DestFirst(&delta, &group->children[i]->pos, &self->pos);
                magnitude = Vec3_Magnitude(&delta);
                limit = 10.0f * ((1.0f + ordinal) * (self->scale * group->ramp.t));
                if (limit < magnitude) {
                    Vec3_Scale(1.0f / limit, &delta, &delta);
                    Vec3_Add_DestFirst(&group->children[i]->pos, &self->pos, &delta);
                }
                group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                if (self->variant == 2 || self->variant == 3) {
                    group->children[i]->slot.SetRotationZ(0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                }
                scale = 0.9f * ((16.0f - (ordinal - 8.0f)) / 16.0f) + 0.1f;
                if (1.0f < scale) {
                    scale = 1.0f;
                }
                switch (self->variant) {
                case 0:
                    break;
                case 1:
                    scale *= 2.0f;
                    break;
                case 2:
                    scale *= 1.3f;
                    break;
                case 3:
                    scale *= 1.3f;
                    break;
                }
                group->children[i]->scale = scale * self->scale;
                group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                alpha = 0.8f * ((16.0f - ordinal) / 16.0f) + 0.2f;
                switch (self->variant) {
                case 2:
                    break;
                case 3:
                    break;
                case 0:
                    alpha *= 0.15f;
                    break;
                case 1:
                    alpha *= 0.15f;
                    break;
                }
                group->children[i]->slot.alpha = alpha * self->slot.alpha;
                group->children[i]->slot.visible = self->slot.visible;
                if (self->variant == 2 || self->variant == 3) {
                    Vec3_Copy(&group->children[i]->slot.color, &self->slot.color);
                }
            }
        }
        if (self->finished) {
            for (i = 0; i < 16; ++i) {
                group->children[i]->Free();
                group->children[i] = 0;
            }
            self->Free();
        }
        break;
    }
}

/* Sets the trail's variant and colour (Item_KartPart, after spawning it). */
extern "C" void Effect_GlowTrail_SetVariantAndColor(DrawEffect *self, unsigned char variant, float x, float y, float z)
{
    if (self != 0) {
        self->variant = variant;
        Vec3_Set(&self->slot.color, x, y, z);
    }
}

/* Called by Item_KartPart each frame: places the trail and sets its size
 * and opacity; hidden at zero opacity. */
extern "C" void Effect_GlowTrail_FollowItem(DrawEffect *effect, Vec position, float scale, float intensity) {
    if (effect != 0) {
        Vec3_Copy(&effect->pos, &position);
        effect->scale = scale;
        effect->slot.alpha = intensity;
        if (0.0f < intensity) {
            effect->slot.visible = 1;
        } else {
            effect->slot.visible = 0;
        }
    }
}

/* A spray of sparks that the owner places with
 * Effect_SparkSpray_PlaceChildren: keeps spawning plain sparks or star
 * bursts (by variant) into free child slots until finished. */
void Effect_SparkSprayCompound_Update(DrawEffect *self) {
    int freeIndex;
    DrawEffectWork *group = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        group->timers[0] = 0;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    {
        int i;
        for (i = 0; i < 8; ++i) {
            if (group->children[i] && group->children[i]->finished) {
                DrawEffect_FreeAndClear(&group->children[i]);
            }
        }
    }
    if (group->timers[0] == 0) {
        for (freeIndex = 0; freeIndex < 8; ++freeIndex) {
            if (group->children[freeIndex] == 0) {
                switch (self->variant) {
                case 0:
                    group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_StarBurst_Update);
                    break;
                case 1:
                    group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_SparkPlain_Update);
                    break;
                }
                if (group->children[freeIndex]) {
                    Vec3_Copy(&group->children[freeIndex]->pos, &self->pos);
                    group->children[freeIndex]->work.flags[0] = group->flags[0];
                }
                switch (self->variant) {
                case 0:
                    group->timers[0] = 15;
                    break;
                case 1:
                    group->timers[0] = 10;
                    break;
                }
                break;
            }
        }
    }
    if (self->finished) {
        self->ReleaseSprayChildren(group);
    } else {
        ItemObject_TickTimers(group->timers);
    }
}

/* Moves the spray to position with scale and alpha. */
void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, Vec position, float scale, float alpha) {
    if (effect) {
        DrawEffectWork *group;
        DrawEffect *child;
        Vec3_Copy(&effect->pos, &position);
        effect->scale = scale;
        group = &effect->work;
        effect->slot.alpha = alpha;
        {
            int i;
            for (i = 0; i < 8; ++i) {
                child = group->children[i];
                if (child) {
                    Vec offset;
                    Vec3_Scale(scale, &offset, &child->work.offset);
                    Vec3_Add_DestFirst(&child->pos, &position, &offset);
                    child->pos.y += child->work.twinkle.yOffset;
                    child->slot.SetPositionFromVec(child->pos);
                    DrawEffect_UpdateSlotRotScale(child);
                    child->slot.alpha = alpha;
                    if (!group->children[i]->finished) {
                        child->slot.visible = 1;
                    }
                }
            }
        }
    }
}

/* One star burst: a sparkle (FXMODEL_KIRA2), or with flags[0] the star
 * item's star (FXMODEL_MUTEKI, its colour joints picked at random). */
void Effect_StarBurst_Update(DrawEffect *self) {
    switch (self->state) {
    case 2:
        break;
    default:
        break;
    case DRAWEFFECT_STATE_SETUP:
        if (!self->work.flags[0]) {
            self->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_MUTEKI, 0);
        }
        if ((unsigned char)self->slot.resource == 3) {
            StarJoints joints = { { "muteki_muteki_b_joint", "muteki_muteki_p_joint",
                                    "muteki_muteki_y_joint" } };
            self->slot.ResolveJoint(joints.joints[Rand_RangeIntMax(15) % 3]);
        }
        self->slot.visible = 0;
        self->work.pulse.size = 0.8f * Rand_RangeFloat(0.8f, 1.2f);
        self->work.pulse.t = 0.0f;
        Vec3_Set(&self->work.offset, Rand_RangeFloat(0.8f, 1.2f), Rand_RangeFloat(0.8f, 1.2f),
                 Rand_RangeFloat(0.8f, 1.2f));
        if (Rand_RangeIntMax(15) % 2) {
            self->work.offset.x *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            self->work.offset.y *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            self->work.offset.z *= -1.0f;
        }
        self->work.pulse.yOffset = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        ++self->state;
        self->step = 0;
    case DRAWEFFECT_STATE_RUN:
        self->rot.z = Angle_Wrap(0.034906577f + self->rot.z);
        self->scale =
            self->work.pulse.size *
            (1.0f - FAbs_FloatAsDouble(sinf(0.017453289f * (180.0f * self->work.pulse.t + 90.0f))));
        self->work.pulse.t += 0.033333335f;
        if (1.0f < self->work.pulse.t) {
            self->slot.visible = 0;
            self->finished = 1;
            ++self->state;
        }
        break;
    }
}

/* One sparkle (FXMODEL_KIRA2) of a spark spray. */
void Effect_SparkPlain_Update(DrawEffect *self) {
    switch (self->state) {
    case 2:
        break;
    default:
        break;
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        self->slot.visible = 0;
        self->work.twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        self->work.twinkle.phase = 0.0f;
        Vec3_Set(&self->work.offset, Rand_RangeFloat(0.8f, 1.2f), Rand_RangeFloat(0.8f, 1.2f),
                 Rand_RangeFloat(0.8f, 1.2f));
        if (Rand_RangeIntMax(15) % 2) {
            self->work.offset.x *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            self->work.offset.y *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            self->work.offset.z *= -1.0f;
        }
        self->work.twinkle.yOffset = 0.0f;
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        self->work.twinkle.yOffset -= 0.1f;
        self->work.twinkle.phase = Angle_Wrap(0.5235987f + self->work.twinkle.phase);
        {
            float oscillation = sinf(self->work.twinkle.phase);
            self->scale = self->work.twinkle.size * (((1.0f + oscillation) / 2.0f) / 2.0f + 0.5f);
        }
        self->work.twinkle.size -= 0.02f;
        if (self->work.twinkle.size < 0.0f) {
            self->slot.visible = 0;
            self->finished = 1;
            ++self->state;
        }
        break;
    }
}

/* One sparkle (FXMODEL_KIRA2) near a kart, keeping its offset from the
 * kart and twinkling out. */
void Effect_KartOrbitSpark_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        self->work.twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        self->work.twinkle.phase = 0.0f;
        self->pos.x += Rand_RangeFloat(-1.5f, 1.5f);
        self->pos.y += Rand_RangeFloat(-0.5f, 1.5f);
        self->pos.z += Rand_RangeFloat(-1.5f, 1.5f);
        if (self->work.driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, self->work.driver->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &translation);
        } else {
            Vec3_Copy(&self->work.offset, &self->pos);
        }
        self->work.twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        self->work.twinkle.phase = 0.0f;
        ++self->state;
    case DRAWEFFECT_STATE_RUN: {
        float wave, pulse;
        self->work.offset.y -= 0.1f;
        self->work.twinkle.phase = Angle_Wrap(0.5235987f + self->work.twinkle.phase);
        wave = sinf(self->work.twinkle.phase);
        pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
        self->scale = self->work.twinkle.size * pulse;
        if (self->work.driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, self->work.driver->GetKartRootMtx());
            Vec3_Add_DestFirst(&self->pos, &translation, &self->work.offset);
        } else {
            Vec3_Copy(&self->pos, &self->work.offset);
        }
        self->work.twinkle.size -= 0.02f;
        if (self->work.twinkle.size < 0.0f) {
            self->Free();
            return;
        }
        break;
    }
    }
    DrawEffect_HideInFirstPerson(self, self->work.driver);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
}

/* One smoke puff: white, siratama or curse-purple smoke (flags[2]), tinted
 * by work.offset, sized by flags[1] (1..4), growing in unless flags[0]
 * and drifting with the kart it belongs to. */
void Effect_SmokePiece_Update(DrawEffect *self) {
    Vec translation;
    Vec delta;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->work.flags[2]) {
        case 0:
            self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
            break;
        case 1:
            self->slot.BindResourceEx(FXMODEL_SMOKE_SIRATAMA_W, 0);
            break;
        case 2:
            self->slot.BindResourceEx(FXMODEL_SMOKE_CURSE_PURPLE, 0);
            break;
        }
        Vec3_Copy(&self->slot.color, &self->work.offset);
        if (self->work.flags[0] == 0) {
            self->work.piece.grow = 1.0f;
        } else {
            self->work.piece.grow = 0.0f;
        }
        switch (self->work.flags[1]) {
        case 1:
            self->work.piece.size = 0.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 2:
            self->work.piece.size = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 3:
            self->work.piece.size = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 4:
            self->work.piece.size = 2.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        if (self->work.flags[0] == 0) {
            self->work.piece.alpha = 0.0f;
        } else {
            self->work.piece.alpha = 1.0f;
        }
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.piece.spin = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        if (self->work.driver) {
            Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
        }
        Vec3_Set(&self->work.origin, 0.0f, 0.0f, 0.0f);
        self->work.timers[0] = 15;
        self->work.piece.pull = 1.0f;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: {
        float limit;
        self->work.piece.grow += 0.3f;
        limit = 1.0f;
        if (limit <= self->work.piece.grow) {
            self->work.piece.grow = limit;
        }
    }
        {
            float limit;
            self->work.piece.alpha += 0.3f;
            limit = 1.0f;
            if (limit <= self->work.piece.alpha) {
                self->work.piece.alpha = limit;
            }
        }
        if (1.0f <= self->work.piece.grow && 1.0f <= self->work.piece.alpha) {
            ++self->state;
        }
        break;
    case 2:
        self->work.piece.grow += 0.005f;
        self->work.piece.alpha -= 0.02f;
        if (self->work.piece.alpha < 0.0f) {
            self->Free();
            return;
        }
        break;
    }
    if (self->work.timers[0] == 0) {
        self->work.piece.pull -= 0.033333335f;
        if (self->work.piece.pull < 0.0f) {
            self->work.piece.pull = 0.0f;
        }
    }
    Vec3_Scale(0.95f, &self->vel, &self->vel);
    self->vel.y += 0.01f;
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->work.driver) {
        Mtx44_GetTranslation_RowMajor(&translation, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &translation, &self->work.offset);
        Vec3_Scale(self->work.piece.pull, &delta, &delta);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->work.offset, &translation);
        Vec3_Copy(&self->work.origin, &delta);
    }
    self->rot.z = Angle_Wrap(self->rot.z + self->work.piece.spin);
    switch (self->work.flags[2]) {
    case 0:
        self->scale = 3.0f * (self->work.piece.grow * self->work.piece.size);
        break;
    case 1:
        self->scale = 2.0f * (self->work.piece.grow * self->work.piece.size);
        break;
    case 2:
        self->scale = 2.0f * (self->work.piece.grow * self->work.piece.size);
        break;
    }
    switch (self->work.flags[3]) {
    case 0:
        self->slot.alpha = 0.5f * self->work.piece.alpha;
        break;
    case 1:
        self->slot.alpha = self->work.piece.alpha;
        break;
    case 2:
        self->slot.alpha = 0.2f * self->work.piece.alpha;
        break;
    }
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    ItemObject_TickTimers(self->work.timers);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}

/* One splash piece of a hit (variant 0 oil, 1 pie, 2 ink, 3 Mario's and
 * 4 Luigi's fire ball sparks; three times the size with flags[0]),
 * spinning, thrown out along vel and moving with the kart it belongs to. */
void Effect_HitSplash_Update(DrawEffect *self) {
    Vec translation;
    Vec delta;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->variant) {
        case 0:
            self->slot.BindResourceEx(FXMODEL_OIL_HANE, 0);
            break;
        case 1:
            self->slot.BindResourceEx(FXMODEL_TIP_PIE, 0);
            break;
        case 2:
            self->slot.BindResourceEx(FXMODEL_TIP_INK, 0);
            break;
        case 3:
            self->slot.BindResourceEx(FXMODEL_SPARK_MARIO, 0);
            break;
        case 4:
            self->slot.BindResourceEx(FXMODEL_SPARK_LUIGI, 0);
            break;
        }
        self->work.hitBurst.size = Rand_RangeFloat(0.7f, 1.3f);
        switch (self->variant) {
        case 0:
            break;
        case 1:
            self->work.hitBurst.size *= 3.0f;
            break;
        case 2:
            break;
        case 3:
            self->work.hitBurst.size *= 0.3f;
            break;
        case 4:
            self->work.hitBurst.size *= 0.3f;
            break;
        }
        if (self->work.flags[0]) {
            self->work.hitBurst.size *= 3.0f;
        }
        self->work.hitBurst.life = 1.0f;
        self->work.hitBurst.stretch = Rand_RangeFloat(-0.5f, 0.5f);
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.hitBurst.spin = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->work.timers[0] = 30;
        if (self->work.driver) {
            Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
        }
        if (self->work.item) {
            Vec3_Subtract_DestFirst(&self->work.offset, &self->pos, &self->work.item->position);
            Rand_RangeFloat(-5.0f, 5.0f);
            Rand_RangeFloat(-5.0f, 5.0f);
            Rand_RangeFloat(-5.0f, 5.0f);
            self->work.hitBurst.homing = Rand_RangeFloat(0.5f, 1.5f);
        }
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->work.timers[0] == 0) {
        self->work.hitBurst.life -= 0.05f;
        if (self->work.hitBurst.life < 0.0f) {
            self->Free();
            return;
        }
    }
    self->vel.y += -0.05f;
    self->vel.x *= 0.99f;
    self->vel.z *= 0.99f;
    self->rot.z = Angle_Wrap(self->rot.z + self->work.hitBurst.spin);
    if (FAbs_FloatAsDouble(self->work.hitBurst.stretch) < 0.01f) {
        self->work.hitBurst.stretch = 0.0f;
    } else if (self->work.hitBurst.stretch < 0.0f) {
        self->work.hitBurst.stretch += 0.01f;
    } else {
        self->work.hitBurst.stretch -= 0.01f;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->work.driver) {
        Mtx44_GetTranslation_RowMajor(&translation, self->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &translation, &self->work.offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->work.offset, &translation);
    }
    if (self->work.item) {
        if (Item_AdvanceTrackedHomingState(self->work.item, &self->work.offset,
                                           self->work.hitBurst.homing) == 1) {
            self->work.timers[0] = 0;
        }
        Vec3_Add_DestFirst(&self->pos, &self->work.item->position, &self->work.offset);
    }
    self->scale = self->work.hitBurst.size * self->work.hitBurst.life;
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetRotationZ(self->rot.z);
    {
        float anisotropy, scale;
        anisotropy = self->work.hitBurst.stretch;
        scale = self->scale;
        self->slot.SetScaleVec3(scale * (1.0f + anisotropy), scale * (1.0f - anisotropy), scale);
    }
    ItemObject_TickTimers(self->work.timers);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}
