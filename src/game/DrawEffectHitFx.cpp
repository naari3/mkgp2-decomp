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

void Effect_GlowTrail_Update(DrawEffect *effect) {
    int i;
    int shift;
    DrawEffectWork *group = &effect->work;
    float ordinal;
    int spawn;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (spawn = 0; spawn < 16; ++spawn) {
            group->children[spawn] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[spawn]) {
                switch (effect->variant) {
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
                Vec3_Copy(&group->children[spawn]->slot.color, &effect->slot.color);
                Vec3_Copy(&group->children[spawn]->pos, &effect->pos);
            }
        }
        group->ramp.t = 0.0f;
        ++effect->state;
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
            Vec3_Copy(&group->children[0]->pos, &effect->pos);
        }
        ordinal = 0.0f;
        for (i = 0; i < 16; ++i, ordinal += 1.0f) {
            if (group->children[i]) {
                Vec delta;
                float magnitude, limit, scale, alpha;
                Vec3_Subtract_DestFirst(&delta, &group->children[i]->pos, &effect->pos);
                magnitude = Vec3_Magnitude(&delta);
                limit = 10.0f * ((1.0f + ordinal) * (effect->scale * group->ramp.t));
                if (limit < magnitude) {
                    Vec3_Scale(1.0f / limit, &delta, &delta);
                    Vec3_Add_DestFirst(&group->children[i]->pos, &effect->pos, &delta);
                }
                group->children[i]->slot.SetPositionFromVec(group->children[i]->pos);
                if (effect->variant == 2 || effect->variant == 3) {
                    group->children[i]->slot.SetRotationZ(0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                }
                scale = 0.9f * ((16.0f - (ordinal - 8.0f)) / 16.0f) + 0.1f;
                if (1.0f < scale) {
                    scale = 1.0f;
                }
                switch (effect->variant) {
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
                group->children[i]->scale = scale * effect->scale;
                group->children[i]->slot.SetScaleUniform(group->children[i]->scale);
                alpha = 0.8f * ((16.0f - ordinal) / 16.0f) + 0.2f;
                switch (effect->variant) {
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
                group->children[i]->slot.alpha = alpha * effect->slot.alpha;
                group->children[i]->slot.visible = effect->slot.visible;
                if (effect->variant == 2 || effect->variant == 3) {
                    Vec3_Copy(&group->children[i]->slot.color, &effect->slot.color);
                }
            }
        }
        if (effect->finished) {
            for (i = 0; i < 16; ++i) {
                group->children[i]->Free();
                group->children[i] = 0;
            }
            effect->Free();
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
void Effect_SparkSprayCompound_Update(DrawEffect *effect) {
    int freeIndex;
    DrawEffectWork *group = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        group->timers[0] = 0;
        ++effect->state;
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
                switch (effect->variant) {
                case 0:
                    group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_StarBurst_Update);
                    break;
                case 1:
                    group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_SparkPlain_Update);
                    break;
                }
                if (group->children[freeIndex]) {
                    Vec3_Copy(&group->children[freeIndex]->pos, &effect->pos);
                    group->children[freeIndex]->work.flags[0] = group->flags[0];
                }
                switch (effect->variant) {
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
    if (effect->finished) {
        effect->ReleaseSprayChildren(group);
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
void Effect_StarBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case DRAWEFFECT_STATE_SETUP:
        if (!effect->work.flags[0]) {
            effect->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        } else {
            effect->slot.BindResourceEx(FXMODEL_MUTEKI, 0);
        }
        if ((unsigned char)effect->slot.resource == 3) {
            StarJoints joints = { { "muteki_muteki_b_joint", "muteki_muteki_p_joint",
                                    "muteki_muteki_y_joint" } };
            effect->slot.ResolveJoint(joints.joints[Rand_RangeIntMax(15) % 3]);
        }
        effect->slot.visible = 0;
        effect->work.pulse.size = 0.8f * Rand_RangeFloat(0.8f, 1.2f);
        effect->work.pulse.t = 0.0f;
        Vec3_Set(&effect->work.offset, Rand_RangeFloat(0.8f, 1.2f), Rand_RangeFloat(0.8f, 1.2f),
                 Rand_RangeFloat(0.8f, 1.2f));
        if (Rand_RangeIntMax(15) % 2) {
            effect->work.offset.x *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            effect->work.offset.y *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            effect->work.offset.z *= -1.0f;
        }
        effect->work.pulse.yOffset = 0.0f;
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        ++effect->state;
        effect->step = 0;
    case DRAWEFFECT_STATE_RUN:
        effect->rot.z = Angle_Wrap(0.034906577f + effect->rot.z);
        effect->scale =
            effect->work.pulse.size *
            (1.0f - FAbs_FloatAsDouble(sinf(0.017453289f * (180.0f * effect->work.pulse.t + 90.0f))));
        effect->work.pulse.t += 0.033333335f;
        if (1.0f < effect->work.pulse.t) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

/* One sparkle (FXMODEL_KIRA2) of a spark spray. */
void Effect_SparkPlain_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        effect->slot.visible = 0;
        effect->work.twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        effect->work.twinkle.phase = 0.0f;
        Vec3_Set(&effect->work.offset, Rand_RangeFloat(0.8f, 1.2f), Rand_RangeFloat(0.8f, 1.2f),
                 Rand_RangeFloat(0.8f, 1.2f));
        if (Rand_RangeIntMax(15) % 2) {
            effect->work.offset.x *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            effect->work.offset.y *= -1.0f;
        }
        if (Rand_RangeIntMax(15) % 2) {
            effect->work.offset.z *= -1.0f;
        }
        effect->work.twinkle.yOffset = 0.0f;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
        effect->work.twinkle.yOffset -= 0.1f;
        effect->work.twinkle.phase = Angle_Wrap(0.5235987f + effect->work.twinkle.phase);
        {
            float oscillation = sinf(effect->work.twinkle.phase);
            effect->scale = effect->work.twinkle.size * (((1.0f + oscillation) / 2.0f) / 2.0f + 0.5f);
        }
        effect->work.twinkle.size -= 0.02f;
        if (effect->work.twinkle.size < 0.0f) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

/* One sparkle (FXMODEL_KIRA2) near a kart, keeping its offset from the
 * kart and twinkling out. */
void Effect_KartOrbitSpark_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_KIRA2, 0);
        effect->work.twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        effect->work.twinkle.phase = 0.0f;
        effect->pos.x += Rand_RangeFloat(-1.5f, 1.5f);
        effect->pos.y += Rand_RangeFloat(-0.5f, 1.5f);
        effect->pos.z += Rand_RangeFloat(-1.5f, 1.5f);
        if (effect->work.driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, effect->work.driver->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&effect->work.offset, &effect->pos, &translation);
        } else {
            Vec3_Copy(&effect->work.offset, &effect->pos);
        }
        effect->work.twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        effect->work.twinkle.phase = 0.0f;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN: {
        float wave, pulse;
        effect->work.offset.y -= 0.1f;
        effect->work.twinkle.phase = Angle_Wrap(0.5235987f + effect->work.twinkle.phase);
        wave = sinf(effect->work.twinkle.phase);
        pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
        effect->scale = effect->work.twinkle.size * pulse;
        if (effect->work.driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, effect->work.driver->GetKartRootMtx());
            Vec3_Add_DestFirst(&effect->pos, &translation, &effect->work.offset);
        } else {
            Vec3_Copy(&effect->pos, &effect->work.offset);
        }
        effect->work.twinkle.size -= 0.02f;
        if (effect->work.twinkle.size < 0.0f) {
            effect->Free();
            return;
        }
        break;
    }
    }
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetScaleUniform(effect->scale);
}

