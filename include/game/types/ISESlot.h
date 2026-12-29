#ifndef GAME_TYPES_ISESLOT_H
#define GAME_TYPES_ISESLOT_H

#include "game/types/ItemLaunch.h"

struct ItemObject;
struct KartDriver;
struct RaceContextSlot;
typedef struct ISESlot ISESlot;
/* ISESlot::subState: the item appears after a delay, waits in the hand and
 * is gone. */
enum ISESlotState { ISESLOT_WAITING, ISESLOT_HELD, ISESLOT_RELEASED };

struct ISESlot {
    /* 0x000 */ float timer;
    /* 0x004 */ unsigned char active;
    /* 0x005 */ unsigned char releaseRequested;  /* RequestRelease; FrameUpdate launches the item */
    /* 0x006 */ unsigned char pad_006[0x2];
    /* 0x008 */ int releaseMode;  /* 5 thrown forward (Init), 6 backwards, 3 eaten: KartDriver::ReleaseHeldItem */
    /* 0x00C */ int subState;  /* enum ISESlotState */
    /* 0x010 */ int kartIdx;
    /* 0x014 */ int typeId;
    /* 0x018 */ struct ItemObject *item;
    /* 0x01C */ struct KartDriver *owner;
    /* 0x020 */ struct RaceContextSlot *target;
    ISESlot();
    ~ISESlot();
    int SetHomingTarget(KartDriver *target, KartDriver *kart);
    int StopEffect(int idx, unsigned char value);
    int RequestRelease(int mode);
    unsigned char IsActive();
    int FrameUpdate();
    int SetItemLaunch(char val);  /* enum ItemLaunch */
    int Deactivate();
    int Init(struct KartDriver *owner, int kartSlot, int ownerSlot, int type);  /* kartSlot: the owner's RaceSlotType; a CPU kart aims at its race slot's target */
    void Launch();
    void AimItem();

    void TimedRemapAndSpawn();
};

#endif /* GAME_TYPES_ISESLOT_H */
