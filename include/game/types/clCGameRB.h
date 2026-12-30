#ifndef GAME_TYPES_CLCGAMERB_H
#define GAME_TYPES_CLCGAMERB_H

#include "game/types/clCGame.h"

struct clCarObject; struct ChallengeGoalCamera; struct clMap; struct HSD_LObj; struct LakituStart; struct clObjCollChecker; struct PathManager; struct RIRival; struct HudManager; struct clCamera; struct clJobRunner; struct clShadow;

/* The RB rival-run challenge (src/game/clCGameRB.cpp). */
struct clCGameRB : clCGame {
    virtual int Update();
    void CheckGoal();
    void ShowResult();
    virtual void Draw();
    virtual ~clCGameRB();
    clCarObject *car;         /* 0x08 */
    LakituStart *lakitu;      /* 0x0C */
    clMap *environment; /* 0x10 */
    clCamera *scene;            /* 0x14 */
    ChallengeGoalCamera *goalCamera;   /* 0x18 */
    clShadow *shadow;           /* 0x1C */
    HSD_LObj *lights;           /* 0x20 */
    PathManager *participants; /* 0x24 */
    HudManager *hud;                 /* 0x28 */
    clObjCollChecker *collision;   /* 0x2C */
    RIRival *rival;             /* 0x30 */
    unsigned char active;       /* 0x34 */
    unsigned char unused35;          /* only cleared in the constructor */
    unsigned char finished;     /* 0x36 */
    bool won;                   /* 0x37 */
    int resultFrames;           /* 0x38 */
    clCGameRB();
    static clCGameRB *CheckType(clJobRunner *);
};
#endif /* GAME_TYPES_CLCGAMERB_H */
