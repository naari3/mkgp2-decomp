#ifndef GAME_TYPES_CLFRNKDISP_H
#define GAME_TYPES_CLFRNKDISP_H
#include "game/KartChoiceOwnerPrivate.h"
#include "game/types/clCDispInterface.h"

/* Face-rank display: the player's face icon with its rank / reaction mark. */
struct clFRnkDisp : clCDispInterface {
    virtual ~clFRnkDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Request();
    int layer, phase, choice;
    clFaceRank *child;
    clFaceEffect *other;
    std::auto_ptr<clFloatCounter> fade, scale;
    KartDriver *render;
    int state, selected;
    float x, y, vx, vy;
    clFRnkDisp(int);
};
#endif
