#ifndef GAME_TYPES_CLFLOWCLASS_H
#define GAME_TYPES_CLFLOWCLASS_H

/*
 * clFlowClass (0x54 bytes): the cc class select flow (50/100/150 cc, or the
 * extra/mirror pair when the extra mode is on).
 *
 *   ctor, dtor, Update, Draw    game/clFlowClass.cpp
 *   clFlowClass_TickConfirm     game/clFlowClass_TickConfirm.cpp
 */
#include "game/types/Sprite.h"
#include "game/types/clFlowProcess.h"

class clFlowClass : public clFlowProcess {
public:
    clFlowClass();
    virtual ~clFlowClass();
    virtual int Update();
    virtual void Draw();

    unsigned char advance;       /* 0x04 step to the next state */
    unsigned char mode;          /* 0x05 1 = extra mode */
    unsigned char fading;        /* 0x06 */
    unsigned char pad7;
    int count;                   /* 0x08 sprites still animating */
    int selection;               /* 0x0C cursor: 0..2 */
    int unknown10;               /* 0x10 */
    int state;                   /* 0x14 */
    int selectedSpecial;         /* 0x18 cursor on the third entry */
    int indicatorStarted;        /* 0x1C */
    float timeLeft;              /* 0x20 */
    float elapsed;               /* 0x24 */
    int result;                  /* 0x28 next flow, -1 while running */
    Sprite *indicator;           /* 0x2C */
    Sprite *sprites[3];          /* 0x30 one per class */
    Sprite *extra;               /* 0x3C title (anims 0x45..0x47) */
    int unknown40;               /* 0x40 */
    Sprite *left, *right;        /* 0x44 */
    int ticks;                   /* 0x4C */
    float startX, startY;        /* 0x50 */
};

#endif /* GAME_TYPES_CLFLOWCLASS_H */
