#include "game/types/EffectResource.h"

#include "game/types/EffectState.h"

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
