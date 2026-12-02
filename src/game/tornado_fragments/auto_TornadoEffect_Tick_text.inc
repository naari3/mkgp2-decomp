/* === extracted from auto_TornadoEffect_Tick_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

extern void DrawEffect_SetByte104(void *fx, int on);
extern void DrawEffect_SetFloat108Avg(void *fx, float l, float r);
extern void DrawEffect_SetFloat110(void *fx, float v);
extern void KartDriver_SetUniformScale_4Wheels(void *kart, float s);
extern void KartItem_BroadcastParamToCarAndISE(void *kart, int param);
extern float Object_GetJObjRotationY(void *obj);
extern void Object_SetColorAlphaOnly(void *obj, int idx, float a);
extern void Object_SetJObjRotationY(void *obj, float ry);

extern const float lbl_806D28C8;
extern const float lbl_806D28CC;
extern const float lbl_806D28D0;
extern const float lbl_806D28D4;
extern const float lbl_806D28D8;
extern const float lbl_806D28DC;
extern const float lbl_806D28E8;
extern const float lbl_806D28EC;
extern const float lbl_806D28F0;
extern const float lbl_806D28F4;
extern const float lbl_806D28F8;
extern const float lbl_806D28FC;
extern const float lbl_806D2900;
extern const float lbl_806D2904;
extern const float lbl_806D2908;
extern const float lbl_806D290C;
extern const float lbl_806D2910;
extern const float lbl_806D2914;
extern const double lbl_806D2918;
extern const float lbl_806D2920;
extern const float lbl_806D2924;
extern const float lbl_806D2928;

#include "game/types/TEPtr3.h"
extern const TEPtr3 TornadoEffect_Tick_rodata_802EDC3C[1]; /* zero templates for the two pointer triples */
extern const TEPtr3 TornadoEffect_Tick_rodata_802EDC48[1];

static inline unsigned char TE_StateHasFlag(ItemEffectBus *st, ItemEffectMask mask)
{
    ItemEffectMask f = st->mask;
    f |= st->snapshot;
    if ((f & mask) == 0) {
        return 0;
    }
    return 1;
}

static inline unsigned char TE_StateHasFlagLo(ItemEffectBus *st, ItemEffectMask mask)
{
    if ((st->mask & mask) == 0) {
        return 0;
    }
    return 1;
}

