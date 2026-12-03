#ifndef GAME_TYPES_CLRIPPLE_H
#define GAME_TYPES_CLRIPPLE_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct MorphNode;

/* Water ripples (objview/clRipple.cpp). */
class clRipple : public clMapEffectParts {
public:
    clNormal3D *model;
    float phase;
    MorphNode *head;

    clRipple();
    virtual ~clRipple();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLRIPPLE_H */
