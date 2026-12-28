#ifndef GAME_RACESOUNDINLINE_H
#define GAME_RACESOUNDINLINE_H

#include "game/types/RaceSound.h"
#include "game/RaceSound.h"

/* The end of a race's sounds. In its own header so that only its users
 * carry the inline. */
static inline void RaceSound_Destroy()
{
    if (g_raceSound != 0) {
        delete g_raceSound;
        g_raceSound = 0;
    }
}

#endif /* GAME_RACESOUNDINLINE_H */
