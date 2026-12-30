#ifndef GAME_TYPES_CLFLOWCLASS_H
#define GAME_TYPES_CLFLOWCLASS_H

/*
 * clFlowClass (0x54 bytes): the cc class select flow (50/100/150 cc; while
 * the cancel button is held a solo game is switched to time attack, which
 * offers only 100 and 150 cc).
 *
 *   ctor, dtor, Update, Draw    game/clFlowClass.cpp
 *   clFlowClass::TickConfirm    game/clFlowClass.cpp
 */
#include "game/sprite/Sprite.h"
#include "game/types/clFlowProcess.h"

class clInputInterface;

class clFlowClass : public clFlowProcess {
public:
    clFlowClass();
    virtual ~clFlowClass();
    virtual int Update();
    void SwitchModeOnCancel(clInputInterface *player);
    void PlaceArrows();
    virtual void Draw();
    int TickConfirm();

    /* state. advance steps to the next number. The other modes go SELECT,
     * CLEAR_OTHERS, CONFIRM, EXIT; versus jumps from SELECT to VS_DECIDED
     * and goes on through VS_SYNC (wait for the other cabinets'
     * class), VS_SHOW_PICK and VS_EXIT. */
    enum State {
        STATE_INTRO = 0,
        STATE_SELECT = 1,
        STATE_CLEAR_OTHERS = 2,
        STATE_CONFIRM = 3,
        STATE_EXIT = 4,
        STATE_VS_DECIDED = 9,
        STATE_VS_SYNC = 10,
        STATE_VS_SHOW_PICK = 11,
        STATE_VS_EXIT = 12
    };

    unsigned char advance;       /* 0x04 step to the next state */
    unsigned char mode;          /* 0x05 GAMEMODE_GP, or GAMEMODE_TA while the cancel button is held in SELECT (g_gameMode follows it) */
    unsigned char fading;        /* 0x06 */
    int count;                   /* 0x08 sprites still animating */
    int selection;               /* 0x0C cursor: enum CcClass */
    int unused10;                /* 0x10: no source names it */
    int state;                   /* 0x14 */
    int selectedSpecial;         /* 0x18 cursor on 150 cc */
    int indicatorStarted;        /* 0x1C */
    float timeLeft;              /* 0x20 */
    float elapsed;               /* 0x24 */
    int result;                  /* 0x28 next flow, -1 while running */
    Sprite *indicator;           /* 0x2C */
    Sprite *sprites[3];          /* 0x30 one per class */
    Sprite *extra;               /* 0x3C title (anims 0x45..0x47) */
    int unused40;                /* 0x40: the constructor clears it, nothing reads it */
    Sprite *left, *right;        /* 0x44 */
    int ticks;                   /* 0x4C */
    float startX, startY;        /* 0x50 */
};

#endif /* GAME_TYPES_CLFLOWCLASS_H */
