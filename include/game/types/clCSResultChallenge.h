#ifndef GAME_TYPES_CLCSRESULTCHALLENGE_H
#define GAME_TYPES_CLCSRESULTCHALLENGE_H

/* The challenge result board (game/clCSResultChallenge.cpp): the coin and
 * spark models, confetti, the card prompt (clCpop) and the record panel. */
#include "game/types/clYTaskInterface.h"
#include "game/types/VObj.h"
#include "game/types/VHolder.h"
#include "game/types/PtrHolder.h"
#include "game/types/Spark.h"

struct ConfettiField;
struct HudResSet;
struct clCSModel;

class clCSResultChallenge : public clCTaskInterface {
public:
    unsigned char active;
    int layer;
    int state;
    float t;
    int mode;
    PtrHolder coinModel;
    PtrHolder sparkModel;
    float cx;
    float cy;
    char pad34[4];
    float rot;
    float rotSpeed;
    Spark sparks[5];
    ConfettiField *confetti;
    clCTaskInterface *counter;
    /* std::auto_ptr here colours Draw differently (docs/thread_tips.md). */
    VHolder<HudResSet> step;
    unsigned char glow;
    clCSResultChallenge(int layer, unsigned char active, int mode, int id);
    virtual ~clCSResultChallenge();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void TickHud();
};

#endif /* GAME_TYPES_CLCSRESULTCHALLENGE_H */
