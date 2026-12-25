#ifndef GAME_TYPES_OPERATOR_NEW_H
#define GAME_TYPES_OPERATOR_NEW_H

/* The global allocation functions as the game units call them (MSL's own
 * <new> is not on their include path). The runtime library defines them. */
#include "game/types/size_t.h"

void *operator new(size_t size);
void operator delete(void *p) throw();

#endif /* GAME_TYPES_OPERATOR_NEW_H */
