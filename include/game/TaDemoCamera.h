#ifndef GAME_TADEMOCAMERA_H
#define GAME_TADEMOCAMERA_H

#include "game/types/Vec.h"

/* Where the camera stands and looks before a time-attack race (clGame.cpp). */
struct TaBookend { Vec eye, target; };

extern "C" {
/* The entry for the current cup and round, or NULL. */
struct TaBookend *TaMode_GetDemoCameraBookend(void);
}

#endif /* GAME_TADEMOCAMERA_H */
