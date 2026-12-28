#ifndef GAME_TYPES_CLCGAMEDK_H
#define GAME_TYPES_CLCGAMEDK_H

#include "game/types/clCGame.h"

struct ChallengeGoalCamera; struct CourseEnvironment; struct HSD_LObj; struct HudManager; struct IconSet; struct LakituStart; struct clCGameDKCoin; struct clCamera; struct clJobRunner; struct clShadow; struct clWater;

/* The DK coin challenge (src/game/clCGameDK.cpp). */
struct KartDriver;
struct Vec3c;
struct Vec;
struct clCGameDK : clCGame {
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDK();
    struct clCarObject *car;
    LakituStart *lakitu;
    CourseEnvironment *environment;
    clCamera *scene;
    ChallengeGoalCamera *goalCam;
    clShadow *shadow;
    HSD_LObj *lights;
    int x24;                /* nothing reads or writes it */
    HudManager *hud;
    IconSet *icons;
    clWater *water;
    unsigned char active;   /* set by the first Update; Draw waits for it */
    unsigned char x35;      /* nothing reads or writes it */
    unsigned char won;      /* every NokoNoko defeated */
    int endDelay;           /* frames left after the race ends before the result */
    int resultFrames;       /* frames since the result was shown */
    int count;
    clCGameDKCoin *shots;
    clCGameDK();
    KartDriver *GetRender();
    void CheckHit(Vec *pos, float radius, Vec &hit, Vec &dir, Vec3c &vel);
};
#endif /* GAME_TYPES_CLCGAMEDK_H */
