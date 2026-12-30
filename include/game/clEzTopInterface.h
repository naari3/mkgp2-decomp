#ifndef GAME_CLEZTOPINTERFACE_H
#define GAME_CLEZTOPINTERFACE_H

#include "game/types/clSceneInterface.h"

class clEzTopInterface : public clSceneInterface {
public:
    clEzTopInterface();
    virtual ~clEzTopInterface() {}
    int cup, longRound, variant, reverse, startAnim, timer, enemyMax, autoAccelerate;
    int role, itemChoiceMode, items[3], character, kart, mode, roundIndex, cc, timerOn;
    int jumpMode;
    int enemyLevel;
};

#endif
