#ifndef GAME_PATHFOLLOWERPRIVATE_H
#define GAME_PATHFOLLOWERPRIVATE_H

#include "game/types/PathCursor.h"
#include <game/PathCursor.h>
#include "game/MathLib.h"

#include "game/types/KartDriver.h"
#include "game/types/PathFollower.h"
#include "game/PathData.h"
extern "C" {
int PathVariant_Select(int rank);
#include "game/KartItem.h"
}

static inline void FollowerLocate(PathCursor *cursor, Vec *position)
{
    cursor->SetIndex(cursor->FindNearest(0, position->x, position->y, position->z, 400.0f));
}
#endif
