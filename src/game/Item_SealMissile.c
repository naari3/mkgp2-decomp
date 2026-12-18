#include "game/DrawEffectAccess.h"
#include "game/types/ItemObject.h"
#include "game/types/SealMissileWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"

typedef struct JointNames {
    char n[3][0x40];
} JointNames;

/* .rodata 0x803307E8..0x80330D10, after the shared speed table. */
static const Vec sRenderOffset59 = { 0.0f, 0.0f, 0.0f };
static const Vec sRenderRotation59 = { -1.570796f, 1.570796f, 0.0f };
static const Vec sRenderOffset = { 0.0f, 0.0f, 0.0f };
static const Vec sRenderRotation = { 3.141592f, 2.0943947f, -0.5235987f };
static const Vec sClampOffset59 = { 0.0f, 1.0f, -6.0f };
static const Vec sClampOffset = { 0.0f, 3.0f, -9.0f };
static const JointNames sCenterJoints = { { "item_center_aka_joint", "item_center_midori_joint", "item_center_ao_joint" } };
static const char sNull2Joint[20] = "item_null2_joint";
static const char sKaseJoint[16] = "item_kase_joint";

extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern float Vec3_HorizontalYawTo(void *a, void *b);
extern float Vec3_PitchTo(void *a, void *b);
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern float Vec3_DistanceSqrt(void *a, void *b);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *y, void *n);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
#ifdef __MWERKS__
extern void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec pos, Vec vel, int mode) { DrawEffect_ItemHitOriented_Spawn(&pos, &vel, mode); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void SpriteSlot_TickAnim(void *slot);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif
extern float KartFxParam_GetConst1p5(void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);


void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *w)
{
    float m[4][4];
    Vec pts[3];
    float m2[4][4];
    Vec rootPos;
    Vec target;
    Vec fwd;
    Vec tmpv;
    Vec diff;
    float gy;
    float gy2;
    float dist;
    float yaw;
    float d;
    float p0;
    int i;

    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(*(void **)(&w->target)));
    Mtx44_GetTranslation_ColMajor(&rootPos, m);
    Mtx44_TransformVec3(&target, m, sClampOffset);
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->step++;
        self->subStep++;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            w->u14.pitchVel = 0.0f;
            self->subStep++;
        case 1:
            break;
        }
        Vec3_Lerp(&self->position, target, self->position, w->u14.pitchVel);
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&self->position, &target), 0.052359864f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_PitchTo(&self->position, &target), 0.052359864f);
        w->u14.pitchVel += 0.3f;
        if (1.0f <= w->u14.pitchVel) {
            self->step++;
            self->subStep = 0;
        }
        break;
    case 2:
        if (FinalLapCoinJump_CheckActiveForObject(*(void **)(&w->target))) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        for (i = 0; i < 3; i++) {
            JointNames names = sCenterJoints;
            JointByName_GetWorldPosition(&pts[i], &self->sprite, names.n[i]);
            pts[i].y = pts[i].y - 3.0f * self->scale;
        }
        GetSpawnPosition(&fwd, 0.0f, 0.0f, -1.0f);
        Vec2_RotateX(&fwd, &fwd, self->rotation.x);
        Vec2_RotateY(&fwd, &fwd, self->rotation.y);
        Vec3_Add_DestFirst(&fwd, &self->position, &fwd);
        Vec3_Copy(&self->position, &target);
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, (char *)sNull2Joint, 0x10, 1);
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.flags = 4;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            w->sparkPoint = 0;
            w->shaken = 0;
            w->timers[0] = 1200;
            w->timers[1] = 0;
            w->timers[2] = 10;
            w->u14.pitchVel = 0.0f;
            w->u18.rollVel = 0.0f;
            Vec3_Copy(&w->anchor, &self->position);
            Vec3_Copy(&w->motion, &fwd);
            w->seCh = -1;
            self->subStep++;
        case 1:
            dist = Vec3_DistanceSqrt(&w->anchor, &self->position);
            if (2.0f < dist) {
                dist = 2.0f;
            }
            Vec3_Copy(&w->anchor, &self->position);
            if (0.1f < dist) {
                self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&w->motion, &self->position), 0.052359864f);
                Vec3_Copy(&w->motion, &fwd);
            }
            yaw = Mtx44_GetYawOfPosZ(m);
            d = BuildOrientationFromYaw(yaw - self->rotation.y);
            if (1.0471973f < FAbs_FloatAsDouble(d)) {
                if (0.0f < d) {
                    self->rotation.y = BuildOrientationFromYaw(yaw - 1.0471973f);
                } else {
                    self->rotation.y = BuildOrientationFromYaw(1.0471973f + yaw);
                }
            }
            if (ItemObject_GetGroundTypeAt(pts[1], &gy, 0) && pts[1].y < gy) {
                if (w->u14.pitchVel < 0.0f) {
                    w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                }
                Vec3_Copy(&tmpv, &pts[1]);
                tmpv.y = gy;
                p0 = Vec3_PitchTo(&self->position, &tmpv);
                self->rotation.x += Vec3_PitchTo(&self->position, &pts[1]) - p0;
                if (0.1f < dist && w->timers[1] == 0) {
                    Vec3_Subtract_DestFirst(&diff, &w->anchor, &self->position);
                    DrawEffect_ItemHitOriented_Spawn(pts[w->sparkPoint], diff, 1);
                    w->sparkPoint = (w->sparkPoint + 1) % 3;
                    w->timers[1] = 3;
                }
            }
            if (FAbs_FloatAsDouble(self->rotation.x) < 1.5707959793508053) {
                w->u14.pitchVel -= 0.008726644f;
            } else {
                w->u14.pitchVel += 0.008726644f;
            }
            if (w->u14.pitchVel < -0.087266445f) {
                w->u14.pitchVel = -0.087266445f;
            }
            if (0.087266445f < w->u14.pitchVel) {
                w->u14.pitchVel = 0.087266445f;
            }
            self->rotation.x = BuildOrientationFromYaw(self->rotation.x + w->u14.pitchVel);
            if (1.0471973f < self->rotation.x) {
                self->rotation.x = 1.0471973f;
                w->u14.pitchVel = 0.0f;
            }
            if (self->rotation.x < -2.6179934f) {
                self->rotation.x = -2.6179934f;
                w->u14.pitchVel = 0.0f;
            }
            if (ItemObject_GetGroundTypeAt(pts[0], &gy2, 0) && pts[0].y < gy2) {
                if (w->u14.pitchVel < 0.0f) {
                    w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                }
                if (w->u18.rollVel < 0.0f) {
                    w->u18.rollVel *= -1.0f;
                } else {
                    w->u18.rollVel += 0.017453289f;
                }
            }
            if (ItemObject_GetGroundTypeAt(pts[2], &gy2, 0) && pts[2].y < gy2) {
                if (w->u14.pitchVel < 0.0f) {
                    w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                }
                if (0.0f < w->u18.rollVel) {
                    w->u18.rollVel *= -1.0f;
                } else {
                    w->u18.rollVel += -0.017453289f;
                }
            }
            if (w->u18.rollVel < -0.087266445f) {
                w->u18.rollVel = -0.087266445f;
            }
            if (0.087266445f < w->u18.rollVel) {
                w->u18.rollVel = 0.087266445f;
            }
            self->rotation.z = BuildOrientationFromYaw(self->rotation.z + w->u18.rollVel);
            if (0.785398f < FAbs_FloatAsDouble(self->rotation.z)) {
                if (0.0f < self->rotation.z) {
                    self->rotation.z = 0.785398f;
                } else {
                    self->rotation.z = -0.785398f;
                }
                w->u18.rollVel = 0.0f;
            }
            break;
        }
        Matrix4_Identity(m2);
        Mtx44_Scale_Uniform(self->scale, m2, m2);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m2, m2);
        Matrix4_PreMultiplyRotX(self->rotation.x, m2, m2);
        Matrix4_PreMultiplyRotY(self->rotation.y, m2, m2);
        Mtx44_Translate(m2, m2, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m2);
        SpriteSlot_TickAnim(&self->sprite);
        if (w->timers[2] == 0) {
            if (w->target->itemBus->mask & 0x10000) {
                w->timers[0] = 0;
                w->shaken = 1;
            }
            w->timers[0] = 0;
        }
        if (w->timers[0] == 0) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(0x96, w->seCh);
                w->seCh = -1;
            }
            self->step++;
            self->subStep = 0;
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0x96);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(0x96, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x96, self->position, w->seCh);
        }
        break;
    case 3:
        switch (self->subStep) {
        case 0:
            self->sprite.animated = 1;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            self->sprite.flags = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 3.5f, 0.2f);
            Vec2_RotateY(&self->velocity, &self->velocity, self->rotation.y);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, (char *)sNull2Joint, 0x10, 0);
            w->timers[0] = 10;
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &rootPos);
            Vec3_Copy(&w->motion, &self->velocity);
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->subStep++;
        case 1:
            w->motion.y += -0.2f;
            Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
            Vec3_Add_DestFirst(&self->position, &rootPos, &w->anchor);
            self->rotation.x = BuildOrientationFromYaw(-0.087266445f + self->rotation.x);
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    return;
                }
            }
            break;
        }
        break;
    }
    Item_DecayVelocityScalar(self, 0.8f * KartFxParam_GetConst1p5(*(void **)(&w->target)));
}

