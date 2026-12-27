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
}

static inline void FollowerLocate(PathCursor *cursor, Vec *position)
{
    cursor->SetIndex(cursor->FindNearest(0, position->x, position->y, position->z, 400.0f));
}
#endif
