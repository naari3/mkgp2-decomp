extern "C" {
#include "game/HomingMarker.h"
}
#include "game/types/EffectHandle.h"
#include "game/types/SharedRef.h"


/* Same body as HomingMarker::Draw (HomingMarker.cpp), kept by the coin game. */
void EffectHandle::Draw() {
    ref->Draw();
}
