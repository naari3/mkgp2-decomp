#ifndef GAME_TYPES_CLITEMBOX_H
#define GAME_TYPES_CLITEMBOX_H

#include "game/types/DebrisBurst.h"
#include "game/types/Vec3f.h"

typedef struct clItemBox clItemBox;
#ifdef __cplusplus
#include "game/types/pmf.h"
PMF_TYPE(clItemBoxStep, clItemBox, int, ());
#else
typedef struct clItemBoxStep {
    int thisDelta;
    int vtableOffset;
    union {
        void *function;
        int vptrOffset;
    } target;
} clItemBoxStep;
#endif

#ifdef __cplusplus
#include "game/types/Vec3c.h"
#else
typedef Vec3f Vec3c;
#endif

struct clItemBox {
    float baseHeight;
    DebrisBurst *debris;
    Vec3c position;
    float rotation;
    clItemBoxStep step;
    int state;
    float phase;
    float timer;
    float scale;
#ifdef __cplusplus
    clItemBox(float x, float z);
    clItemBox(float x, float y, float z);
    ~clItemBox();
    int Tick();
    void Draw();
    void TransitionToDebris(float hx, float hy, float hz);
    int PopOut();
    int Bobbing();
    int Debris();
    int Idle();
#endif
    bool IsPickedUp();
    void ResetTimer();
#ifdef __cplusplus
    void DrawModel();
#endif
};

#endif /* GAME_TYPES_CLITEMBOX_H */
