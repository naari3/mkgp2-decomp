#ifndef GAME_TYPES_REARTARGETPICKER_H
#define GAME_TYPES_REARTARGETPICKER_H

/* KartDriver::targetPicker: picks the kart an item thrown backwards goes
 * for (RearTargetPicker.cpp). One of three range tests is chosen by the item
 * type and kept as a pointer to member function. C++ only. */
#include "game/types/RearTarget.h"
#include "game/types/pmf.h"

struct KartDriver;
struct RearTargetPicker;
PMF_TYPE(RearTargetTest, RearTargetPicker, int, (KartDriver *target, RearTarget *result));

struct RearTargetPicker {
    int type;            /* 0x00: enum ItemTargetPick the test was chosen for */
    int picked;          /* 0x04: kart slot of the current target, -1 none */
    KartDriver *kart;    /* 0x08: the kart that holds the item */
    RearTargetTest find; /* 0x0C */
    RearTarget cur;      /* 0x18 */

    RearTargetPicker(KartDriver *kart);
    void ResetEntry(RearTarget *entry)
    {
        if (entry == 0) {
            entry = &cur;
        }
        entry->Reset();
    }
    int FindRangedTarget(KartDriver *target, RearTarget *result);
    int FindTongueTarget(KartDriver *target, RearTarget *result);
    int FindMeleeTarget(KartDriver *target, RearTarget *result);

    RearTarget *GetTarget();
    void Init(int type);
    int PickNearest();
};

#endif /* GAME_TYPES_REARTARGETPICKER_H */
