#ifndef GAME_KARTJOINTPOSITION_H
#define GAME_KARTJOINTPOSITION_H

/* Where a joint of the kart or its driver is. */

#include "game/GameIds.h"
#include "game/KartItem.h"
#include "game/MathLib.h"

static inline void KartDriver_GetJointPosition(Vec *out, KartDriver *&driver, int joint) {
    Mtx44_GetTranslation_RowMajor(out, KartDriver_GetJointByIdx(driver, joint));
}

#endif /* GAME_KARTJOINTPOSITION_H */
