#include "game/DrawEffectAccess.h"

const char lbl_8032A778[] = "muteki_muteki_b_joint";

const char lbl_8032A790[] = "muteki_muteki_p_joint";

const char lbl_8032A7A8[] = "muteki_muteki_y_joint";

typedef struct { const char *joints[3]; } StarJoints;

const StarJoints Effect_StarBurst_Update_rodata_8032A7C0 = { { lbl_8032A778, lbl_8032A790, lbl_8032A7A8 } };

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

extern int Rand_RangeIntMax(int max);

extern void VfxSlot_ResolveJoint(void *slot, const char *name);

extern double sin(double x);

extern void Effect_ExplosionPiece_Update(DrawEffect *effect);

int Rand_RangeIntMax(int max);

static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

extern void DrawEffect_NoopUpdate(DrawEffect *self);

extern float FAbs_FloatAsDouble(float x);

double sin(double);

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

/* rear-wheel joint table {2, 3} */
extern const int lbl_806D51AC;

extern void DrawEffect_Free(void *self);

DrawEffect *DrawEffect_SpawnDirect(void *callback);

void Vec3_Copy(Vec *, const Vec *);

int Rand_RangeIntMax(int);

float BuildOrientationFromYaw(float);

/* The item a flash tracks. */
typedef struct HitItem { unsigned char pad[0xA0]; Vec position; } HitItem;

#define HIT_ITEM(e) ((HitItem *)(e)->target)

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54B0, lbl_806D54B4;

extern const float lbl_806D54B8, lbl_806D54BC, lbl_806D54C0, lbl_806D54C4;

extern const float lbl_806D54C8, lbl_806D54CC, lbl_806D54D0, lbl_806D54D4;

extern const float lbl_806D54D8, lbl_806D54DC, lbl_806D54E0, lbl_806D54E4;

extern const float lbl_806D54E8, lbl_806D54EC, lbl_806D54F0, lbl_806D54F4;

int Item_AdvanceTrackedHomingState(HitItem *, Vec *, float);

extern const float lbl_806D54B0, lbl_806D54B4, lbl_806D54B8, lbl_806D54C0;

extern const float lbl_806D54C4, lbl_806D54C8, lbl_806D54CC, lbl_806D54E0;

extern const float lbl_806D54E8, lbl_806D54F4, lbl_806D54F8, lbl_806D54FC;

extern const float lbl_806D5500, lbl_806D5504, lbl_806D5508, lbl_806D550C;

extern const float lbl_806D5510, lbl_806D5514, lbl_806D5518, lbl_806D551C;

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54E8;

extern const float lbl_806D5520, lbl_806D54E0, lbl_806D54BC;

extern const float lbl_806D5524, lbl_806D5528, lbl_806D54B8;

extern const float lbl_806D54C0, lbl_806D5510;

extern const float lbl_806D54F8, lbl_806D54FC, lbl_806D552C;

extern const float lbl_806D5524, lbl_806D5528, lbl_806D54B8, lbl_806D54C0, lbl_806D5510;

/* Target-observed field view; live Ghidra types were unavailable. */
extern const float lbl_806D54F8, lbl_806D54FC, lbl_806D54E8, lbl_806D552C;

extern const float lbl_806D54C8, lbl_806D54CC, lbl_806D54C4, lbl_806D5530;

extern const float lbl_806D5534, lbl_806D54B8, lbl_806D5514;

float Rand_RangeFloat(float, float);

float FAbs_FloatAsDouble(float);

extern void Effect_StarBurst_Update(DrawEffect *self);

extern void Effect_SparkPlain_Update(DrawEffect *self);

static inline void ReleaseSprayChildren(DrawEffect *effect, DrawEffectLinks *group) {
    int index;
    for (index = 0; index < 8; ++index) {
        DrawEffect_Free(group->children[index]);
        group->children[index] = 0;
    }
    DrawEffect_Free(effect);
}

extern double sin(double);

/* joints of the shock ring (Effect_DriftExplosion_Res7A_JointChain_Update), in order */
extern const char lbl_8032A890[];

extern double sin(double angle);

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

