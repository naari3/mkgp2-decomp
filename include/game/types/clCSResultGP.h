#ifndef GAME_TYPES_CLCSRESULTGP_H
#define GAME_TYPES_CLCSRESULTGP_H

/* The GP result board (game/clCSResultGP.cpp): the six podium entries,
 * the goal logo and the rank gauge. Finish is in clCSResultGP_Finish.h. */
#include "game/types/clYTaskInterface.h"

struct clCSParts;
struct clCSKartModel;

struct clCSResultGPEntry {
    int count;
    float t;
    clCSKartModel *obj; /* the kart on the podium step */
};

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
    void DrawModels();
};

#endif
