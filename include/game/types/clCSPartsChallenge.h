#ifndef GAME_TYPES_CLCSPARTSCHALLENGE_H
#define GAME_TYPES_CLCSPARTSCHALLENGE_H

/* clCSPartsChallenge (game/clCSPartsChallenge.cpp): the cup trophy part of the result
 * screens, with the cup title and caption. 0x44 bytes. */
#include "game/types/clCSPartsInerface.h"

struct clMnPedalSprTask;

class clCSPartsChallenge : public clCSPartsInerface {
public:
    int cup;
    int state;
    float t;
    float t2;
    clMnPedalSprTask *pedal;
    struct SpriteAnimHandle *anims[3];
    int sprite;
    unsigned char done;
    float t3;

    clCSPartsChallenge();
    virtual ~clCSPartsChallenge();
    virtual void Update();
    virtual void Draw();
    virtual void Render();
    bool HasPedal() const { return pedal ? true : false; }
    void DrawCaption(float fade);
    void DrawTitle(float fade); /* fade: 0 transparent .. 1 opaque */
};

#endif /* GAME_TYPES_CLCSPARTSCHALLENGE_H */
