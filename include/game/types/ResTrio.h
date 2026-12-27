#ifndef GAME_TYPES_RESTRIO_H
#define GAME_TYPES_RESTRIO_H

#include "game/types/ResCtrl.h"

/* Three sprite draw requests (the tail of HudResSet). The destructor is
 * defined in game/clCSResultChallenge.cpp: under -sym on its copy sits in that
 * unit's own .text. */
struct ResTrio {
    ResCtrl res[3];
    ~ResTrio();
    void Draw(int layer);
};

#endif /* GAME_TYPES_RESTRIO_H */
