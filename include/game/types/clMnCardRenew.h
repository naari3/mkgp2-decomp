#ifndef GAME_TYPES_CLMNCARDRENEW_H
#define GAME_TYPES_CLMNCARDRENEW_H
/* The card-renew prompt (game/CardCreditFlow.cpp, private parts in
 * game/CardCreditFlowPrivate.h); the card setup flow
 * (game/CardSetupFlowDraw.cpp) creates one. */
#include "game/FlowScene.h"
struct CoinCounter; struct ChoicePanel; struct FlowPanel; struct SpritePairOwner;
struct clMnCardRenew : clMnCardT0Interface {
    int resumeState,mode,delay,coins;
    unsigned char first; char pad39[3]; int slot;
    unsigned char changing,unavailable; char pad42[2]; int inputDelay;
    CoinCounter *prompt; ChoicePanel *choice; FlowPanel *text; SpritePairOwner *mark;
    clMnCardRenew(int mode,int id);
    virtual ~clMnCardRenew();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void Create();
    void Eject();
    void SelectYes();
    void SelectNo();
    void Select();
};
#endif
