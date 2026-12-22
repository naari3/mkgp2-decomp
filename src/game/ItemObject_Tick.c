/* ---- ItemObject_Tick.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/HornWork.h"
#include "game/types/Vec.h"
#include "game/types/FloatTriple.h"
#include "game/types/HandheldItemWork.h"
#include "game/types/ScaleCurve.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/DrawEffectAccess.h"
#include "game/types/HandheldPose.h"
#include "game/types/HeldPropWork.h"
#include "game/types/CameraView.h"
#include "game/types/EffectAnchor.h"
#include "game/types/ShellHoldWork.h"
#include "game/types/ShellPose.h"

/* Held-item and shell poses (.data 0x80420808..0x80420F28). */
ShellPose g_shellPoses[13] = {
    { 1, 92, 1.2f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 30.0f, -90.0f }, { 0, 0, 0, 1, 0, 0, 0, 0x5C, 0, 0, 0, 0 }, { -1.0f, 0.25f, 0.1f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 92, 1.2f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 30.0f, -90.0f }, { 0, 0, 0, 2, 0, 0, 0, 0x5C, 0, 0, 0, 0 }, { -1.0f, 0.25f, 0.1f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 203, 1.2f, { -1.2f, 0.5f, 0.0f }, { 0.0f, -60.0f, -90.0f }, { 0, 0, 0, 3, 0, 0, 0, 0xCB, 0, 0, 0, 0 }, { 1.0f, 0.5f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 4, 192, 1.2f, { -1.5f, 0.5f, 0.0f }, { 0.0f, 110.0f, -90.0f }, { 0, 0, 0, 4, 0, 0, 0, 0xC0, 0, 0, 0, 0 }, { 0.0f, 0.5f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 5, 192, 1.2f, { -1.5f, 0.5f, 0.0f }, { 0.0f, 90.0f, -90.0f }, { 0, 0, 0, 5, 0, 0, 0, 0xC0, 0, 0, 0, 0 }, { 0.0f, 0.5f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 92, 0.72f, { -2.5f, 0.5f, 0.5f }, { 0.0f, 20.0f, -90.0f }, { 0, 0, 0, 6, 0, 0, 0, 0x5C, 0, 0, 0, 0 }, { -2.5f, 0.5f, 0.5f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 7, 187, 1.0f, { -2.5f, 0.5f, 0.0f }, { 180.0f, 90.0f, 0.0f }, { 0, 0, 0, 7, 0, 0, 0, 0xBB, 0, 0, 0, 0 }, { -2.5f, 0.5f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 9, 187, 2.0f, { -0.5f, 0.0f, 0.4f }, { 0.0f, 150.0f, -90.0f }, { 0, 0, 0, 9, 0, 0, 0, 0xBB, 0, 0, 0, 0 }, { -0.5f, 0.0f, 0.4f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 10, 133, 1.2f, { -1.0f, 0.5f, 0.0f }, { 0.0f, -10.0f, -90.0f }, { 0, 0, 0, 0xA, 0, 0, 0, 0x85, 0, 0, 0, 0 }, { -1.0f, 0.5f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 8, 144, 1.2f, { -2.0f, 0.5f, 0.0f }, { 0.0f, 60.0f, -90.0f }, { 0, 0, 0, 8, 0, 0, 0, 0x90, 0, 0, 0, 0 }, { -2.0f, 0.5f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 11, 203, 1.2f, { 0.0f, 0.0f, 0.0f }, { 180.0f, 30.0f, 0.0f }, { 0, 0, 0, 0xB, 0, 0, 0, 0xCB, 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 129, 92, 1.2f, { 0.0f, 0.0f, 0.8f }, { 0.0f, 0.0f, -90.0f }, { 0, 0, 0, 0x81, 0, 0, 0, 0x5C, 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 134, 92, 1.2f, { -0.5f, 0.5f, 1.5f }, { 0.0f, 30.0f, -90.0f }, { 0, 0, 0, 0x86, 0, 0, 0, 0x5C, 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
};
Vec g_shellLerpEnds[2] = {
    { -1.0f, 0.0f, 2.5f },
    { -1.0f, 0.0f, 0.0f }
};
/* decl: HandheldPose */
HandheldPose g_handheldItemPoses[10] = {
    { 0, { 0 }, 1.3f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, 0.0f } },
    { 0, { 0 }, 0.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.1f, { 0.0f, 3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.1f, { 0.0f, 3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 2.0f, 0.0f }, { 0.0f, 120.0f, 0.0f } },
    { 0, { 0 }, 1.1f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.2f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 1, { 0 }, 1.0f, { -1.5f, 1.0f, 0.0f }, { -90.0f, 0.0f, -100.0f } },
    { 0, { 0 }, 0.4f, { 0.0f, 4.0f, 0.0f }, { 0.0f, -50.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 1.0f, 0.0f }, { 0.0f, -30.0f, 0.0f } }
};
EffectAnchor g_effectAnchorsKind0C[10] = {
    { 1.0f, 2.0f },
    { 3.0f, 4.5f },
    { 0.0f, 1.5f },
    { 0.0f, 1.8f },
    { 4.5f, 2.5f },
    { 2.5f, 2.5f },
    { 0.0f, 1.5f },
    { 2.5f, 1.5f },
    { 3.0f, 7.0f },
    { 3.0f, 2.0f }
};
HandheldPose g_handheldPosesKind1E[6] = {
    { 0, { 0 }, 1.0f, { 0.0f, 2.0f, 0.0f }, { 20.0f, 125.0f, 0.0f } },
    { 0, { 0 }, 0.9f, { 0.0f, 3.5f, 0.0f }, { 20.0f, 150.0f, 0.0f } },
    { 0, { 0 }, 0.5f, { 0.0f, 2.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, { 0 }, 2.5f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } }
};
HandheldPose g_handheldPosesKind24[6] = {
    { 0, { 0 }, 0.9f, { 0.0f, 1.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.9f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.9f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.9f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 90.0f, 0.0f } },
    { 0, { 0 }, 2.2f, { 0.0f, 0.7f, 0.0f }, { 0.0f, 180.0f, 0.0f } },
    { 0, { 0 }, 1.0f, { 0.0f, 1.0f, 0.0f }, { 0.0f, -30.0f, 0.0f } }
};
ScaleCurve ItemObject_Tick_Kind29_LightAttachment_data_80420ED8 = { { 1.0f, 0.736f, 1.0834f, 1.26709f, 1.0f }, { 1.0f, 0.69324f, 1.3203f, 0.6579f, 1.0f }, { 1.0f, 0.985f, 0.8814f, 1.19209f, 1.0f }, { 80.0f, 97.0f, 108.0f, 115.0f, 120.0f } };

/* ItemObject_TickHornBlastShockwave (0x800DFF34): horn shockwave item.
 * Phase 0 shows the horn in the character's hand and fades it in, starting
 * the horn SE once it is triggered. Phase 1 grows the ring over the kart
 * (scaled by the Kinopio boost bonus) and hits drivers in range every 30
 * frames, then fades out. */

extern const FloatTriple ItemObject_TickHornBlastShockwave_rodata_8032E540;
extern const FloatTriple ItemObject_TickHornBlastShockwave_rodata_8032E54C;
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_Container_Free(void *self);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
static inline void SoundMgr_PlaySE_Positional_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_Positional(se, &pos, ch); }
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
#ifdef __MWERKS__
extern void Item_RenderHandheldByCharacter(ItemObject *self, Vec ofs, Vec rot, int c, float d);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_RenderHandheldByCharacter(ItemObject *, Vec *, Vec *, int, float);
static inline void Item_RenderHandheldByCharacter_ByValue(ItemObject *self, Vec ofs, Vec rot, int c, float d) { Item_RenderHandheldByCharacter(self, &ofs, &rot, c, d); }
#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue
#endif
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Item_PropagateHitToDriversInRadius(void *item, void *driver);
extern float KartCharacterParam_GetKinopioBoostBonus(void *driver);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_TickHornBlastShockwave(ItemObject *self)
{
    HornWork *w = (HornWork *)self->work;
    ItemObject hit;
    float root[4][4];
    float m[4][4];
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2A);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->timers[0] = 0;
        w->sePlaying = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                self->sprite.alpha += 0.1f;
                if (1.0f < self->sprite.alpha) {
                    self->sprite.alpha = 1.0f;
                }
                if (w->blast | (unsigned char)(w->launch == 1)) {
                    if (w->sePlaying == 0) {
                        pos = self->position;
                        SoundMgr_PlaySE_Positional(0xBF, &pos, 0);
                        w->sePlaying = 1;
                    }
                    self->subStep = 1;
                }
                break;
            case 1:
                self->sprite.alpha -= 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.alpha = 0.0f;
                    if (w->blast != 0) {
                        self->step = 1;
                        self->subStep = 0;
                    } else {
                        if (w->sePlaying != 0) {
                            SoundMgr_StopSE_OrSpecial(0xBF, 0);
                            w->sePlaying = 0;
                        }
                        self->sprite.animated = 0;
                        ItemObject_DecrementCategoryBudget(self);
                        SpriteSlot_Container_Free(self);
                        return;
                    }
                }
                break;
            }
            Item_RenderHandheldByCharacter(self, *(const Vec *)&ItemObject_TickHornBlastShockwave_rodata_8032E540, *(const Vec *)&ItemObject_TickHornBlastShockwave_rodata_8032E54C, 0, 1.4f);
            break;
        case 1:
            switch (self->subStep) {
            case 0:
                self->sprite.alpha += 0.1f;
                if (1.0f < self->sprite.alpha) {
                    self->sprite.alpha = 1.0f;
                }
                if (w->timers[0] == 0) {
                    memcpy(&hit, self, sizeof(ItemObject));
                    hit.kind = 0x2A;
                    hit.sprite.cls = 0x9B;
                    ((HornWork *)hit.work)->aliased = w->aliased;
                    Vec3_Copy(&hit.position, &self->position);
                    hit.scale = 200.0f;
                    Item_PropagateHitToDriversInRadius(&hit, w->driver);
                    w->timers[0] = 30;
                }
                if (w->launch) {
                    self->subStep = 1;
                }
                break;
            case 1:
                self->sprite.alpha -= 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    if (w->sePlaying != 0) {
                        SoundMgr_StopSE_OrSpecial(0xBF, 0);
                        w->sePlaying = 0;
                    }
                    self->sprite.alpha = 0.0f;
                    self->sprite.animated = 0;
                    ItemObject_DecrementCategoryBudget(self);
                    SpriteSlot_Container_Free(self);
                    return;
                }
                break;
            }
            self->scale = 1.5f * KartCharacterParam_GetKinopioBoostBonus(w->driver);
            Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(w->driver));
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotY(3.141592f, m, m);
            Matrix4_PreMultiplyTranslation(0.0f, 8.0f, -8.0f, m, m);
            Matrix4_Multiply(root, m, root);
            Matrix4_Identity(m);
            Mtx44_Scale_Uniform(self->scale, m, m);
            Matrix4_Multiply(root, m, root);
            DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, root);
            Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
            break;
        }
        if (w->launch == 2) {
            w->launch = 0;
            if (w->sePlaying != 0) {
                SoundMgr_StopSE_OrSpecial(0xBF, 0);
                w->sePlaying = 0;
            }
            self->sprite.animated = 0;
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}

/* ItemObject_Tick_Kind29_LightAttachment (0x800E03E4): light (lightning)
 * item effect attached over the kart. It hits all drivers, then on the
 * trigger flag switches to its second animation for 180 frames with a
 * child effect, and fades out. Its offset eases toward a rest point and
 * its scale pulses along a 4-segment keyframe curve. */

extern Vec ItemObject_Tick_Kind29_LightAttachment_rodata_8032E534;
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void Item_PropagateHitToAllDrivers(ItemObject *self, void *driver);
extern void Effect_TwoChild_Res35_36_Init(unsigned char *self);
extern void Vec3_Lerp(void *, Vec *a, Vec *b, float t);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
/* by-value call sites; the parameter is laid out like the argument copy */
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
extern void SpriteSlot_SetPositionFromVec(void *slot, Vec *pos);
extern void SpriteSlot_SetRotationQuatFromVec(void *slot, Vec *rot);
extern void SpriteSlot_SetScaleXYZ(void *slot, float x, float y, float z);

/* Keep both terms when this general interpolation is inlined at a zero target. */
static inline float LerpScalar(float a, float b, float t)
{
    return a * t + b * (1.0f - t);
}

static inline void Vec_SetUniform(Vec *out, float value)
{
    out->x = value;
    out->y = value;
    out->z = value;
}

void ItemObject_Tick_Kind29_LightAttachment(ItemObject *self, HandheldItemWork *sub)
{
    float root[4][4];
    Vec scale;
    Vec a;
    Vec b;
    Vec local;
    Vec pos;
    Vec rot;
    float t;
    Vec *sp;
    ScaleCurve *c;
    float f;
    int i;
    int off;

    switch (self->step) {
    case 0:
        sub->u14.angle = 0.0f;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 2.0f);
        sub->applyTransform = 0;
        Item_PropagateHitToAllDrivers(self, sub->driver);
        self->step++;
    case 1:
        if (self->sprite.state == 1) {
            sub->timers[0] = 180;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            sub->applyTransform = 1;
            sub->fx = (void *)DrawEffect_SpawnDirect(Effect_TwoChild_Res35_36_Init);
            self->step++;
        }
        break;
    case 2:
        if (sub->timers[0] == 0) {
            self->step++;
        }
        break;
    case 3:
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            if (sub->fx != 0) {
                *(signed char *)(sub->fx + 0xC9) = 1;
            }
            sub->fx = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }

    sub->u14.angle = 0.05f;
    if (1.0f < sub->u14.angle) {
        sub->u14.angle = 1.0f;
    }
    b = sub->offset;
    a = ItemObject_Tick_Kind29_LightAttachment_rodata_8032E534;
    Vec3_Lerp(&sub->offset, &a, &b, sub->u14.angle);
    t = sub->u14.angle;
    self->rotation.x = LerpScalar(0.0f, self->rotation.x, t);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(sub->driver));
        local = sub->offset;
        Mtx44_TransformVec3(&self->position, root, &local);
    }
    if (sub->applyTransform == 0) {
        pos = self->position;
        SpriteSlot_SetPositionFromVec(&self->sprite, &pos);
        rot = self->rotation;
        SpriteSlot_SetRotationQuatFromVec(&self->sprite, &rot);
        t = 80.0f + self->sprite.frame;
        sp = &scale;
        Vec_SetUniform(sp, self->scale);
        c = &ItemObject_Tick_Kind29_LightAttachment_data_80420ED8;
        off = 0;
        for (i = 0; i < 4; i++, off += 4) {
            if (c->t[i] <= t && t <= c->t[i + 1]) {
                /* View all three channels at the same key offset. */
                ScaleCurve *segment = (ScaleCurve *)((unsigned long)c + off);
                f = (1.0f / (c->t[i + 1] - c->t[i])) * (t - c->t[i]);
                sp->x = sp->x * (f * (segment->x[1] - segment->x[0]) + segment->x[0]);
                sp->y = sp->y * (f * (segment->y[1] - segment->y[0]) + segment->y[0]);
                sp->z = sp->z * (f * (segment->z[1] - segment->z[0]) + segment->z[0]);
            }
        }
        SpriteSlot_SetScaleXYZ(&self->sprite, sp->x, sp->y, sp->z);
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

/* ItemObject_Tick_Kind28_BananaTrioChild (0x800E076C): one of the three
 * bananas orbiting a kart. The variant picks the slot: it hides that banana's
 * joint and offsets the orbit start by 120 degrees per slot. It circles
 * the kart, faces it, and fades out once the driver's trio flag drops or
 * its 600-frame life ends. */

extern const char ItemObject_Tick_rodata_8032E060[];
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern float KartFxParam_GetConst1p5(void *driver);
extern void Vec3_Scale(float scale, Vec *dst, const Vec *src);
extern float Vec3_HorizontalYawTo(Vec *a, Vec *b);

void ItemObject_Tick_Kind28_BananaTrioChild(ItemObject *self)
{
    HandheldItemWork *w = (HandheldItemWork *)self->work;
    float root[4][4];
    Vec scaled;
    Vec kart;
    Vec local;
    const char *names = ItemObject_Tick_rodata_8032E060;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x28);
        switch (self->variant) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 1);
            break;
        case 1:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 1);
            break;
        case 2:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 0);
            break;
        }
        self->sprite.alpha = 0.0f;
        GetSpawnPosition(&w->offset, 0.0f, 3.0f, 5.0f);
        if (self->variant == 1) {
            Vec2_RotateY(&w->offset, &w->offset, 2.0943947f);
        }
        if (self->variant == 2) {
            Vec2_RotateY(&w->offset, &w->offset, 4.1887894f);
        }
        w->timers[0] = 600;
        self->state = 1;
    case 1:
        self->scale = 2.0f * KartFxParam_GetConst1p5(w->driver);
        Vec2_RotateY(&w->offset, &w->offset, 0.087266445f);
        if (w->driver != 0) {
            Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(w->driver));
            Vec3_Scale(KartFxParam_GetConst1p5(w->driver), &scaled, &w->offset);
            local = scaled;
            Mtx44_TransformVec3(&self->position, root, &local);
        }
        if (w->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&kart, KartDriver_GetKartRootMtx(w->driver));
            self->rotation.y = Vec3_HorizontalYawTo(&kart, &self->position);
        }
        if (!(w->driver->itemBus->mask & 0x20000000ULL)) {
            w->timers[0] = 0;
        }
        if (w->timers[0] != 0) {
            self->sprite.alpha += 0.1f;
            if (1.0f < self->sprite.alpha) {
                self->sprite.alpha = 1.0f;
            }
        } else {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                SpriteSlot_Container_Free(self);
                return;
            }
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}