/* One smoke puff: white, siratama or curse-purple smoke (flags[2]), tinted
 * by work.offset, sized by flags[1] (1..4), growing in unless flags[0]
 * and drifting with the kart it belongs to. */
void Effect_SmokePiece_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (effect->work.flags[2]) {
        case 0:
            effect->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
            break;
        case 1:
            effect->slot.BindResourceEx(FXMODEL_SMOKE_SIRATAMA_W, 0);
            break;
        case 2:
            effect->slot.BindResourceEx(FXMODEL_SMOKE_CURSE_PURPLE, 0);
            break;
        }
        Vec3_Copy(&effect->slot.color, &effect->work.offset);
        if (effect->work.flags[0] == 0) {
            effect->work.piece.grow = 1.0f;
        } else {
            effect->work.piece.grow = 0.0f;
        }
        switch (effect->work.flags[1]) {
        case 1:
            effect->work.piece.size = 0.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 2:
            effect->work.piece.size = Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 3:
            effect->work.piece.size = 1.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        case 4:
            effect->work.piece.size = 2.5f * Rand_RangeFloat(0.8f, 1.2f);
            break;
        }
        if (effect->work.flags[0] == 0) {
            effect->work.piece.alpha = 0.0f;
        } else {
            effect->work.piece.alpha = 1.0f;
        }
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        effect->work.piece.spin = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        if (effect->work.driver) {
            Mtx44_GetTranslation_RowMajor(&effect->work.offset, effect->work.driver->GetKartRootMtx());
        }
        Vec3_Set(&effect->work.origin, 0.0f, 0.0f, 0.0f);
        effect->work.timers[0] = 15;
        effect->work.piece.pull = 1.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: {
        float limit;
        effect->work.piece.grow += 0.3f;
        limit = 1.0f;
        if (limit <= effect->work.piece.grow) {
            effect->work.piece.grow = limit;
        }
    }
        {
            float limit;
            effect->work.piece.alpha += 0.3f;
            limit = 1.0f;
            if (limit <= effect->work.piece.alpha) {
                effect->work.piece.alpha = limit;
            }
        }
        if (1.0f <= effect->work.piece.grow && 1.0f <= effect->work.piece.alpha) {
            ++effect->state;
        }
        break;
    case 2:
        effect->work.piece.grow += 0.005f;
        effect->work.piece.alpha -= 0.02f;
        if (effect->work.piece.alpha < 0.0f) {
            effect->Free();
            return;
        }
        break;
    }
    if (effect->work.timers[0] == 0) {
        effect->work.piece.pull -= 0.033333335f;
        if (effect->work.piece.pull < 0.0f) {
            effect->work.piece.pull = 0.0f;
        }
    }
    Vec3_Scale(0.95f, &effect->vel, &effect->vel);
    effect->vel.y += 0.01f;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->work.driver) {
        Mtx44_GetTranslation_RowMajor(&translation, effect->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->work.offset);
        Vec3_Scale(effect->work.piece.pull, &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->work.offset, &translation);
        Vec3_Copy(&effect->work.origin, &delta);
    }
    effect->rot.z = Angle_Wrap(effect->rot.z + effect->work.piece.spin);
    switch (effect->work.flags[2]) {
    case 0:
        effect->scale = 3.0f * (effect->work.piece.grow * effect->work.piece.size);
        break;
    case 1:
        effect->scale = 2.0f * (effect->work.piece.grow * effect->work.piece.size);
        break;
    case 2:
        effect->scale = 2.0f * (effect->work.piece.grow * effect->work.piece.size);
        break;
    }
    switch (effect->work.flags[3]) {
    case 0:
        effect->slot.alpha = 0.5f * effect->work.piece.alpha;
        break;
    case 1:
        effect->slot.alpha = effect->work.piece.alpha;
        break;
    case 2:
        effect->slot.alpha = 0.2f * effect->work.piece.alpha;
        break;
    }
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    ItemObject_TickTimers(effect->work.timers);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}