void TornadoEffect_Tick(TornadoEffect *e)
{
    float old;
    ItemEffectBus *st;
    float l;
    float r;

    st = ((KartDriver *)TE_PTR(e, 0xC))->itemBus;
    if (e->shadowAreaFrames > 0) {
        e->shadowAreaFrames--;
    }
    if (TE_StateHasFlag(st, 0x0800000000000000ULL) == 1) {
        KartItem_BroadcastParamToCarAndISE(TE_PTR(e, 0xC), st->field4C);
    } else {
        KartItem_BroadcastParamToCarAndISE(TE_PTR(e, 0xC), -1);
    }
    if (e->itemCooldown > 0) {
        e->itemCooldown--;
    }
    if (e->visualState != 0) {
        e->visualStateFrames++;
    }
    if (e->secondaryVisualState != 0) {
        e->secondaryVisualStateFrames++;
    }
    if (e->renderFrames > 0) {
        e->renderFrames--;
        Object_SetJObjRotationY(TE_PTR(e, 0xA8), Object_GetJObjRotationY(TE_PTR(e, 0xA8)) - lbl_806D28DC);
        Object_SetColorAlphaOnly(TE_PTR(e, 0xA8), 0,
                                 Saturate_Double(lbl_806D28E8 * ((float)e->renderFrames / lbl_806D28EC), lbl_806D28C8,
                                                 e->tireEffectsEnabled == 1 ? lbl_806D28D4 : lbl_806D28D8));
    }

    old = e->wheelScale;
    switch (e->wheelScaleMode) {
    case 0:
        if (old > lbl_806D28CC) {
            e->wheelScale = old - lbl_806D28D0;
            if (e->wheelScale < lbl_806D28CC) {
                e->wheelScale = lbl_806D28CC;
            }
        } else {
            e->wheelScale = old + lbl_806D28D0;
            if (e->wheelScale > lbl_806D28CC) {
                e->wheelScale = lbl_806D28CC;
            }
        }
        break;
    case 1:
        if (old > e->targetWheelScale) {
            e->wheelScale = old - lbl_806D28D0;
            if (e->wheelScale < e->targetWheelScale) {
                e->wheelScale = e->targetWheelScale;
            }
        } else {
            e->wheelScale = old + lbl_806D28D0;
            if (e->wheelScale > e->targetWheelScale) {
                e->wheelScale = e->targetWheelScale;
            }
        }
        break;
    case 2: {
        float d = e->wheelScaleStep;
        float v = old + d;
        if (v > lbl_806D28F0 || v < lbl_806D28F4) {
            e->wheelScaleStep = -d;
        }
        e->wheelScale = Saturate_Double(v, lbl_806D28F4, lbl_806D28F0);
        break;
    }
    }
    if (e->wheelScale > old) {
        if (e->scaleChange <= 0) {
            e->scaleChange = 1;
            e->wheelScaleChange = 1;
        }
    } else if (e->wheelScale < old) {
        if (e->scaleChange >= 0) {
            e->scaleChange = -1;
            e->wheelScaleChange = -1;
        }
    } else {
        e->scaleChange = 0;
        e->wheelScaleChange = 0;
    }
    KartDriver_SetUniformScale_4Wheels(TE_PTR(e, 0xC), e->wheelScale);

    {
        float inc;
        float max;
        if (e->tireRate < lbl_806D28D8) {
            inc = lbl_806D28D0;
        } else {
            inc = lbl_806D28F8;
        }
        max = lbl_806D28FC;
        if (e->fullTireStrength == 1) {
            max = lbl_806D28CC;
        }
        e->tireStrength = Saturate_Double(e->tireStrength + inc, lbl_806D28C8, max);
    }
    {
        float steer = e->steer;
        float a;
        l = e->tireStrength;
        r = l;
        { double d = __fabs(steer); a = d; }
        if (a > lbl_806D2900) {
            float k = lbl_806D2904 * (lbl_806D28CC - a) + lbl_806D2904;
            if (steer < lbl_806D28C8) {
                l = l * k;
            } else {
                r = l * k;
            }
        }
    }
    if (e->tireEffectsEnabled == 0 || e->suppressTireEffect == 1 || e->warpTransit == 1) {
        l = lbl_806D28C8;
        r = l;
    }
    DrawEffect_SetFloat108Avg(TE_PTR(e, 0x10), l, r);

    if (e->warpTransit == 1) {
        DrawEffect_SetByte10C(TE_PTR(e, 0x10), 1);
        if (e->warpFrames > 0) {
            e->warpFrames--;
            if (e->warpFrames == 0) {
                DrawEffect_SetByte10C(TE_PTR(e, 0x10), 0);
                e->warpTransit = 0;
            }
        }
    } else {
        DrawEffect_SetByte10C(TE_PTR(e, 0x10), 0);
        e->warpFrames = 0;
    }

    if (e->suppressTireEffect == 1) {
        DrawEffect_SetBytePairD4D5(TE_PTR(e, 0x10), 0, 0);
    } else {
        if (e->tireEffectsEnabled == 1) {
            DrawEffect_SetBytePairD4D5(TE_PTR(e, 0x10), e->leftTerrainType, e->rightTerrainType);
        } else {
            DrawEffect_SetBytePairD4D5(TE_PTR(e, 0x10), 0, 0);
        }
        if (e->pendingTireStrength > lbl_806D28C8 && e->tireEffectsEnabled == 1) {
            DrawEffect_SetFloat110(TE_PTR(e, 0x10), e->pendingTireStrength);
        }
        e->pendingTireStrength = lbl_806D28C8;
    }

    {
        float add = lbl_806D28C8;
        st = ((KartDriver *)TE_PTR(e, 0xC))->itemBus;
        if (TE_StateHasFlagLo(st, 0x20) == 1) {
            if (st->actionMode == 1) {
                add = lbl_806D2908;
            } else {
                add = lbl_806D290C;
            }
        }
        e->lean = e->lean + Saturate_Double(e->targetLean + add - e->lean, lbl_806D2910, lbl_806D2914);
        st->timer48 = lbl_806D2918 * e->lean;
    }
    if (e->drawSpecialEffect == 1) {
        DrawEffect_SetByte104(TE_PTR(e, 0x10), 1);
    } else {
        DrawEffect_SetByte104(TE_PTR(e, 0x10), 0);
    }

    if (e->scaleMode == 0) {
        return;
    }
    switch (e->scaleMode) {
    case 1:
        e->scale.y += 0.016666668f;
        if (e->scale.y > 1.0f) {
            e->scale.y = 1.0f;
            e->scaleMode = 0;
        }
        break;
    case 2: {
        float t = e->targetScale.y;
        float c = e->scale.y;
        if (c < t) {
            c += lbl_806D2924;
            if (c > t) {
                e->scaleMode = 0;
                c = t;
            }
        } else if (c > t) {
            c -= lbl_806D2928;
            if (c < t) {
                e->scaleMode = 0;
                c = t;
            }
        }
        e->scale.x = c;
        e->scale.y = c;
        e->scale.z = c;
        break;
    }
    case 3: {
        TEPtr3 tgt;
        TEPtr3 cur;
        int done;
        int i;
        float **tp;
        float **cp;
        tgt = TornadoEffect_Tick_rodata_802EDC3C[0];
        tgt.p[0] = &e->targetScale.x;
        tgt.p[1] = &e->targetScale.y;
        tgt.p[2] = &e->targetScale.z;
        cur = TornadoEffect_Tick_rodata_802EDC48[0];
        cur.p[0] = &e->scale.x;
        cur.p[1] = &e->scale.y;
        cur.p[2] = &e->scale.z;
        done = 0;
        tp = tgt.p;
        cp = cur.p;
        for (i = 0; i < 3; i++) {
            float t = **tp;
            float c = **cp;
            if (c < t) {
                c += lbl_806D28D0;
                if (c > t) {
                    c = t;
                    done++;
                }
            } else if (c > t) {
                c -= lbl_806D28D0;
                if (c < t) {
                    c = t;
                    done++;
                }
            }
            **cp = c;
            tp++;
            cp++;
        }
        if (done >= 3) {
            e->scaleMode = 0;
        }
        break;
    }
    }
}

