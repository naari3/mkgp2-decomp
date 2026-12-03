#include "game/KartMovement.h"

void KartMovement_SyncPrevMatrices(KartMovement *o) {
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            o->matrixD8[i][j] = o->orientation[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            o->previous[i][j] = o->orientation[i][j];
        }
    }
}
