/* DrawEffect_KartWheel_TripleChildUpdate (0x800C2AAC): drives one wheel
 * effect and its three sub-children. The parent trails `pos` on a 0.1
 * leash, and each child sits on the parent-to-camera line, scaled per
 * resource type (self->variant = 0x5B..0x5D). Children 1 and 2 also cycle a
 * flicker phase. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

#include "game/types/ChildOffsets.h"

extern unsigned char lbl_805DF3D0[];
extern const ChildOffsets DrawEffect_KartWheel_TripleChildUpdate_rodata_8032A76C;
extern double sin(double x);

/* The wheel effect's view of itself from 0xCC on: three sub-effects. */
typedef struct WheelTrio {
    unsigned char pad00[0x10];
    DrawEffect *child[3];  /* 0xDC */
} WheelTrio;

#define CH (d->child[i])

/* Keep the offset and child-size products separate: each rounds to float. */
static inline float ChildLineScale(float inverseLength, float offset,
                                   float childScale, float factor)
{
    offset *= inverseLength;
    offset = childScale * offset;
    return factor * offset;
}

void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *self, Vec *pos, float scale, float alpha)
{
    Vec diff;
    Vec dir;
    ChildOffsets offs;
    Vec cpos;
    WheelTrio *d;
    float len;
    float s1;
    float s2;
    float s3;
    float k;
    float t;
    float sn;
    float inv;
    float m;
    int i;

    if (self != 0) {
        d = (WheelTrio *)&self->target;
        Vec3_Subtract_DestFirst(&diff, &self->pos, pos);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (0.1f < len) {
            Vec3_Scale(&diff, &diff, 0.1f * (1.0f / len));
            Vec3_Add_DestFirst(&self->pos, pos, &diff);
        }
        s1 = 0.5f * scale;
        self->scale = scale;
        s2 = 0.6f * scale;
        s3 = 3.0f * scale;
        self->slot.alpha = alpha;
        for (i = 0; i < 3; i++) {
            if (CH != 0) {
                CH->slot.alpha = alpha;
                switch (self->variant) {
                case 0:
                    CH->scale = scale;
                    break;
                case 0x5B:
                    CH->scale = s1;
                    break;
                case 0x5C:
                    CH->scale = s2;
                    break;
                case 0x5D:
                    CH->scale = s2;
                    break;
                }
                switch (self->variant) {
                case 0x5B:
                    k = 3.0f;
                    break;
                case 0x5C:
                    k = 10.0f;
                    break;
                case 0x5D:
                    k = 10.0f;
                    break;
                }
                offs = DrawEffect_KartWheel_TripleChildUpdate_rodata_8032A76C;
                Vec3_Subtract_DestFirst(&dir, &self->pos, (Vec *)(lbl_805DF3D0 + 0x80));
                len = Vec3_Magnitude_Wrapper(&dir);
                len = 1.0f / len;
                Vec3_Scale(&dir, &dir, ChildLineScale(len, offs.v[i], CH->scale, k));
                Vec3_Add_DestFirst(&CH->pos, &self->pos, &dir);
                if (i != 0) {
                    t = CH->param[0];
                    t += 0.008333334f;
                    if (1.0f < t) {
                        t = 0.0f;
                        CH->rot.z =
                            0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
                    }
                    CH->param[0] = t;
                    CH->pos.y += s3 * t + -1.0f;
                    CH->rot.z = BuildOrientationFromYaw(0.006544983f + CH->rot.z);
                    sn = sin(0.017453289f * (360.0f * t + 270.0f));
                    CH->slot.alpha = CH->slot.alpha * ((1.0f + sn) / 2.0f);
                }
                if (i != 0) {
                    CH->slot.alpha = 0.0f;
                }
                cpos = CH->pos;
                VfxSlot_SetPositionFromVec(&CH->slot, &cpos);
                VfxSlot_SetRotationZ(&CH->slot, CH->rot.z);
                VfxSlot_SetScaleUniform(&CH->slot, CH->scale);
                CH->slot.visible = 1;
            }
        }
    }
}
