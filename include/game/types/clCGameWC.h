#ifndef GAME_TYPES_CLCGAMEWC_H
#define GAME_TYPES_CLCGAMEWC_H

#include "game/types/clCGame.h"

struct CarObject; struct ChallengeGoalCamera; struct CourseEnvironment; struct HSD_LObj; struct HudManager; struct LakituStart; struct BananaField; struct RCDirLine; struct RCQuadEdges; struct clCamera; struct clShadow;

/* The WC reverse-run challenge (src/game/ReverseChallenge.cpp). */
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
    RCDirLine *dirLine;
    RCQuadEdges *edges;
    BananaField *banana;
    float x34, x38, x3C;
    unsigned char x40, x41, x42, pad43;
    int x44;
    unsigned char x48, pad49[3];
    clCGameWC();
};
#endif /* GAME_TYPES_CLCGAMEWC_H */
