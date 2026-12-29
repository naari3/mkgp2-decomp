/* DrawEffect callbacks, 0x800C4C30..0x800C64A8: sparks, star bursts, glow
 * trails, spark sprays, the sparks circling a kart, smoke pieces and hit
 * splashes. */
#include "game/DegToRad.h"
#include "game/DrawEffectAccess.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectFreeInline.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"
#include "game/types/VfxSlot.h"

struct StarJoints { const char *joints[3]; };

inline void DrawEffect::ReleaseSprayChildren(DrawEffectWork *group) {
    for (int index = 0; index < 8; ++index) {
        DrawEffect_FreeAndClear(&group->children[index]);
    }
    Free();
}

/* Defined below. */
void Effect_SparkPlain_Update(DrawEffect *self);
void Effect_StarBurst_Update(DrawEffect *self);

/* A trail of sixteen glows that follow one another: by variant
 * (GlowTrailVariant) FXMODEL_MARUBOKE_G, FXMODEL_TIP_AURA_W, FXMODEL_SPARK_MARIO or
 * FXMODEL_SPARK_LUIGI. */
void Effect_GlowTrail_Update(DrawEffect *self) {
    int i;
    int shift;
    DrawEffectWork *group = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (int spawn = 0; spawn < 16; ++spawn) {
            group->children[spawn] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (group->children[spawn]) {
                switch (self->variant) {
                case GLOWTRAIL_BLUR:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_MARUBOKE_G, 0);
                    break;
                case GLOWTRAIL_AURA:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_TIP_AURA_W, 0);
                    break;
                case GLOWTRAIL_MARIO_SPARK:
                    group->children[spawn]->slot.BindResourceEx(FXMODEL_SPARK_MARIO, 0);
                    break;
                case GLOWTRAIL_LUIGI_SPARK:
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
        float ordinal = 0.0f;
        for (i = 0; i < 16; ++i, ordinal += 1.0f) {
            if (group->children[i]) {
                Vec delta;
                float alpha;
                Vec3_Subtract_DestFirst(&delta, &group->children[i]->pos, &self->pos);
                float magnitude = Vec3_Magnitude(&delta);
                float limit = 10.0f * ((1.0f + ordinal) * (self->scale * group->ramp.t));
                if (limit < magnitude) {
                    Vec3_Scale(1.0f / limit, &delta, &delta);
                    Vec3_Add_DestFirst(&group->children[i]->pos, &self->pos, &delta);
                }
                group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                if (self->variant == GLOWTRAIL_MARIO_SPARK || self->variant == GLOWTRAIL_LUIGI_SPARK) {
                    group->children[i]->slot.SetRotationZ(DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                }
                float scale = 0.9f * ((16.0f - (ordinal - 8.0f)) / 16.0f) + 0.1f;
                if (1.0f < scale) {
                    scale = 1.0f;
                }
                switch (self->variant) {
                case GLOWTRAIL_BLUR:
                    break;
                case GLOWTRAIL_AURA:
                    scale *= 2.0f;
                    break;
                case GLOWTRAIL_MARIO_SPARK:
                    scale *= 1.3f;
                    break;
                case GLOWTRAIL_LUIGI_SPARK:
                    scale *= 1.3f;
                    break;
                }
                group->children[i]->scale = scale * self->scale;
                group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                alpha = 0.8f * ((16.0f - ordinal) / 16.0f) + 0.2f;
                switch (self->variant) {
                case GLOWTRAIL_MARIO_SPARK:
                    break;
                case GLOWTRAIL_LUIGI_SPARK:
                    break;
                case GLOWTRAIL_BLUR:
                    alpha *= 0.15f;
                    break;
                case GLOWTRAIL_AURA:
                    alpha *= 0.15f;
                    break;
                }
                group->children[i]->slot.alpha = alpha * self->slot.alpha;
                group->children[i]->slot.visible = self->slot.visible;
                if (self->variant == GLOWTRAIL_MARIO_SPARK || self->variant == GLOWTRAIL_LUIGI_SPARK) {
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
void DrawEffect::GlowTrail_SetVariantAndColor(unsigned char variant, float x, float y, float z)
{
    if (this != 0) {
        this->variant = variant;
        Vec3_Set(&slot.color, x, y, z);
    }
}

/* Called by Item_KartPart each frame: places the trail and sets its size
 * and opacity; hidden at zero opacity. */
void DrawEffect::GlowTrail_FollowItem(Vec position, float scale, float intensity) {
    if (this != 0) {
        Vec3_Copy(&pos, &position);
        this->scale = scale;
        slot.alpha = intensity;
        if (0.0f < intensity) {
            slot.visible = 1;
        } else {
            slot.visible = 0;
        }
    }
}

/* A spray of sparks that the owner places with
 * DrawEffect::SparkSpray_PlaceChildren: keeps spawning plain sparks or star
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
        for (int i = 0; i < 8; ++i) {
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
void DrawEffect::SparkSpray_PlaceChildren(Vec position, float scale, float alpha) {
    if (this) {
        DrawEffect *child;
        Vec3_Copy(&pos, &position);
        this->scale = scale;
        DrawEffectWork *group = &work;
        slot.alpha = alpha;
        {
            for (int i = 0; i < 8; ++i) {
                child = group->children[i];
                if (child) {
                    Vec offset;
                    Vec3_Scale(scale, &offset, &child->work.offset);
                    Vec3_Add_DestFirst(&child->pos, &position, &offset);
                    child->pos.y += child->work.twinkle.yOffset;
                    DrawEffect_PlaceSlot(child);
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
        self->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        ++self->state;
        self->step = 0;
    case DRAWEFFECT_STATE_RUN:
        self->rot.z = Angle_Wrap(DEG_TO_RAD(2.0f) + self->rot.z);
        self->scale =
            self->work.pulse.size *
            (1.0f - Math_FAbs(sinf(DEG_TO_RAD(180.0f * self->work.pulse.t + 90.0f))));
        self->work.pulse.t += 1.0f / 30.0f;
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
        self->work.twinkle.phase = Angle_Wrap(DEG_TO_RAD(30.0f) + self->work.twinkle.phase);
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
        self->work.offset.y -= 0.1f;
        self->work.twinkle.phase = Angle_Wrap(DEG_TO_RAD(30.0f) + self->work.twinkle.phase);
        float wave = sinf(self->work.twinkle.phase);
        float pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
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

/* One smoke puff (work.smoke), tinted by work.offset, growing or fading in
 * and drifting with the kart it belongs to. */
void Effect_SmokePiece_Update(DrawEffect *self) {
    Vec translation;
    Vec delta;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->work.smoke.kind) {
        case SMOKE_WHITE:
            self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
            break;
        case SMOKE_SIRATAMA:
            self->slot.BindResourceEx(FXMODEL_SMOKE_SIRATAMA_W, 0);
            break;
        case SMOKE_CURSE:
            self->slot.BindResourceEx(FXMODEL_SMOKE_CURSE_PURPLE, 0);
            break;
        }
        Vec3_Copy(&self->slot.color, &self->work.offset);
        if (self->work.smoke.grows == 0) {
            self->work.piece.grow = 1.0f;
        } else {
            self->work.piece.grow = 0.0f;
        }
        switch (self->work.smoke.size) {
        case SMOKE_SMALL:
            self->work.piece.size = 0.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case SMOKE_NORMAL:
            self->work.piece.size = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case SMOKE_LARGE:
            self->work.piece.size = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case SMOKE_HUGE:
            self->work.piece.size = 2.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        if (self->work.smoke.grows == 0) {
            self->work.piece.alpha = 0.0f;
        } else {
            self->work.piece.alpha = 1.0f;
        }
        self->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        self->work.piece.spin = DEG_TO_RAD(Rand_RangeFloat(-2.0f, 2.0f));
        if (self->work.driver) {
            Mtx44_GetTranslation_RowMajor(&self->work.offset, self->work.driver->GetKartRootMtx());
        }
        Vec3_Set(&self->work.origin, 0.0f, 0.0f, 0.0f);
        self->work.timers[0] = 15;
        self->work.piece.pull = 1.0f;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: {
        self->work.piece.grow += 0.3f;
        float limit = 1.0f;
        if (limit <= self->work.piece.grow) {
            self->work.piece.grow = limit;
        }
    }
        {
            self->work.piece.alpha += 0.3f;
            float limit = 1.0f;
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
        self->work.piece.pull -= 1.0f / 30.0f;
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
    switch (self->work.smoke.kind) {
    case SMOKE_WHITE:
        self->scale = 3.0f * (self->work.piece.grow * self->work.piece.size);
        break;
    case SMOKE_SIRATAMA:
        self->scale = 2.0f * (self->work.piece.grow * self->work.piece.size);
        break;
    case SMOKE_CURSE:
        self->scale = 2.0f * (self->work.piece.grow * self->work.piece.size);
        break;
    }
    switch (self->work.smoke.shade) {
    case SMOKE_HALF:
        self->slot.alpha = 0.5f * self->work.piece.alpha;
        break;
    case SMOKE_FULL:
        self->slot.alpha = self->work.piece.alpha;
        break;
    case SMOKE_THIN:
        self->slot.alpha = 0.2f * self->work.piece.alpha;
        break;
    }
    DrawEffect_PlaceSlot(self);
    ItemObject_TickTimers(self->work.timers);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}

/* One splash piece of a hit (HitSplashVariant; three times the size with
 * work.hitSplash.big), spinning, thrown out along vel and moving with the kart it belongs to. */
void Effect_HitSplash_Update(DrawEffect *self) {
    Vec translation;
    Vec delta;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->variant) {
        case HITSPLASH_OIL:
            self->slot.BindResourceEx(FXMODEL_OIL_HANE, 0);
            break;
        case HITSPLASH_PIE:
            self->slot.BindResourceEx(FXMODEL_TIP_PIE, 0);
            break;
        case HITSPLASH_INK:
            self->slot.BindResourceEx(FXMODEL_TIP_INK, 0);
            break;
        case HITSPLASH_MARIO_SPARK:
            self->slot.BindResourceEx(FXMODEL_SPARK_MARIO, 0);
            break;
        case HITSPLASH_LUIGI_SPARK:
            self->slot.BindResourceEx(FXMODEL_SPARK_LUIGI, 0);
            break;
        }
        self->work.hitBurst.size = Rand_RangeFloat(0.7f, 1.3f);
        switch (self->variant) {
        case HITSPLASH_OIL:
            break;
        case HITSPLASH_PIE:
            self->work.hitBurst.size *= 3.0f;
            break;
        case HITSPLASH_INK:
            break;
        case HITSPLASH_MARIO_SPARK:
            self->work.hitBurst.size *= 0.3f;
            break;
        case HITSPLASH_LUIGI_SPARK:
            self->work.hitBurst.size *= 0.3f;
            break;
        }
        if (self->work.hitSplash.big) {
            self->work.hitBurst.size *= 3.0f;
        }
        self->work.hitBurst.life = 1.0f;
        self->work.hitBurst.stretch = Rand_RangeFloat(-0.5f, 0.5f);
        self->rot.z = DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f));
        self->work.hitBurst.spin = DEG_TO_RAD(Rand_RangeFloat(-10.0f, 10.0f));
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
    if (Math_FAbs(self->work.hitBurst.stretch) < 0.01f) {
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
        if (self->work.item->AdvanceTrackedHomingState(&self->work.offset,
                                           self->work.hitBurst.homing) == 1) {
            self->work.timers[0] = 0;
        }
        Vec3_Add_DestFirst(&self->pos, &self->work.item->position, &self->work.offset);
    }
    self->scale = self->work.hitBurst.size * self->work.hitBurst.life;
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetRotationZ(self->rot.z);
    {
        float scale;
        float anisotropy = self->work.hitBurst.stretch;
        scale = self->scale;
        self->slot.SetScaleVec3(scale * (1.0f + anisotropy), scale * (1.0f - anisotropy), scale);
    }
    ItemObject_TickTimers(self->work.timers);
    DrawEffect_HideInFirstPerson(self, self->work.driver);
}
