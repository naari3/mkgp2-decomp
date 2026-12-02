/* KartFx_DispatchGroupD_RingBurst: the kart effect controller (KartFxState)
 * bursts a ring of drift sparks or boost charge rings. Local declaration order preserves the target stack layout. Native EH is
 * compiler-generated; no resource is owned here.
 */
#include "game/types/KartFxState.h"

struct RingVec {
    float value[3];
};
struct RingAngles { float value[8]; };
struct RingColor { float value[3]; };
struct RingOrder { int value[8]; };
struct RingColors { RingColor color; RingOrder order; };
struct RingResources {
    unsigned char before[0x588];
    RingAngles angles;
    RingColors colors;
};
extern "C" {
extern const RingResources KartFxExhaustRay_rodata_80329E20;
extern const float lbl_806D51E8, lbl_806D51C0, lbl_806D51C8;
extern const float lbl_806D53B0, lbl_806D53B4, lbl_806D52C4;
extern const float lbl_806D53B8, lbl_806D53BC, lbl_806D53C0;
extern const float lbl_806D53C4, lbl_806D53C8, lbl_806D53CC;
extern int g_cupId;
const float *KartDriver_GetKartRootMtx(KartDriver *);
void Mtx_TransposeToMtx44(float *, const float *);
void Mtx44_GetTranslation_ColMajor(RingVec *, const float *);
float BuildOrientationFromYaw(float);
int Rand_RangeInt(int, int);
void EffectVfx1C_DriftSparkRing_Tick(DrawEffect *);
void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *);
void EffectVfx86_BoostRingCenter_Tick(DrawEffect *);
DrawEffect *DrawEffect_SpawnDirect(void (*)(DrawEffect *));

void KartFx_DispatchGroupD_RingBurst(void *, KartFxState *payload, void *, int enabled) {
    const RingResources *resources = &KartFxExhaustRay_rodata_80329E20;
    RingVec position;
    RingColor color;
    RingAngles angles;
    RingOrder order;
    float base[16];
    float strength = payload->strength;
    strength *= lbl_806D51E8;
    payload->strength = lbl_806D51C0;
    if (strength < lbl_806D51C8) return;
    signed char kind = 0;
    if (payload->state[0] == payload->state[1]) kind = payload->state[0];
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(payload->kart));
    Mtx44_GetTranslation_ColMajor(&position, base);
    switch (kind) {
    case 1: case 2: case 3:
        if (enabled) {
            angles = resources->angles;
            angles.value[0] = BuildOrientationFromYaw(lbl_806D53B0);
            angles.value[1] = BuildOrientationFromYaw(lbl_806D53B4);
            angles.value[2] = BuildOrientationFromYaw(lbl_806D52C4);
            angles.value[3] = BuildOrientationFromYaw(lbl_806D53B8);
            angles.value[4] = BuildOrientationFromYaw(lbl_806D53BC);
            angles.value[5] = BuildOrientationFromYaw(lbl_806D53C0);
            angles.value[6] = BuildOrientationFromYaw(lbl_806D53C4);
            angles.value[7] = BuildOrientationFromYaw(lbl_806D53C8);
            color = resources->colors.color;
            order = resources->colors.order;
            for (int i = 0; i < 2; ++i) {
                int a = Rand_RangeInt(0, 2);
                int b = a + Rand_RangeInt(1, 2);
                if (b >= 3) b -= 3;
                order.value[i*3+2] = a;
                order.value[i*3+3] = b;
                order.value[i*3+4] = 3 - a - b;
            }
            for (int i = 0; i < 8; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx1C_DriftSparkRing_Tick);
                if (effect) {
                    effect->variant = (unsigned char)kind;
                    effect->driver = payload->kart;
                    effect->param[0] = angles.value[i];
                    effect->param[1] = strength;
                    effect->param[2] = color.value[order.value[i]];
                    effect->flags[0] = i >= 2 ? 1 : 0;
                }
            }
        }
        break;
    case 4:
        if (enabled) {
            float angle = lbl_806D51C0;
            for (int i = 0; i < 24; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx84_85_BoostChargeRing_Tick);
                if (effect) {
                    effect->driver = payload->kart;
                    effect->param[0] = angle;
                }
                angle = BuildOrientationFromYaw(lbl_806D53CC + angle);
            }
        }
        if (g_cupId != 8 && enabled) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx86_BoostRingCenter_Tick);
            if (effect) effect->driver = payload->kart;
        }
        break;
    }
}
}
