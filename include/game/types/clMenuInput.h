#ifndef GAME_TYPES_CLMENUINPUT_H
#define GAME_TYPES_CLMENUINPUT_H

#include "game/types/teSingleton.h"

/* The menu input singleton (RTTI "clMenuInput"). Users see an inline
 * destructor and emit weak copies of it and the tables;
 * game/clMenuInput.cpp defines CLMENUINPUT_DTOR_DEFINED and holds the
 * out-of-line one that the linker keeps. */
class clMenuInput : public teSingleton<clMenuInput> {
public:
    /* The fields as InputState (game/types/InputState.h) sees them. */
    clMenuInput() : enabled(0), flag5(1), flag6(1) {
        for (int i = 0; i < 8; i++) words[i] = 0;
    }
#ifdef CLMENUINPUT_DTOR_DEFINED
    virtual ~clMenuInput();
#else
    virtual ~clMenuInput() {}
#endif
    unsigned char enabled, flag5, flag6;
    int words[8];
};

#endif /* GAME_TYPES_CLMENUINPUT_H */
