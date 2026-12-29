#ifndef GAME_PATHMANAGER_H
#define GAME_PATHMANAGER_H

/* The race path manager: a cursor over the course path and one entry per
 * kart (RegisterCarObject fills them, PathManager::UpdateAll
 * advances them); PathManager.cpp. */
#include "game/PathCursor.h"
#include "game/types/PathEntry.h"

struct clCarObject;
/* Karts a path manager follows. */
enum { PATH_KARTS = 8 };

typedef struct PathManager PathManager;
struct PathManager {
    /* 0x000 */ PathCursor cursor;
    /* 0x010 */ PathEntry entries[PATH_KARTS];
    /* 0x4D0 */ int bonusLap;  /* laps that already gave the timer bonus (PathManager::UpdateAll) */
    /* 0x4D4 */ unsigned char active[PATH_KARTS];
    /* 0x4DC */ unsigned char pad_4DC[0x4E8 - 0x4DC];
    PathManager(Waypoint *path, clCarObject *car, struct KartDriver *driver, float *x, float *y, float *z);
    ~PathManager();
    int RegisterCarObject(float *x, float *y, float *z, clCarObject *car, struct KartDriver *driver, int slot);
    /* PathManager.cpp */
    Waypoint *LookupMaxProgressOffset(int kartIndex, int offsetDelta);
    PathEntry * GetEntry(int kartIndex);
    void RefreshFinishPositions();
    int CompareKartProgress(int a, int b);
    void ResetCursorForKart(int kart);
    float Distance(int a, int b);

    void DetachAll()
    {
        int i;

        for (i = 0; i < 8; i++) {
            entries[i].node = -1;
            active[i] = 0;
        }
    }

    Waypoint *LookupCheckpointOffset(int kartIndex, int offsetDelta);
    int UpdateAll();
};
#include "game/PathCursor.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartDriver;
struct PathManager;
struct Waypoint;

struct PathEntry;

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern unsigned char g_playDemoActive;
}

#endif /* GAME_PATHMANAGER_H */
