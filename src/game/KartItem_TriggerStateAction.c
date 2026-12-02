#include "game/types/KartDriver.h"

/* The kart item side is the KartDriver itself. */
typedef struct KartDriver KartItem;

void fn_801737F0(void *state);

void KartItem_TriggerStateAction(KartItem *item) {
    fn_801737F0(item->driver_29C);
}
