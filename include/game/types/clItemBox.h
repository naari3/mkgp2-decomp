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
struct ItemBoxVec : Vec3f {
    ItemBoxVec(float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
    ~ItemBoxVec() {}
};
#else
typedef Vec3f ItemBoxVec;
#endif

struct clItemBox {
    float baseHeight;
    DebrisBurst *debris;
    ItemBoxVec position;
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
};

#endif /* GAME_TYPES_CLITEMBOX_H */
