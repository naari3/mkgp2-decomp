#include "game/types/CardTaskPrintJob.h"

#pragma exceptions on
extern "C" int CardTaskPrintJob_IsRunning_Thunk(CardTaskPrintJob *self) {
    return PMF_CALL(self, self->is_running)();
}
