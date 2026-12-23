#include "game/HomingMarker.h"
#include "game/types/EffectHandle.h"


/* Same body as EffectHandle_Draw (HomingMarker.cpp), kept by the coin game. */
void HomingTarget_Draw(EffectHandle *self) {
    HomingTargetRef_Draw(self->ref);
}
