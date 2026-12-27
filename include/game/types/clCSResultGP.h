#ifndef GAME_TYPES_CLCSRESULTGP_H
#define GAME_TYPES_CLCSRESULTGP_H

/* The GP result board (game/clCSResultGP.cpp): the six podium entries,
 * the goal logo and the rank badge. Finish is in clCSResultGP_Finish.h. */
#include "game/types/clYTaskInterface.h"

struct clCSParts;
struct clCSKartModel;

struct clCSResultGPEntry {
    /* phase: each kart waits for the one ahead, drives in from the right,
     * its rank number pops up, and it stays on its step. */
    enum Phase {
        PHASE_NONE = 0,  /* no kart in this place */
        PHASE_WAIT = 1,
        PHASE_DRIVE_IN = 2,
        PHASE_RANK = 3,
        PHASE_STAND = 4
    };
    int phase;
    float t;
    clCSKartModel *obj; /* the kart on the podium step */
};

class clCSResultGP : public clCTaskInterface {
public:
    int layer;
    float t;
    unsigned char on;
    clCTaskInterface *goal;  /* the goal logo, a clCSPartsGoal */
    int unused20;    /* never used */
    clCSParts *rank; /* the rank badge, a clCSPartsResultRank */
    int unused28;    /* written, never read */
    clCSResultGPEntry e[6];
    int highlight;
    clCSResultGP(int layer, int id);
    virtual ~clCSResultGP();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void DrawModels();
};

#endif
