/* Compound ring placement, 0x800C3EBC..0x800C4204.
 * Matching: the tilt assignment sits inside the orientation expression in
 * both modes, which gives the target its i/3, i%3 register order.
 * Unsupported mode values deliberately leave orientation/tilt live, as in target. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/RingVec.h"

typedef struct RingPair { float value[2]; } RingPair;

extern const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A754, Effect_CompoundRing_PlaceChildren_rodata_8032A760;
extern const RingPair lbl_806D53E0;
extern const float lbl_806D5484, lbl_806D544C, lbl_806D5488;
extern const float lbl_806D5464, lbl_806D5410, lbl_806D5400, lbl_806D5404;
extern const float lbl_806D548C, lbl_806D5490;
double sin(double);

void Effect_CompoundRing_PlaceChildren(DrawEffect *effect, void *source,
                                     float angle, float scale, float opacity)
{
    Vec translation;
    Vec temp;
    RingVec scales;
    RingVec offsets;
    Vec slotPosition;
    RingPair signs;
    float orientation;
    float tilt;
    DrawEffectLinks *ring;
    int i;
    DrawEffect *child;

    Mtx44_GetTranslation_RowMajor(&translation, source);
    scales = Effect_CompoundRing_PlaceChildren_rodata_8032A754;
    offsets = Effect_CompoundRing_PlaceChildren_rodata_8032A760;
    signs = lbl_806D53E0;
    ring = (DrawEffectLinks *)&effect->target;
    Vec3_Copy(&effect->pos, &translation);
    effect->rot.y = angle;
    effect->scale = scale;
    effect->slot.alpha = opacity;
    ring->param[0] = BuildOrientationFromYaw(lbl_806D5484 + ring->param[0]);
    for (i = 0; i < 6; ++i) {
        if (ring->children[i]) {
            switch (ring->flags[0]) {
            case 0:
                orientation = BuildOrientationFromYaw((ring->param[0] - offsets.value[i % 3]) * (tilt = signs.value[i / 3]) + effect->rot.y);
                tilt *= lbl_806D5488 * (float)sin(lbl_806D544C * orientation);
                break;
            case 1:
                orientation = BuildOrientationFromYaw((lbl_806D5464 * (tilt = signs.value[i / 3]) + effect->rot.y) - lbl_806D5410 * offsets.value[i % 3]);
                tilt *= lbl_806D5488 * (float)sin(lbl_806D544C * orientation);
                break;
            }
            child = ring->children[i];
            GetSpawnPosition(&temp, lbl_806D5400, lbl_806D5400, lbl_806D5404);
            Vec3_Scale(effect->scale, &temp, &temp);
            Vec2_RotateX(&temp, &temp, tilt);
            Vec2_RotateY(&temp, &temp, orientation);
            temp.y += lbl_806D548C * effect->scale;
            Vec3_Copy(&child->offset, &child->origin);
            Vec3_Copy(&child->origin, &temp);
            Vec3_Add_DestFirst(&temp, &effect->pos, &temp);
            Vec3_Copy(&ring->children[i]->pos, &temp);
            ring->children[i]->scale = lbl_806D5490 * (effect->scale * scales.value[i % 3]);
            ring->children[i]->slot.alpha = effect->slot.alpha;
            slotPosition = ring->children[i]->pos;
            VfxSlot_SetPositionFromVec(&ring->children[i]->slot, &slotPosition);
            VfxSlot_SetScaleUniform(ring->children[i]->scale, &ring->children[i]->slot);
            ring->children[i]->slot.visible = 1;
        }
    }
}
