#ifndef GAME_ITEMHITVOICE_H
#define GAME_ITEMHITVOICE_H

/* What the thrower says when its item reaches another kart. */

#include "game/ItemAlias.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/types/ItemObject.h"

/* It hit. */
static inline void Item_SayHit(ItemObject *&item, KartDriver *&driver) {
    RaceVoice_OnItemHitKart(driver, ItemTracker_GetTargetKart(item), ItemAlias_HitRemapLookup(item->kind));
}

#endif /* GAME_ITEMHITVOICE_H */
