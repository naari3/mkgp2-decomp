#ifndef GAME_PATHFOLLOWERPRIVATE_H
#define GAME_PATHFOLLOWERPRIVATE_H
#include <game/PathCursor.h>
#include "game/MathLib.h"

#include "game/types/KartDriver.h"
#include "game/types/PathFollower.h"
extern "C" {
int PathVariant_Select(int);
void *PathFollower_EnsureGlobalAlloc(void);
void *PathData_GetByContext(void *, int);
void PathCursor_ResetToPath(PathCursor *, void *);
#include "game/KartItem.h"
int Waypoint_FindNearest(PathCursor *path, float *outDist, float x, float y, float z, float maxDist);
void PathCursor_SetIndex(PathCursor *, int);
void Waypoint_Advance(PathCursor *);
}

static inline void FollowerLocate(PathCursor *cursor, Vec3 *position)
{
    PathCursor_SetIndex(cursor, Waypoint_FindNearest(cursor, 0, position->x,
                        position->y, position->z, 400.0f));
}
#endif
