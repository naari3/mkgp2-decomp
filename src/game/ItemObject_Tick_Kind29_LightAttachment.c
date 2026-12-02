/* ItemObject_Tick_Kind29_LightAttachment (0x800E03E4): light (lightning)
 * item effect attached over the kart. It hits all drivers, then on the
 * trigger flag switches to its second animation for 180 frames with a
 * child effect, and fades out. Its offset eases toward a rest point and
 * its scale pulses along a 4-segment keyframe curve. */
#include "game/types/ItemObject.h"
#include "game/types/HandheldItemWork.h"
#include "game/types/Vec.h"

#include "game/types/ScaleCurve.h"

extern Vec ItemObject_Tick_Kind29_LightAttachment_rodata_8032E534;
extern ScaleCurve ItemObject_Tick_Kind29_LightAttachment_data_80420ED8;
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void Item_PropagateHitToAllDrivers(ItemObject *self, void *driver);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_TwoChild_Res35_36_Init(unsigned char *self);
extern void Vec3_Lerp(void *dst, Vec *a, Vec *b, float t);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void SpriteSlot_SetPositionFromVec(void *slot, Vec *pos);
extern void SpriteSlot_SetRotationQuatFromVec(void *slot, Vec *rot);
extern void SpriteSlot_SetScaleXYZ(void *slot, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);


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
            sub->fx = DrawEffect_SpawnDirect(Effect_TwoChild_Res35_36_Init);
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
