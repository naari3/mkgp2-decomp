/* ItemObject_Teresa_TrackToKart_Sub (0x800E3C30): Teresa (Boo) item that
 * flies to the target kart's joint 13 and follows it. It plays its laugh
 * animations, then fades out. If the target becomes invincible (status
 * flag 0x10000) it bursts into six pieces and vanishes; while the target
 * is not in the stolen state its lifetime is cut short. */
#include "game/types/ItemObject.h"
#include "game/types/TeresaWork.h"
#include "game/types/Vec.h"

extern const char lbl_8032E630[];
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_ExplosionPiece_Update(unsigned char *self);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(Vec *out, const Vec *in, float angle);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void Vec3_Scale(Vec *out, const Vec *in, float s);
extern void Vec3_Add_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern float AngleStepTowards_Shortest(float current, float target, float step);
extern float KartFxParam_GetConst1p5(void *driver);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);


#include "game/ItemEffectBusPrivate.h"

static inline unsigned char has_flag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char result;

    if ((st->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

void ItemObject_Teresa_TrackToKart_Sub(ItemObject *self, TeresaWork *sub)
{
    float root[4][4];
    Vec trans;
    Vec target;
    Vec diff;
    Vec se1;
    Vec se2;
    Vec local;
    Vec se3;
    Vec jpos;
    unsigned char *e;
    int i;

    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timers[0] = 1800;
        sub->timers[2] = 10;
        sub->u14.groundY = 0.0f;
        se1 = self->position;
        SoundMgr_PlaySE_Positional(0x88, &se1, 0);
        self->step++;
    case 1:
        if (self->sprite.state == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
        }
        if (sub->timers[0] == 0 && self->sprite.state == 2) {
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0x88, &se2, 0);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            sub->timers[1] = 40;
            self->step++;
        }
        break;
    case 2:
        if (sub->timers[1] == 0) {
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

    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.flags |= 2;
    } else {
        self->sprite.flags &= ~2;
    }
    if (sub->target != 0 && sub->timers[2] == 0) {
        ItemEffectBus *st = sub->target->itemBus;
        if (has_flag(st, 0x10000ULL)) {
            JointByName_GetWorldPosition(&jpos, &self->sprite, lbl_8032E630);
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e != 0) {
                    Vec3_Copy((Vec *)(e + 0x8C), &jpos);
                    GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    e[0x190] = 1;
                    e[0x191] = 2;
                    e[0x192] = 1;
                    *(void **)(e + 0x11C) = sub->target;
                    GetSpawnPosition((Vec *)(e + 0x120), 1.0f, 1.0f, 1.0f);
                    e[0x193] = 1;
                }
            }
            se3 = self->position;
            SoundMgr_PlaySE_Positional(0x87, &se3, 0);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        } else if (!(st->mask & 2ULL)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->target != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(sub->target, 13));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        GetSpawnPosition(&target, 0.0f, 0.0f, -0.1f);
        local = target;
        Mtx44_TransformVec3(&target, root, &local);
        sub->u14.groundY += 0.05f;
        if (1.0f < sub->u14.groundY) {
            sub->u14.groundY = 1.0f;
        }
        if (1.0f == sub->u14.groundY) {
            Vec3_Copy(&self->position, &target);
        } else {
            Vec3_Subtract_DestFirst(&diff, &target, &self->position);
            Vec3_Scale(&diff, &diff, sub->u14.groundY);
            Vec3_Add_DestFirst(&self->position, &self->position, &diff);
        }
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&self->position, &trans), 0.785398f);
    }
    Item_DecayVelocityScalar(self, 0.6f * KartFxParam_GetConst1p5(sub->target));
}
