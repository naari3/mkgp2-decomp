#include "game/DrawEffectAccess.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectFreeInline.h"
#include "game/DrawEffectSlotInline.h"
#include "game/MathLib.h"

typedef struct { const char *joints[3]; } StarJoints;





#include "game/types/math_fns.h"

extern void Effect_ExplosionPiece_Update(DrawEffect *effect);


static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

#include "game/DrawEffectPool.h"




/* rear-wheel joint table {2, 3} */






/* The item a flash tracks. */
#include "game/types/ItemObject.h"
#include "game/Item.h"
#include "game/VfxSlot.h"



/* Target-observed field view; live Ghidra types were unavailable. */



extern void Effect_StarBurst_Update(DrawEffect *self);

extern void Effect_SparkPlain_Update(DrawEffect *self);

static inline void ReleaseSprayChildren(DrawEffect *effect, DrawEffectLinks *group) {
    int index;
    for (index = 0; index < 8; ++index) {
        DrawEffect_FreeAndClear(&group->children[index]);
    }
    DrawEffect_Free(effect);
}




void Effect_HitFlash_Update(DrawEffect *effect);
void Effect_ExplosionPiece_Update(DrawEffect *effect);
void Effect_KartOrbitSpark_Update(DrawEffect *effect);
void Effect_SparkPlain_Update(DrawEffect *effect);
void Effect_StarBurst_Update(DrawEffect *effect);
void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, const Vec *position, float scale, float alpha);
void Effect_SparkSprayCompound_Update(DrawEffect *effect);
void DrawEffect_ApplyScaleAndIntensity(DrawEffect *effect, Vec position, float scale, float intensity);
void VfxEffect_InitVariantAndResetPos(DrawEffect *self, unsigned char variant, float x, float y, float z);
void Effect_Cluster16_Update(DrawEffect *effect);

/* ---- Effect_Cluster16_Update (0x800C6074) ---- */
/* A trail of sixteen sprites that follow one another. */

/* fakematch (cast): reaches the effects it spawned and its parameters
 * through a DrawEffectLinks view of &effect->target, kept in a register;
 * without it Effect_Cluster16_Update no longer matches (others not tried).
 * natural: `effect->children[i]`, `effect->param[n]` without the view */
void Effect_Cluster16_Update(DrawEffect *effect) {
    int i;
    int shift;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    float ordinal;
    int spawn;
    switch(effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        for(spawn=0;spawn<16;++spawn) {
            group->children[spawn]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(group->children[spawn]) {
                switch(effect->variant) {
                case 0: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x8A,0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x89,0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x57,0); break;
                case 3: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x58,0); break;
                }
                Vec3_Copy(&group->children[spawn]->slot.color,&effect->slot.color);
                Vec3_Copy(&group->children[spawn]->pos,&effect->pos);
            }
        }
        group->ramp.t=0.0f;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
        group->ramp.t+=0.05f;
        if(1.0f<group->ramp.t) group->ramp.t=1.0f;
        for(shift=0;shift<15;++shift) {
            if(group->children[15-shift] && group->children[14-shift])
                Vec3_Copy(&group->children[15-shift]->pos,&group->children[14-shift]->pos);
        }
        if(group->children[0]) Vec3_Copy(&group->children[0]->pos,&effect->pos);
        ordinal=0.0f;
        for(i=0;i<16;++i,ordinal+=1.0f) {
            if(group->children[i]) {
                Vec delta;
                float magnitude, limit, scale, alpha;
                Vec3_Subtract_DestFirst(&delta,&group->children[i]->pos,&effect->pos);
                magnitude=Vec3_Magnitude_Wrapper(&delta);
                limit=10.0f*((1.0f+ordinal)*(effect->scale*group->ramp.t));
                if(limit<magnitude) {
                    Vec3_Scale(1.0f/limit, &delta, &delta);
                    Vec3_Add_DestFirst(&group->children[i]->pos,&effect->pos,&delta);
                }
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                if(effect->variant==2 || effect->variant==3)
                    VfxSlot_SetRotationZ(0.017453289f*Rand_RangeFloat(-180.0f,180.0f), &group->children[i]->slot);
                scale=0.9f*((16.0f-(ordinal-8.0f))/16.0f)+0.1f;
                if(1.0f<scale) scale=1.0f;
                switch(effect->variant) {
                case 0: break;
                case 1: scale*=2.0f; break;
                case 2: scale*=1.3f; break;
                case 3: scale*=1.3f; break;
                }
                group->children[i]->scale=scale*effect->scale;
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                alpha=0.8f*((16.0f-ordinal)/16.0f)+0.2f;
                switch(effect->variant) {
                case 2: break;
                case 3: break;
                case 0: alpha*=0.15f; break;
                case 1: alpha*=0.15f; break;
                }
                group->children[i]->slot.alpha=alpha*effect->slot.alpha;
                group->children[i]->slot.visible=effect->slot.visible;
                if(effect->variant==2 || effect->variant==3)
                    Vec3_Copy(&group->children[i]->slot.color,&effect->slot.color);
            }
        }
        if(effect->finished) {
            for(i=0;i<16;++i) {
                DrawEffect_Free(group->children[i]);
                group->children[i]=0;
            }
            DrawEffect_Free(effect);
        }
        break;
    }
}

