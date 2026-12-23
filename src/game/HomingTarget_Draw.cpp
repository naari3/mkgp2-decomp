extern "C" {
#include "game/HomingMarker.h"
}
#include "game/types/EffectHandle.h"


/* Same body as HomingMarker::Draw (HomingMarker.cpp), kept by the coin game. */
void EffectHandle::Draw() {
    HomingTargetRef_Draw(ref);
}
