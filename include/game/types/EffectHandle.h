#ifndef GAME_TYPES_EFFECTHANDLE_H
#define GAME_TYPES_EFFECTHANDLE_H

#include "game/types/Vec3f.h"

struct SharedRef;

/* A shared homing-target effect (HomingMarker.cpp holds the constructor
 * and destructor); the KP mini-game gives each of its shells one too. */
typedef struct EffectHandle EffectHandle;
struct EffectHandle {
    /* 0x000 */ struct SharedRef *ref;
    /* 0x004 */ Vec3f anchor;
    /* 0x010 */ Vec3f cur;
    /* 0x01C */ float blend;
#ifdef __cplusplus
    EffectHandle();
    ~EffectHandle();
    void Draw();
    void Update();
    void SetPosition(Vec3f *pos);
    void Reset();
    int Arm();
#endif
};

#endif /* GAME_TYPES_EFFECTHANDLE_H */