/* ItemObject_Tick_Kind28_BananaTrioSpawner (0x800E0B10): the triple-banana
 * spawner swings its offset around the kart; after half a turn it spawns
 * the three child bananas, and it retires itself after a full turn. The
 * offset radius and height blend toward kart-scaled targets as it turns. */

extern const float lbl_806D5BB0; /* 0.0 */
extern const float lbl_806D5BB8; /* 1.0 */
extern const float lbl_806D5BC8; /* pi */
extern const float lbl_806D5BE0; /* 3.0 */
extern const float lbl_806D5BE4; /* 5.0 */
extern const float lbl_806D5BF4; /* 2pi */
extern const float lbl_806D5BF8; /* 2pi/30 */
extern float Vec3_ToYaw(const Vec *v);
extern unsigned char * ItemObject_AllocFromPool(void *);
extern float KartFxParam_GetConst1p5(void *kart);
extern float Vec3_HorizontalMagnitude(const Vec *v);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void ItemObject_Tick_Kind28_BananaTrioSpawner(ItemObject *self, HandheldItemWork *w)
{
    float len;
    float u;
    float t;
    float radius;

    switch (self->step) {
    default:
        break;
    case 2: /* Children have been spawned; continue the orbit below. */
        break;
    case 0:
        w->u14.angle = lbl_806D5BF4 - Vec3_ToYaw(&w->offset);
        w->angleStart = w->u14.angle;
        SoundMgr_PlaySE_Positional_ByValue(0xC3, *&self->position, 0);
        self->step++;
    case 1:
        if (w->u14.angle < lbl_806D5BC8) {
            int i;
            for (i = 0; i < 3; i++) {
                unsigned char *child = (void *)ItemObject_AllocFromPool((void (*)())ItemObject_Tick_Kind28_BananaTrioChild);
                if (child != 0) {
                    *(unsigned int *)(child + 0x10) = (unsigned char)i;
                    *(void **)(child + 0x184) = w->driver;
                }
            }
            self->step++;
        }
        break;
    }

    Vec2_RotateY(&w->offset, &w->offset, lbl_806D5BF8);
    w->u14.angle -= lbl_806D5BF8;
    if (w->u14.angle < lbl_806D5BB0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    self->sprite.alpha = w->u14.angle / lbl_806D5BC8;
    if (self->sprite.alpha < lbl_806D5BB0) {
        self->sprite.alpha = lbl_806D5BB0;
    }
    {
        float span = w->angleStart - lbl_806D5BC8;
        t = (span - (w->u14.angle - lbl_806D5BC8)) / span;
    }
    if (1.0f < t) {
        t = 1.0f;
    }
    {
        radius = lbl_806D5BE4 * KartFxParam_GetConst1p5(w->driver);
        len = Vec3_HorizontalMagnitude(&w->offset);
        Vec3_ScaleXZ(&w->offset, &w->offset, lbl_806D5BB8 / len);
        u = lbl_806D5BB8 - t;
        Vec3_ScaleXZ(&w->offset, &w->offset, radius * t + len * u);
        radius = lbl_806D5BE0 * KartFxParam_GetConst1p5(w->driver);
        w->offset.y = radius * t + w->offset.y * u;
    }
    if (w->driver != 0) {
        float m[4][4];
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(w->driver));
        Mtx44_TransformVec3_ByValue(&self->position, m, w->offset);
    }
    if (w->driver != 0) {
        self->rotation.y = BuildOrientationFromYaw(lbl_806D5BC8 + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(w->driver)));
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

/* ItemObject_Tick_Kind27_TimedDrop (0x800E0DE4): item that circles the
 * kart for two turns, spiralling outward and then back in, with a bob
 * that dips lower on the last turn. It spawns an orbit spark at the start,
 * then fades out. */

extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float AngleStepTowards_Shortest(float current, float target, float step);
extern void Effect_KartOrbitSpark_Update(unsigned char *self);

void ItemObject_Tick_Kind27_TimedDrop(ItemObject *self, HandheldItemWork *sub)
{
    float root[4][4];
    Vec v;
    Vec local;
    float h;
    unsigned char *e;

    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->u14.angle = 0.0f;
        sub->timers[0] = 0;
        self->step++;
    case 1:
        if (6.283184f < sub->u14.angle) {
            sub->u14.angle -= 6.283184f;
            self->step++;
        }
        break;
    case 2:
        if (6.283184f < sub->u14.angle) {
            self->step++;
        }
        break;
    case 3:
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }

    sub->offset.y += 0.15f;
    h = Vec3_HorizontalMagnitude(&sub->offset);
    Vec3_ScaleXZ(&sub->offset, &sub->offset, 1.0f / h);
    {
        Vec *p;
        if (self->step == 1) {
            h += 0.15f;
        } else {
            h -= 0.1f;
        }
        p = &sub->offset;
        Vec3_ScaleXZ(p, p, h);
    }
    Vec2_RotateY(&sub->offset, &sub->offset, 0.17453289f);
    sub->u14.angle += 0.17453289f;
    if (sub->driver != 0) {
        Vec3_Copy(&v, &sub->offset);
        if (self->step != 3) {
            v.y = -10.0f * (FAbs_FloatAsDouble(BuildOrientationFromYaw(sub->u14.angle)) / 3.141592f) + v.y;
        } else {
            v.y = 5.0f * (FAbs_FloatAsDouble(BuildOrientationFromYaw(sub->u14.angle)) / 3.141592f) + v.y;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(sub->driver));
        local = v;
        Mtx44_TransformVec3(&self->position, root, &local);
    }
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(sub->driver));
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, BuildOrientationFromYaw(1.570796f + (sub->u14.angle + Mtx44_GetYawOfPosZ(root))), 1.570796f);
    }
    if (sub->timers[0] == 0) {
        e = (void *)DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (e != 0) {
            Vec3_Copy((Vec *)(e + 0x8C), &self->position);
            *(void **)(e + 0x11C) = sub->driver;
        }
        sub->timers[0] = 2;
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

/* ItemObject_Tick_Kind2426_FastDrop (0x800E10E8): DrawEffect tick for the
 * fast-dropping item kinds 0x24/0x26. Falls with decaying speed, follows the
 * owner kart's root matrix, and drops an orbit spark every 5 frames. */

extern const float lbl_806D5BB4; /* 0.1 */
extern const float lbl_806D5BD4; /* 2.0 */
extern const float lbl_806D5C10; /* 20 deg */
extern const float lbl_806D5C14; /* 0.5 */

void ItemObject_Tick_Kind2426_FastDrop(ItemObject *self, HandheldItemWork *work)
{
    float m[4][4];
    unsigned char *spark;

    switch (self->step) {
    case 0:
        work->u14.speed = lbl_806D5BD4;
        work->timers[0] = 0x14;
        work->timers[1] = 0;
        self->step++;
    case 1:
        break;
    }

    if (work->timers[0] == 0) {
        self->sprite.alpha -= lbl_806D5BB4;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }

    work->u14.speed -= lbl_806D5C14;
    if (work->u14.speed < 0.0f) {
        work->u14.speed = 0.0f;
    }
    work->offset.y += work->u14.speed;
    self->rotation.y = BuildOrientationFromYaw(lbl_806D5C10 + self->rotation.y);

    if (work->driver != 0) {
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(work->driver));
        Mtx44_TransformVec3_ByValue(&self->position, m, work->offset);
    }

    if (FinalLapCoinJump_CheckActiveForObject(work->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (work->timers[1] == 0) {
        spark = (unsigned char *)DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (spark != 0) {
            Vec3_Copy(V_(spark, 0x8C), &self->position);
            *(void **)(spark + 0x11C) = work->driver;
        }
        work->timers[1] = 5;
    }
}

/* ItemObject_Tick_Dispatch24To29 (0x800E1298): item kinds 0x24..0x29
 * (handheld fast drop, two spinning drops, timed drop, banana trio spawner
 * and light attachment). Holds the item in the character's hand with a
 * per-kind offset/rotation, launches or drops it on the hold flag, then runs
 * the kind's own tick. A child effect follows the item each frame. */

extern void SpriteSlot_TickAnim(void *slot);
extern void Effect_SparkSprayCompound_Init(unsigned char *self);
extern void Effect_BindRes25_Init(unsigned char *self);
extern double sin(double x);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void ItemObject_Tick_Kind2426_FastDrop(ItemObject *self, HandheldItemWork *sub);
extern void ItemObject_Tick_Kind27_TimedDrop(ItemObject *self, HandheldItemWork *sub);
extern void ItemObject_Tick_Kind28_BananaTrioSpawner(ItemObject *self, HandheldItemWork *sub);
extern void ItemObject_Tick_Kind29_LightAttachment(ItemObject *self, HandheldItemWork *sub);
#ifdef __MWERKS__
extern void Effect_TwoChildPlace_AndForward_E4(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildPlace_AndForward_E4(unsigned char *, Vec *, float, float);
static inline void Effect_TwoChildPlace_AndForward_E4_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_TwoChildPlace_AndForward_E4(e, &pos, scale, alpha); }
#define Effect_TwoChildPlace_AndForward_E4 Effect_TwoChildPlace_AndForward_E4_ByValue
#endif
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_BuildYawPitchScaleMtx_48(e, &pos, scale, alpha); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
extern void Effect_ApplyParentToChildPair_DcDe(unsigned char *e, float m[4][4], float alpha);

static inline float sinf(float x)
{
    return sin(x);
}

static inline void SpinDrop_Tick(ItemObject *self, HandheldItemWork *sub)
{
    float root[4][4];
    Vec se;

    switch (self->step) {
    case 0:
        sub->u14.angle = 2.0f;
        se = self->position;
        SoundMgr_PlaySE_Positional(0xAB, &se, 0);
        self->step++;
    case 1:
        break;
    }
    sub->u14.angle -= 0.2f;
    if (sub->u14.angle < 0.0f) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    sub->offset.y += sub->u14.angle;
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(sub->driver));
        Mtx44_TransformVec3_ByValue(&self->position, root, sub->offset);
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

void ItemObject_Tick_Dispatch24To29(ItemObject *self)
{
    float inv[4][4];
    float m[4][4];
    float jm[4][4];
    Vec ofs;
    Vec rot;
    Vec v;
    const char *names = ItemObject_Tick_rodata_8032E060;
    HandheldItemWork *sub = (HandheldItemWork *)self->work;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x24:
            self->variant = 0;
            break;
        case 0x25:
            self->variant = 1;
            break;
        case 0x26:
            self->variant = 2;
            break;
        case 0x27:
            self->variant = 3;
            break;
        case 0x28:
            self->variant = 4;
            break;
        case 0x29:
            self->variant = 5;
            break;
        }
        switch (self->kind) {
        case 0x24:
            SpriteSlot_InitNonLoop(&self->sprite, 0x24);
            break;
        case 0x25:
            SpriteSlot_InitNonLoop(&self->sprite, 0x25);
            break;
        case 0x26:
            SpriteSlot_InitNonLoop(&self->sprite, 0x26);
            break;
        case 0x27:
            SpriteSlot_InitNonLoop(&self->sprite, 0x27);
            break;
        case 0x28:
            SpriteSlot_InitNonLoop(&self->sprite, 0x28);
            break;
        case 0x29:
            SpriteSlot_InitNonLoop(&self->sprite, 0x29);
            break;
        }
        self->sprite.flags = 4;
        self->sprite.alpha = 0.0f;
        sub->applyTransform = 1;
        sub->u14.angle = 0.0f;
        switch (self->kind) {
        case 0x24:
            sub->fx = (void *)DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x25:
        case 0x26:
            sub->fx = (void *)DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        case 0x27:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            sub->fx = (void *)DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        case 0x28:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x4F8, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x508, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x51C, 0x10, 1);
            sub->fx = (void *)DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x29:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            break;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->state = 1;
    case 1:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        Vec3_Copy(&ofs, &g_handheldPosesKind24[self->variant].ofs);
        rot.x = 0.017453289f * g_handheldPosesKind24[self->variant].rot.x;
        rot.y = 0.017453289f * g_handheldPosesKind24[self->variant].rot.y;
        rot.z = 0.017453289f * g_handheldPosesKind24[self->variant].rot.z;
        if (self->kind == 0x24 || self->kind == 0x25 || self->kind == 0x26) {
            sub->u14.angle = BuildOrientationFromYaw(0.087266445f + sub->u14.angle);
            rot.y = BuildOrientationFromYaw(rot.y + sub->u14.angle);
            ofs.y = (1.0f + sinf(sub->u14.angle)) / 2.0f + ofs.y;
        }
        Item_RenderHandheldByCharacter(self, ofs, rot, 0, g_handheldPosesKind24[self->variant].scale);
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            if (sub->fx != 0) {
                *(signed char *)(sub->fx + 0xC9) = 1;
            }
            sub->fx = 0;
            self->sprite.alpha = 1.0f;
            if (sub->driver != 0) {
                Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(sub->driver));
                Mtx44_Inverse_GaussJordan(inv, inv);
                Mtx44_TransformVec3_ByValue(&sub->offset, inv, self->position);
            }
            self->state = 2;
            self->step = 0;
            break;
        case 2:
            sub->launch = 0;
            if (sub->fx != 0) {
                *(signed char *)(sub->fx + 0xC9) = 1;
            }
            sub->fx = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    case 2:
        switch (self->kind) {
        case 0x24:
            ItemObject_Tick_Kind2426_FastDrop(self, sub);
            break;
        case 0x25:
            SpinDrop_Tick(self, sub);
            break;
        case 0x26:
            SpinDrop_Tick(self, sub);
            break;
        case 0x27:
            ItemObject_Tick_Kind27_TimedDrop(self, sub);
            break;
        case 0x28:
            ItemObject_Tick_Kind28_BananaTrioSpawner(self, sub);
            break;
        case 0x29:
            ItemObject_Tick_Kind29_LightAttachment(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    if (sub->applyTransform != 0) {
        SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    }
    SpriteSlot_TickAnim(&self->sprite);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    if (sub->fx != 0) {
        switch (self->kind) {
        case 0x24:
            GetSpawnPosition(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3_ByValue(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, 2.0f * self->scale, 0.0f);
            }
            break;
        case 0x25:
        case 0x26:
            GetSpawnPosition(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3_ByValue(&v, m, v);
            if (self->sprite.animated) {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 2.5f * self->scale, self->sprite.alpha);
            } else {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 2.5f * self->scale, 0.0f);
            }
            break;
        case 0x27:
            GetSpawnPosition(&v, 0.0f, 1.5f, 0.0f);
            Mtx44_TransformVec3_ByValue(&v, m, v);
            if (self->sprite.animated) {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 1.3f * self->scale, self->sprite.alpha);
            } else {
                Effect_BuildYawPitchScaleMtx_48(sub->fx, v, 1.3f * self->scale, 0.0f);
            }
            break;
        case 0x28:
            GetSpawnPosition(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3_ByValue(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(sub->fx, v, self->scale, 0.0f);
            }
            break;
        case 0x29:
            JointByName_GetMatrix4x4Transposed(jm, &self->sprite, names + 0x530);
            if (self->sprite.animated) {
                Effect_ApplyParentToChildPair_DcDe(sub->fx, jm, self->sprite.alpha);
            } else {
                Effect_ApplyParentToChildPair_DcDe(sub->fx, jm, 0.0f);
            }
            break;
        }
    }
    Timer_Tick(&sub->timers[0]);
    Timer_Tick(&sub->timers[1]);
    Timer_Tick(&sub->timers[2]);
    Timer_Tick(&sub->timers[3]);
}

/* ItemObject_Tick_Dispatch1eTo23 (0x800E1E70): handheld item kinds
 * 0x1E..0x23. The item stays in the character's hand with a per-kind
 * offset/rotation (kind 0x21 spins) until the release flag is set, and a
 * child effect follows it each frame. */

extern void SpriteSlot_InitLoop(void *slot, int id);
extern void Effect_BindRes31or34_Init(unsigned char *self);
#ifdef __MWERKS__
extern void Effect_ApplyUvScrollAlong_E4(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_ApplyUvScrollAlong_E4(unsigned char *, Vec *, float, float);
static inline void Effect_ApplyUvScrollAlong_E4_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_ApplyUvScrollAlong_E4(e, &pos, scale, alpha); }
#define Effect_ApplyUvScrollAlong_E4 Effect_ApplyUvScrollAlong_E4_ByValue
#endif

void ItemObject_Tick_Dispatch1eTo23(ItemObject *self)
{
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    Vec rot;
    Vec v;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x1E:
            self->variant = 0;
            break;
        case 0x1F:
            self->variant = 1;
            break;
        case 0x20:
            self->variant = 2;
            break;
        case 0x21:
            self->variant = 3;
            break;
        case 0x22:
            self->variant = 4;
            break;
        case 0x23:
            self->variant = 5;
            break;
        }
        switch (self->kind) {
        case 0x1E:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1E);
            break;
        case 0x1F:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1F);
            break;
        case 0x20:
            SpriteSlot_InitNonLoop(&self->sprite, 0x20);
            break;
        case 0x21:
            SpriteSlot_InitNonLoop(&self->sprite, 0x21);
            break;
        case 0x22:
            SpriteSlot_InitLoop(&self->sprite, 0x22);
            break;
        case 0x23:
            SpriteSlot_InitLoop(&self->sprite, 0x23);
            break;
        }
        self->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->u14.spin = 0.0f;
        switch (self->kind) {
        case 0x1E:
        case 0x1F:
        case 0x20:
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x21:
            break;
        case 0x22:
        case 0x23:
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_BindRes31or34_Init);
            if (w->fx != 0 && self->kind == 0x23) {
                *(int *)(w->fx + 0x10) = 1;
            }
            break;
        }
        self->state = 1;
    case 1:
        break;
    }

    if (w->release) {
        if (w->fx != 0) {
            *(signed char *)(w->fx + 0xC9) = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    self->sprite.alpha += 0.1f;
    if (1.0f < self->sprite.alpha) {
        self->sprite.alpha = 1.0f;
    }
    rot.x = 0.017453289f * g_handheldPosesKind1E[self->variant].rot.x;
    rot.y = 0.017453289f * g_handheldPosesKind1E[self->variant].rot.y;
    rot.z = 0.017453289f * g_handheldPosesKind1E[self->variant].rot.z;
    if (self->kind == 0x21) {
        w->u14.spin = BuildOrientationFromYaw(0.087266445f + w->u14.spin);
        rot.y = BuildOrientationFromYaw(rot.y + w->u14.spin);
    }
    Item_RenderHandheldByCharacter(self, g_handheldPosesKind1E[self->variant].ofs, rot, 0, g_handheldPosesKind1E[self->variant].scale);
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_TickAnim(&self->sprite);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    if (w->fx != 0) {
        switch (self->kind) {
        case 0x1E:
            GetSpawnPosition(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3_ByValue(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, 0.0f);
            }
            break;
        case 0x1F:
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, self->position, 2.6f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, self->position, 2.6f * self->scale, 0.0f);
            }
            break;
        case 0x20:
            GetSpawnPosition(&v, 0.0f, 4.0f, 0.0f);
            Mtx44_TransformVec3_ByValue(&v, m, v);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 1.1f * (4.0f * self->scale), self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 1.1f * (4.0f * self->scale), 0.0f);
            }
            break;
        case 0x22:
        case 0x23:
            if (self->sprite.animated) {
                Effect_ApplyUvScrollAlong_E4(w->fx, self->position, 1.3 * self->scale, self->sprite.alpha);
            } else {
                Effect_ApplyUvScrollAlong_E4(w->fx, self->position, 1.3 * self->scale, 0.0f);
            }
            break;
        }
    }
}

