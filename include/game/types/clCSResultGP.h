#ifndef GAME_TYPES_CLCSRESULTGP_H
#define GAME_TYPES_CLCSRESULTGP_H

#include "game/types/RaceHud_support.h"
#include "game/types/clResultTask.h"

class clCSResultGP : public clCTaskInterface {
public:
    int layer;
    float t;
    unsigned char on;
    clCTaskInterface *countText;
    int f20;
    clCSParts *gauge; /* a clCSPartsResultRank */
    int f28;
    clCSResultGPEntry e[6];
    int highlight;
    clCSResultGP(int layer, int id);
    virtual ~clCSResultGP();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

/* Defined here, not in the .cpp: built with -sym on (non-deferred), the
 * function is generated first and goes to this header's .text section,
 * after the .cpp's functions, as in the target. */
void clCSResultGP::Finish() {
    delete this;
}

#endif
