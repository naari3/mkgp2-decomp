#include "game/RaceDigitListPrivate.h"

extern "C" void DigitListBase_ctor(RaceDigitList *self) {
    self->count = 0;
    RaceDigitNode *end = (RaceDigitNode *)&self->last;
    end->next = end;
    end->prev = end;
}