/* ItemObject_Tick_Dispatch16To1d (0x800E246C): handheld item kinds
 * 0x16..0x1D held by the character until the release flag is set. Kind
 * 0x19 pulses its scale along per-axis keyframe curves, kind 0x1B keeps a
 * second sprite nudged toward the camera, kind 0x1C flickers, and the
 * others drive a child effect from a named joint. */

typedef struct PulseKey {
    float t[9];
    float v[9];
} PulseKey;

typedef struct {
    PulseKey axis[3];
} PulseTable;

extern CameraView g_drawEffectCamera;
extern void ItemObject_NullTick(ItemObject *self);
extern void SpriteSlot_SetTranslateDxDy(void *slot, float dx, float dy);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void CoinJumpFx_SpawnSlots(unsigned char *self);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void CoinJumpFx_UpdateParticleGrid(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void CoinJumpFx_UpdateParticleGrid(unsigned char *, Vec *, float, float);
static inline void CoinJumpFx_UpdateParticleGrid_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { CoinJumpFx_UpdateParticleGrid(e, &pos, scale, alpha); }
#define CoinJumpFx_UpdateParticleGrid CoinJumpFx_UpdateParticleGrid_ByValue
#endif
extern void Mtx_Copy(void *dst, const void *src);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Vec3_Scale(float s, Vec *out, const Vec *in);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif

void ItemObject_Tick_Dispatch16To1d(ItemObject *self)
{
    HeldPropWork *w = (HeldPropWork *)self->work;
    PulseTable tbl;
    float m[4][4];
    float sm[4][4];
    float tm[4][4];
    Vec s;
    Vec v;
    Vec v2;
    Vec v3;
    Vec d;
    const char *names = ItemObject_Tick_rodata_8032E060;
    PulseKey *k;
    float *out;
    int i;
    int j;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x16:
            SpriteSlot_InitNonLoop(&self->sprite, 0x16);
            break;
        case 0x17:
            SpriteSlot_InitNonLoop(&self->sprite, 0x17);
            break;
        case 0x18:
            SpriteSlot_InitNonLoop(&self->sprite, 0x18);
            break;
        case 0x19:
            SpriteSlot_InitNonLoop(&self->sprite, 0x19);
            break;
        case 0x1A:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1A);
            break;
        case 0x1B:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1B);
            break;
        case 0x1C:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1C);
            break;
        case 0x1D:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1D);
            break;
        }
        self->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->u14.fade = 0.0f;
        w->phase = 0.0f;
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, 12));
        switch (self->kind) {
        case 0x16:
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x17:
            break;
        case 0x18:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        case 0x19:
            break;
        case 0x1A:
            w->fx = (void *)DrawEffect_SpawnDirect(CoinJumpFx_SpawnSlots);
            break;
        case 0x1B:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x544, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x558, 0x10, 1);
            w->child = (void *)ItemObject_AllocFromPool((void (*)())ItemObject_NullTick);
            if (w->child != 0) {
                SpriteSlot_InitNonLoop(&w->child->sprite, 0x1B);
                SpriteSlot_SetTranslateDxDy(&w->child->sprite, 0.0f, -0.008333334f);
                SpriteSlot_SetJointVisibilityByName(&w->child->sprite, names + 0x544, 0x10, 1);
                SpriteSlot_SetJointVisibilityByName(&w->child->sprite, names + 0x558, 0x10, 0);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&w->child->sprite, 1);
            }
            break;
        }
        w->timers[0] = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        break;
    }

    if (w->release) {
        SpriteSlot_Container_Free(w->child);
        w->child = 0;
        if (w->fx != 0) {
            *(signed char *)(w->fx + 0xC9) = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (self->kind == 0x16) {
        GabyouItem_BuildLocalTransformFromHandJoint(1.0f, 2.8797927f, 1.0f, self, 0);
    } else {
        GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.0f, self, 0);
    }
    if (self->kind == 0x19) {
        tbl = *(const PulseTable *)(names + 0x3FC);
        k = tbl.axis;
        out = &s.x;
        for (i = 0; i < 3; i++) {
            if (w->phase <= k->t[0]) {
                *out = k->v[1];
            } else if (k->t[8] <= w->phase) {
                *out = k->v[8];
            } else {
                for (j = 0; j < 8; j++) {
                    if (k->t[j] <= w->phase && w->phase < k->t[j + 1]) {
                        *out = (w->phase - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) + k->v[j];
                    }
                }
            }
            *out = 0.5f * *out + 0.5f;
            k++;
            out++;
        }
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Matrix4_Identity(sm);
        Mtx44_Scale_PerAxis(sm, sm, s.x, s.y, s.z);
        Matrix4_Multiply(m, sm, m);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        w->phase += 1.0f;
        if (101.0f <= w->phase) {
            w->phase = 101.0f;
        }
    }
    SpriteSlot_TickAnim(&self->sprite);
    w->u14.fade += 0.1f;
    if (1.0f < w->u14.fade) {
        w->u14.fade = 1.0f;
    }
    self->sprite.alpha = w->u14.fade;
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    switch (self->kind) {
    case 0x16:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v, &self->sprite, names + 0x574);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, 0.0f);
            }
        }
        break;
    case 0x18:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v2, &self->sprite, names + 0x58C);
            if (self->sprite.animated) {
                Effect_BuildYawPitchScaleMtx_48(w->fx, v2, 2.5f * self->scale, self->sprite.alpha);
            } else {
                Effect_BuildYawPitchScaleMtx_48(w->fx, v2, 2.5f * self->scale, 0.0f);
            }
        }
        break;
    case 0x1A:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v3, &self->sprite, names + 0x5A0);
            if (self->sprite.animated) {
                CoinJumpFx_UpdateParticleGrid(w->fx, v3, 0.7f * self->scale, self->sprite.alpha);
            } else {
                CoinJumpFx_UpdateParticleGrid(w->fx, v3, 0.7f * self->scale, 0.0f);
            }
        }
        break;
    case 0x1B:
        if (w->child != 0) {
            Mtx_Copy(w->child->sprite.matrix, self->sprite.matrix);
            Vec3_Copy(&w->child->position, &self->position);
            Vec3_Copy(&w->child->rotation, &self->rotation);
            w->child->scale = self->scale;
            if (self->sprite.animated) {
                w->child->sprite.alpha = self->sprite.alpha;
            } else {
                w->child->sprite.alpha = 0.0f;
            }
            Vec3_Subtract_DestFirst(&d, (Vec *)(&g_drawEffectCamera.eye), &w->child->position);
            Vec3_Scale(0.1f * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
            Mtx_TransposeToMtx44(tm, w->child->sprite.matrix);
            Mtx44_Translate(tm, tm, d);
            DbgScene_CopyMatrix3x4Transpose(w->child->sprite.matrix, tm);
        }
        if (w->timers[0] == 0) {
            w->timers[0] = 60;
        }
        break;
    case 0x1C:
        w->phase = BuildOrientationFromYaw(0.034906577f + w->phase);
        self->sprite.alpha *= 0.2f * sinf(w->phase) + 0.6f;
        break;
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}