void Effect_Cluster16_Update(DrawEffect *effect) {
    int i;
    int shift;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    float ordinal;
    int spawn;
    switch(effect->state) {
    case 0:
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
        group->param[0]=0.0f;
        ++effect->state;
    case 1:
        group->param[0]+=0.05f;
        if(1.0f<group->param[0]) group->param[0]=1.0f;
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
                limit=10.0f*((1.0f+ordinal)*(effect->scale*group->param[0]));
                if(limit<magnitude) {
                    Vec3_Scale(1.0f/limit, &delta, &delta);
                    Vec3_Add_DestFirst(&group->children[i]->pos,&effect->pos,&delta);
                }
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                if(effect->variant==2 || effect->variant==3)
                    VfxSlot_SetRotationZ(0.017453288659453392f*Rand_RangeFloat(-180.0f,180.0f), &group->children[i]->slot);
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

void Effect_SparkSprayCompound_Update(DrawEffect *effect) {
    int freeIndex;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        group->timers[0] = 0;
        ++effect->state;
        break;
    case 1: break;
    }
    { int i; for (i = 0; i < 8; ++i) {
        if (group->children[i] && group->children[i]->finished) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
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
        if (group->timers[0]) --group->timers[0];
        if (group->timers[1]) --group->timers[1];
        if (group->timers[2]) --group->timers[2];
        if (group->timers[3]) --group->timers[3];
    }
}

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
                child->pos.y += child->param[2];
                VfxSlot_SetPositionFromVec_ByValue(&child->slot, child->pos);
                VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                VfxSlot_SetScaleUniform(child->scale, &child->slot);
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
            StarJoints joints = Effect_StarBurst_Update_rodata_8032A7C0;
            VfxSlot_ResolveJoint(&effect->slot, joints.joints[Rand_RangeIntMax(15) % 3]);
        }
        effect->slot.visible = 0;
        effect->param[0] = lbl_806D54F8 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC);
        effect->param[1] = lbl_806D54E8;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= lbl_806D552C;
        effect->param[2] = lbl_806D54E8;
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        ++effect->state;
        effect->step = 0;
    case 1:
        effect->rot.z = BuildOrientationFromYaw(lbl_806D5530 + effect->rot.z);
        effect->scale = effect->param[0] * (lbl_806D54B8 - FAbs_FloatAsDouble((float)sin(lbl_806D54C4 * (lbl_806D54CC * effect->param[1] + lbl_806D5534))));
        effect->param[1] += lbl_806D5514;
        if (lbl_806D54B8 < effect->param[1]) {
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
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= lbl_806D552C;
        effect->param[2] = lbl_806D54E8;
        ++effect->state;
    case 1:
        effect->param[2] -= lbl_806D5524;
        effect->param[1] = BuildOrientationFromYaw(lbl_806D5528 + effect->param[1]);
        {
            float oscillation = (float)sin(effect->param[1]);
            effect->scale = effect->param[0] * (((1.0f + oscillation) / 2.0f) / 2.0f + 0.5f);
        }
        effect->param[0] -= lbl_806D5510;
        if (effect->param[0] < lbl_806D54E8) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

void Effect_KartOrbitSpark_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        effect->pos.x += Rand_RangeFloat(lbl_806D5520, lbl_806D54E0);
        effect->pos.y += Rand_RangeFloat(lbl_806D54BC, lbl_806D54E0);
        effect->pos.z += Rand_RangeFloat(lbl_806D5520, lbl_806D54E0);
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &translation);
        } else {
            Vec3_Copy(&effect->offset, &effect->pos);
        }
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        ++effect->state;
    case 1:
    {
        float wave, pulse;
        effect->offset.y -= lbl_806D5524;
        effect->param[1] = BuildOrientationFromYaw(lbl_806D5528 + effect->param[1]);
        wave = (float)sin(effect->param[1]);
        pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
        effect->scale = effect->param[0] * pulse;
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Add_DestFirst(&effect->pos, &translation, &effect->offset);
        } else {
            Vec3_Copy(&effect->pos, &effect->offset);
        }
        effect->param[0] -= lbl_806D5510;
        if (effect->param[0] < lbl_806D54E8) {
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    }
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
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
        if (effect->flags[0] == 0) effect->param[0] = 1.0f;
        else effect->param[0] = lbl_806D54E8;
        switch (effect->flags[1]) {
        case 1: effect->param[1] = lbl_806D54C0 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 2: effect->param[1] = Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 3: effect->param[1] = lbl_806D54E0 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 4: effect->param[1] = lbl_806D5500 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        }
        if (effect->flags[0] == 0) effect->param[2] = lbl_806D54E8;
        else effect->param[2] = 1.0f;
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        effect->param[3] = lbl_806D54C4 * Rand_RangeFloat(lbl_806D5504, lbl_806D5508);
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        GetSpawnPosition(&effect->origin, lbl_806D54E8, lbl_806D54E8, lbl_806D54E8);
        effect->timers[0] = 15;
        effect->param[4] = 1.0f;
        ++effect->state;
        break;
    case 1:
        {
            float limit;
            effect->param[0] += lbl_806D54B4;
            limit = 1.0f;
            if (limit <= effect->param[0]) effect->param[0] = limit;
        }
        {
            float limit;
            effect->param[2] += lbl_806D54B4;
            limit = 1.0f;
            if (limit <= effect->param[2]) effect->param[2] = limit;
        }
        if (1.0f <= effect->param[0] && 1.0f <= effect->param[2]) ++effect->state;
        break;
    case 2:
        effect->param[0] += lbl_806D550C;
        effect->param[2] -= lbl_806D5510;
        if (effect->param[2] < lbl_806D54E8) { DrawEffect_Free(effect); return; }
        break;
    }
    if (effect->timers[0] == 0) {
        float zero;
        effect->param[4] -= lbl_806D5514;
        zero = 0.0f;
        if (effect->param[4] < zero) effect->param[4] = zero;
    }
    Vec3_Scale(lbl_806D5518, &effect->vel, &effect->vel);
    effect->vel.y += lbl_806D54F4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Scale(effect->param[4], &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
        Vec3_Copy(&effect->origin, &delta);
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[3]);
    switch (effect->flags[2]) {
    case 0: effect->scale = lbl_806D54B0 * (effect->param[0] * effect->param[1]); break;
    case 1: effect->scale = lbl_806D5508 * (effect->param[0] * effect->param[1]); break;
    case 2: effect->scale = lbl_806D5508 * (effect->param[0] * effect->param[1]); break;
    }
    switch (effect->flags[3]) {
    case 0: effect->slot.alpha = lbl_806D54C0 * effect->param[2]; break;
    case 1: effect->slot.alpha = effect->param[2]; break;
    case 2: effect->slot.alpha = lbl_806D551C * effect->param[2]; break;
    }
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void Effect_HitFlash_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case 0:
        switch (effect->variant) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x4D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x80, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x81, 0); break;
        case 3: VfxSlot_BindResourceEx(&effect->slot, 0x57, 0); break;
        case 4: VfxSlot_BindResourceEx(&effect->slot, 0x58, 0); break;
        }
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        switch (effect->variant) {
        case 0: break;
        case 1: effect->param[0] *= lbl_806D54B0; break;
        case 2: break;
        case 3: effect->param[0] *= lbl_806D54B4; break;
        case 4: effect->param[0] *= lbl_806D54B4; break;
        }
        if (effect->flags[0]) effect->param[0] *= lbl_806D54B0;
        effect->param[1] = lbl_806D54B8;
        effect->param[2] = Rand_RangeFloat(lbl_806D54BC, lbl_806D54C0);
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        effect->param[3] = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54D0, lbl_806D54D4);
        effect->timers[0] = 30;
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        if (HIT_ITEM(effect)) {
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &HIT_ITEM(effect)->position);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            effect->param[4] = Rand_RangeFloat(lbl_806D54C0, lbl_806D54E0);
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->timers[0] == 0) {
        effect->param[1] -= lbl_806D54E4;
        if (effect->param[1] < lbl_806D54E8) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->vel.y += lbl_806D54EC;
    effect->vel.x *= lbl_806D54F0;
    effect->vel.z *= lbl_806D54F0;
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[3]);
    if (FAbs_FloatAsDouble(effect->param[2]) < lbl_806D54F4) effect->param[2] = lbl_806D54E8;
    else if (effect->param[2] < lbl_806D54E8) effect->param[2] += lbl_806D54F4;
    else effect->param[2] -= lbl_806D54F4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
    }
    if (HIT_ITEM(effect)) {
        if (Item_AdvanceTrackedHomingState(HIT_ITEM(effect), &effect->offset, effect->param[4]) == 1) effect->timers[0] = 0;
        Vec3_Add_DestFirst(&effect->pos, &HIT_ITEM(effect)->position, &effect->offset);
    }
    effect->scale = effect->param[0] * effect->param[1];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    {
        float one, anisotropy, scale;
        anisotropy = effect->param[2];
        one = lbl_806D54B8;
        scale = effect->scale;
        VfxSlot_SetScaleVec3(&effect->slot, scale * (one + anisotropy), scale * (one - anisotropy), scale);
    }
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}
