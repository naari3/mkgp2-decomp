#include "game/types/ItemObject.h"
#include "game/types/SealMissileWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"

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
extern void GetSpawnPosition(void *out, float x, float y, float z);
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
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void Vec3_Copy(void *dst, void *src);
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
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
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
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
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

extern void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);

extern Vec lbl_80330C14;
extern char lbl_80330D00[];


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
    Mtx44_TransformVec3(&target, m, lbl_80330C14);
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
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80330D00, 0x10, 1);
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
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80330D00, 0x10, 0);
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
