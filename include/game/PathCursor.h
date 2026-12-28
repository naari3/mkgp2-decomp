#ifndef GAME_PATHCURSOR_H
#define GAME_PATHCURSOR_H

#include "game/types/Vec.h"

#include "game/types/PathCursor.h"


#include "game/Terrain.h"
#include "game/MathInline.h"
#include "game/types/mtx_fns.h"

static inline int PathCursor_Wrap(PathCursor *path, int delta)
{
    int index = path->cursor + delta;

    if (delta >= 0) {
        while (index >= path->count) {
            index -= path->count;
        }
    } else {
        while (index < 0) {
            index += path->count;
        }
    }
    return index;
}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#include "game/types/teSingleton.h"
class clLineManager;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/PathCursor.h"
struct Waypoint;

extern "C" {

int Path_CountWaypointsAndSnapGround(struct Waypoint *list);

}

#include "game/types/PathCursor.h"

#endif