/* Sets an effect's variant and its colour. */
void VfxEffect_InitVariantAndResetPos(DrawEffect *self, unsigned char variant, float x, float y, float z)
{
    if (self != 0) {
        self->variant = variant;
        GetSpawnPosition(&self->slot.color, x, y, z);
    }
}

/* ---- DrawEffect_ApplyScaleAndIntensity (0x800C5FBC), VfxEffect_InitVariantAndResetPos (0x800C6040) ---- */

/* Places an effect and sets its size and opacity; hidden at zero opacity. */
void DrawEffect_ApplyScaleAndIntensity(DrawEffect *effect, Vec position, float scale, float intensity) {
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

/* fakematch (cast): reaches the effects it spawned and its parameters
 * through a DrawEffectLinks view of &effect->target, kept in a register;
 * without it Effect_Cluster16_Update no longer matches (others not tried).
 * natural: `effect->children[i]`, `effect->param[n]` without the view */
void Effect_SparkSprayCompound_Update(DrawEffect *effect) {
    int freeIndex;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        group->timers[0] = 0;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    { int i; for (i = 0; i < 8; ++i) {
        if (group->children[i] && group->children[i]->finished) {
            DrawEffect_FreeAndClear(&group->children[i]);
        }
    } }
    if (group->timers[0] == 0) {
        for (freeIndex = 0; freeIndex < 8; ++freeIndex) {
            if (group->children[freeIndex] == 0) {
                switch (effect->variant) {
                case 0: group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_StarBurst_Update); break;
                case 1: group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_SparkPlain_Update); break;
                }
                if (group->children[freeIndex]) {
                    Vec3_Copy(&group->children[freeIndex]->pos, &effect->pos);
                    group->children[freeIndex]->flags[0] = group->flags[0];
                }
                switch (effect->variant) {
                case 0: group->timers[0] = 15; break;
                case 1: group->timers[0] = 10; break;
                }
                break;
            }
        }
    }
    if (effect->finished) {
        ReleaseSprayChildren(effect, group);
    } else {
        ItemObject_TickTimers(group->timers);
    }
}

/* fakematch (cast): reaches the effects it spawned and its parameters
 * through a DrawEffectLinks view of &effect->target, kept in a register;
 * without it Effect_Cluster16_Update no longer matches (others not tried).
 * natural: `effect->children[i]`, `effect->param[n]` without the view */
void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group;
        DrawEffect *child;
        Vec3_Copy(&effect->pos, position);
        effect->scale = scale;
        group = (DrawEffectLinks *)&effect->target;
        effect->slot.alpha = alpha;
        { int i; for (i = 0; i < 8; ++i) {
            child = group->children[i];
            if (child) {
                Vec offset;
                Vec3_Scale(scale, &offset, &child->offset);
                Vec3_Add_DestFirst(&child->pos, position, &offset);
                child->pos.y += child->twinkle.yOffset;
                VfxSlot_SetPositionFromVec_ByValue(&child->slot, child->pos);
                DrawEffect_UpdateSlotRotScale(child);
                child->slot.alpha = alpha;
                if (!group->children[i]->finished) child->slot.visible = 1;
            }
        } }
    }
}