extern void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);


void Item_SealMissile_ClampOn59(ItemObject *self, SealMissileWork *w)
{
    float m[4][4];
    Vec rootPos;
    Vec target;
    Vec probe;
    Vec fwd;
    Vec tmpv;
    float gy;
    float dist;
    float yaw;
    float d;
    float p0;
    ItemEffectBus *bus;

    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(*(void **)(&w->target)));
    Mtx44_GetTranslation_ColMajor(&rootPos, m);
    Mtx44_TransformVec3(&target, m, sClampOffset59);
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->step++;
        self->subStep++;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            w->u14.pitchVel = 0.0f;
            self->subStep++;
        case 1:
            break;
        }
        Vec3_Lerp(&self->position, target, self->position, w->u14.pitchVel);
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&self->position, &target), 0.052359864f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_PitchTo(&self->position, &target), 0.052359864f);
        w->u14.pitchVel += 0.3f;
        if (1.0f <= w->u14.pitchVel) {
            self->step++;
            self->subStep = 0;
        }
        break;
    case 2:
        if (FinalLapCoinJump_CheckActiveForObject(*(void **)(&w->target))) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        GetSpawnPosition(&probe, 0.0f, -3.0f, -10.0f);
        Vec2_RotateX(&probe, &probe, self->rotation.x);
        Vec2_RotateY(&probe, &probe, self->rotation.y);
        Vec3_Add_DestFirst(&probe, &self->position, &probe);
        GetSpawnPosition(&fwd, 0.0f, 0.0f, -1.0f);
        Vec2_RotateX(&fwd, &fwd, self->rotation.x);
        Vec2_RotateY(&fwd, &fwd, self->rotation.y);
        Vec3_Add_DestFirst(&fwd, &self->position, &fwd);
        Vec3_Copy(&self->position, &target);
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, (char *)sKaseJoint, 0x10, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            w->timers[0] = 1200;
            w->timers[1] = 0;
            w->timers[2] = 10;
            w->u14.pitchVel = 0.0f;
            Vec3_Copy(&w->anchor, &self->position);
            Vec3_Copy(&w->motion, &fwd);
            w->seCh = -1;
            self->subStep++;
        case 1:
            dist = Vec3_DistanceSqrt(&w->anchor, &self->position);
            if (2.0f < dist) {
                dist = 2.0f;
            }
            Vec3_Copy(&w->anchor, &self->position);
            SpriteSlot_SetScale(&self->sprite, dist / 2.0f);
            if (0.1f < dist) {
                self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&w->motion, &self->position), 0.017453289f);
                Vec3_Copy(&w->motion, &fwd);
            }
            yaw = Mtx44_GetYawOfPosZ(m);
            d = BuildOrientationFromYaw(yaw - self->rotation.y);
            if (1.0471973f < FAbs_FloatAsDouble(d)) {
                if (0.0f < d) {
                    self->rotation.y = BuildOrientationFromYaw(yaw - 1.0471973f);
                } else {
                    self->rotation.y = BuildOrientationFromYaw(1.0471973f + yaw);
                }
            }
            if (ItemObject_GetGroundTypeAt(probe, &gy, 0) && probe.y < gy) {
                if (w->u14.pitchVel < 0.0f) {
                    w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                }
                Vec3_Copy(&tmpv, &probe);
                tmpv.y = gy;
                p0 = Vec3_PitchTo(&self->position, &tmpv);
                self->rotation.x += Vec3_PitchTo(&self->position, &probe) - p0;
                if (0.1f < dist && w->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(tmpv, self->velocity, 2);
                    w->timers[1] = 3;
                }
            }
            if (FAbs_FloatAsDouble(self->rotation.x) < 1.5707959793508053) {
                w->u14.pitchVel -= 0.008726644f;
            } else {
                w->u14.pitchVel += 0.008726644f;
            }
            if (w->u14.pitchVel < -0.087266445f) {
                w->u14.pitchVel = -0.087266445f;
            }
            if (0.087266445f < w->u14.pitchVel) {
                w->u14.pitchVel = 0.087266445f;
            }
            self->rotation.x = BuildOrientationFromYaw(self->rotation.x + w->u14.pitchVel);
            if (1.0471973f < self->rotation.x) {
                self->rotation.x = 1.0471973f;
                w->u14.pitchVel = 0.0f;
            }
            if (self->rotation.x < -2.6179934f) {
                self->rotation.x = -2.6179934f;
                w->u14.pitchVel = 0.0f;
            }
            break;
        }
        if (w->timers[2] == 0) {
            bus = w->target->itemBus;
            if (bus->mask & 0x10000) {
                ItemEffectBus_ClearMask(bus, 0x800000);
                w->timers[0] = 0;
            }
            if (!(bus->mask & 0x800000)) {
                w->timers[0] = 0;
            }
        }
        if (w->timers[0] == 0) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(0x9D, w->seCh);
                w->seCh = -1;
            }
            self->step++;
            self->subStep = 0;
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0x9D);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(0x9D, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x9D, self->position, w->seCh);
        }
        break;
    case 3:
        switch (self->subStep) {
        case 0:
            self->sprite.animated = 1;
            GetSpawnPosition(&self->velocity, 0.0f, 3.5f, 0.2f);
            Vec2_RotateY(&self->velocity, &self->velocity, self->rotation.y);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, (char *)sKaseJoint, 0x10, 0);
            w->timers[0] = 10;
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &rootPos);
            Vec3_Copy(&w->motion, &self->velocity);
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->subStep++;
        case 1:
            w->motion.y += -0.2f;
            Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
            Vec3_Add_DestFirst(&self->position, &rootPos, &w->anchor);
            self->rotation.x = BuildOrientationFromYaw(-0.087266445f + self->rotation.x);
            if (w->timers[0] == 0) {
                self->sprite.alpha -= 0.05f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                    return;
                }
            }
            break;
        }
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f * KartFxParam_GetConst1p5(*(void **)(&w->target)));
}

