#ifndef GAME_TYPES_DEBRISRESPONDER_H
#define GAME_TYPES_DEBRISRESPONDER_H

#include "game/types/DebrisBurst.h"
#include "game/types/Vec.h"

struct DebrisResponder {
    DebrisBurst *debris;
    DebrisResponder(Vec, Vec);
    ~DebrisResponder();

    unsigned char TickDebris();
    void Rebind();
};

#endif /* GAME_TYPES_DEBRISRESPONDER_H */
