#ifndef GAME_TYPES_CLCGAMEDK_H
#define GAME_TYPES_CLCGAMEDK_H

#include "game/types/clCGame.h"

struct CarObject; struct ChallengeGoalCamera; struct CourseEnvironment; struct HSD_LObj; struct HUD; struct IconSet; struct LakituStart; struct clCGameDKCoin; struct clCamera; struct clJobRunner; struct clShadow; struct clWater;

/* The DK coin challenge (src/game/clCGameDK.cpp). */
struct clCGameDK : clCGame {
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDK();
    CarObject *car;
    LakituStart *lakitu;
    CourseEnvironment *input;
    clCamera *scene;
    ChallengeGoalCamera *goalCam;
    clShadow *shadow;
    HSD_LObj *lights;
    int x24;
    HUD *hud;
    IconSet *icons;
    clWater *water;
    unsigned char x34, x35, x36;
    int x38, x3C;
    int count;
    clCGameDKCoin *shots;
    clCGameDK();
    static clCGameDK *CheckType(clJobRunner *);
};
#endif /* GAME_TYPES_CLCGAMEDK_H */
