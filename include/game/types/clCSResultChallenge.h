#ifndef GAME_TYPES_CLCSRESULTCHALLENGE_H
#define GAME_TYPES_CLCSRESULTCHALLENGE_H

/* The challenge result board (game/clCSResultChallenge.cpp): the coin and
 * spark models, confetti, the card prompt (clCpop) and the record panel. */
#include "game/types/clYTaskInterface.h"
#include "game/types/VObj.h"
#include "game/types/PtrHolder.h"
#include "game/types/Spark.h"
#include "game/types/HudResHolder.h"

struct ConfettiField;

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
    HudResHolder step;
    unsigned char glow;
    clCSResultChallenge(int layer, unsigned char active, int mode, int id);
    virtual ~clCSResultChallenge();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    static clCSResultChallenge *CheckType(clYTaskInterface *);
};

#endif /* GAME_TYPES_CLCSRESULTCHALLENGE_H */
