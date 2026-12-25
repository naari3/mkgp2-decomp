#ifndef GAME_TYPES_ITEMOBJECT_H
#define GAME_TYPES_ITEMOBJECT_H

#include "game/types/BoomerangWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/SpriteSlot.h"
#include "game/types/Vec.h"

struct BoomerangReturnState {
    unsigned char state;
    unsigned char step;
};

/* An item object: one entry of g_itemObjectManager (0x100 entries of 0x1EC
 * bytes, handed out by ItemObject_AllocFromPool). The tick callback runs it
 * through the states in `state` / `step`; everything a kind needs beyond the
 * common header lives in `work`, whose layout each kind defines itself. */
typedef struct ItemObject ItemObject;
/* ItemObject::hitState. ItemObjectManager's pair test skips an item whose
 * state is OFF, and marks both items of a hit HIT for that frame; the item
 * code arms it (ACTIVE) once the item is out. */
enum ItemHitState {
    ITEMHIT_OFF = 0,
    ITEMHIT_ACTIVE = 1,
    ITEMHIT_HIT = 2
};

struct ItemObject {
    /* 0x000 */ signed char inUse;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ void (*tick)(ItemObject *self);
    /* 0x008 */ int kind;
    /* 0x00C */ int released;
    /* 0x010 */ int variant;
    /* 0x014 */ SpriteSlot sprite;
    /* 0x078 */ void (*draw)(void *arg);  /* replaces SpriteSlot_RegisterDraw */
    /* 0x07C */ void *drawArg;  /* passed to draw instead of &sprite */
    /* 0x080 */ unsigned char pad_080[0xC];
    /* 0x08C */ signed char hitPriority;  /* the lower one is pushed away */
    /* 0x08D */ signed char hitState;  /* ITEMHIT_* */
    /* 0x08E */ char hitSource;  /* 1 = another item, 2 = a kart */
    /* 0x08F */ unsigned char pad_08F[0x1];
    /* 0x090 */ Vec hitImpulse;
    /* 0x09C */ ItemObject *hitBy;
    /* 0x0A0 */ Vec position;
    /* 0x0AC */ Vec rotation;
    /* 0x0B8 */ Vec velocity;
    /* 0x0C4 */ float scale;
    /* 0x0C8 */ signed char state;
    /* 0x0C9 */ signed char step;
    /* 0x0CA */ signed char subStep;
    /* 0x0CB */ signed char mode;
    /* 0x0CC */ Vec center;  /* collision / culling sphere */
    /* 0x0D8 */ float radius;
    /* 0x0DC */ signed char visible;  /* set by the manager each frame */
    /* 0x0DD */ unsigned char pad_0DD[0x3];
    /* 0x0E0 */ void (*postTick)(ItemObject *self);
    /* 0x0E4 */ ItemObject *parent;  /* item that spawned and drives this one */
    /* 0x0E8 */ unsigned char pad_0E8[0x4];
    /* 0x0EC */ union {
        unsigned char work[0x100];
        ItemWorkCommon common;
        BoomerangWork boomerang;
        struct BoomerangReturnState boomerangReturn;  /* hand part of the boomerang, kind 0x57 */
        struct {
            unsigned char pad_00[0x20];
            float radiusScale;  /* scales both ends of the kart collision cone */
        } kartCollision;
    };
#ifdef __cplusplus
    void CheckKartCollision(ItemObject *item);
    void CheckPairCollision(ItemObject *b);
#endif
};

/* ItemObject::state, as every item's tick dispatches it: 0 binds the sprite
 * and moves to 1; 1 runs the item's own behaviour (held, thrown, placed);
 * 2 runs the reaction that `mode` selects, set by the hit handlers; 3 is
 * set with sprite.animated = 0 when the item is finished, and is not ticked. */
enum ItemState {
    ITEM_STATE_SPAWN = 0,
    ITEM_STATE_ACTIVE = 1,
    ITEM_STATE_REACT = 2,
    ITEM_STATE_DONE = 3
};

/* The first two values of an item's step and subStep: most item ticks open
 * with `switch (step)` where the first case sets the item up and advances
 * (falling through), and the second only waits for the code after it. */
enum ItemStepPhase {
    ITEM_STEP_SETUP = 0,
    ITEM_STEP_RUN = 1
};

#endif /* GAME_TYPES_ITEMOBJECT_H */
