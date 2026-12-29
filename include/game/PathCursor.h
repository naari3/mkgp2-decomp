#ifndef GAME_PATHCURSOR_H
#define GAME_PATHCURSOR_H

/* One course path waypoint; a list ends at the first negative flag. */
struct Waypoint {
    int flag;
    float x, y, z;
    float SegmentYaw(const Waypoint *b) const;
    float WaypointDistance(float x, float y, float z) const;
};

/* Cursor over a course path's waypoint list (constructor and
 * PathCursor::ResetToPath set it up). The path manager embeds one at 0. */
typedef struct PathCursor PathCursor;
struct PathCursor {
    /* 0x000 */ int count;        /* clLineManager::ResolveByKey: number of waypoints */
    /* 0x004 */ int cursor;       /* current waypoint, -1 before the first */
    /* 0x008 */ int progress;
    /* 0x00C */ Waypoint *points;
    PathCursor(Waypoint *points);
    ~PathCursor();
    void ResetToPath(Waypoint *points);
    int HasPathLoaded();
    int AdvanceIndex(int delta);
    int GetCurrentIndex();
    int GetTotalCount();
    Waypoint *GetWaypointPtr(int index);
    Waypoint *SetIndex(int index);
    Waypoint *Advance();
    int FindBestAhead(int start, int from, int to, float x, float y, float z, float *outDist);
    int FindNearest(float *outDist, float x, float y, float z, float maxDist);
    float Distance(float x, float y, float z);
    float OffsetDistance(int step, float x, float y, float z);
    float ProjectAlongSegment(int step, float x, float z);
    /* cursor + delta, wrapped into 0..count-1. */
    int Wrap(int delta);
};

#include "game/Terrain.h"
#include <dolphin/mtx.h>

inline int PathCursor::Wrap(int delta)
{
    int index = cursor + delta;

    if (delta >= 0) {
        while (index >= count) {
            index -= count;
        }
    } else {
        while (index < 0) {
            index += count;
        }
    }
    return index;
}

struct Waypoint;

extern "C" {

int Path_CountWaypointsAndSnapGround(Waypoint *list);

}

#endif
