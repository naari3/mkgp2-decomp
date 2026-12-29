#ifndef GAME_TYPES_CLCGAMEWC_H
#define GAME_TYPES_CLCGAMEWC_H

#include "game/types/clCGame.h"
#include "game/types/Vec.h"

struct ChallengeGoalCamera; struct CourseEnvironment; struct HSD_LObj; struct HudManager; struct LakituStart; struct BananaField; struct ChallengeGoalLine; struct RCQuadEdges; struct clCamera; struct clShadow;

/* The WC reverse-run challenge (src/game/clCGameWC.cpp). */
struct clCGameWC : clCGame {
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameWC();
    CourseEnvironment *environment;
    clShadow *shadow;
    HSD_LObj *lights;
    struct clCarObject *car;
    LakituStart *lakitu;
    clCamera *scene;
    ChallengeGoalCamera *goalCam;
    HudManager *hud;
    ChallengeGoalLine *dirLine;
    RCQuadEdges *edges;
    BananaField *banana;
    Vec prevPos;          /* the kart's position last frame: the banana check sweeps from it */
    unsigned char started; /* set by the first Update; Draw waits for it */
    unsigned char finished;/* past the goal or out of time */
    unsigned char cleared; /* reached the goal in time */
    unsigned char pad43;
    int resultFrame;       /* frames since finishing; the result is shown at 0 */
    unsigned char x48, pad49[3]; /* x48: only cleared in the constructor */
    clCGameWC();
};
#endif /* GAME_TYPES_CLCGAMEWC_H */
