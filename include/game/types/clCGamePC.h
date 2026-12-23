#ifndef GAME_TYPES_CLCGAMEPC_H
#define GAME_TYPES_CLCGAMEPC_H

#include "game/types/clCGame.h"
#include "game/types/Vec3f.h"
struct BLGoalLine; struct BiribiriObstacles; struct ChallengeGoalCamera; struct HSD_LObj; struct LakituStart; struct clShadow; struct clCamera; struct CourseEnvironment;

/* The PC (biribiri obstacle) challenge (src/game/BiribiriLand.cpp). */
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
    struct HudManager *hud;
    unsigned char visible, brake, finished, success;
    int resultTimer;
    BiribiriObstacles *obstacles;
    BLGoalLine *goal;
    Vec3f unused;
    clCGamePC();
};
#endif /* GAME_TYPES_CLCGAMEPC_H */
