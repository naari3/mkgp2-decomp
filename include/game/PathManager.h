#ifndef GAME_PATHMANAGER_H
#define GAME_PATHMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartDriver;
struct PathManager;

#ifdef __cplusplus
extern "C" {
#endif

void PathManager_RefreshFinishPositions(struct PathManager *path);
#ifndef PATHMANAGER_OWNER /* the callers' view; PathManager.cpp defines it as `int PathManager_UpdateAll(UpdateManager *self)` */
int PathManager_UpdateAll(struct PathManager *path);
#endif
#ifndef PATHMANAGER_OWNER /* the callers' view; PathManager.cpp defines it as `void *Path_LookupCheckpointOffset(PathManager *self, int kartIndex, int offsetDelta)` */
float *Path_LookupCheckpointOffset(struct PathManager *path, int kartIndex, int offsetDelta);
#endif
void Path_ResetCursorForKart(struct PathManager *path, int kart);
int Race_CompareKartProgress(struct PathManager *path, int a, int b);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PathEntry;

#ifdef __cplusplus
extern "C" {
#endif

struct PathEntry *PathManager_GetEntrySubStruct(struct PathManager *path, int index);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_playDemoActive;
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/RivalWaypoint.h"

#ifdef __cplusplus
extern "C" {
#endif

RivalWaypoint *Path_LookupMaxProgressOffset(struct PathManager *path, int index, int depth);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PATHMANAGER_H */
