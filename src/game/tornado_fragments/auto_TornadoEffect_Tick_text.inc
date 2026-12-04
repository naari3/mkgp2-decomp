/* === extracted from auto_TornadoEffect_Tick_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

extern void DrawEffect_SetByte104(void *fx, int on);
extern void DrawEffect_SetFloat108Avg(void *fx, float l, float r);
extern void DrawEffect_SetFloat110(void *fx, float v);
extern void KartDriver_SetUniformScale_4Wheels(void *kart, float s);
extern void KartItem_BroadcastParamToCarAndISE(void *kart, int param);
extern float Object_GetJObjRotationY(void *obj);
extern void Object_SetColorAlphaOnly(void *obj, float a, int idx);
extern void Object_SetJObjRotationY(void *obj, float ry);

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

    st = e->driver->itemBus;
    if (e->shadowAreaFrames > 0) {
        e->shadowAreaFrames--;
    }
    if (TE_StateHasFlag(st, 0x0800000000000000ULL) == 1) {
        KartItem_BroadcastParamToCarAndISE(e->driver, st->field4C);
    } else {
        KartItem_BroadcastParamToCarAndISE(e->driver, -1);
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
        Object_SetJObjRotationY(e->model, Object_GetJObjRotationY(e->model) - 3.0f);
        Object_SetColorAlphaOnly(e->model, Saturate_Double(2.0f * ((float)e->renderFrames / 60.0f), 0.0f,
                                                 e->tireEffectsEnabled == 1 ? 0.3f : 0.7f), 0);
    }

    old = e->wheelScale;
    switch (e->wheelScaleMode) {
    case 0:
        if (old > 1.0f) {
            e->wheelScale = old - 0.1f;
            if (e->wheelScale < 1.0f) {
                e->wheelScale = 1.0f;
            }
        } else {
            { float step = 0.1f; e->wheelScale = old + step; }
            if (e->wheelScale > 1.0f) {
                e->wheelScale = 1.0f;
            }
        }
        break;
    case 1:
        if (old > e->targetWheelScale) {
            e->wheelScale = old - 0.1f;
            if (e->wheelScale < e->targetWheelScale) {
                e->wheelScale = e->targetWheelScale;
            }
        } else {
            { float step = 0.1f; e->wheelScale = old + step; }
            if (e->wheelScale > e->targetWheelScale) {
                e->wheelScale = e->targetWheelScale;
            }
        }
        break;
    case 2: {
        float d = e->wheelScaleStep;
        float v = old + d;
        if (v > 1.25f || v < 0.75f) {
            e->wheelScaleStep = -d;
        }
        e->wheelScale = Saturate_Double(v, 0.75f, 1.25f);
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
    KartDriver_SetUniformScale_4Wheels(e->driver, e->wheelScale);

    {
        float inc;
        float max;
        if (e->tireRate < 0.7f) {
            inc = 0.1f;
        } else {
            inc = (-0.1f);
        }
        max = 0.49f;
        if (e->fullTireStrength == 1) {
            max = 1.0f;
        }
        e->tireStrength = Saturate_Double(e->tireStrength + inc, 0.0f, max);
    }
    {
        float steer = e->steer;
        float a;
        l = e->tireStrength;
        r = l;
        { double d = __fabs(steer); a = d; }
        if (a > 0.2f) {
            float k = 0.5f * (1.0f - a) + 0.5f;
            if (steer < 0.0f) {
                l = l * k;
            } else {
                r = l * k;
            }
        }
    }
    if (e->tireEffectsEnabled == 0 || e->suppressTireEffect == 1 || e->warpTransit == 1) {
        l = 0.0f;
        r = l;
    }
    DrawEffect_SetFloat108Avg(e->effect, l, r);

    if (e->warpTransit == 1) {
        DrawEffect_SetByte10C(e->effect, 1);
        if (e->warpFrames > 0) {
            e->warpFrames--;
            if (e->warpFrames == 0) {
                DrawEffect_SetByte10C(e->effect, 0);
                e->warpTransit = 0;
            }
        }
    } else {
        DrawEffect_SetByte10C(e->effect, 0);
        e->warpFrames = 0;
    }

    if (e->suppressTireEffect == 1) {
        DrawEffect_SetBytePairD4D5(e->effect, 0, 0);
    } else {
        if (e->tireEffectsEnabled == 1) {
            DrawEffect_SetBytePairD4D5(e->effect, e->leftTerrainType, e->rightTerrainType);
        } else {
            DrawEffect_SetBytePairD4D5(e->effect, 0, 0);
        }
        if (e->pendingTireStrength > 0.0f && e->tireEffectsEnabled == 1) {
            DrawEffect_SetFloat110(e->effect, e->pendingTireStrength);
        }
        e->pendingTireStrength = 0.0f;
    }

    {
        float add = 0.0f;
        st = e->driver->itemBus;
        if (TE_StateHasFlagLo(st, 0x20) == 1) {
            if (st->actionMode == 1) {
                add = (-10.0f);
            } else {
                add = 10.0f;
            }
        }
        e->lean = e->lean + Saturate_Double(e->targetLean + add - e->lean, (-1.5f), 1.5f);
        st->timer48 = 0.017453292519943295 * e->lean;
    }
    if (e->drawSpecialEffect == 1) {
        DrawEffect_SetByte104(e->effect, 1);
    } else {
        DrawEffect_SetByte104(e->effect, 0);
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
            c += 0.026f;
            if (c > t) {
                e->scaleMode = 0;
                c = t;
            }
        } else if (c > t) {
            c -= 0.028f;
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
                c += 0.1f;
                if (c > t) {
                    c = t;
                    done++;
                }
            } else if (c > t) {
                c -= 0.1f;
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

