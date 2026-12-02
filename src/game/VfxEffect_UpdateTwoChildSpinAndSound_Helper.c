/* Update two orbiting children and maintain their positional sound. */
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSpin.h"

extern double sin(double);
extern int SoundMgr_CountActiveSEInstances(int sound);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int sound, const Vec *position, int channel);
extern void SoundMgr_PlaySE_WithChannel(int sound, const Vec *position, int channel);

#pragma use_lmw_stmw on
void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *self,
                                                const Vec *position,
                                                float scale, float alpha)
{
    if (self != 0) {
        unsigned char *cursor;
        unsigned char *state = DRAW_EFFECT_SPIN_WORK(self);
        float *angle = DrawEffectSpin_Angles(state);
        signed char *channel = DrawEffectSpin_SoundChannel(state);
        int i;
        float childScale;
        Vec3_Copy(&self->pos, position);
        *angle = BuildOrientationFromYaw(0.26179933547973633f + *angle);
        childScale = 0.2f * scale;
        for (i = 0, cursor = state; i < 2; i++, cursor += sizeof(self->children[0])) {
            DrawEffect **child = DrawEffectSpin_Children(cursor);
            if (*child != 0) {
                Vec3_Copy(&(*child)->pos, position);
                (*child)->pos.x += Rand_RangeFloat(-0.5f, 0.5f);
                (*child)->pos.y += Rand_RangeFloat(-0.5f, 0.5f);
                (*child)->pos.z += Rand_RangeFloat(-0.5f, 0.5f);
                if (i != 0) {
                    (*child)->rot.z = *angle;
                } else {
                    (*child)->rot.z = -*angle;
                }
                (*child)->scale = childScale;
                if (i != 0) {
                    float pulse = (float)sin(*angle);
                    (*child)->scale *= 0.2f * pulse + 1.0f;
                } else {
                    float pulse = (float)sin(BuildOrientationFromYaw(1.570796012878418f + *angle));
                    (*child)->scale *= 0.2f * pulse + 1.0f;
                }
                (*child)->slot.alpha = alpha;
                {
                    Vec pos = (*child)->pos;
                    VfxSlot_SetPositionFromVec(&(*child)->slot, &pos);
                }
                VfxSlot_SetRotationZ((*child)->rot.z, &(*child)->slot);
                VfxSlot_SetScaleUniform((*child)->scale, &(*child)->slot);
                (*child)->slot.visible = 1;
            }
        }
        if (*channel < 0) {
            *channel = SoundMgr_CountActiveSEInstances(0xBA);
            if (*channel >= 0) {
                Vec pos = self->pos;
                SoundMgr_PlaySE_Positional(0xBA, &pos, *channel);
            }
        } else {
            Vec pos = self->pos;
            SoundMgr_PlaySE_WithChannel(0xBA, &pos, *channel);
        }
    }
}
#pragma use_lmw_stmw reset
