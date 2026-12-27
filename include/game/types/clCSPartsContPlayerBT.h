#ifndef GAME_TYPES_CLCSPARTSCONTPLAYERBT_H
#define GAME_TYPES_CLCSPARTSCONTPLAYERBT_H

/*
 * clCSPartsContPlayerBT (RTTI): a row of four player icons, one per linked
 * cabinet slot, on the battle continue / next race screens; they wait on it
 * until no slot is still flagged. game/clCSPartsContPlayerBT.cpp.
 */
/* No weak copy of the base destructor in the units that only use it. */
#ifndef GAME_TYPES_CLCSPARTSINERFACE_H
#define CLCSPARTS_EXTERN_DTOR
#endif
#include "game/types/clCSPartsInerface.h"

struct SlotIcon;

struct clCSPartsContPlayerBT : clCSPartsInerface {
    /* state: tracks the four cabinets' answers until BeginClose */
    enum State {
        STATE_INIT = 0,
        STATE_TRACK = 1,
        STATE_CLOSING = 2,   /* BeginClose: 15 frames */
        STATE_CLOSED = 3
    };
    virtual void Update();
    int state;
    float unused1C; /* cleared by the constructor, never read */
    int frame;
    int timer;
    unsigned char closing;
    int slotState[4];
    SlotIcon *icons[4];
    clCSPartsContPlayerBT();
    virtual ~clCSPartsContPlayerBT();
    virtual void Draw();
    int CountFlagged();  /* slots still in state 1 or 3 */
    void BeginClose();   /* starts the closing animation */
    void SetLayer(int layer);
};

#endif /* GAME_TYPES_CLCSPARTSCONTPLAYERBT_H */
