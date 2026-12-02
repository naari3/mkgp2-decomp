/* ItemObject_Tick_Kind27_TimedDrop (0x800E0DE4): item that circles the
 * kart for two turns, spiralling outward and then back in, with a bob
 * that dips lower on the last turn. It spawns an orbit spark at the start,
 * then fades out. */
#include "game/types/ItemObject.h"
#include "game/types/HandheldItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern float Vec3_HorizontalMagnitude(const Vec *v);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern float AngleStepTowards_Shortest(float current, float target, float step);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_KartOrbitSpark_Update(unsigned char *self);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);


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
        e = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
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
