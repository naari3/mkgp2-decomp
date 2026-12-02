#ifndef GAME_TYPES_RACEHUDSLOTS_H
#define GAME_TYPES_RACEHUDSLOTS_H

/* The display slots of the race HUD (RaceHud, 0x80 bytes) that the C
 * setters hand to __dynamic_cast to look up a display. Unsigned: the setters
 * test them with cmplwi. */
typedef struct RaceHudSlots {
    char pad_00[0x1C];
    unsigned int lapDisp;   /* 0x1C: LapDisp, HUD_SetTotalLaps */
    unsigned int rankDisp;  /* 0x20: RnkDisp, HUD_SetRacePosition */
    char pad_24[0x6C - 0x24];
    int currentLap;         /* 0x6C: HUD_SetCurrentLap */
} RaceHudSlots;

#endif /* GAME_TYPES_RACEHUDSLOTS_H */
