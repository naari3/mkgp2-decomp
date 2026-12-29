#ifndef GAME_KARTPOSITION_H
#define GAME_KARTPOSITION_H

#include "dolphin/mtx.h"
#include "game/MathLib.h"
#include "game/types/KartDriver.h"

/* Where the kart is, from its root matrix. */
static inline void KartDriver_ReadPosition(KartDriver *&kart, Vec *out) {
    out->x = kart->GetKartRootMtx()[0][3];
    out->y = kart->GetKartRootMtx()[1][3];
    out->z = kart->GetKartRootMtx()[2][3];
}

#endif /* GAME_KARTPOSITION_H */
