#ifndef GAME_TYPES_CLCSRESULTTA_H
#define GAME_TYPES_CLCSRESULTTA_H

#include "game/types/RaceHud_support.h"
#include "game/types/clResultTask.h"
#include "game/types/clCSPartsMsgWindow.h"

class clCSResultTA : public clCTaskInterface {
public:
    int layer;
    float timer;
    float slideT;
    float blinkT;
    int state;
    int rank;
    unsigned char noRecord;   /* fn_80169DF0 (card flag): skip the name entry */
    unsigned char ghostAppeared;
    float time;
    float f30;
    CountText *text;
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
