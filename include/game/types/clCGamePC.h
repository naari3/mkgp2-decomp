#ifndef GAME_TYPES_CLCGAMEPC_H
#define GAME_TYPES_CLCGAMEPC_H

#include "game/types/clCGame.h"
#include "game/types/Vec3f.h"
struct BiribiriObstacles; struct ChallengeGoalCamera; struct HSD_LObj; struct LakituStart; struct clShadow;

/* The PC (biribiri obstacle) challenge (src/game/BiribiriLand.c). */
class clCGamePC : public clCGame {
public:
    virtual int Update();
    virtual void Draw();
    virtual ~clCGamePC();
    void *car;
    LakituStart *lakitu;
    void *environment, *scene;
    ChallengeGoalCamera *goalCamera;
    clShadow *shadow;
    HSD_LObj *lights;
    void *hud;
    unsigned char visible, brake, finished, success;
    int resultTimer;
    BiribiriObstacles *obstacles;
    void *goal;
    Vec3f unused;
    clCGamePC();
};
#endif /* GAME_TYPES_CLCGAMEPC_H */
