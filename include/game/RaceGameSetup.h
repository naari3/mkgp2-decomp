#ifndef GAME_RACEGAMESETUP_H
#define GAME_RACEGAMESETUP_H

/* A step of the setup the race and challenge game scenes (clCGame*)
 * repeat. In its own header so that only its users carry it.
 *
 * The functions this calls are declared by each unit before it includes
 * this header (their declarations differ between units). */

/* The start of a game scene's constructor: the draw manager, DMA
 * channels, screen transition, sound channels and the item and course
 * object managers, with resource loading off. */
static inline void RaceGame_InitManagers(void)
{
    DrawManager_GetOrCreate();
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    TransitionEffect_GetOrCreate();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
}

/* After the race camera is set: run one system tick, then reset the
 * ranking table and create the item boxes with the default set. */
static inline void RaceGame_StartRace(void)
{
    ProcessSystemTick(0);
    RankingTable_Init(GetRaceContextPtr());
    g_pcbSlotMode = 0;
    clItemBoxManager_GetOrCreate(0);
}

/* Make `*shadow` the active and the race camera, then start the race
 * (RaceGame_StartRace). The camera member goes by address: the scenes
 * read it again after SetActiveCamera. A template, so that units where
 * clShadow is only declared can include this header. */
template <class Camera>
inline void RaceGame_StartWithCamera(Camera **shadow)
{
    SetActiveCamera(0, *shadow);
    g_raceCamera = *shadow;
    RaceGame_StartRace();
}

#endif /* GAME_RACEGAMESETUP_H */
