#ifndef GAME_TYPES_DEBRISRESPONDER_H
#define GAME_TYPES_DEBRISRESPONDER_H

#include "game/types/DebrisBurst.h"
#include "game/types/Vec.h"

typedef struct DebrisResponder {
    DebrisBurst *debris;
    DebrisResponder(Vec, Vec);
    ~DebrisResponder();

    unsigned char TickDebris();
    void Rebind();
} DebrisResponder;

#endif /* GAME_TYPES_DEBRISRESPONDER_H */
