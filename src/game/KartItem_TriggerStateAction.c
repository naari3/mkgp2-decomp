#include "game/types/KartDriver.h"

/* The kart item side is the KartDriver itself. */
typedef struct KartDriver KartItem;

void HomingMarker_Update(void *state);

void KartItem_TriggerStateAction(KartItem *item) {
    HomingMarker_Update(item->driver_29C);
}
