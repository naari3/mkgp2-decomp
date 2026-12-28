#ifndef GAME_TYPES_CLITEMBOX_H
#define GAME_TYPES_CLITEMBOX_H

#include "game/types/DebrisBurst.h"
#include "game/types/Vec.h"

typedef struct clItemBox clItemBox;
#include "game/types/pmf.h"
PMF_TYPE(clItemBoxStep, clItemBox, int, ());

#include "game/types/Vec3c.h"

/* clItemBox::state, the index of its step function in g_itemBoxStepTable:
 * the box grows in, bobs until a kart hits it and bursts into debris; when
 * the burst ends it is GONE (IsPickedUp) until Idle starts it growing in
 * again. */
enum ItemBoxState {
    ITEMBOX_POP_OUT = 0,
    ITEMBOX_BOBBING = 1,
    ITEMBOX_DEBRIS = 2,
    ITEMBOX_GONE = 3
};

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
    bool IsPickedUp();
    void ResetTimer();
    void DrawModel();
};

#endif /* GAME_TYPES_CLITEMBOX_H */
