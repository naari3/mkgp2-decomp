#ifndef GAME_TYPES_CLGAME_H
#define GAME_TYPES_CLGAME_H

/* clGame: the race context singleton (teSingleton<clGame>, clGame.cpp). Its
 * instance, teSingleton<clGame>::ms_instance, is g_clGameInstance. */
#include "game/types/teSingleton.h"

extern "C++" {
class clGame : public teSingleton<clGame> {
public:
    clGame();
    virtual ~clGame();
};
}

#endif /* GAME_TYPES_CLGAME_H */
