#include "game/CardTaskPrintJobState_private.h"

extern CardTaskPrintJobCallback __ptmf_null;

void CardTaskPrintJob_InitStateVector(CardTaskPrintJobState *self)
{
    self->step = __ptmf_null;
    self->result = 0;
    self->status = 0;
}
