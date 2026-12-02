#include "game/types/DebrisArray.h"

extern void clItemBoxResponder_Rebind(void *responder);

void DebrisArray_DrawForward(DebrisArray *self) {
    clItemBoxResponder_Rebind(self->responder);
}
