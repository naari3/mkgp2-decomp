#ifndef GAME_TYPES_CLGAMESINGLE_H
#define GAME_TYPES_CLGAMESINGLE_H

#include "game/types/clGameWorld.h"

struct LakituStart; struct JyugemuFlag; struct JyugemuReverseFlag;
struct FinalLapBanner; struct clMap; struct clCamera;
struct clShadow; struct HudManager; struct clEnemyThinkManager; struct clObjCollChecker;
struct ItemShowcase;

/* The single-player GP race (src/game/clGameSingle.cpp). */
class clGameSingle : public clGameWorld {
public:
    clGameSingle();
    virtual ~clGameSingle();
    virtual int Update();
    void CheckTimeUp();
    void StepLapOrGoal();
    virtual void Draw();
    LakituStart *lakitu;
    JyugemuFlag *jyugemuFlag;
    JyugemuReverseFlag *jyugemuReverse;
    FinalLapBanner *lapBanner;
    clMap *environment;
    void *unused18;     /* 0x18: never read or written */
    clCamera *scene;
    void *unused20[2];  /* 0x20: never read or written */
    clShadow *camera;
    HudManager *hud;
    void *unused30;     /* 0x30: never read or written */
    clEnemyThinkManager *ai;
    clObjCollChecker *coll;
    ItemShowcase *overlay;
};

#endif /* GAME_TYPES_CLGAMESINGLE_H */
