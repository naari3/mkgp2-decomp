#include "game/types/CarObjectView.h"

extern void KartMovement_SetReverse(void *, int);

#pragma exceptions on
void CarObject_SetReverse(CarObjectView *self, int v) {
    KartMovement_SetReverse(self->movement, v);
}
#pragma exceptions reset
