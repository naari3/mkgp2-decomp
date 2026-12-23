#ifndef GAME_TYPES_PATHFOLLOWER_H
#define GAME_TYPES_PATHFOLLOWER_H

/* A computer kart's position on the course paths (PathFollower.cpp):
 * which path it follows, the cursor on it and the waypoint it is heading
 * for. clEnemyRunInterface owns one. C++ only. */
#include "game/types/PathCursor.h"

struct KartDriver;

struct FollowerCursor : PathCursor {
    FollowerCursor(void *);
    ~FollowerCursor();
};
struct FollowerCursorOwner {
    FollowerCursor *p;
    FollowerCursorOwner() : p(0) {}
    ~FollowerCursorOwner() throw() { delete p; }
    void Assign(FollowerCursor *value) throw() {
        if (p != value) {
            delete p;
            p = value;
        }
    }
};
struct PathFollower {
    KartDriver *driver;
    int index;
    int path;
    FollowerCursorOwner cursor;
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
