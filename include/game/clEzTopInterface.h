#ifndef GAME_CLEZTOPINTERFACE_H
#define GAME_CLEZTOPINTERFACE_H

#include "game/types/clSceneInterface.h"

class clEzTopInterface : public clSceneInterface {
public:
    clEzTopInterface();
    virtual ~clEzTopInterface() {}
    int cup, longRound, variant, reverse, startAnim, timer, itemCount, randomItem;
    int role, modeFlag, items[3], character, kart, mode, roundIndex, cc, gate;
    int jumpMode;
    int selection;
};

#endif
