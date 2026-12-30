#ifndef GAME_TYPES_CLCGAMEMR_H
#define GAME_TYPES_CLCGAMEMR_H

#include "game/types/clCGame.h"
#include "game/types/Vec.h"
struct ChallengeGoalCamera; struct clMap; class clSea; class clRipple; struct GoalSegment; struct GoalLineSet; struct HSD_LObj; struct LakituStart; struct SuikaBallObj; struct SuikaSlot; struct clCGameMRCoin; struct clCamera; struct clShadow;

/* The Suika (watermelon ball) coin challenge (src/game/clCGameMR.cpp). */
struct clCGameMR : clCGame {
    virtual int Update();
    void ReactToMelon();
    virtual void Draw();
    virtual ~clCGameMR();
    void CreateSuikaBall();
    const struct MRCourseData *courseData;
    struct clCarObject *car;
    LakituStart *lakitu;
    clMap *environment;
    clCamera *scene;
    ChallengeGoalCamera *goalCamera;
    clShadow *shadow;
    HSD_LObj *lights;
    int x28;  /* nothing reads or writes it (nor x38) */
    struct HudManager *hud;
    unsigned char active, bgmOn, finished;
    bool goalReached;
    int state, x38;
    SuikaBallObj *suikaBall;
    GoalSegment *goalLine;
    clSea *sea;       /* 0x44 */
    clRipple *ripple; /* 0x48 */
    float speedScale;
    Vec prevPos;
    SuikaSlot *slots;
    clCGameMRCoin *coinBurst; /* the coins that fly out when the ball crosses the goal */
    GoalLineSet *checkpoints;
    int coins;
    clCGameMR();
    void PlayAmbience();
    void ShowResult();
    void AddBallToCamera(class clShadow *cam);
};
#endif /* GAME_TYPES_CLCGAMEMR_H */
