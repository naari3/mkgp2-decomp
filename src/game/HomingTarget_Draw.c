#include "game/types/EffectHandle.h"

extern void HomingTargetRef_Draw(struct SharedRef *);

/* Same body as EffectHandle_Draw (HomingMarker.cpp), kept by the coin game. */
void HomingTarget_Draw(EffectHandle *self) {
    HomingTargetRef_Draw(self->ref);
}
