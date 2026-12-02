#include "game/types/DrawEffect.h"

extern void Vec3_Copy(float *dst, float *src);

void DrawEffect_ApplyScaleAndIntensity(DrawEffect *effect, float scale, float intensity,
                                       float *position) {
    if (effect != 0) {
        Vec3_Copy(&effect->pos.x, position);
        effect->scale = scale;
        effect->slot.alpha = intensity;
        if (0.0f < intensity) {
            effect->slot.visible = 1;
        } else {
            effect->slot.visible = 0;
        }
    }
}
