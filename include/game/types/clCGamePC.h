#ifndef GAME_TYPES_CLCGAMEPC_H
#define GAME_TYPES_CLCGAMEPC_H

#include "game/types/clCGame.h"
#include "game/types/Vec.h"
struct ChallengeGoalLine; struct HudManager; struct BiribiriObstacles; struct ChallengeGoalCamera; struct HSD_LObj; struct LakituStart; struct clShadow; struct clCamera; struct CourseEnvironment;

/* The PC (biribiri obstacle) challenge (src/game/clCGamePC.cpp). */
class clCGamePC : public clCGame {
public:
    virtual int Update();
    virtual void Draw();
    virtual ~clCGamePC();
    struct clCarObject *car;
    LakituStart *lakitu;
    CourseEnvironment *environment;
    clCamera *scene;
    ChallengeGoalCamera *goalCamera;
    clShadow *shadow;
    HSD_LObj *lights;
    HudManager *hud;
    unsigned char visible, brake, finished, success;
    int resultTimer;
    BiribiriObstacles *obstacles;
    ChallengeGoalLine *goal;
    Vec unused;
    clCGamePC();
};
#endif /* GAME_TYPES_CLCGAMEPC_H */
