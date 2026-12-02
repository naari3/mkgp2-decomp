/* Homing child, flight and held tornado states. */
#include "src/game/tornado_fragments/ti_shared.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

/* Held and thrown tornadoes keep three child sprites in the common
 * child slot and the two slots that follow it. */
typedef union TornadoFlightWork {
    ItemWorkCommon common;
    struct {
        unsigned char finished;
        unsigned char pad01[0x17];
        float scaleStep;
        float phase;
        float widthScale;
        unsigned char pad24[0x1c];
        Vec previousTargetPosition;
        unsigned char *fx;
        unsigned char pad50[12];
        ItemObject *children[3];
    };
} TornadoFlightWork;

#define TORNADO_WORK(item) ((TornadoFlightWork *)(void *)&(item)->common)

extern ItemObject *ItemObject_AllocFromPool();

#include "src/game/tornado_fragments/ti_homing_child.inc"
#include "src/game/tornado_fragments/ti_lock_on.inc"
#include "src/game/tornado_fragments/ti_flight.inc"
#include "src/game/tornado_fragments/ti_hold.inc"
