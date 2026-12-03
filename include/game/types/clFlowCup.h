#ifndef GAME_TYPES_CLFLOWCUP_H
#define GAME_TYPES_CLFLOWCUP_H

/* The cup select flow (game/clFlowCup.c; FigureSlot_Tick.cpp animates its
 * cup icons, clFlowFigure_Unlocks.c refreshes the rounds). */
#include "game/types/Sprite.h"
#include "game/types/CupSide.h"
#include "game/types/clFlowProcess.h"

/* One cup icon: its animation state machine (FigureSlot_Tick). */
struct CupSlot {
    int state;
    int phase;
    int ticks;
    Sprite *sprite;
};

/* The two sprites of a round marker; roundState picks one. */
struct CupPair {
    Sprite *a;
    Sprite *b;
};

/* g_cupIconIds: icon label/sub anim params and the icon position. */
struct CupIcon {
    short label;
    short sub;
    float x;
    float y;
};

class clFlowCup : public clFlowProcess {
public:
    int round;
    int nextScene;
    int state;
    unsigned char advance;
    int timer;
    Sprite *sprite18;
    Sprite *message;
    CupSlot slots[9];
    Sprite *music;
    int musicState;
    int unlockedRounds;   /* rounds open on this page (FigureUnlocks_Refresh) */
    int musicSel;
    unsigned char showC0;
    int roundState[4];    /* per round: 1 open, 0 next to open, -1 locked; picks pairs[i].a/.b */
    float timeLeft;
    CupPair pairs[4];
    Sprite *spriteF8;
    Sprite *spriteFC;
    int labelParam;       /* short * anim params of `message` (0x175B / 0x1EA3) */
    int valueParam;
    Sprite *arrowLeft;
    Sprite *arrowRight;
    unsigned char showArrowLeft;
    unsigned char showArrowRight;
    float pairAlpha;
    unsigned char mode;   /* 1: the second cup page (every cup cleared in 3rd or better) */
    float frameSlideX;
    float cupSlideX;
    Sprite *icons[9];
    Sprite *sprite148;
    Sprite *sprite14C;
    Sprite *sprite150;
    unsigned char lastCupOpen;       /* the eighth cup icon is shown on page 0 / page 1 */
    unsigned char lastCupOpenSecond;

    clFlowCup();
    virtual ~clFlowCup();
    virtual int Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLFLOWCUP_H */