void Effect_StarBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        if (!effect->flags[0]) VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        else VfxSlot_BindResourceEx(&effect->slot, 3, 0);
        if ((unsigned char)effect->slot.resource == 3) {
            StarJoints joints = { { "muteki_muteki_b_joint", "muteki_muteki_p_joint", "muteki_muteki_y_joint" } };
            VfxSlot_ResolveJoint(&effect->slot, joints.joints[Rand_RangeIntMax(15) % 3]);
        }
        effect->slot.visible = 0;
        effect->pulse.size = 0.8f * Rand_RangeFloat(0.8f, 1.2f);
        effect->pulse.t = 0.0f;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(0.8f, 1.2f),
            Rand_RangeFloat(0.8f, 1.2f),
            Rand_RangeFloat(0.8f, 1.2f));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= -1.0f;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= -1.0f;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= -1.0f;
        effect->pulse.yOffset = 0.0f;
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        ++effect->state;
        effect->step = 0;
    case 1:
        effect->rot.z = BuildOrientationFromYaw(0.034906577f + effect->rot.z);
        effect->scale = effect->pulse.size * (1.0f - FAbs_FloatAsDouble((float)sin(0.017453289f * (180.0f * effect->pulse.t + 90.0f))));
        effect->pulse.t += 0.033333335f;
        if (1.0f < effect->pulse.t) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

void Effect_SparkPlain_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->slot.visible = 0;
        effect->twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        effect->twinkle.phase = 0.0f;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(0.8f, 1.2f),
            Rand_RangeFloat(0.8f, 1.2f),
            Rand_RangeFloat(0.8f, 1.2f));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= -1.0f;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= -1.0f;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= -1.0f;
        effect->twinkle.yOffset = 0.0f;
        ++effect->state;
    case 1:
        effect->twinkle.yOffset -= 0.1f;
        effect->twinkle.phase = BuildOrientationFromYaw(0.5235987f + effect->twinkle.phase);
        {
            float oscillation = (float)sin(effect->twinkle.phase);
            effect->scale = effect->twinkle.size * (((1.0f + oscillation) / 2.0f) / 2.0f + 0.5f);
        }
        effect->twinkle.size -= 0.02f;
        if (effect->twinkle.size < 0.0f) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

void Effect_KartOrbitSpark_Update(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        effect->twinkle.phase = 0.0f;
        effect->pos.x += Rand_RangeFloat(-1.5f, 1.5f);
        effect->pos.y += Rand_RangeFloat(-0.5f, 1.5f);
        effect->pos.z += Rand_RangeFloat(-1.5f, 1.5f);
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &translation);
        } else {
            Vec3_Copy(&effect->offset, &effect->pos);
        }
        effect->twinkle.size = Rand_RangeFloat(0.7f, 1.3f);
        effect->twinkle.phase = 0.0f;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
    {
        float wave, pulse;
        effect->offset.y -= 0.1f;
        effect->twinkle.phase = BuildOrientationFromYaw(0.5235987f + effect->twinkle.phase);
        wave = (float)sin(effect->twinkle.phase);
        pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
        effect->scale = effect->twinkle.size * pulse;
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Add_DestFirst(&effect->pos, &translation, &effect->offset);
        } else {
            Vec3_Copy(&effect->pos, &effect->offset);
        }
        effect->twinkle.size -= 0.02f;
        if (effect->twinkle.size < 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    }
    DrawEffect_HideDuringCoinJump(effect, effect->driver);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}

