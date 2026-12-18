#ifndef GAME_TYPES_CLMNCARDT00_H
#define GAME_TYPES_CLMNCARDT00_H

/* clMnCardT00: the card read / print / cleaning task (game/clMnCardT00.cpp);
 * game/clMnCardT0.cpp casts to it. */
#include "game/FlowScene.h"

extern "C" const int g_cardMenuTimeouts[];
struct clMnCardT00 : clMnCardT0Interface {
    clMnCardT00(int arg) : clMnCardT0Interface(arg), kind(2), retries(0), reading(0), flash(0) {
        state = 0; subState = 0; timer = g_cardMenuTimeouts[0] + 1;
    }
    virtual ~clMnCardT00();
    virtual void Finish(); virtual void Update(); virtual void Draw();
    void PrintCard(); void CleanCard();
    int kind, retries; unsigned char reading; char pad31[3]; int flash;
};

#endif /* GAME_TYPES_CLMNCARDT00_H */