/* ItemObject_Tick_DispatchcTo15 (0x800E2CF0): handheld item kinds
 * 0x0C..0x15. Each kind is held either by the character's hand or by the
 * kart's joint 12 with a per-kind offset/rotation, scaled by the driver's
 * boost bonus, and drives a child effect until the release flag is set
 * (kinds 0x14/0x15 play an SE when dropped). */

extern const char ItemObject_Tick_DispatchcTo15_rodata_8032E5EC[];
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
#ifdef __MWERKS__
extern void KartDriver_BuildJoint12EulerTransform(void *slot, void *driver, Vec ofs, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_BuildJoint12EulerTransform(void *, void *, Vec *, Vec *, float);
static inline void KartDriver_BuildJoint12EulerTransform_ByValue(void *slot, void *driver, Vec ofs, Vec rot, float scale) { KartDriver_BuildJoint12EulerTransform(slot, driver, &ofs, &rot, scale); }
#define KartDriver_BuildJoint12EulerTransform KartDriver_BuildJoint12EulerTransform_ByValue
#endif

void ItemObject_Tick_DispatchcTo15(ItemObject *self)
{
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    Vec ofs;
    Vec rot;
    Vec rot2;
    Vec v;
    Vec se1;
    Vec se2;
    float k;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0xC:
            self->variant = 0;
            break;
        case 0xD:
            self->variant = 1;
            break;
        case 0xE:
            self->variant = 2;
            break;
        case 0xF:
            self->variant = 3;
            break;
        case 0x10:
            self->variant = 4;
            break;
        case 0x11:
            self->variant = 5;
            break;
        case 0x12:
            self->variant = 6;
            break;
        case 0x13:
            self->variant = 7;
            break;
        case 0x14:
            self->variant = 8;
            break;
        case 0x15:
            self->variant = 9;
            break;
        }
        switch (self->kind) {
        case 0xC:
            SpriteSlot_InitNonLoop(&self->sprite, 0xC);
            break;
        case 0xD:
            SpriteSlot_InitNonLoop(&self->sprite, 0xD);
            break;
        case 0xE:
            SpriteSlot_InitLoop(&self->sprite, 0xE);
            break;
        case 0xF:
            SpriteSlot_InitLoop(&self->sprite, 0xF);
            break;
        case 0x10:
            SpriteSlot_InitNonLoop(&self->sprite, 0x10);
            break;
        case 0x11:
            SpriteSlot_InitNonLoop(&self->sprite, 0x11);
            break;
        case 0x12:
            SpriteSlot_InitLoop(&self->sprite, 0x12);
            break;
        case 0x13:
            SpriteSlot_InitNonLoop(&self->sprite, 0x13);
            break;
        case 0x14:
            SpriteSlot_InitNonLoop(&self->sprite, 0x14);
            break;
        case 0x15:
            SpriteSlot_InitNonLoop(&self->sprite, 0x15);
            break;
        }
        self->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        switch (self->kind) {
        case 0xE:
        case 0x10:
        case 0x15:
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0xC:
        case 0xD:
        case 0xF:
        case 0x11:
        case 0x13:
        case 0x14:
            w->fx = (void *)DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        }
        self->state = 1;
    case 1:
        break;
    }

    if (w->release) {
        switch (self->kind) {
        case 0x13:
            break;
        case 0x14:
            se1 = self->position;
            SoundMgr_PlaySE_Positional(0xB4, &se1, 0);
            break;
        case 0x15:
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0xB0, &se2, 0);
            break;
        }
        if (w->fx != 0) {
            *(signed char *)(w->fx + 0xC9) = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    self->sprite.alpha += 0.1f;
    if (1.0f < self->sprite.alpha) {
        self->sprite.alpha = 1.0f;
    }
    self->scale = g_handheldItemPoses[self->variant].scale * KartFxParam_GetConst1p5(w->driver) * KartCharacterParam_GetKinopioBoostBonus(w->driver);
    if (g_handheldItemPoses[self->variant].onKart) {
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, 12));
        Vec3_Copy(&ofs, &g_handheldItemPoses[self->variant].ofs);
        rot.x = 0.017453289f * g_handheldItemPoses[self->variant].rot.x;
        rot.y = 0.017453289f * g_handheldItemPoses[self->variant].rot.y;
        rot.z = 0.017453289f * g_handheldItemPoses[self->variant].rot.z;
        KartDriver_BuildJoint12EulerTransform(&self->sprite, w->driver, ofs, rot, self->scale);
    } else {
        rot2.x = 0.017453289f * g_handheldItemPoses[self->variant].rot.x;
        rot2.y = 0.017453289f * g_handheldItemPoses[self->variant].rot.y;
        rot2.z = 0.017453289f * g_handheldItemPoses[self->variant].rot.z;
        Item_RenderHandheldByCharacter(self, g_handheldItemPoses[self->variant].ofs, rot2, 0, g_handheldItemPoses[self->variant].scale);
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    SpriteSlot_TickAnim(&self->sprite);
    switch (self->kind) {
    case 0x13:
        JointByName_GetWorldPosition(&v, &self->sprite, ItemObject_Tick_DispatchcTo15_rodata_8032E5EC);
        break;
    case 0x10:
        JointByName_GetWorldPosition(&v, &self->sprite, ItemObject_Tick_DispatchcTo15_rodata_8032E5EC);
        break;
    case 0xC:
        JointByName_GetWorldPosition(&v, &self->sprite, ItemObject_Tick_DispatchcTo15_rodata_8032E5EC);
        break;
    default:
        GetSpawnPosition(&v, 0.0f, g_effectAnchorsKind0C[self->variant].y, 0.0f);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3_ByValue(&v, m, v);
        break;
    }
    k = self->scale * g_effectAnchorsKind0C[self->variant].scale;
    switch (self->kind) {
    case 0xE:
    case 0x10:
    case 0x15:
        if (self->sprite.animated) {
            Effect_TwoChildPlace_AndForward_E4(w->fx, v, k, self->sprite.alpha);
        } else {
            Effect_TwoChildPlace_AndForward_E4(w->fx, v, k, 0.0f);
        }
        break;
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x11:
    case 0x13:
    case 0x14:
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, v, k, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, v, k, 0.0f);
        }
        break;
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}