void Effect_ExplosionPiece_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case 0:
        switch (effect->flags[2]) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x6D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x6F, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x6E, 0); break;
        }
        Vec3_Copy(&effect->slot.color, &effect->offset);
        if (effect->flags[0] == 0) effect->piece.grow = 1.0f;
        else effect->piece.grow = 0.0f;
        switch (effect->flags[1]) {
        case 1: effect->piece.size = 0.5f * Rand_RangeFloat(0.8f, 1.2f); break;
        case 2: effect->piece.size = Rand_RangeFloat(0.8f, 1.2f); break;
        case 3: effect->piece.size = 1.5f * Rand_RangeFloat(0.8f, 1.2f); break;
        case 4: effect->piece.size = 2.5f * Rand_RangeFloat(0.8f, 1.2f); break;
        }
        if (effect->flags[0] == 0) effect->piece.alpha = 0.0f;
        else effect->piece.alpha = 1.0f;
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        effect->piece.spin = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        GetSpawnPosition(&effect->origin, 0.0f, 0.0f, 0.0f);
        effect->timers[0] = 15;
        effect->piece.pull = 1.0f;
        ++effect->state;
        break;
    case 1:
        {
            float limit;
            effect->piece.grow += 0.3f;
            limit = 1.0f;
            if (limit <= effect->piece.grow) effect->piece.grow = limit;
        }
        {
            float limit;
            effect->piece.alpha += 0.3f;
            limit = 1.0f;
            if (limit <= effect->piece.alpha) effect->piece.alpha = limit;
        }
        if (1.0f <= effect->piece.grow && 1.0f <= effect->piece.alpha) ++effect->state;
        break;
    case 2:
        effect->piece.grow += 0.005f;
        effect->piece.alpha -= 0.02f;
        if (effect->piece.alpha < 0.0f) { DrawEffect_Free(effect); return; }
        break;
    }
    if (effect->timers[0] == 0) {
        effect->piece.pull -= 0.033333335f;
        if (effect->piece.pull < 0.0f) effect->piece.pull = 0.0f;
    }
    Vec3_Scale(0.95f, &effect->vel, &effect->vel);
    effect->vel.y += 0.01f;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Scale(effect->piece.pull, &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
        Vec3_Copy(&effect->origin, &delta);
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->piece.spin);
    switch (effect->flags[2]) {
    case 0: effect->scale = 3.0f * (effect->piece.grow * effect->piece.size); break;
    case 1: effect->scale = 2.0f * (effect->piece.grow * effect->piece.size); break;
    case 2: effect->scale = 2.0f * (effect->piece.grow * effect->piece.size); break;
    }
    switch (effect->flags[3]) {
    case 0: effect->slot.alpha = 0.5f * effect->piece.alpha; break;
    case 1: effect->slot.alpha = effect->piece.alpha; break;
    case 2: effect->slot.alpha = 0.2f * effect->piece.alpha; break;
    }
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    ItemObject_TickTimers(effect->timers);
    DrawEffect_HideDuringCoinJump(effect, effect->driver);
}

void Effect_HitFlash_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (effect->variant) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x4D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x80, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x81, 0); break;
        case 3: VfxSlot_BindResourceEx(&effect->slot, 0x57, 0); break;
        case 4: VfxSlot_BindResourceEx(&effect->slot, 0x58, 0); break;
        }
        effect->hitBurst.size = Rand_RangeFloat(0.7f, 1.3f);
        switch (effect->variant) {
        case 0: break;
        case 1: effect->hitBurst.size *= 3.0f; break;
        case 2: break;
        case 3: effect->hitBurst.size *= 0.3f; break;
        case 4: effect->hitBurst.size *= 0.3f; break;
        }
        if (effect->flags[0]) effect->hitBurst.size *= 3.0f;
        effect->hitBurst.life = 1.0f;
        effect->hitBurst.stretch = Rand_RangeFloat(-0.5f, 0.5f);
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        effect->hitBurst.spin = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        effect->timers[0] = 30;
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        if (effect->item) {
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &effect->item->position);
            Rand_RangeFloat(-5.0f, 5.0f);
            Rand_RangeFloat(-5.0f, 5.0f);
            Rand_RangeFloat(-5.0f, 5.0f);
            effect->hitBurst.homing = Rand_RangeFloat(0.5f, 1.5f);
        }
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->timers[0] == 0) {
        effect->hitBurst.life -= 0.05f;
        if (effect->hitBurst.life < 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->vel.y += -0.05f;
    effect->vel.x *= 0.99f;
    effect->vel.z *= 0.99f;
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->hitBurst.spin);
    if (FAbs_FloatAsDouble(effect->hitBurst.stretch) < 0.01f) effect->hitBurst.stretch = 0.0f;
    else if (effect->hitBurst.stretch < 0.0f) effect->hitBurst.stretch += 0.01f;
    else effect->hitBurst.stretch -= 0.01f;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
    }
    if (effect->item) {
        if (Item_AdvanceTrackedHomingState(effect->item, &effect->offset, effect->hitBurst.homing) == 1) effect->timers[0] = 0;
        Vec3_Add_DestFirst(&effect->pos, &effect->item->position, &effect->offset);
    }
    effect->scale = effect->hitBurst.size * effect->hitBurst.life;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    {
        float anisotropy, scale;
        anisotropy = effect->hitBurst.stretch;
        scale = effect->scale;
        VfxSlot_SetScaleVec3(&effect->slot, scale * (1.0f + anisotropy), scale * (1.0f - anisotropy), scale);
    }
    ItemObject_TickTimers(effect->timers);
    DrawEffect_HideDuringCoinJump(effect, effect->driver);
}
