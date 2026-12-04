#ifndef GAME_TYPES_CLMENUINPUT_H
#define GAME_TYPES_CLMENUINPUT_H

#include "game/types/teSingleton.h"

/* The menu input singleton (RTTI "clMenuInput"). Users see an inline
 * destructor and emit weak copies of it and the tables;
 * game/clMenuInput.cpp defines CLMENUINPUT_DTOR_DEFINED and holds the
 * out-of-line one that the linker keeps. */
class clMenuInput : public teSingleton<clMenuInput> {
public:
#ifdef CLMENUINPUT_DTOR_DEFINED
    virtual ~clMenuInput();
#else
    virtual ~clMenuInput() {}
#endif
};

#endif /* GAME_TYPES_CLMENUINPUT_H */
