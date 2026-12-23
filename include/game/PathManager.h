#ifndef GAME_PATHMANAGER_H
#define GAME_PATHMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif

void PathManager_RefreshFinishPositions(void *path);
int PathManager_RegisterCarObject(void *, float *, float *, float *, int, struct KartDriver *, int);
void PathManager_UpdateAll(void *path);
float *Path_LookupCheckpointOffset(void *path, int a, int b);
void Path_ResetCursorForKart(void *, int);
int Race_CompareKartProgress(void *path, int a, int b);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PATHMANAGER_H */
