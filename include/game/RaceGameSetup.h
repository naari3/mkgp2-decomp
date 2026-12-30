#ifndef GAME_RACEGAMESETUP_H
#define GAME_RACEGAMESETUP_H

#include "sound/SoundChannels.h"
#include "game/TransitionEffect.h"
#include "game/DrawEffectPool.h"
#include "game/ItemObjectManager.h"
#include "game/SceneDrawList.h"
#include "game/clRom.h"
#include "game/clDrawManager.h"

/* A step of the setup the race and challenge game scenes (clCGame*)
 * repeat. In its own header so that only its users carry it. */

/* The start of a game scene's constructor: the draw manager, DMA
 * channels, screen transition, sound channels and the item and course
 * object managers, with resource loading off. */
static inline void RaceGame_InitManagers(void)
{
    DrawManager_GetOrCreate();
    SetResourceLoadingFlag(0);
    SceneLights_Init();
    TransitionEffect_GetOrCreate();
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    DrawEffectPool_Init();
}

/* After the race camera is set: run one system tick, then reset the
 * ranking table and create the item boxes with the default set. */
static inline void RaceGame_StartRace(void)
{
    ProcessSystemTick(0);
    GetRaceContextPtr()->ClearSlots();
    g_pcbSlotMode = 0;
    clItemBoxManager_GetOrCreate(0);
}

/* Make `*shadow` the active and the race camera, then start the race
 * (RaceGame_StartRace). The camera member goes by address: the scenes
 * read it again after Frame_SetHook. A template, so that units where
 * clShadow is only declared can include this header. */
template <class Camera>
inline void RaceGame_StartWithCamera(Camera **shadow)
{
    Frame_SetHook(0, *shadow);
    g_raceShadow = *shadow;
    RaceGame_StartRace();
}

#endif /* GAME_RACEGAMESETUP_H */
