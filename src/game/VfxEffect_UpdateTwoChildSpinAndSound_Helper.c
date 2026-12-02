/* Update two orbiting children and maintain their positional sound. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#ifdef __MWERKS__
#include "libc/stddef.h"
#else
#include <stddef.h>
#endif


extern double sin(double);
extern int SoundMgr_CountActiveSEInstances(int sound);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int sound, const Vec *position, int channel);
extern void SoundMgr_PlaySE_WithChannel(int sound, const Vec *position, int channel);

/* The loop advances one pointer slot from the start of the effect work. */
#define SPIN_WORK_OFFSET(member) (offsetof(DrawEffect, member) - offsetof(DrawEffect, target))
#define CHILD (*(DrawEffect **)(cursor + SPIN_WORK_OFFSET(children)))
#define ANGLE (*(float *)(state + SPIN_WORK_OFFSET(param)))
#define CHANNEL (*(signed char *)(state + SPIN_WORK_OFFSET(flags)))

#pragma use_lmw_stmw on
void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *self,
                                                const Vec *position,
                                                float scale, float alpha)
{
    if (self != 0) {
        unsigned char *cursor;
        unsigned char *state = (unsigned char *)self + offsetof(DrawEffect, target);
        int i;
        float childScale;
        Vec3_Copy(&self->pos, position);
        ANGLE = BuildOrientationFromYaw(0.26179933547973633f + ANGLE);
        childScale = 0.2f * scale;
        for (i = 0, cursor = state; i < 2; i++, cursor += sizeof(self->children[0])) {
            if (CHILD != 0) {
                Vec3_Copy(&CHILD->pos, position);
                CHILD->pos.x += Rand_RangeFloat(-0.5f, 0.5f);
                CHILD->pos.y += Rand_RangeFloat(-0.5f, 0.5f);
                CHILD->pos.z += Rand_RangeFloat(-0.5f, 0.5f);
                if (i != 0) {
                    CHILD->rot.z = ANGLE;
                } else {
                    CHILD->rot.z = -ANGLE;
                }
                CHILD->scale = childScale;
                if (i != 0) {
                    float pulse = (float)sin(ANGLE);
                    CHILD->scale *= 0.2f * pulse + 1.0f;
                } else {
                    float pulse = (float)sin(BuildOrientationFromYaw(1.570796012878418f + ANGLE));
                    CHILD->scale *= 0.2f * pulse + 1.0f;
                }
                CHILD->slot.alpha = alpha;
                {
                    Vec pos = CHILD->pos;
                    VfxSlot_SetPositionFromVec(&CHILD->slot, &pos);
                }
                VfxSlot_SetRotationZ(&CHILD->slot, CHILD->rot.z);
                VfxSlot_SetScaleUniform(&CHILD->slot, CHILD->scale);
                CHILD->slot.visible = 1;
            }
        }
        if (CHANNEL < 0) {
            CHANNEL = SoundMgr_CountActiveSEInstances(0xBA);
            if (CHANNEL >= 0) {
                Vec pos = self->pos;
                SoundMgr_PlaySE_Positional(0xBA, &pos, CHANNEL);
            }
        } else {
            Vec pos = self->pos;
            SoundMgr_PlaySE_WithChannel(0xBA, &pos, CHANNEL);
        }
    }
}
#pragma use_lmw_stmw reset
