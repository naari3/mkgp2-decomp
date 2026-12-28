#ifndef GAME_TYPES_CLMRPUKUPUKU_H
#define GAME_TYPES_CLMRPUKUPUKU_H
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/Vec.h"

/* One Cheep Cheep of clMRPukupuku (three of them): where it is along its
 * arc, its pitch (bob), turn and roll, and its timer. */
struct PukupukuPlacement {
    Vec pos;
    float bob, yaw, roll, t;
    int timer;
};

/* The Cheep Cheeps that leap out of the water by the Mario cup's course
 * (objview/clMRPukupuku.cpp). */
struct clMRPukupuku : clMapEffectParts {
    virtual ~clMRPukupuku();
    virtual void Update();
    virtual void Draw();
    clNormal3D *model;
    PukupukuPlacement *slots;
    clMRPukupuku();
};
#endif
