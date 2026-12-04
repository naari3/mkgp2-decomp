#include "game/types/CarObject.h"

extern void KartMovement_SetReverse(void *, int);

#pragma exceptions on
void CarObject_SetReverse(CarObject *self, int v) {
    KartMovement_SetReverse(self->movement, v);
}
