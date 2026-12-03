/* Triple-item throw phase: swing the held item, aim at the nearest kart and release it. */
#include "game/types/ItemObject.h"
#include "game/types/LauncherItemWork.h"
#include "game/types/Vec.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"

extern void AnimState_SetGlobalScale(void *anim, float s);
extern void AnimState_SetEnabledTimers(void *anim, float t);
extern void AnimState_Step(void *anim);
extern float AnimState_GetTotalScaleX(void *anim);
extern float AnimState_GetTotalScaleY(void *anim);
extern float AnimState_GetTotalScaleZ(void *anim);
extern float BuildOrientationFromYaw(float yaw);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void *FindNearestDriverWithinConeAndRadius(Vec pos, void *kart, int flag, float yaw, float cone, float radius);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void * FindNearestDriverWithinConeAndRadius(Vec *, void *, int, float, float, float);
static inline void * FindNearestDriverWithinConeAndRadius_ByValue(Vec pos, void *kart, int flag, float yaw, float cone, float radius) { return FindNearestDriverWithinConeAndRadius(&pos, kart, flag, yaw, cone, radius); }
#define FindNearestDriverWithinConeAndRadius FindNearestDriverWithinConeAndRadius_ByValue
#endif
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern ItemObject *ItemObject_SpawnWithAlias(int id, int alias);
extern void JointByName_GetWorldPosition(void *out, void *slot, char *name);
extern void KartBurstShard_SpawnSet(unsigned char *fx);
extern int KartCharacterParam_GetIdentityIndex(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float dst[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern float Mtx44_GetPitchOfPosZ_Padded(void *m);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *m);
extern float Mtx44_GetYawOfPosZ_Padded(void *m);
extern void Mtx44_Lerp(float dst[4][4], float a[4][4], float b[4][4], float t);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void Mtx_TransposeToMtx44(float dst[4][4], void *src);
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int ch);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int anim, float frame);
extern void SpriteSlot_SetJointScaleByName(void *slot, char *name, float x, float y, float z);
extern void SpriteSlot_TickAnim(void *slot);
extern float Mtx44_GetZAxisScale(float m[4][4]);

extern float g_pumpSwingStep; /* swing speed */
extern float g_pumpSwingMax; /* swing limit */
extern float g_pumpAimRadius; /* aim radius */
extern float g_pumpAimCone; /* aim cone */
extern char lbl_80332498[];
extern char lbl_803324AC[];
extern Vec g_pumpMountOffsets[];

#define KART_FLAGS(k) ((k)->itemBus->mask)

/* Places an effect's matrix so that its origin sits on the named joint of self. */
static inline void PlaceAtJoint(unsigned char *fx, ItemObject *self, char *name)
{
    float m[4][4];
    Vec jp;
    Vec tr;

    JointByName_GetWorldPosition(&jp, &self->sprite, name);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    Mtx44_GetTranslation_ColMajor(&tr, m);
    Matrix4_PreMultiplyTranslation(-tr.x + jp.x, -tr.y + jp.y, -tr.z + jp.z, m, m);
    DbgScene_CopyMatrix3x4Transpose(fx + 0x48, m);
}

/* Steps the two joint-scale animations and applies them to the item's joints. */
static inline void ScaleJointsByAnim(ItemObject *self, void *a, void *b)
{
    AnimState_SetGlobalScale(a, 0.0f);
    AnimState_SetGlobalScale(b, 0.0f);
    AnimState_SetEnabledTimers(a, self->sprite.frame);
    AnimState_SetEnabledTimers(b, self->sprite.frame);
    AnimState_Step(a);
    AnimState_Step(b);
    SpriteSlot_SetJointScaleByName(&self->sprite, lbl_803324AC, AnimState_GetTotalScaleX(a),
                                   AnimState_GetTotalScaleY(a), AnimState_GetTotalScaleZ(a));
    SpriteSlot_SetJointScaleByName(&self->sprite, lbl_80332498, AnimState_GetTotalScaleX(b),
                                   AnimState_GetTotalScaleY(b), AnimState_GetTotalScaleZ(b));
}

