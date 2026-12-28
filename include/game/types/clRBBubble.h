#ifndef GAME_TYPES_CLRBBUBBLE_H
#define GAME_TYPES_CLRBBUBBLE_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct BubbleEmitter;
struct BubbleParticle;

/* The RB course's rising bubbles (objview/clRBBubble.cpp). */
class clRBBubble : public clMapEffectParts {
public:
    BubbleEmitter *emitters;
    int count;
    clNormal3D **models;
    BubbleParticle *parts;
    int rand64, rand48;

    clRBBubble(clNormal3D *root);
    virtual ~clRBBubble();
    virtual void Update();
    virtual void Draw();
    virtual void Enable(bool on);
    BubbleParticle *FreeParticle();
    void UpdateParticles();
};

#endif /* GAME_TYPES_CLRBBUBBLE_H */