/* One splash piece of a hit (variant 0 oil, 1 pie, 2 ink, 3 Mario's and
 * 4 Luigi's fire ball sparks; three times the size with flags[0]),
 * spinning, thrown out along vel and moving with the kart it belongs to. */
void Effect_HitSplash_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (effect->variant) {
        case 0:
            effect->slot.BindResourceEx(FXMODEL_OIL_HANE, 0);
            break;
        case 1:
            effect->slot.BindResourceEx(FXMODEL_TIP_PIE, 0);
            break;
        case 2:
            effect->slot.BindResourceEx(FXMODEL_TIP_INK, 0);
            break;
        case 3:
            effect->slot.BindResourceEx(FXMODEL_SPARK_MARIO, 0);
            break;
        case 4:
            effect->slot.BindResourceEx(FXMODEL_SPARK_LUIGI, 0);
            break;
        }
        effect->work.hitBurst.size = Rand_RangeFloat(0.7f, 1.3f);
        switch (effect->variant) {
        case 0:
            break;
        case 1:
            effect->work.hitBurst.size *= 3.0f;
            break;
        case 2:
            break;
        case 3:
            effect->work.hitBurst.size *= 0.3f;
            break;
        case 4:
            effect->work.hitBurst.size *= 0.3f;
            break;
        }
        if (effect->work.flags[0]) {
            effect->work.hitBurst.size *= 3.0f;
        }
        effect->work.hitBurst.life = 1.0f;
        effect->work.hitBurst.stretch = Rand_RangeFloat(-0.5f, 0.5f);
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        effect->work.hitBurst.spin = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        effect->work.timers[0] = 30;
        if (effect->work.driver) {
            Mtx44_GetTranslation_RowMajor(&effect->work.offset, effect->work.driver->GetKartRootMtx());
        }
        if (effect->work.item) {
            Vec3_Subtract_DestFirst(&effect->work.offset, &effect->pos, &effect->work.item->position);
            Rand_RangeFloat(-5.0f, 5.0f);
            Rand_RangeFloat(-5.0f, 5.0f);
            Rand_RangeFloat(-5.0f, 5.0f);
            effect->work.hitBurst.homing = Rand_RangeFloat(0.5f, 1.5f);
        }
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (effect->work.timers[0] == 0) {
        effect->work.hitBurst.life -= 0.05f;
        if (effect->work.hitBurst.life < 0.0f) {
            effect->Free();
            return;
        }
    }
    effect->vel.y += -0.05f;
    effect->vel.x *= 0.99f;
    effect->vel.z *= 0.99f;
    effect->rot.z = Angle_Wrap(effect->rot.z + effect->work.hitBurst.spin);
    if (FAbs_FloatAsDouble(effect->work.hitBurst.stretch) < 0.01f) {
        effect->work.hitBurst.stretch = 0.0f;
    } else if (effect->work.hitBurst.stretch < 0.0f) {
        effect->work.hitBurst.stretch += 0.01f;
    } else {
        effect->work.hitBurst.stretch -= 0.01f;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->work.driver) {
        Mtx44_GetTranslation_RowMajor(&translation, effect->work.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->work.offset);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->work.offset, &translation);
    }
    if (effect->work.item) {
        if (Item_AdvanceTrackedHomingState(effect->work.item, &effect->work.offset,
                                           effect->work.hitBurst.homing) == 1) {
            effect->work.timers[0] = 0;
        }
        Vec3_Add_DestFirst(&effect->pos, &effect->work.item->position, &effect->work.offset);
    }
    effect->scale = effect->work.hitBurst.size * effect->work.hitBurst.life;
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetRotationZ(effect->rot.z);
    {
        float anisotropy, scale;
        anisotropy = effect->work.hitBurst.stretch;
        scale = effect->scale;
        effect->slot.SetScaleVec3(scale * (1.0f + anisotropy), scale * (1.0f - anisotropy), scale);
    }
    ItemObject_TickTimers(effect->work.timers);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}
