#include "game/KartMovement.h"

void KartMovement_SetReverse(KartMovement *o, unsigned char v) {
    o->reverseSteer = v;
    o->reverse = o->reverseSteer;
}
