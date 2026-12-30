#ifndef GAME_TYPES_CLMRPUKUPUKU_H
#define GAME_TYPES_CLMRPUKUPUKU_H
#include "game/types/clMapEffectParts.h"
#include "game/clNormal3D.h"
#include "game/types/Vec.h"

/* One Cheep Cheep of clMRPukupuku (three of them): where it is along its
 * arc and how far along it (t, 0..1), its pitch, turn and roll (always 0),
 * and the frames left under water. */
struct PukupukuPlacement {
    Vec pos;
    float pitch, yaw, roll, t;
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
