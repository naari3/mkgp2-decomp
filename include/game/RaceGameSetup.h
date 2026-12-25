#ifndef GAME_RACEGAMESETUP_H
#define GAME_RACEGAMESETUP_H

/* A step of the setup the race and challenge game scenes (clCGame*)
 * repeat. In its own header so that only its users carry it.
 *
 * The functions this calls are declared by each unit before it includes
 * this header (their declarations differ between units). */

/* After the race camera is set: run one system tick, then reset the
 * ranking table and create the item boxes with the default set. */
static inline void RaceGame_StartRace(void)
{
    ProcessSystemTick(0);
    RankingTable_Init(GetRaceContextPtr());
    g_pcbSlotMode = 0;
    clItemBoxManager_GetOrCreate(0);
}

#endif /* GAME_RACEGAMESETUP_H */
