#ifndef GAME_TYPES_CLCAROBJECT_H
#define GAME_TYPES_CLCAROBJECT_H

#include "game/types/clItemBoxResponder.h"
#include "game/types/clHitReaction.h"

/* A race kart, as the scenes that own one see it: they create it with
 * CarObject_Init (the constructor) and delete it through the primary
 * table (Respond, then the deleting destructor). car.cpp
 * (auto_ONKARTHIT_block.c) defines the class with all its members;
 * types/CarObject.h is the same object without virtuals, for the
 * PlayerCar construction helpers, which would otherwise emit a table. */
class clCarObject : public clItemBoxResponder, clHitReaction {
public:
    /* 0x010 */ char pad010[0x28 - 0x10];
    /* 0x028 */ void *movement;           /* KartMovement */
    /* 0x02C */ char pad02C[0xD4 - 0x2C];
    /* 0x0D4 */ unsigned char physicsOn;  /* CarObject_FrameUpdate runs the physics step only while set; clCGameDN's jump prediction sets it around its steps */
    /* 0x0D5 */ char pad0D5[0xFD - 0xD5];
    /* 0x0FD */ unsigned char coinSePending; /* CoinEvent_PlayResultSE clears it */
    /* 0x0FE */ unsigned char coinSeFE;
    /* 0x0FF */ char pad0FF[0x118 - 0xFF];
    virtual ~clCarObject();
};

#endif /* GAME_TYPES_CLCAROBJECT_H */
