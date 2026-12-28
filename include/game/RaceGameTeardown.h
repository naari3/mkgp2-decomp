#ifndef GAME_RACEGAMETEARDOWN_H
#define GAME_RACEGAMETEARDOWN_H

/* The teardown the race and challenge game scenes (clCGame*) repeat. In
 * its own header so that only its users carry it.
 *
 * The functions these call are declared by each unit before it includes
 * this header (their declarations differ between units, int or void
 * returns, unsigned char or int arguments, and do not overload). */

#include "game/types/clItemBoxManager.h"
#include "game/types/clScreenEffect.h"

/* The first half of a game scene's teardown: items, effects, course
 * archives, the ranking table, the item boxes, the draw list and the
 * screen effect. */
static inline void RaceGame_ReleaseManagers(void)
{
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    RaceContext_ClearSlots(GetRaceContextPtr());
    delete teSingleton<clItemBoxManager>::ms_instance;
    teSingleton<clItemBoxManager>::ms_instance = 0;
    SceneDrawList_Reset();
    delete teSingleton<clScreenEffect>::ms_instance;
    teSingleton<clScreenEffect>::ms_instance = 0;
}

#endif /* GAME_RACEGAMETEARDOWN_H */
