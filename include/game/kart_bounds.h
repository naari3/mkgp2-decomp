#ifndef GAME_KART_BOUNDS_H
#define GAME_KART_BOUNDS_H

/* The kart's half extents (x is also the contact radius: two karts touch when
 * their distance is below x * scale + x) and the four ground corners at 3/4 of
 * the width. A static const of a shared header: clEnemyThink.cpp,
 * clEnemyRunInterface.cpp, AI_CalcLapSpeedBonus.cpp and EnmyFaceEffect.cpp each
 * have a copy behind their sSpeedCurves (game/speed_curves.h). */
#include "game/types/Vec.h"

static const Vec sKartBounds = { 9.6f, 9.6f, 12.0f };
static const Vec sKartCorners[4] = {
    { 7.2000003f, 0.0f, 9.6f },
    { -7.2000003f, 0.0f, 9.6f },
    { 7.2000003f, 0.0f, -9.6f },
    { -7.2000003f, 0.0f, -9.6f },
};

#endif /* GAME_KART_BOUNDS_H */
