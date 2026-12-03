#include "game/types/clRom.h"

void *Archive_GetCurrent(clRom *self) {
    return self->archive;
}