/* ItemObject_Tick_DispatchShellGroup (0x800E33C4): shell-type items held
 * on the kart (kinds 1..0xB, 0x89, 0x8F). The item is attached to the
 * kart's joint 12, grows in with a sine pulse after being fired, hits the
 * kart that touches it and fades out on the hold flag 0x18C. Kind 8 also
 * drives a trail effect with a looping SE, kind 0xB animates its chain. */

extern const char lbl_8032E618[];
extern void SpriteSlot_SetJointScaleByName(void *slot, const char *name, float x, float y, float z);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void DrawEffect_Cb_KartShadow_TwoSlot(unsigned char *self);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void ItemHit_Dispatch(ItemObject *self, int a, Vec *pos, int b);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void SoundMgr_PlaySE_WithChannel(int se, Vec *pos, int ch);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void DrawEffect_KartItemTrail_ExplodeAndPropagate(unsigned char *e, void *mtx, float alpha);

static inline void Shell_TrailSE(ItemObject *self)
{
    ShellHoldWork *w = (ShellHoldWork *)self->work;
    Vec se5;
    Vec se4;

    if (w->driver->localPlayer != 0) {
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0x91);
            if (w->seCh >= 0) {
                se4 = self->position;
                SoundMgr_PlaySE_Positional(0x91, &se4, w->seCh);
            }
        } else {
            se5 = self->position;
            SoundMgr_PlaySE_WithChannel(0x91, &se5, w->seCh);
        }
    }
}

