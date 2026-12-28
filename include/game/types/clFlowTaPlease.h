#ifndef CLFLOWTAPLEASE_PRIVATE_H
#define CLFLOWTAPLEASE_PRIVATE_H
#include "game/CreditHud.h"
#include "game/FlowScene.h"
#include "game/types/clFlowProcess.h"
#include "game/singleton.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/Sprite.h"
#include "game/types/ReverseMark.h"
typedef TextManager C8Text;
/* The time attack's panel before the race (clFlowTaPlease.cpp). */
struct clFlowTaPlease : clFlowProcess {
    int frames;         /* counts up; again from 0 once leaving */
    int selection;      /* the next FlowStep, -1 until chosen */
    Sprite *sprite;
    C8Text *text;
    C8Text *texts[3];
    short *params[4];
    unsigned char leaving;  /* fading to the race (after 240 frames, or the pedal after 120) */
    std::auto_ptr<SpritePairOwner> prompt;
    std::auto_ptr<ReverseMark> reverseMark;
    virtual ~clFlowTaPlease();
    virtual int Update();
    virtual void Draw();
    clFlowTaPlease();
    void SetTrackLabels(unsigned int round, int cup);
    void UpdateFade();

    float FadeRatio();
};
#endif