void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *sub)
{
    float joint[4][4];
    float m[4][4];
    float prev[4][4];
    float r[4][4];
    Vec pos;
    float yaw;
    ItemObject *it;  /* also holds the burst effect below */

    switch (self->subStep) {
    case 0:
        sub->timers[0] = 600;
        sub->swing = 0.0f;
        sub->swingRight = 0;
        sub->mount = 0.0f;
        sub->unk_01C = 0.0f;
        sub->fire = 0;
        sub->timers[2] = 60;
        self->subStep++;
    case 1:
        sub->mount += 0.1f;
        if (1.0f < sub->mount) {
            sub->mount = 1.0f;
            self->subStep++;
        }
        break;
    case 2:
        sub->timers[1] = 10;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        self->subStep++;
    case 3:
        if (sub->swingRight) {
            sub->swing += g_pumpSwingStep;
            if (g_pumpSwingMax < sub->swing) {
                sub->swing = g_pumpSwingMax;
                sub->swingRight = 0;
            }
        } else {
            sub->swing -= g_pumpSwingStep;
            if (sub->swing < -g_pumpSwingMax) {
                sub->swing = -g_pumpSwingMax;
                sub->swingRight = 1;
            }
        }
        if (sub->timers[1] == 0) {
            yaw = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
            yaw = BuildOrientationFromYaw(yaw + sub->swing);
            Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetKartRootMtx(sub->driver));
            sub->target = FindNearestDriverWithinConeAndRadius(pos, sub->driver, 1, yaw, g_pumpAimCone, g_pumpAimRadius);
            if (sub->target != 0 && (KART_FLAGS(sub->target) & 0x0080000000000000ULL) != 0) {
                sub->target = 0;
            }
            sub->fire = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            self->subStep++;
        } else if (sub->timers[0] == 0) {
            self->subStep = 5;
        }
        break;
    case 4:
        if (self->sprite.state == 1) {
            self->subStep = 2;
        }
        break;
    case 5:
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (sub->timers[2] == 0 && (KART_FLAGS(sub->driver) & 0x0000040000000000ULL) == 0) {
        sub->timers[0] = 0;
    }

    Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(sub->driver, 15));
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotY(1.570796f, m, m);
    Mtx44_Translate(m, m, g_pumpMountOffsets[KartCharacterParam_GetIdentityIndex(sub->driver)]);
    Matrix4_Multiply(m, m, joint);
    if (self->subStep == 1) {
        if (sub->child != 0) {
            Mtx_TransposeToMtx44(prev, sub->child->sprite.matrix);
        } else {
            Mtx_TransposeToMtx44(prev, self->sprite.matrix);
        }
        Mtx44_Lerp(m, m, prev, sub->mount);
    }
    if (sub->child != 0) {
        DbgScene_CopyMatrix3x4Transpose(sub->child->sprite.matrix, m);
        it = sub->child;
        Mtx44_GetTranslation_RowMajor(&it->position, it->sprite.matrix);
        sub->child->sprite.animated = self->sprite.animated;
        sub->child->sprite.alpha = self->sprite.alpha;
    }

    self->scale = Mtx44_GetZAxisScale(m);
    GetSpawnPosition(&self->position, 0.0f, 1.0f, 0.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->rotation.x = Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
    self->rotation.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
    Matrix4_Identity(r);
    Matrix4_PreMultiplyTranslation(0.0f, -1.0f, 0.0f, r, r);
    Matrix4_PreMultiplyRotY(1.570796f, r, r);
    Matrix4_PreMultiplyRotY(sub->swing, r, r);
    Mtx44_Scale_Uniform(self->scale, r, r);
    Matrix4_PreMultiplyRotX(self->rotation.x, r, r);
    Matrix4_PreMultiplyRotY(self->rotation.y, r, r);
    Mtx44_Translate(r, r, self->position);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, r);

    /* The target tests both pointers as integers and loads them again below. */
    if (self->sprite.anim == 1 && *(unsigned int *)&sub->animA != 0 && *(unsigned int *)&sub->animB != 0) {
        void *a = sub->animA;
        void *b = sub->animB;

        ScaleJointsByAnim(self, a, b);
    }

    {
        int visible = self->sprite.animated;
        self->sprite.animated = 1;
        SpriteSlot_TickAnim(&self->sprite);
        self->sprite.animated = visible;
    }

    if (sub->fire) {
        it = ItemObject_SpawnWithAlias(0x9E, 0xFF);
        if (it != 0) {
            JointByName_GetWorldPosition(&it->position, &self->sprite, lbl_80332498);
            it->rotation.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
            it->rotation.y = BuildOrientationFromYaw(it->rotation.y + sub->swing);
            ((ItemWorkCommon *)it->work)->owner = sub->owner;
            ((ItemWorkCommon *)it->work)->driver = sub->driver;
            ((ItemWorkCommon *)it->work)->homing = sub->target;
        }
        if (self->sprite.animated) {
            it = (ItemObject *)DrawEffect_SpawnDirect(KartBurstShard_SpawnSet);
            PlaceAtJoint((unsigned char *)it, self, lbl_80332498);
            ((DrawEffect *)it)->driver = sub->driver;
            KartBurstShard_SpawnSet((unsigned char *)it);
        }
        SoundMgr_PlaySE_Positional(0xD0, self->position, 0);
        sub->fire = 0;
    }
}
