#ifndef GAME_RACEBEGININLINE_H
#define GAME_RACEBEGININLINE_H

#include "game/clGame.h"

/* The end of a game scene's constructor: show the course through `scene`,
 * with Lakitu's start signal and the end of the race still to come. In its
 * own header so that only its users carry the inline. */
static inline void RaceGame_BeginWithCamera(struct clCamera *&scene)
{
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
}

#endif /* GAME_RACEBEGININLINE_H */
