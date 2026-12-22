#ifndef GAME_TYPES_CLCGAMEMR_H
#define GAME_TYPES_CLCGAMEMR_H

#include "game/types/clCGame.h"
#include "game/types/Vec3.h"
struct ChallengeGoalCamera; struct CourseEnvironment; class clSea; class clRipple; struct Destroyable; struct GoalSegment; struct GoalLineSet; struct HSD_LObj; struct LakituStart; struct SuikaBallObj; struct SuikaSlot; struct clCGameMRCoin; struct clCamera; struct clShadow;

/* The Suika (watermelon ball) coin challenge (src/game/clCGameMR.cpp). */
struct clCGameMR : clCGame {
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameMR();
    float *courseData;
    Destroyable *car;
    LakituStart *lakitu;
    CourseEnvironment *environment;
    clCamera *scene;
    ChallengeGoalCamera *m1C;
    clShadow *shadow;
    HSD_LObj *lights;
    int x28;
    void *hud;
    unsigned char active, bgmOn, finished, goalReached;
    int state, x38;
    SuikaBallObj *m3C;
    GoalSegment *goalLine;
    clSea *sea;       /* 0x44 */
    clRipple *ripple; /* 0x48 */
    float speedScale;
    Vec3 prevPos;
    SuikaSlot *slots;
    clCGameMRCoin *m60;
    GoalLineSet *checkpoints;
    int coins;
    clCGameMR();
    void AddBallToCamera(void *cam);
    void PrintTypeNames();
};
#endif /* GAME_TYPES_CLCGAMEMR_H */
