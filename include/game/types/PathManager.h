#ifndef GAME_TYPES_PATHMANAGER_H
#define GAME_TYPES_PATHMANAGER_H

/* The race path manager: a cursor over the course path and one entry per
 * kart (PathManager_RegisterCarObject fills them, PathManager_UpdateAll
 * advances them). PathManager_Init (PathManager_Init.cpp) is its
 * constructor. The destructor keeps the symbol name
 * PathParticipantArray_Dtor: RivalRun calls it as a plain function with
 * the delete flag. */
#include "game/types/PathCursor.h"
#include "game/types/PathEntry.h"

struct CarObject;
typedef struct PathManager PathManager;
struct PathManager {
    /* 0x000 */ PathCursor cursor;
    /* 0x010 */ PathEntry entries[8];
    /* 0x4D0 */ int bonusLap;  /* laps that already gave the timer bonus (PathManager_UpdateAll) */
    /* 0x4D4 */ unsigned char active[8];
    /* 0x4DC */ unsigned char pad_4DC[0x4E8 - 0x4DC];
#ifdef __cplusplus
    PathManager(void *pathKey, CarObject *car, void *driver, float *x, float *y, float *z);
    ~PathManager();
    /* PathManager_RegisterCarObject (PathManager.c) */
    void RegisterCarObject(float *x, float *y, float *z, CarObject *car, void *driver, int slot);

    void DetachAll()
    {
        int i;

        for (i = 0; i < 8; i++) {
            entries[i].node = -1;
            active[i] = 0;
        }
    }
#endif
};

#endif /* GAME_TYPES_PATHMANAGER_H */
