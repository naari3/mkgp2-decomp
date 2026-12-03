#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */
typedef struct KartDriver KartMovement;

unsigned int KartMovement_CanReceiveItem(KartMovement *km, unsigned char param_2) {
    int state = km->currentState;
    if (state == -1) return 0;
    if (state == -1) return 0;
    if (state == 0x17) return 0;
    if (state == 0x1c) return 0;
    if (km->refusesItems == 1) return 0;
    if ((param_2 != 0) && (km->noItems == 1)) return 0;
    return 1;
}

unsigned int GetAnimState(KartMovement *km) {
    return km->currentState;
}
