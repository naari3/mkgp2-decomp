#ifndef GAME_RACESOUNDINLINE_H
#define GAME_RACESOUNDINLINE_H

#include "game/types/RaceSound.h"
#include "game/RaceSound.h"

/* The race's sounds, in their own header so that only their users carry the
 * inlines. */

/* Creates them, unless they are there already. */
static inline void RaceSound_Create()
{
    if (g_raceSound == 0) {
        g_raceSound = new RaceSound(1);
    }
}

/* The end of them. */
static inline void RaceSound_Destroy()
{
    if (g_raceSound != 0) {
        delete g_raceSound;
        g_raceSound = 0;
    }
}

/* The race sounds' frame, while there are any. */
static inline void RaceSound_UpdateFrame(void)
{
    if (g_raceSound != 0) {
        g_raceSound->Update();
    }
}

#endif /* GAME_RACESOUNDINLINE_H */
