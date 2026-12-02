#include "game/types/FileLoader.h"

void *Archive_GetCurrent(FileLoader *self) {
    return self->data;
}
