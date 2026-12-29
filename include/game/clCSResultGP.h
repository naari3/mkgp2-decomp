#ifndef GAME_CLCSRESULTGP_H
#define GAME_CLCSRESULTGP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void clCSResultGP_Load(void);

}

/* The GP result board (game/clCSResultGP.cpp): the six podium entries,
 * the goal logo and the rank badge. */
#include "game/types/clYTaskInterface.h"

struct clCSPartsResultRank;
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

/* The Grand Prix result: the karts driving onto the podium steps
 * (clCSResultGP.cpp). */
class clCSResultGP : public clCTaskInterface {
public:
    int layer;
    float t;
    unsigned char on;
    clCTaskInterface *goal;  /* the goal logo, a clCSPartsGoal */
    int unused20;    /* never used */
    clCSPartsResultRank *rank;
    int unused28;    /* written, never read */
    clCSResultGPEntry e[6];
    int highlight;
    clCSResultGP(int layer, int id);
    virtual ~clCSResultGP();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void DrawModels();
};

#endif /* GAME_CLCSRESULTGP_H */
