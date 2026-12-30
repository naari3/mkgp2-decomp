#ifndef GAME_CLGAMEBATTLE_H
#define GAME_CLGAMEBATTLE_H
#include "game/types/clGameWorld.h"

extern "C" {
extern unsigned char g_vsFirstFrameDone;
extern int g_vsMyPcb;
extern int g_vsSeedDelay;
}

struct LakituStart;
struct JyugemuFlag; struct JyugemuReverseFlag; struct FinalLapBanner;
struct clMap; struct clCamera; struct clShadow; struct HudManager;
struct clEnemyThinkManager; struct clObjCollChecker; struct ItemShowcase;
class clGameBattle : public clGameWorld {
public:
    clGameBattle();
    virtual ~clGameBattle();
    virtual int Update();
    void StepTimeLimit();
    void StepLapOrGoal();
    void PublishRouletteSlots();
    virtual void Draw();

    /* filled by VSMode_Init */
    LakituStart *lakitu;             /* 0x04 jyugemu_start countdown */
    JyugemuFlag *flag;               /* 0x08 */
    JyugemuReverseFlag *reverseFlag; /* 0x0C */
    FinalLapBanner *lapBanner;       /* 0x10 */
    clMap *environment;  /* 0x14 */
    clCamera *scene;                 /* 0x18 course scene */
    struct clCamera *secondCamera;   /* 0x1C: always 0 (clCarObject::UpdateCamera) */
    clShadow *camera;                /* 0x20 */
    HudManager *hud;                    /* 0x24 */
    void *unused28;                  /* 0x28 never read or written */
    clEnemyThinkManager *ai;                    /* 0x2C AI system / ranking */
    clObjCollChecker *collision;       /* 0x30 object collision checker */
    ItemShowcase *finalObject;       /* 0x34 */
};

#endif /* GAME_CLGAMEBATTLE_H */
