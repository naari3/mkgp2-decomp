#include "game/types/ItemObject.h"
#include "game/types/StickyItemWork.h"
#include "game/ItemEffectBusPrivate.h"

#include "game/types/Vec.h"

extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void VfxLaughInner_Tick(unsigned char *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Vec3_ToYaw(void *v);
extern float FAbs_FloatAsDouble(float x);
extern float Vec3_HorizontalMagnitude(void *v);
extern void Vec3_ScaleXZ(void *dst, void *src, float s);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec3_Copy(void *dst, void *src);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void DrawEffect_Free(void *e);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double);
extern double cos(double);
extern float Vec3_HorizontalYawTo(void *a, void *b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern float KartFxParam_GetConst1p5(void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

extern Vec lbl_803315D8;


static inline unsigned char Bus_TestFlag(ItemEffectBus *bus, ItemEffectMask mask)
{
    if ((bus->mask & mask) == 0) {
        return 0;
    } else {
        return 1;
    }
}

static inline float LerpF(float a, float b, float t)
{
    b = t * b;
    t = 1.0f - t;
    t = a * t + b;
    return t;
}

void Item_WaraiBukuro_ClingToKart(ItemObject *self, StickyItemWork *w)
{
    Vec home = lbl_803315D8;
    float m[4][4];
    float inv[4][4];
    Vec root;
    Vec rot;
    Vec fw;
    ItemEffectBus *bus;
    unsigned long long flags;
    int boost;
    int mode;
    float y0;
    float t;
    float m0;
    float mag;

    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(w->target));
    Mtx44_GetTranslation_ColMajor(&root, m);
    boost = 0;
    bus = w->target->itemBus;
    if (Bus_TestFlag(bus, 0x10000)) {
        boost = 1;
    }
    flags = bus->mask;
    mode = 0;
    if (flags & 0x80000000) {
        mode = 1;
    }
    if (flags & 0x100000000ULL) {
        mode = 2;
    }
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        w->fx = DrawEffect_SpawnDirect(VfxLaughInner_Tick);
        w->timers[1] = 10;
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            GetSpawnPosition(&self->rotation, 0.0f, 0.0f, 0.0f);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&w->offset, inv, self->position);
            w->u14.angle = 0.0f;
            w->u18.amplitude = 0.785398f;
            w->t = 0.0f;
            y0 = Vec3_ToYaw(&w->offset);
            w->rate = (1.0f / FAbs_FloatAsDouble(Vec3_ToYaw(&home) - y0)) / 0.17453289f;
            if (0.03f < w->rate) {
                w->rate = 0.03f;
            }
            if (w->longLife) {
                w->timers[0] = 660;
            } else {
                w->timers[0] = 480;
            }
            self->subStep++;
        case 1:
            t = w->t;
            w->offset.y = w->offset.y * (1.0f - t) + home.y * t;
            m0 = Vec3_HorizontalMagnitude(&w->offset);
            t = w->t;
            mag = m0 * (1.0f - t) + t * Vec3_HorizontalMagnitude(&home);
            if (m0) {
                Vec3_ScaleXZ(&w->offset, &w->offset, (1.0f / m0) * mag);
            } else {
                GetSpawnPosition(&w->offset, 0.0f, w->offset.y, mag);
            }
            y0 = Vec3_ToYaw(&w->offset);
            t = w->t;
            Vec2_RotateY(&w->offset, &w->offset, -y0 + LerpF(y0, Vec3_ToYaw(&home), t));
            w->t += w->rate;
            if (1.0f < w->t) {
                Vec3_Copy(&w->offset, &home);
                self->subStep++;
            }
            break;
        case 2:
            switch (mode) {
            case 1:
                if (self->sprite.anim != 3) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                    SoundMgr_PlaySE_Positional(0xA5, self->position, 0);
                }
                break;
            case 2:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
                SoundMgr_PlaySE_Positional(0xA6, self->position, 0);
                break;
            }
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                DrawEffect_Free(w->fx);
                w->fx = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        switch (self->sprite.anim) {
        case 4:
            if (0.785398f < w->u18.amplitude) {
                w->u18.amplitude = BuildOrientationFromYaw(w->u18.amplitude - 0.017453289f);
            }
            break;
        case 2:
            if (0.785398f < w->u18.amplitude) {
                w->u18.amplitude = BuildOrientationFromYaw(w->u18.amplitude - 0.017453289f);
            }
            if (self->sprite.state == 2) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            }
            break;
        case 3:
            if (w->u18.amplitude < 1.3089967f) {
                w->u18.amplitude = BuildOrientationFromYaw(0.034906577f + w->u18.amplitude);
            }
            if (self->sprite.state == 2) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            }
            break;
        }
        switch (self->sprite.anim) {
        case 0:
            w->u14.angle = BuildOrientationFromYaw(0.034906577f + w->u14.angle);
            break;
        case 2:
            w->u14.angle = BuildOrientationFromYaw(0.034906577f + w->u14.angle);
            break;
        case 3:
            w->u14.angle = BuildOrientationFromYaw(0.078539796f + w->u14.angle);
            break;
        }
        Vec2_RotateY(&rot, &w->offset, w->u18.amplitude * (float)sin(w->u14.angle));
        rot.y += 4.0f * FAbs_FloatAsDouble((float)cos(w->u14.angle)) + -4.0f;
        Mtx44_TransformVec3(&self->position, m, rot);
        GetSpawnPosition(&fw, 0.0f, 0.0f, -10.0f);
        Mtx44_TransformVec3(&fw, m, fw);
        self->rotation.y = Vec3_HorizontalYawTo(&self->position, &fw);
        if (boost && w->timers[1] == 0) {
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &root);
            self->step++;
            self->subStep = 0;
            return;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            w->timers[0] = 10;
            GetSpawnPosition(&w->vel, 0.0f, 2.0f, -1.0f);
            Vec2_RotateY(&w->vel, &w->vel, self->rotation.y);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 0.0f);
            self->subStep++;
        case 1:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                DrawEffect_Free(w->fx);
                w->fx = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        w->vel.y += -0.1f;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->vel);
        Vec3_Add_DestFirst(&self->position, &root, &w->offset);
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.17453289f);
        break;
    }
    Item_DecayVelocityScalar(self, 0.8f * KartFxParam_GetConst1p5(w->target));
    if (FinalLapCoinJump_CheckActiveForObject(w->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
