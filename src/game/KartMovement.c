#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */
typedef struct KartDriver KartMovement;

void KartMovement_SetRemainingLaps(KartMovement *km, int laps) {
    km->lap = (laps < 0) ? 0 : laps;
}
