#ifndef GAME_TYPES_CLGAME_H
#define GAME_TYPES_CLGAME_H

/* clGame: the race context singleton (teSingleton<clGame>, clGame.cpp). Its
 * instance is teSingleton<clGame>::ms_instance. */
#include "game/types/teSingleton.h"

extern "C++" {
class clGame : public teSingleton<clGame> {
public:
    clGame();
    virtual ~clGame();
};
}

#endif /* GAME_TYPES_CLGAME_H */
