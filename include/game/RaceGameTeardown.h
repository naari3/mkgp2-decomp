#ifndef GAME_RACEGAMETEARDOWN_H
#define GAME_RACEGAMETEARDOWN_H

/* The teardown the race and challenge game scenes (clCGame*) repeat. In
 * its own header so that only its users carry it. */

#include "game/SceneDrawList.h"
#include "game/clGame.h"
#include "game/types/RaceContextArray.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/clRom.h"
#include "game/DrawEffectPool.h"
#include "game/ItemObjectManager.h"
#include "game/clItemBoxManager.h"
#include "game/types/clScreenEffect.h"

/* The first half of a game scene's teardown: items, effects, course
 * archives, the ranking table, the item boxes, the draw list and the
 * screen effect. */
static inline void RaceGame_ReleaseManagers(void)
{
    ItemObjectManager_Reset();
    DrawEffectPool_Shutdown();
    ClRomTable_PurgeAll();
    GetRaceContextPtr()->ClearSlots();
    teSingleton<clItemBoxManager>::DeleteInstance();
    SceneLights_Reset();
    teSingleton<clScreenEffect>::DeleteInstance();
}

/* The end of a challenge scene's teardown. */
static inline void ChallengeGame_ReleaseAll(void)
{
    RaceGame_ReleaseManagers();
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    teSingleton<clDrawManager>::DeleteInstance();
}

#endif /* GAME_RACEGAMETEARDOWN_H */
