#ifndef GAME_TYPES_CLMNCARDCLASSES_H
#define GAME_TYPES_CLMNCARDCLASSES_H
#include "game/FlowScene.h"

/* Defined in clMnCardT0Interface.cpp. */
extern const int g_cardFadeLength;
struct clMnCardErr : clMnTaskInterface {
    virtual ~clMnCardErr();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    TextManager *texts;
    clMnCardErr(int);
};
#endif
