#ifndef GAME_TYPES_CLGAMESINGLE_H
#define GAME_TYPES_CLGAMESINGLE_H

#include "game/types/clGameWorld.h"

struct LakituStart; struct JyugemuFlag; struct JyugemuReverseFlag;
struct FinalLapBanner; struct CourseEnvironment; struct clCamera;
struct clShadow; struct HudManager; struct AISystem; struct clObjCollChecker;
struct ItemShowcase;

/* The single-player GP race (src/game/RaceScene_RenderPass.cpp). */
class clGameSingle : public clGameWorld {
public:
    clGameSingle();
    virtual ~clGameSingle();
    virtual int Update();
    virtual void Draw();
    LakituStart *lakitu;
    JyugemuFlag *jyugemuFlag;
    JyugemuReverseFlag *jyugemuReverse;
    FinalLapBanner *lapBanner;
    CourseEnvironment *environment;
    void *pad18;
    clCamera *scene;
    void *pad20[2];
    clShadow *camera;
    HudManager *hud;
    void *pad30;
    AISystem *ai;
    clObjCollChecker *coll;
    ItemShowcase *overlay;
};

#endif /* GAME_TYPES_CLGAMESINGLE_H */
