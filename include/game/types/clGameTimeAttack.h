#ifndef GAME_TYPES_CLGAMETIMEATTACK_H
#define GAME_TYPES_CLGAMETIMEATTACK_H

/* TaMode_FrameUpdate.cpp declares its own clGameWorld (Update out of line,
 * so that unit emits no weak copy of the base vtable); every other user
 * gets the shared one. */
#ifndef GAME_TA_MODE_INIT_PRIVATE_H
#include "game/types/clGameWorld.h"
#endif

struct LakituStart; struct JyugemuFlag; struct JyugemuReverseFlag;
struct FinalLapBanner; struct CourseEnvironment; struct clCamera;
struct clShadow; struct RaceHud; struct ItemShowcase;

/* The time-attack race (src/game/TaMode_FrameUpdate.cpp). */
struct clGameTimeAttack : clGameWorld {
    LakituStart *lakitu;           /* 0x04 */
    JyugemuFlag *jyugemuFlag;      /* 0x08 */
    JyugemuReverseFlag *jyugemuReverse; /* 0x0C */
    FinalLapBanner *lapBanner;     /* 0x10 */
    CourseEnvironment *environment;   /* 0x14 */
    void *pad18;
    clCamera *scene;                /* 0x1C */
    void *pad20[2];
    clShadow *camera;            /* 0x28 */
    RaceHud *hud;                  /* 0x2C */
    void *pad30;
    int finishFrames;              /* 0x34 */
    unsigned char demoCamera;      /* 0x38 */
    ItemShowcase *overlay;         /* 0x3C */

    clGameTimeAttack();
    virtual ~clGameTimeAttack();
    virtual int Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLGAMETIMEATTACK_H */
