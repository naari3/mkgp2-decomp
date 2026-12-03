/* A spark that only pulses and shrinks; its owner places it. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54E8;
extern const float lbl_806D54F8, lbl_806D54FC, lbl_806D552C;
extern const float lbl_806D5524, lbl_806D5528, lbl_806D54B8, lbl_806D54C0, lbl_806D5510;
int Rand_RangeIntMax(int);
double sin(double);

void Effect_SparkPlain_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->slot.visible = 0;
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= lbl_806D552C;
        effect->param[2] = lbl_806D54E8;
        ++effect->state;
    case 1:
        effect->param[2] -= lbl_806D5524;
        effect->param[1] = BuildOrientationFromYaw(lbl_806D5528 + effect->param[1]);
        {
            float oscillation = (float)sin(effect->param[1]);
            effect->scale = effect->param[0] * (((1.0f + oscillation) / 2.0f) / 2.0f + 0.5f);
        }
        effect->param[0] -= lbl_806D5510;
        if (effect->param[0] < lbl_806D54E8) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}
