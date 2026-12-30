#ifndef GAME_TYPES_CLCGAMEDK_H
#define GAME_TYPES_CLCGAMEDK_H

#include "game/types/clCGame.h"

struct ChallengeGoalCamera; struct clMap; struct HSD_LObj; struct HudManager; struct IconSet; struct LakituStart; struct clCGameDKCoin; struct clCamera; struct clShadow; struct clWater;

/* The DK STAGE's challenge, Koopa Troopas and a hammer (src/game/clCGameDK.cpp). */
struct KartDriver;
struct Vec3c;
struct Vec;
struct clCGameDK : clCGame {
    virtual int Update();
    void EndGame();
    virtual void Draw();
    virtual ~clCGameDK();
    struct clCarObject *car;
    LakituStart *lakitu;
    clMap *environment;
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
    bool won;               /* every NokoNoko defeated */
    int endDelay;           /* frames left after the race ends before the result */
    int resultFrames;       /* frames since the result was shown */
    int targetCount;        /* Koopa Troopas to knock out, from the course data (15 without) */
    clCGameDKCoin *shots;   /* the coins that fly out of them */
    clCGameDK();
    KartDriver *Driver();
    void CountTimeDown();
    void ShowResult();
    void CheckHit(Vec *pos, float radius, Vec &hit, Vec &dir, Vec3c &vel);
};
#endif /* GAME_TYPES_CLCGAMEDK_H */
