#include "game/types/CarObjectView.h"

extern void fn_801999D0(void *, int);

#pragma exceptions on
void CarObject_ResetPhysics(CarObjectView *self, int v) {
    fn_801999D0(self->movement, v);
}
#pragma exceptions reset
