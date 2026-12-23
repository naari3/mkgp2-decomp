#ifndef GAME_TYPES_RESTRIO_H
#define GAME_TYPES_RESTRIO_H

#include "game/types/ResCtrl.h"

/* Three sprite draw requests (the tail of HudResSet).
 *
 * RESTRIO_EXTERN_DTOR: only declare the destructor, for a -sym on unit
 * whose copy must sit in the unit's own .text: it defines
 * `inline ResTrio::~ResTrio() {}` in its own file
 * (game/clCSResultChallenge.cpp). */
struct ResTrio {
    ResCtrl res[3];
#ifdef RESTRIO_EXTERN_DTOR
    ~ResTrio();
#else
    ~ResTrio() {}
#endif
    void Draw(int layer);
};

#endif /* GAME_TYPES_RESTRIO_H */