void ItemObject_Tick_DispatchShellGroup(ItemObject *self)
{
    ShellHoldWork *w = (ShellHoldWork *)self->work;
    Vec lp;
    Vec rot;
    Vec se;
    Vec se2;
    Vec se3;
    int done = 0;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 1:
            self->variant = 0;
            break;
        case 2:
            self->variant = 1;
            break;
        case 3:
            self->variant = 2;
            break;
        case 4:
            self->variant = 3;
            break;
        case 5:
            self->variant = 4;
            break;
        case 6:
            self->variant = 5;
            break;
        case 7:
            self->variant = 6;
            break;
        case 9:
            self->variant = 7;
            break;
        case 0xA:
            self->variant = 8;
            break;
        case 8:
            self->variant = 9;
            break;
        case 0xB:
            self->variant = 10;
            break;
        case 0x89:
            self->variant = 11;
            break;
        case 0x8F:
            self->variant = 12;
            break;
        }
        SpriteSlot_InitNonLoop(&self->sprite, g_shellPoses[self->variant].anim & 0xFF);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        w->grow = 1.0f;
        if (self->kind == 0xB) {
            SpriteSlot_SetJointScaleByName(&self->sprite, lbl_8032E618, 1.5f, 1.6f, 1.0f);
        }
        if (self->kind == 8) {
            w->trail = (void *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartShadow_TwoSlot);
            w->seCh = -1;
        }
        w->timers[0] = 0;
        self->state = 1;
    case 1:
        break;
    }

    if (ItemCollision_Check(self) == 1) {
        RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
        if (w->driver != ItemTracker_GetTargetKart(self)) {
            ItemHit_Dispatch(self, 0, 0, 0);
            se = self->position;
            SoundMgr_PlaySE_Positional(g_shellPoses[self->variant].se, &se, 0);
        }
    }
    if (w->grow < 1.0f) {
        ItemTracker_SetTrackPhase(self, 1);
    } else {
        ItemTracker_SetTrackPhase(self, 0);
    }
    switch (w->release) {
    case 0:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        break;
    case 1:
        self->sprite.alpha -= 0.02f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            done = 1;
        }
        break;
    case 2:
        done = 1;
        break;
    }
    if (done) {
        if (self->kind == 8) {
            if (w->trail != 0) {
                *(signed char *)(w->trail + 0xC9) = 1;
            }
            w->trail = 0;
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(0x91, w->seCh);
                w->seCh = -1;
            }
        }
        ItemTracker_ReleaseLock(self);
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (w->fired != 0) {
        w->grow = 0.0f;
        if (self->kind == 0xB) {
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0xB6, &se2, 0);
            w->timers[0] = 0;
        } else if (self->kind != 4 && self->kind != 5) {
            se3 = self->position;
            SoundMgr_PlaySE_Positional(0x67, &se3, 0);
        }
        w->fired = 0;
    }
    if (self->kind == 0xB) {
        if (w->timers[0] == 0) {
            w->grow += 0.05f;
        }
    } else {
        w->grow += 0.045454547f;
    }
    if (1.0f < w->grow) {
        w->grow = 1.0f;
    }
    if (w->grow < 1.0f) {
        self->sprite.animated = 1;
    } else if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    self->scale = g_shellPoses[self->variant].scale * KartFxParam_GetConst1p5(w->driver) * KartCharacterParam_GetKinopioBoostBonus(w->driver);
    if (w->grow < 1.0f) {
        self->scale = self->scale * (1.0f + sinf(3.141592f * w->grow));
    }
    Vec3_Lerp_ByValue(&lp, g_shellPoses[self->variant].far, g_shellPoses[self->variant].near, sinf(3.141592f * w->grow));
    if (w->driver->chara == 0xC && self->kind == 8) {
        Vec3_Lerp_ByValue(&lp, g_shellLerpEnds[1], g_shellLerpEnds[0], sinf(3.141592f * w->grow));
    }
    rot.x = 0.017453289f * g_shellPoses[self->variant].rot.x;
    rot.y = 0.017453289f * g_shellPoses[self->variant].rot.y;
    rot.z = 0.017453289f * g_shellPoses[self->variant].rot.z;
    KartDriver_BuildJoint12EulerTransform(&self->sprite, w->driver, lp, rot, self->scale);
    Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
    if (self->kind == 0xB) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 20.0f * w->grow);
        SpriteSlot_SetScale(&self->sprite, 0.0f);
    }
    if (self->kind == 8) {
        if (self->sprite.animated) {
            DrawEffect_KartItemTrail_ExplodeAndPropagate(w->trail, self->sprite.matrix, self->sprite.alpha);
        } else {
            DrawEffect_KartItemTrail_ExplodeAndPropagate(w->trail, self->sprite.matrix, 0.0f);
        }
        Shell_TrailSE(self);
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}

/* ---- ItemObject_Tick_AwaitInitThenFree.c ---- */
#pragma push
#pragma use_lmw_stmw off
typedef struct AwaitInitItem {
    unsigned char pad000[0xC8];
    signed char state;           /* 0x0C8 */
    unsigned char pad0c9[0x18C - 0xC9];
    signed char pendingFree;     /* 0x18C */
} AwaitInitItem;

void ItemObject_Tick_AwaitInitThenFree(AwaitInitItem *self)
{
    switch (self->state) {
    case 0:
        self->state = 1;
    case 1:
        if (self->pendingFree) {
            self->pendingFree = 0;
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
#pragma pop
