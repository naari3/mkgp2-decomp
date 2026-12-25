#ifndef GAME_TYPES_CLMENUINPUT_H
#define GAME_TYPES_CLMENUINPUT_H

/* The menu input singleton (RTTI "clMenuInput") for the units that
 * construct it: the class is in game/types/InputState.h (InputState is its
 * other name); CLMENUINPUT_CONSTRUCTED gives it the inline constructor
 * and, except in game/clMenuInput.cpp (CLMENUINPUT_DTOR_DEFINED), the
 * inline destructor. A unit that includes InputState.h earlier defines
 * CLMENUINPUT_CONSTRUCTED at its top. */
#if defined(GAME_TYPES_INPUTSTATE_H) && !defined(CLMENUINPUT_CONSTRUCTED)
#error "define CLMENUINPUT_CONSTRUCTED before game/types/InputState.h is first included"
#endif
#define CLMENUINPUT_CONSTRUCTED
#include "game/types/InputState.h"

#endif /* GAME_TYPES_CLMENUINPUT_H */
