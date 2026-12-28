#ifndef GAME_TYPES_EFFECTHANDLE_H
#define GAME_TYPES_EFFECTHANDLE_H

#include "game/types/Vec.h"

struct HomingReticle;

/* A shared homing-target effect (HomingMarker.cpp holds the constructor
 * and destructor); the KP mini-game gives each of its shells one too. */
typedef struct EffectHandle EffectHandle;
struct EffectHandle {
    /* 0x000 */ struct HomingReticle *reticle;
    /* 0x004 */ Vec anchor;
    /* 0x010 */ Vec cur;
    /* 0x01C */ float blend;
    EffectHandle();
    ~EffectHandle();
    void Draw();
    void Update();
    void SetPosition(Vec *pos);
    void Reset();
    int Arm();
};

#endif /* GAME_TYPES_EFFECTHANDLE_H */
