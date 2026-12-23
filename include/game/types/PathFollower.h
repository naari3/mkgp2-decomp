#ifndef GAME_TYPES_PATHFOLLOWER_H
#define GAME_TYPES_PATHFOLLOWER_H

/* A computer kart's position on the course paths (PathFollower.cpp):
 * which path it follows, the cursor on it and the waypoint it is heading
 * for. clEnemyRunInterface owns one. C++ only. */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
#include "game/types/PathCursor.h"

struct KartDriver;

struct FollowerCursor : PathCursor {
    FollowerCursor(void *);
    ~FollowerCursor();
};
struct PathFollower {
    KartDriver *driver;
    int index;
    int path;
    std::auto_ptr<FollowerCursor> cursor;
    int cooldown;
    int selection;
    int mode;
    int requested;
    PathFollower(KartDriver *, int);
    ~PathFollower();
    void RequestPath(int value);
    int FindNearestWaypoint(float x, float y, float z, float maxDist);
    Waypoint *GetWaypointAhead(int offset);
    FollowerCursor *GetCursor();
    int GetWaypointIndex() const;
    int GetPath();
    void SetWaypointIndex(int index);
    void AdvanceWaypoint();
    void Update();
};

#endif /* GAME_TYPES_PATHFOLLOWER_H */
