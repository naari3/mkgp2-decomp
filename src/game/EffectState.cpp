/* EffectState, 0x8005B118..0x8005B288: a kart's timed speed effect. */
#include "game/types/EffectResource.h"
#include "game/types/EffectState.h"

struct EffectKart {
    unsigned char pad[0x9C];
    float baseSpeed;
};

extern "C" void EffectState_ReleaseAndClear(EffectState *state) {
    if (state->resource != 0) {
        state->resource->Release();
    }
    state->resource = 0;
    state->content = 0;
}

/* No exception table entry in the binary for this one. */
#pragma push
#pragma exceptions off
extern "C" unsigned char EffectState_HasContent(EffectState *self)
{
    return self->content != 0;
}
#pragma pop

static inline unsigned char ramp(EffectState *effect) {
    if (effect->ramping == 0) {
        return 0;
    }
    effect->current += effect->step;
    if (effect->step > 0) {
        if (effect->target < effect->current) {
            effect->ramping = 0;
            effect->current = effect->target;
        }
    } else {
        if (effect->target > effect->current) {
            effect->ramping = 0;
            effect->current = effect->target;
        }
    }
    return effect->ramping;
}

extern "C" float EffectSpeed_TickAndGet(EffectState *effect) {
    if (effect->content == 0) {
        return effect->kart->baseSpeed;
    }
    effect->resource->Update();
    if (!ramp(effect)) {
        if (effect->resource != 0) {
            effect->resource->Release();
        }
        effect->resource = 0;
        effect->content = 0;
        return effect->kart->baseSpeed;
    }
    return effect->speed;
}
