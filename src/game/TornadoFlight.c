/* Homing child, flight and held tornado states. */
#include "src/game/tornado_fragments/ti_shared.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "libc/stddef.h"

/* ItemObject::work is word-aligned. The held tornado and the thrown
 * tornado each own three child sprites. */
#pragma pack(push, 4)
typedef struct TornadoFlightWork {
    unsigned char finished;
    unsigned char pad01[3];
    unsigned int timers[4];
    union {
        float tether;
        float angle;
    } motion;
    float scaleStep;
    float phase;
    float widthScale;
    unsigned char pad24[12];
    int soundChannel;
    Vec anchor;
    Vec previousTargetPosition;
    unsigned char pad4C[16];
    ItemObject *children[3];
} TornadoFlightWork;
#pragma pack(pop)

#define TORNADO_WORK(item) ((TornadoFlightWork *)(void *)(item)->work)

static inline float *Tornado_Anchor(ItemObject *self)
{
    return (float *)&self->work[offsetof(TornadoFlightWork, anchor)];
}

static inline float *Tornado_PreviousTargetPosition(ItemObject *self)
{
    return (float *)&self->work[offsetof(TornadoFlightWork, previousTargetPosition)];
}

extern ItemObject *ItemObject_AllocFromPool();

#include "src/game/tornado_fragments/ti_homing_child.inc"
#include "src/game/tornado_fragments/ti_lock_on.inc"
#include "src/game/tornado_fragments/ti_flight.inc"
#include "src/game/tornado_fragments/ti_hold.inc"
