#ifndef GAME_TYPES_CLCGAMEYI_H
#define GAME_TYPES_CLCGAMEYI_H

#include "game/types/clCGame.h"

struct clCarObject; struct ChallengeGoalCamera; struct CoinIcons; struct clMap; struct HSD_LObj; struct HudManager; struct LakituStart; struct clCamera; struct clShadow;

/* The YI coin challenge (src/game/clCGameYI.cpp). */
struct clCGameYI : clCGame {
    /* 0x08 */ struct clCarObject *car;
    /* 0x0C */ LakituStart *lakitu;
    /* 0x10 */ clMap *env;
    /* 0x14 */ clCamera *scene;
    /* 0x18 */ ChallengeGoalCamera *goalCam;
    /* 0x1C */ clShadow *shadow;
    /* 0x20 */ HSD_LObj *lights;
    /* 0x24 */ int x24;  /* nothing reads or writes it */
    /* 0x28 */ HudManager *hud;
    /* 0x2C */ CoinIcons *icons;
    /* 0x30 */ unsigned char active;
    /* 0x31 */ bool won;
    /* 0x34 */ int endDelay, resultFrames, targetCoins, awards, divisor;
    clCGameYI();
    virtual void Draw();
    virtual int Update();
    void ShowResult();
    virtual ~clCGameYI();
};
#endif /* GAME_TYPES_CLCGAMEYI_H */
