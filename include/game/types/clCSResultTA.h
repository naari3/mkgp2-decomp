#ifndef GAME_TYPES_CLCSRESULTTA_H
#define GAME_TYPES_CLCSRESULTTA_H

/* The time attack result board (game/RaceHudResultTA.cpp). */
#include "game/types/clYTaskInterface.h"

struct clCSParts;
struct clCSPartsAppearGhost;
struct SpritePairOwner;

class clCSResultTA : public clCTaskInterface {
public:
    int layer;
    float timer;
    float slideT;
    float blinkT;
    int state;
    int rank;
    unsigned char noRecord;   /* Card_IsCardInReader (card flag): skip the name entry */
    unsigned char ghostAppeared;
    float time;
    float f30;
    clCTaskInterface *text; /* the goal logo, clCSPartsGoal */
    clCSParts *gauge;      /* clCSPartsResultStage */
    clCSParts *digits[9];  /* clCSPartsResultTimeNum */
    clCSPartsAppearGhost *ghostMsg;
    int f64;
    SpritePairOwner *box;
    int f6C;
    short name[6];
    clCSResultTA(int layer, int id);
    virtual void Draw();
    virtual ~clCSResultTA();
    virtual void Finish() { delete this; }
    virtual void Update();
};

#endif
