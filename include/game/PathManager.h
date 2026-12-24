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
int PathManager_UpdateAll(struct PathManager *path);
float *Path_LookupCheckpointOffset(struct PathManager *path, int a, int b);
void Path_ResetCursorForKart(struct PathManager *path, int kart);
int Race_CompareKartProgress(struct PathManager *path, int a, int b);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PATHMANAGER_H */