/* Item_SealMissile_BounceSettle (0x801022E0): bounce-off/settle motion of a dropped item.
 * Bound to a kart it keeps its offset and falls; free it settles on the
 * ground. It fades out after 10 frames (immediately for kind 5) and spins
 * by kind. */

extern const float lbl_806D64E8; /* 0.0 */
extern const float lbl_806D64EC; /* 1.0 */
extern const float lbl_806D64F0; /* 2.0 */
extern const float lbl_806D64F4; /* 1.5 */
extern const float lbl_806D6500; /* 3 deg */
extern const float lbl_806D6548; /* 0.05 */
extern const float lbl_806D6544; /* -0.2 */

void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *w)
{
    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->u14.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = lbl_806D64E8;
        }
        if (w->target != 0) {
            Vec kartPos;
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &kartPos);
            Vec3_Copy(&w->motion, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D64E8, lbl_806D64E8, lbl_806D64E8);
        }
        if (self->sprite.anim == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, lbl_806D64E8);
            SpriteSlot_SetScale(&self->sprite, lbl_806D64EC);
        }
        self->step++;
    case 1:
        break;
    }

    if (w->timers[0] == 0) {
        self->sprite.alpha -= lbl_806D6548;
        if (self->sprite.alpha < lbl_806D64E8) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (w->target == 0) {
        float groundY;
        if (self->mode != 5) {
            self->velocity.y += lbl_806D6544;
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            self->position.y += groundY - w->u14.groundY;
            w->u14.groundY = groundY;
        }
    } else {
        Vec kartPos;
        w->motion.y += lbl_806D6544;
        Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
        Vec3_Add_DestFirst(&self->position, &kartPos, &w->anchor);
    }
    switch (self->mode) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6500);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6500);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6500);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D6500 + self->rotation.x);
        break;
    }
    if (self->kind == 0x59) {
        Item_DecayVelocityScalar(self, lbl_806D64F0);
    } else {
        Item_DecayVelocityScalar(self, lbl_806D64F4);
    }
}

extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, Vec a, Vec b, int flag, float s);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern float Vec3_ToPitch(void *v);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern float Vec3_ToYaw(void *v);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec n, int se, int flag);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern int g_ccClass;

void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *w)
{
    Vec n;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            if (self->kind == 0x59) {
                Item_RenderCharacterScaledFromJoint12(self, sRenderOffset59, sRenderRotation59, 1, 2.0f);
            } else {
                Item_RenderCharacterScaledFromJoint12(self, sRenderOffset, sRenderRotation, 1, 1.4f);
            }
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            ItemObject_GetGroundTypeAt(self->position, &w->u14.height, 0);
            w->u14.height = self->position.y - w->u14.height;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            w->timers[0] = 300;
            w->timers[1] = 0;
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == 0 ? 17.0f : 22.0f,
                                    g_ccClass == 0 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        self->rotation.x = Vec3_ToPitch(&self->velocity);
        if (self->kind == 0x59) {
            Item_DecayVelocityScalar(self, 2.0f);
        } else {
            Item_DecayVelocityScalar(self, 1.5f);
        }
        switch (ItemCollision_Check(self)) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
            w->target = ItemTracker_GetTargetKart(self);
            ItemHit_Dispatch(self, 0, 0, 0);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 2:
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->rotation.y = 3.141592f + Vec3_ToYaw(&self->velocity);
            self->state = 2;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            w->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                self->rotation.y = 3.141592f + Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                self->state = 2;
                self->step = 0;
                self->mode = 4;
                return;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (self->kind == 0x59) {
                Item_BounceOffWall(0.2f, 2.0f, self, n, 0xAA, 2);
            } else {
                Item_BounceOffWall(0.2f, 2.0f, self, n, 0x95, 2);
            }
            self->rotation.y = 3.141592f + Vec3_ToYaw(&self->velocity);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u14.height) && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (w->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *w);
extern void Item_SealMissile_ClampOn59(ItemObject *self, SealMissileWork *w);
extern void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *w);
extern void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *w);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_SealMissile(ItemObject *self)
{
    SealMissileWork *w = (SealMissileWork *)self->work;

    switch (self->state) {
    case 0:
        if (self->kind == 0x59) {
            SpriteSlot_InitNonLoop(&self->sprite, 0x58);
        } else {
            SpriteSlot_InitNonLoop(&self->sprite, 0x59);
        }
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_SealMissile_Flight(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            if (self->kind == 0x59) {
                Item_SealMissile_ClampOn59(self, w);
            } else {
                Item_SealMissile_ClampOn(self, w);
            }
            break;
        case 1:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u14.tether = 0.0f;
                w->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.087266445f, 0.087266445f, self, &w->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            if (self->kind == 0x59) {
                Item_DecayVelocityScalar(self, 2.0f);
            } else {
                Item_DecayVelocityScalar(self, 1.5f);
            }
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 9:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case 5:
            Item_SealMissile_BounceSettle(self, w);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

