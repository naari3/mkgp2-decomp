#ifndef GAME_PATHMANAGER_H
#define GAME_PATHMANAGER_H

#include "game/types/PathManager.h"
#include "game/types/PathCursor.h"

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
