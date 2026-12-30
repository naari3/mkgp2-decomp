#ifndef GAME_TYPES_CLGAMETIMEATTACK_H
#define GAME_TYPES_CLGAMETIMEATTACK_H

#include "game/types/clGameWorld.h"

struct LakituStart; struct JyugemuFlag; struct JyugemuReverseFlag;
struct FinalLapBanner; struct clMap; struct clCamera;
struct clShadow; struct HudManager; struct ItemShowcase;

/* The time-attack race (src/game/clGameTimeAttack.cpp). */
struct clGameTimeAttack : clGameWorld {
    LakituStart *lakitu;           /* 0x04 */
    JyugemuFlag *jyugemuFlag;      /* 0x08 */
    JyugemuReverseFlag *jyugemuReverse; /* 0x0C */
    FinalLapBanner *lapBanner;     /* 0x10 */
    clMap *environment;   /* 0x14 */
    void *unused18;     /* 0x18: never read or written */
    clCamera *scene;                /* 0x1C */
    void *unused20[2];  /* 0x20: never read or written */
    clShadow *camera;            /* 0x28 */
    HudManager *hud;                  /* 0x2C */
    void *unused30;     /* 0x30: never read or written */
    int finishFrames;              /* 0x34 */
    unsigned char demoCamera;      /* 0x38 */
    ItemShowcase *overlay;         /* 0x3C */

    clGameTimeAttack();
    virtual ~clGameTimeAttack();
    virtual int Update();
    void UseBoostItem();
    void StepItemLamps();
    void StepTimeLimit();
    void RecordCourseResult(int rank);
    virtual void Draw();
};

#endif /* GAME_TYPES_CLGAMETIMEATTACK_H */
