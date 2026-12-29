#ifndef GAME_CLITEMBOX_H
#define GAME_CLITEMBOX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


/* The three materials the item boxes are drawn in, one pass each
 * (clItemBoxManager::Draw_Inner). */
enum ItemBoxChannel {
    ITEMBOX_CHANNEL_A = 0,
    ITEMBOX_CHANNEL_B = 1,
    ITEMBOX_CHANNEL_DEBRIS = 2
};

extern "C" {

void clItemBoxManager_Bind(int index); /* enum ItemBoxChannel */
void clItemBoxManager_LoadAssets();
void clItemBoxManager_TeardownAssets();
void clItemBoxManager_UnbindCurrent();

}

#include "game/types/DebrisBurst.h"
#include "game/types/pmf.h"
#include "game/types/Vec3c.h"

typedef struct clItemBox clItemBox;
PMF_TYPE(clItemBoxStep, clItemBox, int, ());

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

#endif /* GAME_CLITEMBOX_H */
